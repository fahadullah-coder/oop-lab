#include "EnergyLog.h"

// ============================================================
//  EnergyLog.cpp
// ============================================================

EnergyLog::EnergyLog()
    : logID("LOG000"), deviceReference("NONE"), totalKilowattHours(0.0) {}

EnergyLog::EnergyLog(string id, string devRef)
    : logID(id), deviceReference(devRef), totalKilowattHours(0.0) {}

EnergyLog::~EnergyLog() {}

string EnergyLog::getLogID() const { return logID; }
string EnergyLog::getDeviceReference() const { return deviceReference; }
double EnergyLog::getTotalKWH() const { return totalKilowattHours; }

void EnergyLog::recordUsage(string deviceID, double kwh, string timestamp) {
    UsageEntry entry;
    entry.deviceID = deviceID;
    entry.kilowattHours = kwh;
    entry.timestamp = timestamp;
    entries.push_back(entry);
    totalKilowattHours += kwh;
    cout<<"[EnergyLog] Usage recorded: "<<deviceID<<" | "<<kwh<<"kWh at "<<timestamp<<endl;
}

void EnergyLog::getMonthlyReport() const {
    cout<<"====== Monthly Energy Report ======"<<endl;
    cout<<"  Log ID      : "<<logID<<endl;
    cout<<"  Device Ref  : "<<deviceReference<<endl;
    cout<<"  Total kWh   : "<<totalKilowattHours<<endl;
    cout<<"  Entries     : "<<entries.size()<<endl;
    cout<<"==================================="<<endl;
}

void EnergyLog::compareToAverage(double avgKWH) const {
    cout<<"[EnergyLog] Total Usage  : "<<totalKilowattHours<<" kWh"<<endl;
    cout<<"[EnergyLog] Average Usage: "<<avgKWH<<" kWh"<<endl;
    if(totalKilowattHours > avgKWH)
        cout<<"[EnergyLog] Status: ABOVE average by "<<(totalKilowattHours - avgKWH)<<" kWh"<<endl;
    else
        cout<<"[EnergyLog] Status: BELOW average by "<<(avgKWH - totalKilowattHours)<<" kWh"<<endl;
}

void EnergyLog::displayAllEntries() const {
    cout<<"--- Energy Log Entries ---"<<endl;
    if(entries.empty()) {
        cout<<"  No entries recorded."<<endl;
    } else {
        for(int i = 0; i < (int)entries.size(); i++) {
            cout<<"  ["<<i+1<<"] Device: "<<entries[i].deviceID
                <<" | "<<entries[i].kilowattHours<<"kWh"
                <<" | "<<entries[i].timestamp<<endl;
        }
    }
    cout<<"--------------------------"<<endl;
}
