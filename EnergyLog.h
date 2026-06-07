#ifndef ENERGYLOG_H
#define ENERGYLOG_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ============================================================
//  EnergyLog.h
//  Association to SmartDevice — tracks energy consumption
// ============================================================

struct UsageEntry {
    string deviceID;
    double kilowattHours;
    string timestamp;
};

class EnergyLog {
private:
    string logID;
    string deviceReference; // ID of the associated device
    double totalKilowattHours;
    vector<UsageEntry> entries;

public:
    EnergyLog();
    EnergyLog(string id, string devRef);
    ~EnergyLog();

    // Getters
    string getLogID() const;
    string getDeviceReference() const;
    double getTotalKWH() const;

    // Log methods
    void recordUsage(string deviceID, double kwh, string timestamp);
    void getMonthlyReport() const;
    void compareToAverage(double avgKWH) const;
    void displayAllEntries() const;
};

#endif
