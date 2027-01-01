#pragma once

#include "engine/libs/animation/data/canimpose.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { class CPersistentAnimPose; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { struct SAnimPhysicsPoseParams; }
namespace NRadEngine {
class CPersistentAnimPose : public ::NRadEngine::CAnimPose {
public:
    ::NRadEngine::CAllocator * allocator;
    CPersistentAnimPose();
    ~CPersistentAnimPose();
    void InitializeAsBindPose(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CAnimPose &);
    void Swap(::NRadEngine::CPersistentAnimPose &);
    void Transfer(::NRadEngine::CPersistentAnimPose &);
};
}
static_assert(sizeof(::NRadEngine::CPersistentAnimPose) == 248, "sizeof NRadEngine::CPersistentAnimPose");
static_assert(offsetof(::NRadEngine::CPersistentAnimPose, allocator) == 240, "offsetof NRadEngine::CPersistentAnimPose::allocator");
namespace NRadEngine {
struct SAnimPhysicsPoseParams {
public:
    ::NRadEngine::CPhSkeleton * physicsskeleton;
    ::NRadEngine::CPersistentAnimPose * posecache;
};
}
static_assert(sizeof(::NRadEngine::SAnimPhysicsPoseParams) == 16, "sizeof NRadEngine::SAnimPhysicsPoseParams");
static_assert(offsetof(::NRadEngine::SAnimPhysicsPoseParams, physicsskeleton) == 0, "offsetof NRadEngine::SAnimPhysicsPoseParams::physicsskeleton");
static_assert(offsetof(::NRadEngine::SAnimPhysicsPoseParams, posecache) == 8, "offsetof NRadEngine::SAnimPhysicsPoseParams::posecache");
namespace NRadEngine {
class CAnimPhysics {
public:
    static void ProcessPhysicsPose(::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, ::NRadEngine::SAnimPhysicsPoseParams &);
};
}
static_assert(sizeof(::NRadEngine::CAnimPhysics) == 1, "sizeof NRadEngine::CAnimPhysics");
