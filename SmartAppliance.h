#ifndef SMARTAPPLIANCE_H
#define SMARTAPPLIANCE_H

#include "SmartDevice.h"

// ============================================================
//  SmartAppliance.h
//  Intermediate abstract base class inheriting SmartDevice
//  SmartLock and SmartSpeaker inherit from this
// ============================================================

class SmartAppliance : public SmartDevice {
private:
    double powerRating; // in Watts
    string runMode;     // "idle", "running", "standby"

public:
    SmartAppliance();
    SmartAppliance(string id, string n, string loc, string fw,
                   double power, string mode);
    SmartAppliance(const SmartAppliance &other); // copy constructor
    virtual ~SmartAppliance();

    // Getters
    double getPowerRating() const;
    string getRunMode() const;

    // Setters
    void setPowerRating(double p);
    void setRunMode(string m);

    // SmartAppliance methods
    virtual void startCycle();
    virtual double getPowerUsage() const;

    // Still pure virtual from SmartDevice
    void toggle() override = 0;
    void getStatus() const override = 0;
    void generateReport() const override = 0;
};

#endif
