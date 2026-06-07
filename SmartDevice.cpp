#include "SmartDevice.h"

// ============================================================
//  SmartDevice.cpp
//  Definitions for abstract base class SmartDevice
// ============================================================

// Static member definition
int SmartDevice::deviceCount = 0;

// Default constructor
SmartDevice::SmartDevice() {
    deviceID = "UNKNOWN";
    name = "Unnamed Device";
    location = "Unassigned";
    isOn = false;
    firmwareVersion = "1.0.0";
    deviceCount++;
}

// Parameterized constructor (uses initializer list)
SmartDevice::SmartDevice(string id, string n, string loc, string fw)
    : deviceID(id), name(n), location(loc), isOn(false), firmwareVersion(fw) {
    deviceCount++;
}

// Copy constructor
SmartDevice::SmartDevice(const SmartDevice &other)
    : deviceID(other.deviceID), name(other.name), location(other.location),
      isOn(other.isOn), firmwareVersion(other.firmwareVersion) {
    deviceCount++;
}

// Destructor
SmartDevice::~SmartDevice() {
    deviceCount--;
}

// --- Getters ---
string SmartDevice::getDeviceID() const { return deviceID; }
string SmartDevice::getName() const { return name; }
string SmartDevice::getLocation() const { return location; }
bool SmartDevice::getIsOn() const { return isOn; }
string SmartDevice::getFirmwareVersion() const { return firmwareVersion; }
int SmartDevice::getDeviceCount() { return deviceCount; }

// --- Setters ---
void SmartDevice::setDeviceID(string id) { deviceID = id; }
void SmartDevice::setName(string n) { name = n; }
void SmartDevice::setLocation(string loc) { location = loc; }
void SmartDevice::setFirmwareVersion(string fw) { firmwareVersion = fw; }

// Restart: sets isOn to false then true (base implementation)
void SmartDevice::restart() {
    isOn = false;
    cout<<"[SYSTEM] Device '"<<name<<"' is restarting..."<<endl;
    isOn = true;
    cout<<"[SYSTEM] Device '"<<name<<"' restarted successfully."<<endl;
}

// Power control helpers
void SmartDevice::turnOn() {
    if(!isOn) {
        isOn = true;
        cout<<"[SmartDevice] '"<<name<<"' turned ON."<<endl;
    }
}

void SmartDevice::turnOff() {
    if(isOn) {
        isOn = false;
        cout<<"[SmartDevice] '"<<name<<"' turned OFF."<<endl;
    }
}

// Protected setter implementation
void SmartDevice::setIsOn(bool on) { isOn = on; }

// Operator == : compares devices by deviceID
bool SmartDevice::operator==(const SmartDevice &other) const {
    return deviceID == other.deviceID;
}

// Friend operator << : stream output
ostream &operator<<(ostream &out, const SmartDevice &d) {
    out<<"[Device] ID: "<<d.deviceID<<" | Name: "<<d.name
       <<" | Location: "<<d.location<<" | Status: "<<(d.isOn ? "ON" : "OFF");
    return out;
}
