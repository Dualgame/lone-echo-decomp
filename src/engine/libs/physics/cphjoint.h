#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/cmutex.h"
#include <stddef.h>
namespace NRadEngine { struct SPhJointData; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CPhJoint; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CPhJoint {
public:
    enum EComputeFrameMode : int { ePrepareConstraint = 0, eComputeDefJoint = 1 };
    struct SResolutionState;
    struct SResolutionJoint;
    const ::NRadEngine::SPhJointData * data;
    ::NRadEngine::CTransfQ defworld;
    ::NRadEngine::CTable<unsigned int> clustidx;
    ::NRadEngine::CTable<float> clustmass;
    float mass;
    float imass;
    ::NRadEngine::C33lMatrix it;
    ::NRadEngine::C33lMatrix iit;
    float priority;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::C3Vector comdef;
    ::NRadEngine::C3Vector comrig;
    ::NRadEngine::C33lMatrix itdef;
    ::NRadEngine::C33lMatrix iitdef;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::CQuaternion orient;
    ::NRadEngine::CTransfQ desired;
    ::NRadEngine::CTransfQ local;
    ::NRadEngine::CTransfQ world;
    ::NRadEngine::CTransfQ defjoint;
    ::NRadEngine::CTransfQ deflocal;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int jointidx;
    float kt;
    float kr;
    float ks;
    float sfric;
    float dfric;
    ::NRadEngine::C3Vector angles;
    unsigned int pad_;
    ::NRadEngine::CMutex mutex;
    ::NRadEngine::CPhTarget skeltarg;
    ::NRadEngine::CPhSkeleton * skeleton;
    ::NRadEngine::CPhTarget driver;
    ::NRadEngine::CPhJoint * parent;
    ::NRadEngine::CPhJoint * sibling;
    ::NRadEngine::CPhJoint * child;
    unsigned int depth;
    ::NRadEngine::C3Vector lin;
    ::NRadEngine::C3Vector ang;
    float sum;
    ::NRadEngine::CGeoMath::SEigenBasis eigen;
protected:
    friend class CPhSkeleton;
    void Translate_(const ::NRadEngine::C3Vector &);
    float BodyToJointK(const ::NRadEngine::CPhBody *) const;
    float JointToBodyK(const ::NRadEngine::CPhBody *) const;
    ::NRadEngine::CTransfQ ParentFrame() const;
    void FindParticipatingClusters();
    void UpdateFlags();
    void UpdateDefinition();
    ::NRadEngine::CQuaternion PrepareOrientation(::NRadEngine::C3Vector);
public:
    void PrepareOrientation(::NRadEngine::C34Matrix &, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::CPhJoint::EComputeFrameMode);
    CPhJoint();
    void Setup(const ::NRadEngine::SPhJointData *, const ::NRadEngine::CPhTarget &, unsigned int, const ::NRadEngine::CPhTarget &, ::NRadEngine::CPhJoint *, const ::NRadEngine::CTransfQ &);
    void Reset();
    ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CTransfQ World() const;
    ::NRadEngine::CTransfQ Local() const;
    ::NRadEngine::CTransfQ SkinDelta() const;
    void AddField();
    void SetWarped();
    void SetDesired(const ::NRadEngine::CTransfQ &);
    void SetMaskWeights(float, float, float);
    void SetFriction(float, float);
    void SetDriver(const ::NRadEngine::CPhTarget &);
    ::NRadEngine::CPhTarget Driver() const;
    unsigned int HasParent() const;
    unsigned int CanResolveWithParent() const;
    unsigned int Enabled() const;
    unsigned int Simulates() const;
    unsigned int UsesDriver() const;
    unsigned int SkinnedFull() const;
    unsigned int SkinnedEffect() const;
    unsigned int PotentialFull() const;
    unsigned int PotentialEffect() const;
    unsigned int PotentiallySkinned() const;
    unsigned int SkinnedField() const;
    unsigned int FullAnim() const;
    unsigned int SoftSkinned() const;
    unsigned int Sleeping() const;
    unsigned int Static() const;
    unsigned int Warped() const;
    unsigned int HasResolved() const;
    unsigned int ParentIndex() const;
    ::NRadEngine::CPhJoint * Parent();
    const ::NRadEngine::CPhJoint * Parent() const;
    ::NRadEngine::CPhJoint * Child();
    const ::NRadEngine::CPhJoint * Child() const;
    ::NRadEngine::CPhJoint * Sibling();
    const ::NRadEngine::CPhJoint * Sibling() const;
    unsigned __int64 Depth() const;
    const ::NRadEngine::CPhSkeleton * Skeleton() const;
    const ::NRadEngine::SPhJointData & Data() const;
    void StartFrame();
    void EndFrame();
    void ComputeCOM(::NRadEngine::CPhJoint::EComputeFrameMode);
    void ComputeFrame(::NRadEngine::CPhJoint::EComputeFrameMode);
    void ComputePose();
    void UpdateInertiaTensor();
    void ApplyFriction(::NRadEngine::CQuaternion &);
    static void ResolveAngles(::NRadEngine::CQuaternion &, float, float, float);
    void ConstrainOrientation(::NRadEngine::CQuaternion &);
    void AccumulateAtCOM(::NRadEngine::CQuaternion, ::NRadEngine::C3Vector, float);
    void Accumulate(const ::NRadEngine::CTransfQ &, float);
    void SetJoint(const ::NRadEngine::CTransfQ &);
    void Finalize();
    void RigidShapeMatch();
    void ShapeMatch(const ::NRadEngine::CTransfQ &, float);
    enum EProjectConstraintMode : int { eProjectAveraged = 0, eProjectImmediate = 1, eProjectMixed = 2 };
    void ProjectConstraint(::NRadEngine::CPhJoint::EProjectConstraintMode);
    void ApplySoftSkinCorrection();
    void SetOrigin(const ::NRadEngine::CTransfQ &);
};
}
static_assert(sizeof(::NRadEngine::CPhJoint) == 968, "sizeof NRadEngine::CPhJoint");
static_assert(offsetof(::NRadEngine::CPhJoint, data) == 0, "offsetof NRadEngine::CPhJoint::data");
static_assert(offsetof(::NRadEngine::CPhJoint, defworld) == 8, "offsetof NRadEngine::CPhJoint::defworld");
static_assert(offsetof(::NRadEngine::CPhJoint, clustidx) == 40, "offsetof NRadEngine::CPhJoint::clustidx");
static_assert(offsetof(::NRadEngine::CPhJoint, clustmass) == 96, "offsetof NRadEngine::CPhJoint::clustmass");
static_assert(offsetof(::NRadEngine::CPhJoint, mass) == 152, "offsetof NRadEngine::CPhJoint::mass");
static_assert(offsetof(::NRadEngine::CPhJoint, imass) == 156, "offsetof NRadEngine::CPhJoint::imass");
static_assert(offsetof(::NRadEngine::CPhJoint, it) == 160, "offsetof NRadEngine::CPhJoint::it");
static_assert(offsetof(::NRadEngine::CPhJoint, iit) == 232, "offsetof NRadEngine::CPhJoint::iit");
static_assert(offsetof(::NRadEngine::CPhJoint, priority) == 304, "offsetof NRadEngine::CPhJoint::priority");
static_assert(offsetof(::NRadEngine::CPhJoint, com) == 308, "offsetof NRadEngine::CPhJoint::com");
static_assert(offsetof(::NRadEngine::CPhJoint, comdef) == 320, "offsetof NRadEngine::CPhJoint::comdef");
static_assert(offsetof(::NRadEngine::CPhJoint, comrig) == 332, "offsetof NRadEngine::CPhJoint::comrig");
static_assert(offsetof(::NRadEngine::CPhJoint, itdef) == 344, "offsetof NRadEngine::CPhJoint::itdef");
static_assert(offsetof(::NRadEngine::CPhJoint, iitdef) == 416, "offsetof NRadEngine::CPhJoint::iitdef");
static_assert(offsetof(::NRadEngine::CPhJoint, offset) == 488, "offsetof NRadEngine::CPhJoint::offset");
static_assert(offsetof(::NRadEngine::CPhJoint, orient) == 500, "offsetof NRadEngine::CPhJoint::orient");
static_assert(offsetof(::NRadEngine::CPhJoint, desired) == 516, "offsetof NRadEngine::CPhJoint::desired");
static_assert(offsetof(::NRadEngine::CPhJoint, local) == 548, "offsetof NRadEngine::CPhJoint::local");
static_assert(offsetof(::NRadEngine::CPhJoint, world) == 580, "offsetof NRadEngine::CPhJoint::world");
static_assert(offsetof(::NRadEngine::CPhJoint, defjoint) == 612, "offsetof NRadEngine::CPhJoint::defjoint");
static_assert(offsetof(::NRadEngine::CPhJoint, deflocal) == 644, "offsetof NRadEngine::CPhJoint::deflocal");
static_assert(offsetof(::NRadEngine::CPhJoint, flags) == 676, "offsetof NRadEngine::CPhJoint::flags");
static_assert(offsetof(::NRadEngine::CPhJoint, jointidx) == 680, "offsetof NRadEngine::CPhJoint::jointidx");
static_assert(offsetof(::NRadEngine::CPhJoint, kt) == 684, "offsetof NRadEngine::CPhJoint::kt");
static_assert(offsetof(::NRadEngine::CPhJoint, kr) == 688, "offsetof NRadEngine::CPhJoint::kr");
static_assert(offsetof(::NRadEngine::CPhJoint, ks) == 692, "offsetof NRadEngine::CPhJoint::ks");
static_assert(offsetof(::NRadEngine::CPhJoint, sfric) == 696, "offsetof NRadEngine::CPhJoint::sfric");
static_assert(offsetof(::NRadEngine::CPhJoint, dfric) == 700, "offsetof NRadEngine::CPhJoint::dfric");
static_assert(offsetof(::NRadEngine::CPhJoint, angles) == 704, "offsetof NRadEngine::CPhJoint::angles");
static_assert(offsetof(::NRadEngine::CPhJoint, pad_) == 716, "offsetof NRadEngine::CPhJoint::pad_");
static_assert(offsetof(::NRadEngine::CPhJoint, mutex) == 720, "offsetof NRadEngine::CPhJoint::mutex");
static_assert(offsetof(::NRadEngine::CPhJoint, skeltarg) == 728, "offsetof NRadEngine::CPhJoint::skeltarg");
static_assert(offsetof(::NRadEngine::CPhJoint, skeleton) == 752, "offsetof NRadEngine::CPhJoint::skeleton");
static_assert(offsetof(::NRadEngine::CPhJoint, driver) == 760, "offsetof NRadEngine::CPhJoint::driver");
static_assert(offsetof(::NRadEngine::CPhJoint, parent) == 784, "offsetof NRadEngine::CPhJoint::parent");
static_assert(offsetof(::NRadEngine::CPhJoint, sibling) == 792, "offsetof NRadEngine::CPhJoint::sibling");
static_assert(offsetof(::NRadEngine::CPhJoint, child) == 800, "offsetof NRadEngine::CPhJoint::child");
static_assert(offsetof(::NRadEngine::CPhJoint, depth) == 808, "offsetof NRadEngine::CPhJoint::depth");
static_assert(offsetof(::NRadEngine::CPhJoint, lin) == 812, "offsetof NRadEngine::CPhJoint::lin");
static_assert(offsetof(::NRadEngine::CPhJoint, ang) == 824, "offsetof NRadEngine::CPhJoint::ang");
static_assert(offsetof(::NRadEngine::CPhJoint, sum) == 836, "offsetof NRadEngine::CPhJoint::sum");
static_assert(offsetof(::NRadEngine::CPhJoint, eigen) == 840, "offsetof NRadEngine::CPhJoint::eigen");
struct NRadEngine::CPhJoint::SResolutionJoint {
public:
    unsigned int canmove;
    ::NRadEngine::CTransfQ world;
    float mass;
    float imass;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::C33lMatrix it;
    ::NRadEngine::C33lMatrix iit;
    void TransformAtCOM(const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &);
    void RotateAt(const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &);
    void RotateJoint(const ::NRadEngine::CQuaternion &);
    void RotateAtCOM(const ::NRadEngine::CQuaternion &);
    void Translate(const ::NRadEngine::C3Vector &);
    void ApplyImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
};
static_assert(sizeof(::NRadEngine::CPhJoint::SResolutionJoint) == 200, "sizeof NRadEngine::CPhJoint::SResolutionJoint");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, canmove) == 0, "offsetof NRadEngine::CPhJoint::SResolutionJoint::canmove");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, world) == 4, "offsetof NRadEngine::CPhJoint::SResolutionJoint::world");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, mass) == 36, "offsetof NRadEngine::CPhJoint::SResolutionJoint::mass");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, imass) == 40, "offsetof NRadEngine::CPhJoint::SResolutionJoint::imass");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, com) == 44, "offsetof NRadEngine::CPhJoint::SResolutionJoint::com");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, it) == 56, "offsetof NRadEngine::CPhJoint::SResolutionJoint::it");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionJoint, iit) == 128, "offsetof NRadEngine::CPhJoint::SResolutionJoint::iit");
struct NRadEngine::CPhJoint::SResolutionState {
public:
    ::NRadEngine::CPhJoint::SResolutionJoint p;
    ::NRadEngine::CPhJoint::SResolutionJoint c;
    ::NRadEngine::C3Vector localtranslate;
    ::NRadEngine::CQuaternion localorient;
    ::NRadEngine::SPad<4> pad0;
    void ConstrainTranslation();
    void ConstrainOrientationAtJoint(const ::NRadEngine::CQuaternion &, unsigned int);
    void ConstrainOrientationAtCOM(const ::NRadEngine::CQuaternion &);
};
static_assert(sizeof(::NRadEngine::CPhJoint::SResolutionState) == 432, "sizeof NRadEngine::CPhJoint::SResolutionState");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionState, p) == 0, "offsetof NRadEngine::CPhJoint::SResolutionState::p");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionState, c) == 200, "offsetof NRadEngine::CPhJoint::SResolutionState::c");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionState, localtranslate) == 400, "offsetof NRadEngine::CPhJoint::SResolutionState::localtranslate");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionState, localorient) == 412, "offsetof NRadEngine::CPhJoint::SResolutionState::localorient");
static_assert(offsetof(::NRadEngine::CPhJoint::SResolutionState, pad0) == 428, "offsetof NRadEngine::CPhJoint::SResolutionState::pad0");

