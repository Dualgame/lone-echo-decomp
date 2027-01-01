#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/nodes/cmodelfeature.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/resource/cphysicsresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { struct SPhCompoundEventRecord; }
namespace NRadEngine { struct SPhScriptEventRecord; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { class CPhysicsResourceInstance; }
namespace NRadEngine {
class CPhysicsFeature : public ::NRadEngine::CModelFeature {
public:
    struct SPhysicsCBHandle {
    public:
        unsigned __int64 type;
        unsigned __int64 handle;
    };
    ::NRadEngine::CPhysicsResourceInstance physics;
    ::NRadEngine::CPhTarget skeleton;
    ::NRadEngine::CPhTarget primarybody;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> skinningbodies;
    ::NRadEngine::CTable<::NRadEngine::CPhysicsFeature::SPhysicsCBHandle> physcb;
    ::NRadEngine::C3Vector evtposition;
    ::NRadEngine::C3Vector evtaddforce;
    unsigned int initbodyidx;
    unsigned int initstepidx;
protected:
    unsigned int BodyDetachCB(const ::NRadEngine::SPhCompoundEventRecord &);
    unsigned int CompoundDetachCB(const ::NRadEngine::SPhCompoundEventRecord &);
    unsigned int CompoundFractureCB(const ::NRadEngine::SPhCompoundEventRecord &);
    unsigned int CompoundAllDetachedCB(const ::NRadEngine::SPhCompoundEventRecord &);
    void SpawnAssetCB(const ::NRadEngine::SPhScriptEventRecord &);
    ::NRadEngine::CPhSkeleton * FindPhysicsSkeleton();
    int InitializePhysicsResource();
    int ShutdownPhysicsResource();
    int PhysicsNode_(::NRadEngine::CPhysicsNode * &);
public:
    static int InstallIfRequired(::NRadEngine::CModel &, const ::NRadEngine::CModelLoadOptions &);
    CPhysicsFeature();
    virtual ~CPhysicsFeature();
    virtual int InitializeHeartbeat(const ::NRadEngine::CModelLoadOptions &);
    int Activate(unsigned int, unsigned int);
    int Deactivate(unsigned int);
    unsigned int IsActive() const;
    unsigned int BoneCount() const;
    const ::NRadEngine::CPhysicsResourceInstance & Resource() const;
    ::NRadEngine::CPhysicsResourceInstance & Resource();
    virtual int Shutdown();
    void OnSimulationBefore(float);
    void OnSimulation(float);
    void OnSimulationAfter(float);
    void SetUsePhysicsBounds(unsigned int);
    unsigned int UsePhysicsBounds() const;
    void SetUseVisibility(unsigned int);
    unsigned int UseVisibility() const;
    void SetForceWarp(unsigned int);
    void UpdatePhysicsPose();
    void UpdateVisibility(unsigned int);
    unsigned int HasSkeleton() const;
    ::NRadEngine::CPhTarget & Skeleton();
    ::NRadEngine::CPhTarget & PrimaryBody();
    const ::NRadEngine::CPhTarget & PrimaryBody() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & SkinningBodies() const;
};
}
static_assert(sizeof(::NRadEngine::CPhysicsFeature) == 928, "sizeof NRadEngine::CPhysicsFeature");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, physics) == 24, "offsetof NRadEngine::CPhysicsFeature::physics");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, skeleton) == 736, "offsetof NRadEngine::CPhysicsFeature::skeleton");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, primarybody) == 760, "offsetof NRadEngine::CPhysicsFeature::primarybody");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, skinningbodies) == 784, "offsetof NRadEngine::CPhysicsFeature::skinningbodies");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, physcb) == 840, "offsetof NRadEngine::CPhysicsFeature::physcb");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, evtposition) == 896, "offsetof NRadEngine::CPhysicsFeature::evtposition");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, evtaddforce) == 908, "offsetof NRadEngine::CPhysicsFeature::evtaddforce");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, initbodyidx) == 920, "offsetof NRadEngine::CPhysicsFeature::initbodyidx");
static_assert(offsetof(::NRadEngine::CPhysicsFeature, initstepidx) == 924, "offsetof NRadEngine::CPhysicsFeature::initstepidx");
static_assert(sizeof(::NRadEngine::CPhysicsFeature::SPhysicsCBHandle) == 16, "sizeof NRadEngine::CPhysicsFeature::SPhysicsCBHandle");
static_assert(offsetof(::NRadEngine::CPhysicsFeature::SPhysicsCBHandle, type) == 0, "offsetof NRadEngine::CPhysicsFeature::SPhysicsCBHandle::type");
static_assert(offsetof(::NRadEngine::CPhysicsFeature::SPhysicsCBHandle, handle) == 8, "offsetof NRadEngine::CPhysicsFeature::SPhysicsCBHandle::handle");

namespace NRadEngine {
inline const CPhysicsResourceInstance &CPhysicsFeature::Resource() const { return physics; }
inline CPhysicsResourceInstance &CPhysicsFeature::Resource() { return physics; }
inline CPhTarget &CPhysicsFeature::Skeleton() { return skeleton; }
inline CPhTarget &CPhysicsFeature::PrimaryBody() { return primarybody; }
inline const CPhTarget &CPhysicsFeature::PrimaryBody() const { return primarybody; }
}
inline unsigned int NRadEngine::CPhysicsFeature::BoneCount() const { return physics.PhysicsData().BoneCount(); }

namespace NRadEngine { inline void CPhysicsFeature::SetUseVisibility(unsigned int use) { flags.SetTo(16, use); } }

namespace NRadEngine {
inline unsigned int CPhysicsFeature::UsePhysicsBounds() const { return flags.True(8); }
}
