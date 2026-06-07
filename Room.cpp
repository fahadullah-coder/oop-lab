#include "Room.h"

// ============================================================
//  Room.cpp
// ============================================================

Room::Room()
    : roomID("R000"), roomName("Unnamed Room"), floor(1) {}

Room::Room(string id, string name, int flr)
    : roomID(id), roomName(name), floor(flr) {}

Room::~Room() {
    // Aggregation: we do not delete devices here (SmartHome owns them)
    devices.clear();
}

string Room::getRoomID() const { return roomID; }
string Room::getRoomName() const { return roomName; }
int Room::getFloor() const { return floor; }
int Room::getDeviceCount() const { return (int)devices.size(); }

void Room::addDevice(SmartDevice *device) {
    if(device == nullptr) return;
    devices.push_back(device);
    cout<<"[Room] Device '"<<device->getName()<<"' added to room '"<<roomName<<"'."<<endl;
}

void Room::removeDevice(string deviceID) {
    for(int i = 0; i < (int)devices.size(); i++) {
        if(devices[i]->getDeviceID() == deviceID) {
            cout<<"[Room] Device '"<<devices[i]->getName()<<"' removed from '"<<roomName<<"'."<<endl;
            devices.erase(devices.begin() + i);
            return;
        }
    }
    cout<<"[Room] Device ID '"<<deviceID<<"' not found in '"<<roomName<<"'."<<endl;
}

void Room::turnAllOff() {
    cout<<"[Room] Turning off all devices in '"<<roomName<<"'..."<<endl;
    for(SmartDevice *d : devices) {
        if(d->getIsOn())
            d->toggle();
    }
    cout<<"[Room] All devices in '"<<roomName<<"' turned off."<<endl;
}

void Room::getRoomStatus() const {
    cout<<"====== Room: "<<roomName<<" (Floor "<<floor<<") ======"<<endl;
    cout<<"  Room ID    : "<<roomID<<endl;
    cout<<"  Devices    : "<<devices.size()<<endl;
    if(devices.empty()) {
        cout<<"  (No devices in this room)"<<endl;
    } else {
        for(SmartDevice *d : devices) {
            cout<<"  >> "<<*d<<endl;
        }
    }
    cout<<"========================================="<<endl;
}

SmartDevice* Room::findDeviceByID(string id) const {
    for(SmartDevice *d : devices)
        if(d->getDeviceID() == id) return d;
    return nullptr;
}
