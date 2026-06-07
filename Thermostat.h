#ifndef THERMOSTAT_H
#define THERMOSTAT_H

#include "SmartDevice.h"
#include "Schedulable.h"

// ============================================================
//  Thermostat.h
//  Inherits SmartDevice, implements Schedulable
// ============================================================

class Thermostat : public SmartDevice, public Schedulable {
private:
    double targetTemperature;
    double currentTemperature;
    string mode; // "heat", "cool", "auto"
    string scheduledTime;
    string scheduledAction;
    bool hasSchedule;

public:
    Thermostat();
    Thermostat(string id, string n, string loc, string fw,
               double target, double current, string m);
    Thermostat(const Thermostat &other); // copy constructor
    ~Thermostat();

    // Getters
    double getTargetTemperature() const;
    double getCurrentTemperature() const;
    string getMode() const;

    // Setters
    void setTargetTemperature(double t);
    void setCurrentTemperature(double t);
    void setMode(string m);

    void changeMode(string m);

    // Overridden from SmartDevice
    void toggle() override;
    void getStatus() const override;
    void generateReport() const override;

    // Overridden from Schedulable
    void schedule(string time, string action) override;
    void cancelSchedule() override;
};

#endif
