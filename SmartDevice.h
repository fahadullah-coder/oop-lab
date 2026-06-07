#ifndef SMARTDEVICE_H
#define SMARTDEVICE_H

#include <iostream>
#include <string>
using namespace std;

// ============================================================
//  SmartDevice.h
//  Abstract base class for all smart home devices.
//  Demonstrates: Abstraction, Encapsulation, Inheritance base
// ============================================================

// Static device counter (tracks total devices ever created)
// Declared here, defined in SmartDevice.cpp
class SmartDevice {
private:
    string deviceID;
    string name;
    string location;
    bool isOn;
    string firmwareVersion;

    static int deviceCount; // static member: counts all devices

public:
    // Constructors & Destructor
    SmartDevice();
    SmartDevice(string id, string n, string loc, string fw);
    SmartDevice(const SmartDevice &other); // copy constructor
    virtual ~SmartDevice();

    // Getters
    string getDeviceID() const;
    string getName() const;
    string getLocation() const;
    bool getIsOn() const;
    string getFirmwareVersion() const;
    static int getDeviceCount();

    // Setters
    void setDeviceID(string id);
    void setName(string n);
    void setLocation(string loc);
    void setFirmwareVersion(string fw);

    // Pure virtual methods (abstraction)
    virtual void toggle() = 0;
    virtual void getStatus() const = 0;
    virtual void generateReport() const = 0;

    // Non-pure virtual
    virtual void restart();

    // Power control helpers
    void turnOn();
    void turnOff();

    // Operator overloading: compare two devices by ID
    bool operator==(const SmartDevice &other) const;

    // Friend function: stream output operator
    friend ostream &operator<<(ostream &out, const SmartDevice &d);
protected:
    // Protected setter for derived classes to change power state safely
    void setIsOn(bool on);
};

#endif
