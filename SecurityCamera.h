#ifndef SECURITYCAMERA_H
#define SECURITYCAMERA_H

#include "SmartDevice.h"

// ============================================================
//  SecurityCamera.h
//  Inherits SmartDevice
// ============================================================

class SecurityCamera : public SmartDevice {
private:
    string resolution;     // e.g. "1080p", "4K"
    bool isRecording;
    int motionSensitivity; // 1–10
    int angle;             // camera angle in degrees

public:
    SecurityCamera();
    SecurityCamera(string id, string n, string loc, string fw,
                   string res, int sensitivity, int angle);
    SecurityCamera(const SecurityCamera &other); // copy constructor
    ~SecurityCamera();

    // Getters
    string getResolution() const;
    bool getIsRecording() const;
    int getMotionSensitivity() const;
    int getAngle() const;

    // Setters
    void setResolution(string res);
    void setMotionSensitivity(int s);
    void setAngle(int a);

    // Camera specific
    void startRecording();
    void stopRecording();
    void captureSnapshot();
    void setMotionAlert(int sensitivity);

    // Overridden from SmartDevice
    void toggle() override;
    void getStatus() const override;
    void generateReport() const override;
};

#endif
