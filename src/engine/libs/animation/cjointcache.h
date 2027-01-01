#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { struct TCachedJointHandle; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine {
struct TCachedJointHandle {
public:
    unsigned __int64 handle;
    TCachedJointHandle();
    TCachedJointHandle(const ::NRadEngine::TCachedJointHandle &);
    ::NRadEngine::TCachedJointHandle & operator=(const ::NRadEngine::TCachedJointHandle &);
    unsigned int IsValid() const;
};
}
static_assert(sizeof(::NRadEngine::TCachedJointHandle) == 8, "sizeof NRadEngine::TCachedJointHandle");
static_assert(offsetof(::NRadEngine::TCachedJointHandle, handle) == 0, "offsetof NRadEngine::TCachedJointHandle::handle");
namespace NRadEngine {
class CJointCache {
public:
    struct SCachedJoint {
    public:
        unsigned int jointidx;
        ::NRadEngine::CTransfQ transform;
    };
    ::NRadEngine::CTable<::NRadEngine::CJointCache::SCachedJoint> cache;
    CJointCache();
    void Initialize(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, const ::NRadEngine::CSkeletonData &);
    ::NRadEngine::TCachedJointHandle Register(unsigned int, const ::NRadEngine::CTransfQ &);
    const ::NRadEngine::CTransfQ & Get(const ::NRadEngine::TCachedJointHandle &) const;
    const ::NRadEngine::CTransfQ & Get(unsigned int) const;
    void Set(unsigned int, const ::NRadEngine::CTransfQ &);
    void Update(const ::NRadEngine::CAnimPose &, const ::NRadEngine::CAnimSampleMask *);
    unsigned int Active() const;
};
}
static_assert(sizeof(::NRadEngine::CJointCache) == 56, "sizeof NRadEngine::CJointCache");
static_assert(offsetof(::NRadEngine::CJointCache, cache) == 0, "offsetof NRadEngine::CJointCache::cache");
static_assert(sizeof(::NRadEngine::CJointCache::SCachedJoint) == 36, "sizeof NRadEngine::CJointCache::SCachedJoint");
static_assert(offsetof(::NRadEngine::CJointCache::SCachedJoint, jointidx) == 0, "offsetof NRadEngine::CJointCache::SCachedJoint::jointidx");
static_assert(offsetof(::NRadEngine::CJointCache::SCachedJoint, transform) == 4, "offsetof NRadEngine::CJointCache::SCachedJoint::transform");

namespace NRadEngine {
inline void CJointCache::Set(unsigned int jointidx, const CTransfQ &transform) {
    for (unsigned __int64 i = 0; i < cache.Used(); ++i) {
        if (cache[i].jointidx == jointidx) {
            cache[i].transform = transform;
            return;
        }
    }
}
inline unsigned int CJointCache::Active() const { return cache.Used() > 0; }
}

namespace NRadEngine {
inline const CTransfQ &CJointCache::Get(unsigned int jointidx) const { RAD_ASSERT(jointidx != 0xffffffff); RAD_ASSERT(index < cache.Used()); return cache[jointidx].transform; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::TCachedJointHandle::TCachedJointHandle() : handle(0xffffffff) {}

inline NRadEngine::CJointCache::CJointCache() {}
