#ifndef AUTOMATION_H
#define AUTOMATION_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ============================================================
//  Automation.h
//  Composition: links devices to if-then rules
// ============================================================

class Automation {
private:
    string ruleID;
    string triggerCondition; // e.g. "motion_detected", "time"
    string triggerTime;      // e.g. "22:00"
    vector<string> actionList;
    bool isActive;

public:
    Automation();
    Automation(string id, string condition, string time);
    ~Automation();

    // Getters
    string getRuleID() const;
    string getTriggerCondition() const;
    string getTriggerTime() const;
    bool getIsActive() const;

    // Setters
    void setTriggerCondition(string cond);
    void setTriggerTime(string time);

    // Automation methods
    void addAction(string action);
    void activate();
    void deactivate();
    void editRule(string newCondition, string newTime);
    void evaluateTrigger(string currentCondition, string currentTime);
    void displayRule() const;
};

#endif
