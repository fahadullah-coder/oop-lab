#ifndef SMARTHOME_H
#define SMARTHOME_H

#include "SmartDevice.h"
#include "Room.h"
#include "Automation.h"
#include "EnergyLog.h"
#include "SmartLight.h"
#include "Thermostat.h"
#include "SecurityCamera.h"
#include "SmartLock.h"
#include "SmartSpeaker.h"
#include <vector>

// ============================================================
//  SmartHome.h
//  Aggregation: holds lists of Rooms, Automations, Devices
//  Contains template function findDevice<T>()
//  Contains static device count access
// ============================================================

class SmartHome {
private:
    string homeID;
    string ownerName;
    string wifiNetwork;
    vector<Room*> rooms;          // aggregation of rooms
    vector<Automation*> automations; // aggregation of automations
    vector<SmartDevice*> allDevices; // owns all devices (heap)
    vector<EnergyLog*> energyLogs;

public:
    SmartHome();
    SmartHome(string id, string owner, string wifi);
    ~SmartHome(); // deletes all heap-allocated objects

    // Getters
    string getHomeID() const;
    string getOwnerName() const;
    string getWifiNetwork() const;

    // Room management
    void addRoom(Room *room);
    Room* findRoomByID(string id) const;
    void listRooms() const;

    // Automation management
    void addAutomation(Automation *a);
    void listAutomations() const;
    void runAllAutomations(string condition, string time);

    // Device management
    void addDevice(SmartDevice *device);
    void removeDevice(string deviceID);
    SmartDevice* findDevice(string deviceID) const;
    void listAllDevices() const;
    void generateAllReports() const;

    // Energy
    void addEnergyLog(EnergyLog *log);
    void getEnergyDashboard() const;

    // Template function: generic device finder by type
    // Usage: findDevice<SmartLight>("ID001")
    template<typename T>
    T* findDeviceByType(string deviceID) const {
        for(SmartDevice *d : allDevices) {
            if(d->getDeviceID() == deviceID) {
                T* typed = dynamic_cast<T*>(d);
                if(typed != nullptr) return typed;
            }
        }
        return nullptr;
    }

    // Display home summary
    void displayHomeSummary() const;
};

#endif
