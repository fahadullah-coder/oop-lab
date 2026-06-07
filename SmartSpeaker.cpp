#include "SmartSpeaker.h"

// ============================================================
//  SmartSpeaker.cpp
// ============================================================

SmartSpeaker::SmartSpeaker()
    : SmartAppliance(), volume(50), activeSkill("None") {}

SmartSpeaker::SmartSpeaker(string id, string n, string loc, string fw,
                           double power, string mode, int vol)
    : SmartAppliance(id, n, loc, fw, power, mode), volume(vol),
      activeSkill("None") {}

SmartSpeaker::SmartSpeaker(const SmartSpeaker &other)
    : SmartAppliance(other), volume(other.volume),
      activeSkill(other.activeSkill),
      connectedServices(other.connectedServices) {}

SmartSpeaker::~SmartSpeaker() {
    cout<<"[~SmartSpeaker] '"<<getName()<<"' destroyed."<<endl;
}

int SmartSpeaker::getVolume() const { return volume; }
string SmartSpeaker::getActiveSkill() const { return activeSkill; }

void SmartSpeaker::setVolume(int v) {
    if(v < 0) v = 0;
    if(v > 100) v = 100;
    volume = v;
    cout<<"[SmartSpeaker] '"<<getName()<<"' volume set to "<<volume<<endl;
}

void SmartSpeaker::setActiveSkill(string skill) {
    activeSkill = skill;
    cout<<"[SmartSpeaker] Active skill set to: "<<activeSkill<<endl;
}

void SmartSpeaker::playMusic(string track) {
    cout<<"[SmartSpeaker] '"<<getName()<<"' now playing: \""<<track<<"\" at volume "<<volume<<endl;
}

void SmartSpeaker::addConnectedService(string service) {
    connectedServices.push_back(service);
    cout<<"[SmartSpeaker] Service '"<<service<<"' connected."<<endl;
}

void SmartSpeaker::triggerSkill(string skillName) {
    activeSkill = skillName;
    cout<<"[SmartSpeaker] Skill triggered: "<<skillName<<endl;
}

void SmartSpeaker::processVoiceCommand(string command) {
    cout<<endl;
    cout<<"[VoiceCommand] Processing: \""<<command<<"\""<<endl;
    // Simple keyword-based routing
    if(command.find("turn on") != string::npos || command.find("Turn on") != string::npos)
        cout<<"[VoiceCommand] -> Routing: TURN ON command"<<endl;
    else if(command.find("turn off") != string::npos || command.find("Turn off") != string::npos)
        cout<<"[VoiceCommand] -> Routing: TURN OFF command"<<endl;
    else if(command.find("temperature") != string::npos)
        cout<<"[VoiceCommand] -> Routing: THERMOSTAT command"<<endl;
    else if(command.find("lock") != string::npos)
        cout<<"[VoiceCommand] -> Routing: LOCK command"<<endl;
    else if(command.find("brightness") != string::npos)
        cout<<"[VoiceCommand] -> Routing: LIGHT command"<<endl;
    else if(command.find("play") != string::npos)
        cout<<"[VoiceCommand] -> Routing: MUSIC command"<<endl;
    else
        cout<<"[VoiceCommand] -> Command not recognized. Try: 'turn on/off', 'temperature', 'lock', 'brightness', 'play'"<<endl;
}

void SmartSpeaker::toggle() {
    if(getIsOn()) {
        turnOff();
        cout<<"[SmartSpeaker] '"<<getName()<<"' turned OFF."<<endl;
    } else {
        turnOn();
        cout<<"[SmartSpeaker] '"<<getName()<<"' turned ON. Volume: "<<volume<<endl;
    }
}

void SmartSpeaker::getStatus() const {
    cout<<"--- SmartSpeaker Status ---"<<endl;
    cout<<"  Name        : "<<getName()<<endl;
    cout<<"  ID          : "<<getDeviceID()<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Status      : "<<(getIsOn() ? "ON" : "OFF")<<endl;
    cout<<"  Volume      : "<<volume<<"%"<<endl;
    cout<<"  Active Skill: "<<activeSkill<<endl;
    cout<<"  Services    : "<<connectedServices.size()<<" connected"<<endl;
    cout<<"  Power Rating: "<<getPowerRating()<<"W"<<endl;
    cout<<"---------------------------"<<endl;
}

void SmartSpeaker::generateReport() const {
    cout<<"====== SmartSpeaker Report ======"<<endl;
    cout<<"  Device      : "<<getName()<<" ("<<getDeviceID()<<")"<<endl;
    cout<<"  Location    : "<<getLocation()<<endl;
    cout<<"  Volume      : "<<volume<<"%"<<endl;
    cout<<"  Active Skill: "<<activeSkill<<endl;
    cout<<"  Services    :"<<endl;
    if(connectedServices.empty())
        cout<<"    None"<<endl;
    else
        for(const string &s : connectedServices)
            cout<<"    - "<<s<<endl;
    cout<<"================================="<<endl;
}
