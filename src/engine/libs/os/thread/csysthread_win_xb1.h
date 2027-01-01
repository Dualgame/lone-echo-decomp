#pragma once
#include "os/thread/csysthread.h"

extern "C" {
long _InterlockedIncrement(long volatile *);
long _InterlockedDecrement(long volatile *);
long _InterlockedExchangeAdd(long volatile *, long);
long _InterlockedOr(long volatile *, long);
long _InterlockedAnd(long volatile *, long);
long _InterlockedCompareExchange(long volatile *, long, long);
__int64 _InterlockedIncrement64(__int64 volatile *);
__int64 _InterlockedDecrement64(__int64 volatile *);
__int64 _InterlockedExchangeAdd64(__int64 volatile *, __int64);
__int64 _InterlockedOr64(__int64 volatile *, __int64);
__int64 _InterlockedAnd64(__int64 volatile *, __int64);
__int64 _InterlockedCompareExchange64(__int64 volatile *, __int64, __int64);
void *_InterlockedCompareExchangePointer(void *volatile *, void *, void *);
}
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement, _InterlockedExchangeAdd, _InterlockedOr, _InterlockedAnd)
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedIncrement64, _InterlockedDecrement64, _InterlockedExchangeAdd64)
#pragma intrinsic(_InterlockedOr64, _InterlockedAnd64, _InterlockedCompareExchange64, _InterlockedCompareExchangePointer)

namespace NRadEngine {

struct CSysThreadMutex {
    unsigned int _data[10];
};
static_assert(sizeof(::NRadEngine::CSysThreadMutex) == 40, "sizeof NRadEngine::CSysThreadMutex");

inline unsigned int CSysThread::AtomicUpdateVariable32(volatile long *var, int comparand, int value) {
    return _InterlockedCompareExchange(var, value, comparand) == comparand;
}
inline unsigned int CSysThread::AtomicUpdateVariable64(volatile __int64 *var, __int64 compare, __int64 newval) {
    return _InterlockedCompareExchange64(var, newval, compare) == compare;
}
inline unsigned int CSysThread::AtomicUpdatePointer(void *volatile *var, void *compare, void *newval) {
    return _InterlockedCompareExchangePointer(var, newval, compare) == compare;
}
inline long CSysThread::AtomicAddVariable32(volatile long *var, int value) { return _InterlockedExchangeAdd(var, value); }
inline __int64 CSysThread::AtomicAddVariable64(volatile __int64 *var, __int64 value) {
    return _InterlockedExchangeAdd64(var, value);
}
inline long CSysThread::AtomicOrVariable32(volatile long *var, int value) { return _InterlockedOr(var, value); }
inline __int64 CSysThread::AtomicOrVariable64(volatile __int64 *var, __int64 value) { return _InterlockedOr64(var, value); }
inline long CSysThread::AtomicAndVariable32(volatile long *var, int value) { return _InterlockedAnd(var, value); }
inline __int64 CSysThread::AtomicAndVariable64(volatile __int64 *var, __int64 value) { return _InterlockedAnd64(var, value); }
inline long CSysThread::AtomicIncrementVariable32(volatile long *var) { return _InterlockedIncrement(var) - 1; }
inline __int64 CSysThread::AtomicIncrementVariable64(volatile __int64 *var) { return _InterlockedIncrement64(var) - 1; }
inline long CSysThread::AtomicDecrementVariable32(volatile long *var) { return _InterlockedDecrement(var) + 1; }
inline __int64 CSysThread::AtomicDecrementVariable64(volatile __int64 *var) { return _InterlockedDecrement64(var) + 1; }

}
