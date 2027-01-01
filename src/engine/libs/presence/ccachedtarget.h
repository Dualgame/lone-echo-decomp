#pragma once
#include "presence/cpresence.h"
#include "presence/ctarget.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
template <class T> class CCachedTarget : public CTarget {
public:
    mutable T *cache;
    CCachedTarget() : cache(0) {}
    CCachedTarget(CPresenceTagged *t) : CTarget(t), cache(prcast_<T>(t)) {}
    void SetTarget(T *p) { CTarget::SetTarget(p); cache = p; }
    void Refresh() const { cache = static_cast<T *>(Target_()); }
    unsigned int Valid() const { Refresh(); return cache != 0; }
    T *operator->() const {
        RAD_ASSERT(cache != 0);
        RAD_ASSERT(cache == static_cast<T *>(CTarget::Target_()));
        return cache;
    }
    T *Instance() const { return cache; }
};
}

#define RAD_CCACHEDTARGET_ACCESS(T) \
    inline void ::NRadEngine::CCachedTarget<T>::Refresh() const { \
        const_cast< ::NRadEngine::CCachedTarget<T> *>(this)->cache = static_cast<T *>(::NRadEngine::CTarget::Target_()); } \
    inline unsigned int ::NRadEngine::CCachedTarget<T>::Valid() const { Refresh(); return cache != 0; } \
    inline T *::NRadEngine::CCachedTarget<T>::operator->() const { RAD_ASSERT(cache != 0); RAD_ASSERT(cache == static_cast<T *>(::NRadEngine::CTarget::Target_())); return cache; } \
    inline T *::NRadEngine::CCachedTarget<T>::Instance() const { return cache; }

#define RAD_CCACHEDTARGET_CTORS(T) \
    inline ::NRadEngine::CCachedTarget<T>::CCachedTarget() : ::NRadEngine::CTarget(0), cache(0) {} \
    inline ::NRadEngine::CCachedTarget<T>::CCachedTarget(::NRadEngine::CPresenceTagged *t) \
        : ::NRadEngine::CTarget(t), cache(::NRadEngine::prcast_<T>(t)) {}
