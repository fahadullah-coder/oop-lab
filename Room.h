#ifndef ROOM_H
#define ROOM_H

#include "SmartDevice.h"
#include <vector>

// ============================================================
//  Room.h
//  Aggregation: holds a list of SmartDevice pointers
// ============================================================

class Room {
private:
    string roomID;
    string roomName;
    int floor;
    vector<SmartDevice*> devices; // aggregation (does not own)

public:
    Room();
    Room(string id, string name, int flr);
    ~Room();

    // Getters
    string getRoomID() const;
    string getRoomName() const;
    int getFloor() const;
    int getDeviceCount() const;

    // Room methods
    void addDevice(SmartDevice *device);
    void removeDevice(string deviceID);
    void turnAllOff();
    void getRoomStatus() const;
    SmartDevice* findDeviceByID(string id) const;
};

#endif
