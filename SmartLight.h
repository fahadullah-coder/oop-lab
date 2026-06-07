#ifndef SMARTLIGHT_H
#define SMARTLIGHT_H

#include "SmartDevice.h"
#include "Schedulable.h"

// ============================================================
//  SmartLight.h
//  Inherits SmartDevice, implements Schedulable
//  Demonstrates: Inheritance, Polymorphism, Abstraction
// ============================================================

class SmartLight : public SmartDevice, public Schedulable {
private:
    int brightness;          // 0–100
    int colorTemperature;    // in Kelvin e.g. 2700–6500
    string hexColor;
    string scheduledTime;
    string scheduledAction;
    bool hasSchedule;

public:
    SmartLight();
    SmartLight(string id, string n, string loc, string fw,
               int bright, int colorTemp, string hex);
    SmartLight(const SmartLight &other); // copy constructor
    ~SmartLight();

    // Getters
    int getBrightness() const;
    int getColorTemperature() const;
    string getHexColor() const;

    // Setters
    void setBrightness(int b);
    void setColorTemperature(int ct);
    void setColor(string hex);

    // SmartLight specific
    void dimToSunset();

    // Overridden from SmartDevice (polymorphism)
    void toggle() override;
    void getStatus() const override;
    void generateReport() const override;

    // Overridden from Schedulable
    void schedule(string time, string action) override;
    void cancelSchedule() override;
};

#endif
