#ifndef SCHEDULABLE_H
#define SCHEDULABLE_H

#include <string>
using namespace std;

// ============================================================
//  Schedulable.h
//  Abstract interface for devices that support time-based
//  automation scheduling.
//  Demonstrates: Abstraction (interface/pure virtual)
// ============================================================

class Schedulable {
public:
    virtual void schedule(string time, string action) = 0;
    virtual void cancelSchedule() = 0;
    virtual ~Schedulable() {}
};

#endif
