#ifndef WSN_MODULES_H
#define WSN_MODULES_H

#include <omnetpp.h>
#include <cstring>
#include <cmath>

using namespace omnetpp;

// --- Packet ---
class WsnPacket : public cPacket {
  public:
    simtime_t creationTime;
    WsnPacket(const char *name = nullptr) : cPacket(name) {}
    WsnPacket(const WsnPacket& other) : cPacket(other) { creationTime = other.creationTime; }
    virtual WsnPacket *dup() const override { return new WsnPacket(*this); }
};

// --- Modules ---

class App : public cSimpleModule {
    cMessage *timer;
    int seq;
    double interval;
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

class Energy : public cSimpleModule {
    double residualJoules;
    double txCost;
    double rxCost;
  public:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override {}
    bool consumeTx();
    bool consumeRx();
};

class Mobility : public cSimpleModule {
    cMessage *moveTimer;
    double speed;
    double angle;
    double radius;
    double centerX, centerY;
    std::string pattern;
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void updatePosition();
};

class Radio : public cSimpleModule {
    double range;
    Energy *energyMod;
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    void sendWireless(cMessage *msg);
    double getDist(cModule *a, cModule *b);
};

class Routing : public cSimpleModule {
    long sent;
    long received;
    cHistogram delayStats;
    simsignal_t delaySignal;
    std::string protocol;
  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};

#endif
