#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { struct SAnimJointOffsetParams; }
namespace NRadEngine { struct SAnimTwoBoneIKParams; }
namespace NRadEngine { struct SAnimOneBoneIKParams; }
namespace NRadEngine { struct SAnimTwistJointParams; }
namespace NRadEngine { struct SAnimAimConstraintParams; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { struct SAnimIKCacheEntry; }
namespace NRadEngine {
struct SAnimJointOffsetParams {
public:
    const ::NRadEngine::CBlender * offseteffector;
    unsigned int offsetjointidx;
    unsigned int jointidx;
    ::NRadEngine::CBlender * outblender;
    ::NRadEngine::CTransfQ staticoffset;
    unsigned int usestaticoffset;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SAnimJointOffsetParams) == 64, "sizeof NRadEngine::SAnimJointOffsetParams");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, offseteffector) == 0, "offsetof NRadEngine::SAnimJointOffsetParams::offseteffector");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, offsetjointidx) == 8, "offsetof NRadEngine::SAnimJointOffsetParams::offsetjointidx");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, jointidx) == 12, "offsetof NRadEngine::SAnimJointOffsetParams::jointidx");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, outblender) == 16, "offsetof NRadEngine::SAnimJointOffsetParams::outblender");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, staticoffset) == 24, "offsetof NRadEngine::SAnimJointOffsetParams::staticoffset");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, usestaticoffset) == 56, "offsetof NRadEngine::SAnimJointOffsetParams::usestaticoffset");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetParams, pad_) == 60, "offsetof NRadEngine::SAnimJointOffsetParams::pad_");
namespace NRadEngine {
struct SAnimTwoBoneIKParams {
public:
    unsigned int joint1parent;
    unsigned int joint1;
    unsigned int joint2;
    float ikblend;
    float oriblend;
    unsigned int useeffectorscale;
    const ::NRadEngine::CBlender * polevector;
    const ::NRadEngine::CBlender * endeffector;
};
}
static_assert(sizeof(::NRadEngine::SAnimTwoBoneIKParams) == 40, "sizeof NRadEngine::SAnimTwoBoneIKParams");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, joint1parent) == 0, "offsetof NRadEngine::SAnimTwoBoneIKParams::joint1parent");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, joint1) == 4, "offsetof NRadEngine::SAnimTwoBoneIKParams::joint1");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, joint2) == 8, "offsetof NRadEngine::SAnimTwoBoneIKParams::joint2");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, ikblend) == 12, "offsetof NRadEngine::SAnimTwoBoneIKParams::ikblend");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, oriblend) == 16, "offsetof NRadEngine::SAnimTwoBoneIKParams::oriblend");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, useeffectorscale) == 20, "offsetof NRadEngine::SAnimTwoBoneIKParams::useeffectorscale");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, polevector) == 24, "offsetof NRadEngine::SAnimTwoBoneIKParams::polevector");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKParams, endeffector) == 32, "offsetof NRadEngine::SAnimTwoBoneIKParams::endeffector");
namespace NRadEngine {
struct SAnimOneBoneIKParams {
public:
    unsigned int joint1parent;
    unsigned int joint1;
    float ikblend;
    float oriblend;
    unsigned int useeffectorscale;
    unsigned int _pad;
    const ::NRadEngine::CBlender * endeffector;
};
}
static_assert(sizeof(::NRadEngine::SAnimOneBoneIKParams) == 32, "sizeof NRadEngine::SAnimOneBoneIKParams");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, joint1parent) == 0, "offsetof NRadEngine::SAnimOneBoneIKParams::joint1parent");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, joint1) == 4, "offsetof NRadEngine::SAnimOneBoneIKParams::joint1");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, ikblend) == 8, "offsetof NRadEngine::SAnimOneBoneIKParams::ikblend");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, oriblend) == 12, "offsetof NRadEngine::SAnimOneBoneIKParams::oriblend");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, useeffectorscale) == 16, "offsetof NRadEngine::SAnimOneBoneIKParams::useeffectorscale");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, _pad) == 20, "offsetof NRadEngine::SAnimOneBoneIKParams::_pad");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKParams, endeffector) == 24, "offsetof NRadEngine::SAnimOneBoneIKParams::endeffector");
namespace NRadEngine {
struct SAnimTwistJointParams {
public:
    float *lasthemisphere;
    unsigned int twistinjoint;
    unsigned int twistoutjoint1;
    unsigned int twistoutjoint2;
    ::NRadEngine::C3Vector twistinaxis;
    float twistblend;
    ::NRadEngine::C3Vector twistoutaxis1;
    float twistoutweight1;
    ::NRadEngine::C3Vector twistoutaxis2;
    float twistoutweight2;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SAnimTwistJointParams) == 72, "sizeof NRadEngine::SAnimTwistJointParams");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, lasthemisphere) == 0, "offsetof NRadEngine::SAnimTwistJointParams::lasthemisphere");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistinjoint) == 8, "offsetof NRadEngine::SAnimTwistJointParams::twistinjoint");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutjoint1) == 12, "offsetof NRadEngine::SAnimTwistJointParams::twistoutjoint1");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutjoint2) == 16, "offsetof NRadEngine::SAnimTwistJointParams::twistoutjoint2");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistinaxis) == 20, "offsetof NRadEngine::SAnimTwistJointParams::twistinaxis");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistblend) == 32, "offsetof NRadEngine::SAnimTwistJointParams::twistblend");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutaxis1) == 36, "offsetof NRadEngine::SAnimTwistJointParams::twistoutaxis1");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutweight1) == 48, "offsetof NRadEngine::SAnimTwistJointParams::twistoutweight1");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutaxis2) == 52, "offsetof NRadEngine::SAnimTwistJointParams::twistoutaxis2");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, twistoutweight2) == 64, "offsetof NRadEngine::SAnimTwistJointParams::twistoutweight2");
