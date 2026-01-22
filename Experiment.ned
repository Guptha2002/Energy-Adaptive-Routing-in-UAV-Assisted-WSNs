package Experiment;

simple App {
    parameters:
        string traffic = default("streaming");
        double packetInterval @unit(s) = default(1s);
        int payloadBytes @unit(B) = default(64B);
    gates: output out;
}
simple Radio {
    parameters: string txRange = default("38m");
    gates: input in; output out; input radioIn @directIn;
}
simple Energy {
    parameters:
        double initialJoules @unit(J) = default(20J);
        double supplyVoltage @unit(V) = default(3V);
        double radioTx_mA = default(17.4);
        double radioRx_mA = default(19.7);
        double sleep_mA = default(0.06);
}
simple Mobility {
    parameters:
        double speed @unit(mps) = default(0mps);
        string pattern = default("stationary");
}
simple Routing {
    parameters:
        string protocolA = default("baseline");
        string protocolB = default("baseline");
        bool compareAB = default(false);
    gates: input appIn; output radioOut; input radioIn;
}

module Node {
    parameters:
        int id;
        @display("i=misc/node_vs");
    gates: input radioIn @directIn;
    submodules:
        app: App; routing: Routing; radio: Radio; energy: Energy;
    connections:
        app.out --> routing.appIn;
        routing.radioOut --> radio.in;
        radio.out --> routing.radioIn;
        radioIn --> radio.radioIn;
}

module Sink {
    parameters:
        @display("i=misc/drone");
    gates: input radioIn @directIn;
    submodules:
        app: App; routing: Routing; radio: Radio; energy: Energy; mobility: Mobility;
    connections:
        app.out --> routing.appIn;
        routing.radioOut --> radio.in;
        radio.out --> routing.radioIn;
        radioIn --> radio.radioIn;
}

network WsnNetwork
{
    parameters:
        int numNodes = 18;
        string topologyType = "uav_sink";
        @display("bgb=600,600");
        @signal[delay](type="double");
        @statistic[delay](record=vector,mean);

    submodules:
        sink[1]: Sink {
            @display("p=300,300"); // Center of the circle
        }
        node[numNodes]: Node {
            id = index;
            // CRITICAL FIX: Place nodes at (300, 100) so they are ON the drone's path.
            // If they are at (100,100), the drone never reaches them!
            @display("p=300,100,m,5,50,50");
        }
}