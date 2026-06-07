#include "SmartLight.h"

// ============================================================
//  SmartLight.cpp
//  Implementation of SmartLight class
// ============================================================

SmartLight::SmartLight()
    : SmartDevice(), brightness(50), colorTemperature(4000),
      hexColor("#FFFFFF"), hasSchedule(false) {}

SmartLight::SmartLight(string id, string n, string loc, string fw,
                       int bright, int colorTemp, string hex)
    : SmartDevice(id, n, loc, fw), brightness(bright),
      colorTemperature(colorTemp), hexColor(hex), hasSchedule(false) {}

SmartLight::SmartLight(const SmartLight &other)
    : SmartDevice(other), brightness(other.brightness),
      colorTemperature(other.colorTemperature), hexColor(other.hexColor),
      scheduledTime(other.scheduledTime), scheduledAction(other.scheduledAction),
      hasSchedule(other.hasSchedule) {}

SmartLight::~SmartLight() {
    cout<<"[~SmartLight] '"<<getName()<<"' destroyed."<<endl;
}

// Getters
int SmartLight::getBrightness() const { return brightness; }
int SmartLight::getColorTemperature() const { return colorTemperature; }
string SmartLight::getHexColor() const { return hexColor; }

// Setters
void SmartLight::setBrightness(int b) {
    if(b < 0) b = 0;
    if(b > 100) b = 100;
    brightness = b;
    cout<<"[SmartLight] '"<<getName()<<"' brightness set to "<<brightness<<"%"<<endl;
}

void SmartLight::setColorTemperature(int ct) {
    colorTemperature = ct;
    cout<<"[SmartLight] '"<<getName()<<"' color temperature set to "<<colorTemperature<<"K"<<endl;
}

void SmartLight::setColor(string hex) {
    hexColor = hex;
    cout<<"[SmartLight] '"<<getName()<<"' color set to "<<hexColor<<endl;
}

void SmartLight::dimToSunset() {
    brightness = 20;
    colorTemperature = 2700;
    hexColor = "#FF6B35";
    cout<<"[SmartLight] '"<<getName()<<"' dimmed to sunset mode (20% brightness, warm 2700K)."<<endl;
}

// Polymorphic toggle
void SmartLight::toggle() {
    if(getIsOn()) {
        turnOff();
        cout<<"[SmartLight] '"<<getName()<<"' turned OFF."<<endl;
    } else {
        turnOn();
        cout<<"[SmartLight] '"<<getName()<<"' turned ON. Brightness: "<<brightness<<"%"<<endl;
    }
}

// Polymorphic getStatus
void SmartLight::getStatus() const {
    cout<<"--- SmartLight Status ---"<<endl;
    cout<<"  Name        : "<<getName()<<endl;
    cout<<"  ID          : "<<getDeviceID()<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "ON" : "OFF")<<endl;
    cout<<"  Brightness  : "<<brightness<<"%"<<endl;
    cout<<"  Color Temp  : "<<colorTemperature<<"K"<<endl;
    cout<<"  Hex Color   : "<<hexColor<<endl;
    cout<<"  Firmware    : "<<getFirmwareVersion()<<endl;
    if(hasSchedule)
        cout<<"  Schedule    : "<<scheduledTime<<" -> "<<scheduledAction<<endl;
    else
        cout<<"  Schedule    : None"<<endl;
    cout<<"-------------------------"<<endl;
}

// Polymorphic generateReport
void SmartLight::generateReport() const {
    cout<<"====== SmartLight Report ======"<<endl;
    cout<<"  Device      : "<<getName()<<" ("<<getDeviceID()<<")"<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Current Use : "<<(getIsOn() ? "Active" : "Inactive")<<endl;
    cout<<"  Brightness  : "<<brightness<<"% | Color: "<<hexColor<<endl;
    cout<<"  Color Temp  : "<<colorTemperature<<"K"<<endl;
    cout<<"  Firmware    : "<<getFirmwareVersion()<<endl;
    cout<<"==============================="<<endl;
}

// Schedule
void SmartLight::schedule(string time, string action) {
    scheduledTime = time;
    scheduledAction = action;
    hasSchedule = true;
    cout<<"[SmartLight] '"<<getName()<<"' scheduled: at "<<time<<" -> "<<action<<endl;
}

void SmartLight::cancelSchedule() {
    hasSchedule = false;
    scheduledTime = "";
    scheduledAction = "";
    cout<<"[SmartLight] '"<<getName()<<"' schedule cancelled."<<endl;
}
