#include "Thermostat.h"

// ============================================================
//  Thermostat.cpp
// ============================================================

Thermostat::Thermostat()
    : SmartDevice(), targetTemperature(22.0), currentTemperature(20.0),
      mode("auto"), hasSchedule(false) {}

Thermostat::Thermostat(string id, string n, string loc, string fw,
                       double target, double current, string m)
    : SmartDevice(id, n, loc, fw), targetTemperature(target),
      currentTemperature(current), mode(m), hasSchedule(false) {}

Thermostat::Thermostat(const Thermostat &other)
    : SmartDevice(other), targetTemperature(other.targetTemperature),
      currentTemperature(other.currentTemperature), mode(other.mode),
      scheduledTime(other.scheduledTime), scheduledAction(other.scheduledAction),
      hasSchedule(other.hasSchedule) {}

Thermostat::~Thermostat() {
    cout<<"[~Thermostat] '"<<getName()<<"' destroyed."<<endl;
}

// Getters
double Thermostat::getTargetTemperature() const { return targetTemperature; }
double Thermostat::getCurrentTemperature() const { return currentTemperature; }
string Thermostat::getMode() const { return mode; }

// Setters
void Thermostat::setTargetTemperature(double t) { targetTemperature = t; }
void Thermostat::setCurrentTemperature(double t) { currentTemperature = t; }
void Thermostat::setMode(string m) { mode = m; }

void Thermostat::changeMode(string m) {
    mode = m;
    cout<<"[Thermostat] '"<<getName()<<"' mode changed to: "<<mode<<endl;
}

void Thermostat::toggle() {
    if(getIsOn()) {
        turnOff();
        cout<<"[Thermostat] '"<<getName()<<"' turned OFF."<<endl;
    } else {
        turnOn();
        cout<<"[Thermostat] '"<<getName()<<"' turned ON. Mode: "<<mode
            <<" | Target: "<<targetTemperature<<"C"<<endl;
    }
}

void Thermostat::getStatus() const {
    cout<<"--- Thermostat Status ---"<<endl;
    cout<<"  Name        : "<<getName()<<endl;
    cout<<"  ID          : "<<getDeviceID()<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "ON" : "OFF")<<endl;
    cout<<"  Mode        : "<<mode<<endl;
    cout<<"  Target Temp : "<<targetTemperature<<"°C"<<endl;
    cout<<"  Current Temp: "<<currentTemperature<<"°C"<<endl;
    cout<<"  Firmware    : "<<getFirmwareVersion()<<endl;
    if(hasSchedule)
        cout<<"  Schedule    : "<<scheduledTime<<" -> "<<scheduledAction<<endl;
    else
        cout<<"  Schedule    : None"<<endl;
    cout<<"-------------------------"<<endl;
}

void Thermostat::generateReport() const {
    cout<<"====== Thermostat Report ======"<<endl;
    cout<<"  Device      : "<<getName()<<" ("<<getDeviceID()<<")"<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "Active" : "Inactive")<<endl;
    cout<<"  Mode        : "<<mode<<endl;
    cout<<"  Target Temp : "<<targetTemperature<<"°C"<<endl;
    cout<<"  Current Temp: "<<currentTemperature<<"°C"<<endl;
    if(currentTemperature < targetTemperature && mode == "heat")
        cout<<"  Action      : Heating in progress..."<<endl;
    else if(currentTemperature > targetTemperature && mode == "cool")
        cout<<"  Action      : Cooling in progress..."<<endl;
    else
        cout<<"  Action      : Temperature stable."<<endl;
    cout<<"==============================="<<endl;
}

void Thermostat::schedule(string time, string action) {
    scheduledTime = time;
    scheduledAction = action;
    hasSchedule = true;
    cout<<"[Thermostat] '"<<getName()<<"' scheduled: at "<<time<<" -> "<<action<<endl;
}

void Thermostat::cancelSchedule() {
    hasSchedule = false;
    scheduledTime = "";
    scheduledAction = "";
    cout<<"[Thermostat] '"<<getName()<<"' schedule cancelled."<<endl;
}
