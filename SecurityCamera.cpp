#include "SecurityCamera.h"

// ============================================================
//  SecurityCamera.cpp
// ============================================================

SecurityCamera::SecurityCamera()
    : SmartDevice(), resolution("1080p"), isRecording(false),
      motionSensitivity(5), angle(90) {}

SecurityCamera::SecurityCamera(string id, string n, string loc, string fw,
                               string res, int sensitivity, int ang)
    : SmartDevice(id, n, loc, fw), resolution(res), isRecording(false),
      motionSensitivity(sensitivity), angle(ang) {}

SecurityCamera::SecurityCamera(const SecurityCamera &other)
    : SmartDevice(other), resolution(other.resolution),
      isRecording(other.isRecording), motionSensitivity(other.motionSensitivity),
      angle(other.angle) {}

SecurityCamera::~SecurityCamera() {
    cout<<"[~SecurityCamera] '"<<getName()<<"' destroyed."<<endl;
}

string SecurityCamera::getResolution() const { return resolution; }
bool SecurityCamera::getIsRecording() const { return isRecording; }
int SecurityCamera::getMotionSensitivity() const { return motionSensitivity; }
int SecurityCamera::getAngle() const { return angle; }

void SecurityCamera::setResolution(string res) { resolution = res; }
void SecurityCamera::setMotionSensitivity(int s) {
    if(s < 1) s = 1;
    if(s > 10) s = 10;
    motionSensitivity = s;
}
void SecurityCamera::setAngle(int a) { angle = a; }

void SecurityCamera::startRecording() {
    isRecording = true;
    cout<<"[SecurityCamera] '"<<getName()<<"' started recording at "<<resolution<<"."<<endl;
}

void SecurityCamera::stopRecording() {
    isRecording = false;
    cout<<"[SecurityCamera] '"<<getName()<<"' stopped recording."<<endl;
}

void SecurityCamera::captureSnapshot() {
    cout<<"[SecurityCamera] '"<<getName()<<"' snapshot captured at "<<resolution<<"."<<endl;
}

void SecurityCamera::setMotionAlert(int sensitivity) {
    motionSensitivity = sensitivity;
    cout<<"[SecurityCamera] '"<<getName()<<"' motion alert sensitivity set to "<<motionSensitivity<<"/10."<<endl;
}

void SecurityCamera::toggle() {
    if(isRecording) {
        stopRecording();
        turnOff();
    } else {
        startRecording();
        turnOn();
    }
}

void SecurityCamera::getStatus() const {
    cout<<"--- SecurityCamera Status ---"<<endl;
    cout<<"  Name        : "<<getName()<<endl;
    cout<<"  ID          : "<<getDeviceID()<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "ON" : "OFF")<<endl;
    cout<<"  Resolution  : "<<resolution<<endl;
    cout<<"  Recording   : "<<(isRecording ? "YES" : "NO")<<endl;
    cout<<"  Sensitivity : "<<motionSensitivity<<"/10"<<endl;
    cout<<"  Angle       : "<<angle<<"°"<<endl;
    cout<<"  Firmware    : "<<getFirmwareVersion()<<endl;
    cout<<"-----------------------------"<<endl;
}

void SecurityCamera::generateReport() const {
    cout<<"====== SecurityCamera Report ======"<<endl;
    cout<<"  Device      : "<<getName()<<" ("<<getDeviceID()<<")"<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Resolution  : "<<resolution<<endl;
    cout<<"  Recording   : "<<(isRecording ? "Active" : "Inactive")<<endl;
    cout<<"  Motion Sens.: "<<motionSensitivity<<"/10"<<endl;
    cout<<"  Angle       : "<<angle<<"°"<<endl;
    cout<<"==================================="<<endl;
}
