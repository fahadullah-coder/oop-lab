#include "SmartLock.h"

// ============================================================
//  SmartLock.cpp
// ============================================================

SmartLock::SmartLock()
    : SmartAppliance(), isLocked(true), accessCode("0000") {}

SmartLock::SmartLock(string id, string n, string loc, string fw,
                     double power, string mode, string code)
    : SmartAppliance(id, n, loc, fw, power, mode),
      isLocked(true), accessCode(code) {}

SmartLock::SmartLock(const SmartLock &other)
    : SmartAppliance(other), isLocked(other.isLocked),
      accessCode(other.accessCode), accessLog(other.accessLog) {}

SmartLock::~SmartLock() {
    cout<<"[~SmartLock] '"<<getName()<<"' destroyed."<<endl;
}

bool SmartLock::getIsLocked() const { return isLocked; }
string SmartLock::getAccessCode() const { return accessCode; }

void SmartLock::setAccessCode(string code) {
    accessCode = code;
    cout<<"[SmartLock] '"<<getName()<<"' access code updated."<<endl;
}

void SmartLock::lock() {
    isLocked = true;
    accessLog.push_back("LOCKED");
    cout<<"[SmartLock] '"<<getName()<<"' is now LOCKED."<<endl;
}

void SmartLock::unlock() {
    isLocked = false;
    accessLog.push_back("UNLOCKED");
    cout<<"[SmartLock] '"<<getName()<<"' is now UNLOCKED."<<endl;
}

bool SmartLock::verifyCode(string code) {
    if(code == accessCode) {
        accessLog.push_back("ACCESS GRANTED with code: "+code);
        cout<<"[SmartLock] Access GRANTED."<<endl;
        return true;
    }
    accessLog.push_back("ACCESS DENIED with code: "+code);
    cout<<"[SmartLock] Access DENIED. Wrong code."<<endl;
    return false;
}

void SmartLock::getAccessHistory() const {
    cout<<"--- Access Log for '"<<getName()<<"' ---"<<endl;
    if(accessLog.empty()) {
        cout<<"  No records found."<<endl;
    } else {
        for(int i = 0; i < (int)accessLog.size(); i++) {
            cout<<"  ["<<i+1<<"] "<<accessLog[i]<<endl;
        }
    }
    cout<<"----------------------------------------"<<endl;
}

void SmartLock::toggle() {
    if(isLocked) {
        unlock();
        turnOn();
    } else {
        lock();
        turnOff();
    }
}

void SmartLock::getStatus() const {
    cout<<"--- SmartLock Status ---"<<endl;
    cout<<"  Name        : "<<getName()<<endl;
    cout<<"  ID          : "<<getDeviceID()<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "ON" : "OFF")<<endl;
    cout<<"  Locked      : "<<(isLocked ? "YES" : "NO")<<endl;
    cout<<"  Power Rating: "<<getPowerRating()<<"W"<<endl;
    cout<<"  Run Mode    : "<<getRunMode()<<endl;
    cout<<"  Firmware    : "<<getFirmwareVersion()<<endl;
    cout<<"------------------------"<<endl;
}

void SmartLock::generateReport() const {
    cout<<"====== SmartLock Report ======"<<endl;
    cout<<"  Device      : "<<getName()<<" ("<<getDeviceID()<<")"<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Lock Status : "<<(isLocked ? "LOCKED" : "UNLOCKED")<<endl;
    cout<<"  Log Entries : "<<accessLog.size()<<endl;
    cout<<"=============================="<<endl;
}
