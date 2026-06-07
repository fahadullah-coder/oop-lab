#ifndef SMARTLOCK_H
#define SMARTLOCK_H

#include "SmartAppliance.h"
#include <vector>

// ============================================================
//  SmartLock.h
//  Inherits SmartAppliance
// ============================================================

class SmartLock : public SmartAppliance {
private:
    bool isLocked;
    string accessCode;
    vector<string> accessLog;

public:
    SmartLock();
    SmartLock(string id, string n, string loc, string fw,
              double power, string mode, string code);
    SmartLock(const SmartLock &other); // copy constructor
    ~SmartLock();

    // Getters
    bool getIsLocked() const;
    string getAccessCode() const;

    // Setters
    void setAccessCode(string code);

    // Lock specific
    void lock();
    void unlock();
    bool verifyCode(string code);
    void getAccessHistory() const;

    // Overridden
    void toggle() override;
    void getStatus() const override;
    void generateReport() const override;
};

#endif
