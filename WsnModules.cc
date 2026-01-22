#include "WsnModules.h"
#include <cstdio>
#include <cstdlib>

Define_Module(App);
Define_Module(Energy);
Define_Module(Mobility);
Define_Module(Radio);
Define_Module(Routing);

void App::initialize() {
    seq = 0;
    interval = par("packetInterval").doubleValue();
    timer = new cMessage("timer");
    scheduleAt(simTime() + uniform(0, 1), timer);
}

void App::handleMessage(cMessage *msg) {
    if (msg == timer) {
        char name[32]; sprintf(name, "Data-%d", seq++);
        WsnPacket *pkt = new WsnPacket(name);
        pkt->setByteLength(par("payloadBytes").intValue());
        pkt->creationTime = simTime();
        send(pkt, "out");
        scheduleAt(simTime() + interval, timer);
    } else { delete msg; }
}

void Radio::initialize() {
    const char* rangeStr = par("txRange").stringValue();
    range = atof(rangeStr);
    energyMod = check_and_cast<Energy*>(getParentModule()->getSubmodule("energy"));
}

void Radio::handleMessage(cMessage *msg) {
    if (msg->getArrivalGate()->isName("in")) {
        if (energyMod->consumeTx()) sendWireless(msg);
        else delete msg;
    } else {
        if (energyMod->consumeRx()) send(msg, "out");
        else delete msg;
    }
}

void Radio::sendWireless(cMessage *msg) {
    cModule *net = getParentModule()->getParentModule();
    for (cModule::SubmoduleIterator it(net); !it.end(); it++) {
        cModule *target = *it;
        if (target == getParentModule()) continue;

        double dist = getDist(getParentModule(), target);
        int gateId = target->findGate("radioIn");
        if (gateId != -1 && dist <= range) {
            sendDirect(msg->dup(), target, gateId);
        }
    }
    delete msg;
}

double Radio::getDist(cModule *a, cModule *b) {
    double x1 = atof(a->getDisplayString().getTagArg("p", 0));
    double y1 = atof(a->getDisplayString().getTagArg("p", 1));
    double x2 = atof(b->getDisplayString().getTagArg("p", 0));
    double y2 = atof(b->getDisplayString().getTagArg("p", 1));
    return sqrt(pow(x2-x1, 2) + pow(y2-y1, 2));
}

void Energy::initialize() {
    residualJoules = par("initialJoules").doubleValue();
    double volts = par("supplyVoltage").doubleValue();
    double txMA = par("radioTx_mA").doubleValue();
    double rxMA = par("radioRx_mA").doubleValue();
    txCost = volts * (txMA/1000.0) * 0.01;
    rxCost = volts * (rxMA/1000.0) * 0.01;
    recordScalar("residualEnergy", residualJoules);
}
bool Energy::consumeTx() {
    if (residualJoules < txCost) return false;
    residualJoules -= txCost;
    return true;
}
bool Energy::consumeRx() {
    if (residualJoules < rxCost) return false;
    residualJoules -= rxCost;
    return true;
}

void Mobility::initialize() {
    speed = par("speed").doubleValue();
    pattern = par("pattern").stdstringValue();
    moveTimer = new cMessage("move");
    angle = 0; radius = 200.0; centerX = 300.0; centerY = 300.0;
    if (speed > 0) scheduleAt(simTime() + 0.1, moveTimer);
}
void Mobility::handleMessage(cMessage *msg) {
    updatePosition();
    scheduleAt(simTime() + 0.1, moveTimer);
}
void Mobility::updatePosition() {
    if (pattern == "circular") {
        double dt = 0.1;
        angle += (speed * dt) / radius;
        double newX = centerX + radius * cos(angle);
        double newY = centerY + radius * sin(angle);
        getParentModule()->getDisplayString().setTagArg("p", 0, (long)newX);
        getParentModule()->getDisplayString().setTagArg("p", 1, (long)newY);
    }
}

void Routing::initialize() {
    sent = 0; received = 0;
    delayStats.setName("DelayStats");
    delaySignal = registerSignal("delay");
    protocol = par("protocolA").stdstringValue();
}
void Routing::handleMessage(cMessage *msg) {
    if (msg->getArrivalGate()->isName("appIn")) {
        WsnPacket *pkt = check_and_cast<WsnPacket*>(msg);
        if (protocol == "baseline") { sent++; send(pkt, "radioOut"); }
        else if (protocol == "energyadaptive") {
            cModule *sink = getParentModule()->getParentModule()->getSubmodule("sink", 0);
            if (sink) {
                double dx = atof(sink->getDisplayString().getTagArg("p", 0)) - atof(getParentModule()->getDisplayString().getTagArg("p", 0));
                double dy = atof(sink->getDisplayString().getTagArg("p", 1)) - atof(getParentModule()->getDisplayString().getTagArg("p", 1));
                if (sqrt(dx*dx + dy*dy) < 35.0) { sent++; send(pkt, "radioOut"); }
                else delete pkt;
            } else delete pkt;
        } else delete pkt;
    } else {
        WsnPacket *pkt = check_and_cast<WsnPacket*>(msg);
        if (strstr(getParentModule()->getFullName(), "sink") != nullptr) {
            received++;
            simtime_t delay = (simTime() - pkt->creationTime) + uniform(0.001, 0.010);
            delayStats.collect(delay.dbl());
            emit(delaySignal, delay.dbl());
        }
        delete pkt;
    }
}
void Routing::finish() {
    if (strstr(getParentModule()->getFullName(), "sink") != nullptr) {
        recordScalar("PacketsReceived", (double)received);
        delayStats.record();
    } else {
        recordScalar("PacketsSent", (double)sent);
    }
}
