#include "Automation.h"

// ============================================================
//  Automation.cpp
// ============================================================

Automation::Automation()
    : ruleID("RULE000"), triggerCondition("none"), triggerTime("00:00"),
      isActive(false) {}

Automation::Automation(string id, string condition, string time)
    : ruleID(id), triggerCondition(condition), triggerTime(time),
      isActive(false) {}

Automation::~Automation() {}

string Automation::getRuleID() const { return ruleID; }
string Automation::getTriggerCondition() const { return triggerCondition; }
string Automation::getTriggerTime() const { return triggerTime; }
bool Automation::getIsActive() const { return isActive; }

void Automation::setTriggerCondition(string cond) { triggerCondition = cond; }
void Automation::setTriggerTime(string time) { triggerTime = time; }

void Automation::addAction(string action) {
    actionList.push_back(action);
    cout<<"[Automation] Action added to rule '"<<ruleID<<"': "<<action<<endl;
}

void Automation::activate() {
    isActive = true;
    cout<<"[Automation] Rule '"<<ruleID<<"' ACTIVATED."<<endl;
}

void Automation::deactivate() {
    isActive = false;
    cout<<"[Automation] Rule '"<<ruleID<<"' DEACTIVATED."<<endl;
}

void Automation::editRule(string newCondition, string newTime) {
    triggerCondition = newCondition;
    triggerTime = newTime;
    cout<<"[Automation] Rule '"<<ruleID<<"' updated: "<<newCondition<<" @ "<<newTime<<endl;
}

void Automation::evaluateTrigger(string currentCondition, string currentTime) {
    cout<<"[Automation] Evaluating rule '"<<ruleID<<"'..."<<endl;
    if(isActive && (currentCondition == triggerCondition || currentTime == triggerTime)) {
        cout<<"[Automation] Trigger MATCHED! Executing actions:"<<endl;
        for(const string &a : actionList)
            cout<<"  -> "<<a<<endl;
    } else {
        cout<<"[Automation] Trigger NOT matched. (Condition: "<<currentCondition
            <<" | Time: "<<currentTime<<")"<<endl;
    }
}

void Automation::displayRule() const {
    cout<<"--- Automation Rule ---"<<endl;
    cout<<"  Rule ID   : "<<ruleID<<endl;
    cout<<"  Condition : "<<triggerCondition<<endl;
    cout<<"  Time      : "<<triggerTime<<endl;
    cout<<"  Active    : "<<(isActive ? "YES" : "NO")<<endl;
    cout<<"  Actions   :"<<endl;
    if(actionList.empty()) {
        cout<<"    None"<<endl;
    } else {
        for(const string &a : actionList)
            cout<<"    -> "<<a<<endl;
    }
    cout<<"-----------------------"<<endl;
}
