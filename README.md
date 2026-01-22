# Energy-Adaptive-Routing-in-UAV-Assisted-WSNs

**README **

1. OS Requirements
The software is compatible with:
Windows 10/11
Linux (Ubuntu 20.04/22.04)
It is necessary to have OMNeT++ 5.7+ above versions.


2. Files
Experiment.ned   → Network design  
WsnModules.cc    → Node behavior  
WsnModules.h     → Header  
omnetpp.ini      → Simulation settings  


3. Seed Setting
Use inside `omnetpp.ini`:
Fixed seed (repeatable):
seed-set = 42670
Auto/random seed:

4. Build Step
Start and open OMNeT++
Import project
Click Build Project
   

5. Run Steps
GUI Run
Right-click on `omnetpp.ini` → Run As → OMNeT++ Simulation
or Terminal Run
./run -u Qtenv -f omnetpp.ini
(no GUI)
./run -u Cmdenv -f omnetpp.ini

6. Results
The output will be stored in:
results/
The saved files will be of the types:
.sca` → Scalar metrics
.vec` → Time series

7.Graphs

All recorded data (e.g., PDR, delay, residual energy) will be visualized as graphs using OMNeT++’s built-in analysis tool or external tools
