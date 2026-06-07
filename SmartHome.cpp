#include "SmartHome.h"

// ============================================================
//  SmartHome.cpp
// ============================================================

SmartHome::SmartHome()
    : homeID("HOME001"), ownerName("Owner"), wifiNetwork("HomeNet") {}

SmartHome::SmartHome(string id, string owner, string wifi)
    : homeID(id), ownerName(owner), wifiNetwork(wifi) {}

// Destructor: deletes all heap-allocated objects
SmartHome::~SmartHome() {
    cout<<endl<<"[SmartHome] Shutting down and freeing memory..."<<endl;
    for(SmartDevice *d : allDevices) delete d;
    for(Room *r : rooms) delete r;
    for(Automation *a : automations) delete a;
    for(EnergyLog *e : energyLogs) delete e;
    cout<<"[SmartHome] All resources released."<<endl;
}

string SmartHome::getHomeID() const { return homeID; }
string SmartHome::getOwnerName() const { return ownerName; }
string SmartHome::getWifiNetwork() const { return wifiNetwork; }

void SmartHome::addRoom(Room *room) {
    if(room == nullptr) return;
    rooms.push_back(room);
    cout<<"[SmartHome] Room '"<<room->getRoomName()<<"' added."<<endl;
}

Room* SmartHome::findRoomByID(string id) const {
    for(Room *r : rooms)
        if(r->getRoomID() == id) return r;
    return nullptr;
}

void SmartHome::listRooms() const {
    cout<<"====== Rooms in "<<ownerName<<"'s Home ======"<<endl;
    if(rooms.empty()) {
        cout<<"  No rooms added yet."<<endl;
    } else {
        for(Room *r : rooms)
            cout<<"  >> ["<<r->getRoomID()<<"] "<<r->getRoomName()
                <<" (Floor "<<r->getFloor()
                <<") | Devices: "<<r->getDeviceCount()<<endl;
    }
    cout<<"========================================"<<endl;
}

void SmartHome::addAutomation(Automation *a) {
    if(a == nullptr) return;
    automations.push_back(a);
    cout<<"[SmartHome] Automation rule '"<<a->getRuleID()<<"' added."<<endl;
}

void SmartHome::listAutomations() const {
    cout<<"====== Automation Rules ======"<<endl;
    if(automations.empty()) {
        cout<<"  No rules defined."<<endl;
    } else {
        for(Automation *a : automations)
            a->displayRule();
    }
    cout<<"=============================="<<endl;
}

void SmartHome::runAllAutomations(string condition, string time) {
    cout<<"[SmartHome] Running automation evaluation (Condition: "
        <<condition<<" | Time: "<<time<<")..."<<endl;
    for(Automation *a : automations)
        a->evaluateTrigger(condition, time);
}

void SmartHome::addDevice(SmartDevice *device) {
    if(device == nullptr) return;
    allDevices.push_back(device);
    cout<<"[SmartHome] Device '"<<device->getName()<<"' ("
        <<device->getDeviceID()<<") registered."<<endl;
}

void SmartHome::removeDevice(string deviceID) {
    for(int i = 0; i < (int)allDevices.size(); i++) {
        if(allDevices[i]->getDeviceID() == deviceID) {
            cout<<"[SmartHome] Removing device '"<<allDevices[i]->getName()<<"'."<<endl;
            delete allDevices[i];
            allDevices.erase(allDevices.begin() + i);
            return;
        }
    }
    cout<<"[SmartHome] Device '"<<deviceID<<"' not found."<<endl;
}

SmartDevice* SmartHome::findDevice(string deviceID) const {
    for(SmartDevice *d : allDevices)
        if(d->getDeviceID() == deviceID) return d;
    return nullptr;
}

void SmartHome::listAllDevices() const {
    cout<<"====== All Registered Devices ("<<allDevices.size()<<") ======"<<endl;
    if(allDevices.empty()) {
        cout<<"  No devices registered."<<endl;
    } else {
        for(SmartDevice *d : allDevices)
            cout<<"  >> "<<*d<<endl;
    }
    cout<<"====================================="<<endl;
}

void SmartHome::generateAllReports() const {
    cout<<endl<<"====== FULL HOME DEVICE REPORTS ======"<<endl;
    for(SmartDevice *d : allDevices)
        d->generateReport();
    cout<<"======================================"<<endl;
}

void SmartHome::addEnergyLog(EnergyLog *log) {
    if(log == nullptr) return;
    energyLogs.push_back(log);
}

void SmartHome::getEnergyDashboard() const {
    cout<<"====== ENERGY DASHBOARD ======"<<endl;
    cout<<"  Home        : "<<ownerName<<"'s Smart Home"<<endl;
    cout<<"  Total Logs  : "<<energyLogs.size()<<endl;
    double grandTotal = 0.0;
    for(EnergyLog *e : energyLogs) {
        e->getMonthlyReport();
        grandTotal += e->getTotalKWH();
    }
    cout<<"  Grand Total : "<<grandTotal<<" kWh"<<endl;
    cout<<"=============================="<<endl;
}

void SmartHome::displayHomeSummary() const {
    cout<<endl;
    cout<<"  +-------------------------------------------------+"<<endl;
    cout<<"  |           SMART HOME SYSTEM SUMMARY            |"<<endl;
    cout<<"  +-------------------------------------------------+"<<endl;
    cout<<"  | Home ID    : "<<homeID<<endl;
    cout<<"  | Owner      : "<<ownerName<<endl;
    cout<<"  | WiFi       : "<<wifiNetwork<<endl;
    cout<<"  | Rooms      : "<<rooms.size()<<endl;
    cout<<"  | Devices    : "<<allDevices.size()
        <<" (Total ever: "<<SmartDevice::getDeviceCount()<<")"<<endl;
    cout<<"  | Automations: "<<automations.size()<<endl;
    cout<<"  | Energy Logs: "<<energyLogs.size()<<endl;
    cout<<"  +-------------------------------------------------+"<<endl;
}
