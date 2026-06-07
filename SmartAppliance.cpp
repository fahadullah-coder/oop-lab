#include "SmartAppliance.h"

// ============================================================
//  SmartAppliance.cpp
// ============================================================

SmartAppliance::SmartAppliance()
    : SmartDevice(), powerRating(100.0), runMode("idle") {}

SmartAppliance::SmartAppliance(string id, string n, string loc, string fw,
                               double power, string mode)
    : SmartDevice(id, n, loc, fw), powerRating(power), runMode(mode) {}

SmartAppliance::SmartAppliance(const SmartAppliance &other)
    : SmartDevice(other), powerRating(other.powerRating), runMode(other.runMode) {}

SmartAppliance::~SmartAppliance() {}

double SmartAppliance::getPowerRating() const { return powerRating; }
string SmartAppliance::getRunMode() const { return runMode; }

void SmartAppliance::setPowerRating(double p) { powerRating = p; }
void SmartAppliance::setRunMode(string m) { runMode = m; }

void SmartAppliance::startCycle() {
    runMode = "running";
    cout<<"[SmartAppliance] '"<<getName()<<"' cycle started. Mode: running."<<endl;
}

double SmartAppliance::getPowerUsage() const {
    if(runMode == "running") return powerRating;
    if(runMode == "standby") return powerRating * 0.05;
    return 0.0;
}