#include "engine/libs/physics/data/cphdata.h"
namespace NRadEngine {
inline CTransfQ CPhJoint::World() const { return world; }
inline unsigned int CPhJoint::Simulates() const { return flags.True(0x1, 0); }
inline unsigned int CPhJoint::SkinnedFull() const { return flags.True(0x4, 0); }
inline unsigned int CPhJoint::PotentialFull() const { return flags.True(0x10, 0); }
inline unsigned int CPhJoint::SoftSkinned() const { return flags.True(0x100, 0); }
inline unsigned int CPhJoint::HasResolved() const { return flags.True(0x1000, 0); }
inline unsigned int CPhJoint::PotentialEffect() const { return flags.True(0x20, 0); }
inline unsigned int CPhJoint::SkinnedField() const { return flags.True(0x40, 0); }
inline unsigned int CPhJoint::PotentiallySkinned() const { return PotentialFull() || PotentialEffect() || SkinnedField(); }
inline CPhJoint *CPhJoint::Child() { return child; }
inline const CPhJoint *CPhJoint::Child() const { return child; }
inline CPhJoint *CPhJoint::Sibling() { return sibling; }
inline unsigned __int64 CPhJoint::Depth() const { return depth; }
inline unsigned int CPhJoint::Enabled() const { return PotentialFull() || PotentialEffect() || UsesDriver(); }
inline CTransfQ CPhJoint::SkinDelta() const { return CTransfQ::CalcDelta(data->world, world); }
inline const SPhJointData &CPhJoint::Data() const { return *data; }
}

inline void NRadEngine::CPhJoint::AddField() { flags.Set(64); }
inline ::NRadEngine::CPhTarget NRadEngine::CPhJoint::Driver() const { return driver; }
inline unsigned int NRadEngine::CPhJoint::FullAnim() const { return flags.True(128); }
inline const ::NRadEngine::CPhJoint * NRadEngine::CPhJoint::Parent() const { return parent; }
inline void NRadEngine::CPhJoint::SetDriver(const ::NRadEngine::CPhTarget &a0) { driver = a0; }
inline unsigned int NRadEngine::CPhJoint::SkinnedEffect() const { return flags.True(8); }
inline unsigned int NRadEngine::CPhJoint::Sleeping() const { return flags.True(512); }
inline unsigned int NRadEngine::CPhJoint::Static() const { return flags.True(1024); }
inline unsigned int NRadEngine::CPhJoint::UsesDriver() const { return flags.True(2); }
inline unsigned int NRadEngine::CPhJoint::Warped() const { return flags.True(2048); }
