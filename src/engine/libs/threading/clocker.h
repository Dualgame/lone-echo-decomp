#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/creentrantmutex.h"
namespace NRadEngine {
template <class T> class CLockerT {
public:
    T &lock;
    unsigned int condition;
    SPad<4> pad;
    CLockerT(T &l, unsigned int cond) : lock(l), condition(cond), pad(0) {
        if (condition)
            lock.Lock();
    }
    ~CLockerT() {
        if (condition)
            lock.Unlock();
    }
};
}
