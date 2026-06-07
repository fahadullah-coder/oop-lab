#ifndef SMARTSPEAKER_H
#define SMARTSPEAKER_H

#include "SmartAppliance.h"
#include <vector>

// ============================================================
//  SmartSpeaker.h
//  Inherits SmartAppliance
//  Also handles voice command routing (Voice Command Simulation)
// ============================================================

class SmartSpeaker : public SmartAppliance {
private:
    int volume;           // 0–100
    string activeSkill;
    vector<string> connectedServices;

public:
    SmartSpeaker();
    SmartSpeaker(string id, string n, string loc, string fw,
                 double power, string mode, int vol);
    SmartSpeaker(const SmartSpeaker &other); // copy constructor
    ~SmartSpeaker();

    // Getters
    int getVolume() const;
    string getActiveSkill() const;

    // Setters
    void setVolume(int v);
    void setActiveSkill(string skill);

    // Speaker specific
    void playMusic(string track);
    void addConnectedService(string service);
    void triggerSkill(string skillName);
    void processVoiceCommand(string command);

    // Overridden
    void toggle() override;
    void getStatus() const override;
    void generateReport() const override;
};

#endif
