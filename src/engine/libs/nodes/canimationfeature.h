#pragma once

#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cmodelfeature.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { struct TCachedJointHandle; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CJointCache; }
namespace NRadEngine { class CAnimController; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { struct SCameraPose; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine {
class CAnimationFeature : public ::NRadEngine::CModelFeature {
public:
    ::NRadEngine::CAnimController controller;
    const ::NRadEngine::CSkeletonData * skeleton;
    ::NRadEngine::COBB boundingbox;
    unsigned int boxparentjoint;
    ::NRadEngine::SPad<4> pad_;
protected:
    void CompletePose(unsigned __int64);
    static void CompletePoseCallback(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
    void UpdateBounds();
public:
    static int InstallIfRequired(::NRadEngine::CModel &, const ::NRadEngine::CModelLoadOptions &);
    CAnimationFeature();
    virtual ~CAnimationFeature();
    virtual int InitializeHeartbeat(const ::NRadEngine::CModelLoadOptions &);
    int PostInitialize();
    virtual int Shutdown();
    void OnSimulation(float);
    void OnSimulationAfter(float);
    int SetIKChain(::NRadEngine::SPlayAnimSpec &);
    int PlayAnim(::NRadEngine::SPlayAnimSpec &);
    int PlayAnim(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void KillAnim(::NRadEngine::CTarget, ::NRadEngine::CSymbol64);
    const ::NRadEngine::CSkeletonData & Skeleton() const;
    ::NRadEngine::TCachedJointHandle RegisterCachedJoint(unsigned int);
    ::NRadEngine::TCachedJointHandle RegisterCachedJoint(::NRadEngine::CSymbol64);
    const ::NRadEngine::CTransfQ & CachedJoint(const ::NRadEngine::TCachedJointHandle &) const;
    const ::NRadEngine::CJointCache & JointCache() const;
    ::NRadEngine::CAnimController & Controller();
    const ::NRadEngine::CAnimController & Controller() const;
    unsigned __int64 JointCount() const;
    unsigned int JointIndex(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 JointName(unsigned int) const;
    void Joint(unsigned int, ::NRadEngine::CTransfQ &) const;
    void Joint(unsigned int, ::NRadEngine::CTransfQS &) const;
    void SetJoint(unsigned int, const ::NRadEngine::CTransfQ &);
    void SetJoint(unsigned int, const ::NRadEngine::CTransfQS &);
    void SetJointAndChildren(unsigned int, const ::NRadEngine::CTransfQ &);
    unsigned int SimpleRealIndex(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 SimpleRealNode(unsigned int) const;
    ::NRadEngine::CSymbol64 SimpleRealAttribute(unsigned int) const;
    void SimpleReal(unsigned int, float &) const;
    unsigned int CameraIndex(::NRadEngine::CSymbol64) const;
    unsigned int Camera(unsigned int, ::NRadEngine::SCameraPose &) const;
    const ::NRadEngine::CAnimPose & BindPose() const;
    void UpdatePose(unsigned __int64, const ::NRadEngine::CAnimSampleMask *, ::NRadEngine::TTaskGroup *, ::NRadEngine::TTaskGroup *);
};
}
static_assert(sizeof(::NRadEngine::CAnimationFeature) == 1672, "sizeof NRadEngine::CAnimationFeature");
static_assert(offsetof(::NRadEngine::CAnimationFeature, controller) == 24, "offsetof NRadEngine::CAnimationFeature::controller");
static_assert(offsetof(::NRadEngine::CAnimationFeature, skeleton) == 1616, "offsetof NRadEngine::CAnimationFeature::skeleton");
static_assert(offsetof(::NRadEngine::CAnimationFeature, boundingbox) == 1624, "offsetof NRadEngine::CAnimationFeature::boundingbox");
static_assert(offsetof(::NRadEngine::CAnimationFeature, boxparentjoint) == 1664, "offsetof NRadEngine::CAnimationFeature::boxparentjoint");
static_assert(offsetof(::NRadEngine::CAnimationFeature, pad_) == 1668, "offsetof NRadEngine::CAnimationFeature::pad_");

namespace NRadEngine {
inline CAnimController &CAnimationFeature::Controller() { return controller; }
inline const CSkeletonData &CAnimationFeature::Skeleton() const { RAD_ASSERT(skeleton); return *skeleton; }
inline unsigned int CAnimationFeature::JointIndex(CSymbol64 name) const { return controller.JointIndex(name); }
inline void CAnimationFeature::Joint(unsigned int idx, CTransfQ &transform) const { controller.CurrentPose().Joint(idx, transform); }
inline void CAnimationFeature::Joint(unsigned int idx, CTransfQS &transform) const { controller.CurrentPose().Joint(idx, transform); }
inline void CAnimationFeature::SetJoint(unsigned int idx, const CTransfQ &transform) {
    controller.CurrentPose().SetJoint(idx, transform);
    controller.jointcache.Set(idx, transform);
}
}
namespace NRadEngine {
inline const CAnimPose &CAnimationFeature::BindPose() const { return controller.Skeleton().BindPose(); }
inline unsigned __int64 CAnimationFeature::JointCount() const { return skeleton->JointTree().Used(); }
}
inline const NRadEngine::CAnimController &NRadEngine::CAnimationFeature::Controller() const { return controller; }

namespace NRadEngine {
inline void CAnimationFeature::SimpleReal(unsigned int index, float &value) const {
    const CAnimPose &pose = controller.CurrentPose();
    RAD_ASSERT(index < pose.CountUsage(eSimpleReal));
    const float *reals = pose.RealUsage(eSimpleReal);
    value = reals[index];
}
}

inline int NRadEngine::CAnimationFeature::PostInitialize() { UpdateBounds(); return 0; }

inline NRadEngine::CAnimationFeature::~CAnimationFeature() {}

#include "engine/libs/animation/data/skeletontypes.h"
namespace NRadEngine {
inline unsigned int CAnimationFeature::SimpleRealIndex(CSymbol64 node, CSymbol64 attribute) const { RAD_ASSERT(index != 0xffffffff); return SkeletonLookup2(skeleton->simpleanimationlookup, node, attribute); }
}

inline const ::NRadEngine::CJointCache & NRadEngine::CAnimationFeature::JointCache() const { return controller.JointCache(); }