static_assert(offsetof(::NRadEngine::SAnimTwistJointParams, pad_) == 68, "offsetof NRadEngine::SAnimTwistJointParams::pad_");
namespace NRadEngine {
struct SAnimAimConstraintParams {
public:
    unsigned int jointidx;
    unsigned int targetjointidx;
    unsigned int upjointidx;
    ::NRadEngine::C3Vector aimdir;
    ::NRadEngine::C3Vector updir;
};
}
static_assert(sizeof(::NRadEngine::SAnimAimConstraintParams) == 36, "sizeof NRadEngine::SAnimAimConstraintParams");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintParams, jointidx) == 0, "offsetof NRadEngine::SAnimAimConstraintParams::jointidx");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintParams, targetjointidx) == 4, "offsetof NRadEngine::SAnimAimConstraintParams::targetjointidx");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintParams, upjointidx) == 8, "offsetof NRadEngine::SAnimAimConstraintParams::upjointidx");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintParams, aimdir) == 12, "offsetof NRadEngine::SAnimAimConstraintParams::aimdir");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintParams, updir) == 24, "offsetof NRadEngine::SAnimAimConstraintParams::updir");
namespace NRadEngine {
class CAnimIK {
public:
    static void ComputeJointOffset(const ::NRadEngine::CAnimPose &, ::NRadEngine::SAnimJointOffsetParams &);
    static void ProcessTwoBoneIK(::NRadEngine::CAnimPose &, const ::NRadEngine::SAnimTwoBoneIKParams &);
    static void ProcessOneBoneIK(::NRadEngine::CAnimPose &, const ::NRadEngine::SAnimOneBoneIKParams &);
    static void ProcessTwistJointIK(::NRadEngine::CAnimPose &, const ::NRadEngine::SAnimTwistJointParams &);
    static void ProcessAimConstraintIK(::NRadEngine::CAnimPose &, const ::NRadEngine::SAnimAimConstraintParams &);
};
}
static_assert(sizeof(::NRadEngine::CAnimIK) == 1, "sizeof NRadEngine::CAnimIK");
namespace NRadEngine {
struct SAnimIKCacheEntry {
public:
    int idata;
    float fdata;
    ::NRadEngine::CTransfQ transform;
    SAnimIKCacheEntry();
};
}
static_assert(sizeof(::NRadEngine::SAnimIKCacheEntry) == 40, "sizeof NRadEngine::SAnimIKCacheEntry");
static_assert(offsetof(::NRadEngine::SAnimIKCacheEntry, idata) == 0, "offsetof NRadEngine::SAnimIKCacheEntry::idata");
static_assert(offsetof(::NRadEngine::SAnimIKCacheEntry, fdata) == 4, "offsetof NRadEngine::SAnimIKCacheEntry::fdata");
static_assert(offsetof(::NRadEngine::SAnimIKCacheEntry, transform) == 8, "offsetof NRadEngine::SAnimIKCacheEntry::transform");
namespace NRadEngine {
class CAnimIKCache {
public:
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    unsigned __int64 refcount;
    ::NRadEngine::CMap<::NRadEngine::CPair<::NRadEngine::CSkeletonData const *,unsigned int>,::NRadEngine::SAnimIKCacheEntry> ikjointcache;
    CAnimIKCache() : flags(0) { refcount = 0; }
    virtual ~CAnimIKCache();
    int Initialize();
    int Shutdown();
    ::NRadEngine::SAnimIKCacheEntry & GetData(const ::NRadEngine::CSkeletonData *, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAnimIKCache) == 88, "sizeof NRadEngine::CAnimIKCache");
static_assert(offsetof(::NRadEngine::CAnimIKCache, flags) == 8, "offsetof NRadEngine::CAnimIKCache::flags");
static_assert(offsetof(::NRadEngine::CAnimIKCache, refcount) == 16, "offsetof NRadEngine::CAnimIKCache::refcount");
static_assert(offsetof(::NRadEngine::CAnimIKCache, ikjointcache) == 24, "offsetof NRadEngine::CAnimIKCache::ikjointcache");

namespace NRadEngine {
inline CAnimIKCache::~CAnimIKCache()
{
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SAnimIKCacheEntry::SAnimIKCacheEntry() { idata = 0; fdata = 0.0f; }
