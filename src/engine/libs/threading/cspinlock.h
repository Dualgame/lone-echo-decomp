#pragma once
#include "os/thread/csysthread.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class __declspec(align(64)) CSpinLock {
public:
    volatile long data;
    char padding[60];
    CSpinLock() : data(0) {}
    void Lock() {
        while (1) {
            while (data) {
            }
            if (CSysThread::AtomicUpdateVariable32(&data, 0, 1))
                break;
        }
    }
    unsigned int AttemptLock() { return CSysThread::AtomicUpdateVariable32(&data, 0, 1); }
    void Unlock() { RAD_ASSERT(data == 1); data = 0; }
};

}
