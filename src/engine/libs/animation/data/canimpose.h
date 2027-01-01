#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { struct SAnimPoseData; }
namespace NRadEngine { enum EJointPoseSpace : int; }
namespace NRadEngine { enum EAnimChannelUsage : int; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CAnimPose {
public:
    const ::NRadEngine::CSkeletonData * skeleton;
    ::NRadEngine::SAnimPoseData data;
protected:
    void AllocateAndInitialize(::NRadEngine::CAllocator &, const ::NRadEngine::CSkeletonData &);
    void Free(::NRadEngine::CAllocator &);
public:
    CAnimPose();
    ::NRadEngine::CAnimPose & operator=(const ::NRadEngine::CAnimPose &);
    void InitializeAsBindPose(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CSkeletonData &);
    void Copy(const ::NRadEngine::SAnimPoseData &);
    void Copy(const ::NRadEngine::CAnimPose &);
    void Transfer(::NRadEngine::CAnimPose &);
    void Swap(::NRadEngine::CAnimPose &);
    void ToSpace(::NRadEngine::EJointPoseSpace);
    ::NRadEngine::EJointPoseSpace Space() const;
    const ::NRadEngine::SAnimPoseData & Data() const;
    ::NRadEngine::SAnimPoseData & Data();
    const ::NRadEngine::CSkeletonData & Skeleton() const;
    void Blend(const ::NRadEngine::CAnimPose &, float);
    void Blend(const ::NRadEngine::CAnimPose &, const ::NRadEngine::CAnimPose &, const ::NRadEngine::CAnimPose &, float);
    void Add(const ::NRadEngine::CAnimPose &, float);
    unsigned __int64 UsageOffset(::NRadEngine::EAnimChannelUsage) const;
    unsigned __int64 CountUsage(::NRadEngine::EAnimChannelUsage) const;
    unsigned __int64 CountUsage(unsigned __int64) const;
    ::NRadEngine::CTable<float> & Reals();
    const ::NRadEngine::CTable<float> & Reals() const;
    ::NRadEngine::CTable<::NRadEngine::CTransfQ> & Transforms();
    const ::NRadEngine::CTable<::NRadEngine::CTransfQ> & Transforms() const;
    ::NRadEngine::CTable<::NRadEngine::CTransfQS> & TransformsNU();
    const ::NRadEngine::CTable<::NRadEngine::CTransfQS> & TransformsNU() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & Symbols();
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & Symbols() const;
    const float * RealUsage(::NRadEngine::EAnimChannelUsage) const;
    float *RealUsage(::NRadEngine::EAnimChannelUsage);
    const ::NRadEngine::CTransfQ * TransformUsage(::NRadEngine::EAnimChannelUsage) const;
    ::NRadEngine::CTransfQ * TransformUsage(::NRadEngine::EAnimChannelUsage);
    const ::NRadEngine::CTransfQS * TransformNUUsage(::NRadEngine::EAnimChannelUsage) const;
    ::NRadEngine::CTransfQS * TransformNUUsage(::NRadEngine::EAnimChannelUsage);
    const ::NRadEngine::CSymbol64 * SymbolUsage(::NRadEngine::EAnimChannelUsage) const;
    ::NRadEngine::CSymbol64 * SymbolUsage(::NRadEngine::EAnimChannelUsage);
    void Joint(unsigned int, ::NRadEngine::CTransfQ &) const;
    void Joint(unsigned int, ::NRadEngine::CTransfQS &) const;
    void SetJoint(unsigned int, const ::NRadEngine::CTransfQ &);
    void SetJoint(unsigned int, const ::NRadEngine::CTransfQS &);
    void SetSpace(::NRadEngine::EJointPoseSpace);
    template <class T0> static void ToJointSpace(T0 *, const ::NRadEngine::CSkeletonData &);
    template <class T0> static void ToJointSpace(T0 *, const T0 *, const ::NRadEngine::CSkeletonData &, const T0 &, unsigned int);
    template <class T0> static void ToObjectSpace(T0 *, const T0 *, const ::NRadEngine::CSkeletonData &, const T0 &, unsigned int);
    template <class T0> static void ToObjectSpace(T0 *, const ::NRadEngine::CSkeletonData &);
};
}
static_assert(sizeof(::NRadEngine::CAnimPose) == 240, "sizeof NRadEngine::CAnimPose");
static_assert(offsetof(::NRadEngine::CAnimPose, skeleton) == 0, "offsetof NRadEngine::CAnimPose::skeleton");
static_assert(offsetof(::NRadEngine::CAnimPose, data) == 8, "offsetof NRadEngine::CAnimPose::data");
namespace NRadEngine {
class CTempAnimPose : public ::NRadEngine::CAnimPose {
public:
    ~CTempAnimPose();
    void InitializeAsBindPose(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CSkeletonData &);
    void Initialize(const ::NRadEngine::CAnimPose &);
};
}
static_assert(sizeof(::NRadEngine::CTempAnimPose) == 240, "sizeof NRadEngine::CTempAnimPose");
namespace NRadEngine {
struct SCameraPose {
public:
    ::NRadEngine::CTransfQ transform;
    float fov;
    float nearp;
    float farp;
    float refdepth;
    ::NRadEngine::CSymbol64 lensfrom;
    ::NRadEngine::CSymbol64 lensto;
    float lensblend;
    float aperture;
    float bluramount;
    float neardepthtweak;
    float focusneardepthtweak;
    float focusfardepthtweak;
    float fardepthtweak;
    ::NRadEngine::SPad<4> pad;
    unsigned int FromAnimPose(const ::NRadEngine::CAnimPose &, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SCameraPose) == 96, "sizeof NRadEngine::SCameraPose");
static_assert(offsetof(::NRadEngine::SCameraPose, transform) == 0, "offsetof NRadEngine::SCameraPose::transform");
static_assert(offsetof(::NRadEngine::SCameraPose, fov) == 32, "offsetof NRadEngine::SCameraPose::fov");
static_assert(offsetof(::NRadEngine::SCameraPose, nearp) == 36, "offsetof NRadEngine::SCameraPose::nearp");
static_assert(offsetof(::NRadEngine::SCameraPose, farp) == 40, "offsetof NRadEngine::SCameraPose::farp");
static_assert(offsetof(::NRadEngine::SCameraPose, refdepth) == 44, "offsetof NRadEngine::SCameraPose::refdepth");
static_assert(offsetof(::NRadEngine::SCameraPose, lensfrom) == 48, "offsetof NRadEngine::SCameraPose::lensfrom");
static_assert(offsetof(::NRadEngine::SCameraPose, lensto) == 56, "offsetof NRadEngine::SCameraPose::lensto");
static_assert(offsetof(::NRadEngine::SCameraPose, lensblend) == 64, "offsetof NRadEngine::SCameraPose::lensblend");
static_assert(offsetof(::NRadEngine::SCameraPose, aperture) == 68, "offsetof NRadEngine::SCameraPose::aperture");
static_assert(offsetof(::NRadEngine::SCameraPose, bluramount) == 72, "offsetof NRadEngine::SCameraPose::bluramount");
static_assert(offsetof(::NRadEngine::SCameraPose, neardepthtweak) == 76, "offsetof NRadEngine::SCameraPose::neardepthtweak");
static_assert(offsetof(::NRadEngine::SCameraPose, focusneardepthtweak) == 80, "offsetof NRadEngine::SCameraPose::focusneardepthtweak");
static_assert(offsetof(::NRadEngine::SCameraPose, focusfardepthtweak) == 84, "offsetof NRadEngine::SCameraPose::focusfardepthtweak");
static_assert(offsetof(::NRadEngine::SCameraPose, fardepthtweak) == 88, "offsetof NRadEngine::SCameraPose::fardepthtweak");
static_assert(offsetof(::NRadEngine::SCameraPose, pad) == 92, "offsetof NRadEngine::SCameraPose::pad");

namespace NRadEngine {
template <class T0>
void CAnimPose::ToObjectSpace(T0 *dstpose, const T0 *srcpose, const CSkeletonData &skeleton, const T0 &parent, unsigned int jointidx)
{
    if (jointidx == -1)
        return;

    dstpose[jointidx] = srcpose[jointidx];
    dstpose[jointidx].Append(parent);

    ToObjectSpace(dstpose, srcpose, skeleton, dstpose[jointidx], skeleton.jointhierarchy[jointidx].firstchild);
    ToObjectSpace(dstpose, srcpose, skeleton, parent, skeleton.jointhierarchy[jointidx].nextsibling);
}
}

#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline const CSkeletonData &CAnimPose::Skeleton() const { RAD_ASSERT(skeleton); return *skeleton; }
inline EJointPoseSpace CAnimPose::Space() const { return data.space; }
inline CTable<CTransfQ> &CAnimPose::Transforms() { return data.transforms; }
inline const CTable<CTransfQ> &CAnimPose::Transforms() const { return data.transforms; }
inline CTable<CTransfQS> &CAnimPose::TransformsNU() { return data.transformsnu; }
inline const CTable<CTransfQS> &CAnimPose::TransformsNU() const { return data.transformsnu; }
inline void CAnimPose::SetSpace(EJointPoseSpace space) { data.space = space; }
inline const CTransfQ *CAnimPose::TransformUsage(EAnimChannelUsage usage) const { return data.transforms.Get() + skeleton->UsageOffset(usage); }
inline CTransfQ *CAnimPose::TransformUsage(EAnimChannelUsage usage) { return data.transforms.Get() + skeleton->UsageOffset(usage); }
inline unsigned __int64 CAnimPose::CountUsage(EAnimChannelUsage usage) const { RAD_ASSERT(skeleton); return skeleton->CountUsage(usage); }
inline CTransfQS *CAnimPose::TransformNUUsage(EAnimChannelUsage usage) { return data.transformsnu.Get() + skeleton->UsageOffset(usage); }
inline const CTransfQS *CAnimPose::TransformNUUsage(EAnimChannelUsage usage) const { return data.transformsnu.Get() + skeleton->UsageOffset(usage); }
inline const float *CAnimPose::RealUsage(EAnimChannelUsage usage) const { return data.reals.Get() + skeleton->UsageOffset(usage); }
inline void CAnimPose::Joint(unsigned int idx, CTransfQ &out) const {
    if (!skeleton->NonUniformJointScale()) {
        RAD_ASSERT(idx < CountUsage(eJointTransform));
        out = TransformUsage(eJointTransform)[idx];
    } else {
        RAD_ASSERT(idx < CountUsage(eJointTransformNU));
        const CTransfQS &joint = TransformNUUsage(eJointTransformNU)[idx];
        out.SetT(joint.T());
        out.SetR(joint.R());
        out.SetS(CMath::Max(joint.S().x, CMath::Max(joint.S().y, joint.S().z)));
    }
}
}

namespace NRadEngine {
inline void CAnimPose::Joint(unsigned int idx, CTransfQS &out) const
{
    RAD_ASSERT(index < CountUsage(eJointTransform));
    RAD_ASSERT(index < CountUsage(eJointTransformNU));
    if (!skeleton->NonUniformJointScale())
        out = CTransfQS(TransformUsage(eJointTransform)[idx]);
    else
        out = TransformNUUsage(eJointTransformNU)[idx];
}
inline void CAnimPose::SetJoint(unsigned int index, const CTransfQS &value)
{
    RAD_ASSERT(index < CountUsage(eJointTransform));
    RAD_ASSERT(index < CountUsage(eJointTransformNU));
    if (!skeleton->NonUniformJointScale())
        TransformUsage(eJointTransform)[index] = CTransfQ(value);
    else
        TransformNUUsage(eJointTransformNU)[index] = value;
}
}
inline unsigned __int64 NRadEngine::CAnimPose::CountUsage(unsigned __int64 usage) const { RAD_ASSERT(skeleton); return skeleton->CountUsage(usage); }

namespace NRadEngine {
inline CTable<float> &CAnimPose::Reals() { return data.reals; }
inline const CTable<float> &CAnimPose::Reals() const { return data.reals; }
}

#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
template <class T0> void CAnimPose::ToJointSpace(T0 *pose, const CSkeletonData &skeleton)
{
    const CTable<SSkeletonJoint> &tree = skeleton.JointTree();
    const unsigned __int64 numjoints = tree.Used();
    CThreadData<CStackAllocator, 0> salloc;
    T0 *inverses = (T0 *)salloc->DirectAlloc(numjoints * sizeof(T0), 0);
    for (unsigned __int64 i = 0; i < numjoints; ++i) {
        const SSkeletonJoint &joint = tree[i];
        if (joint.firstchild != (unsigned int)-1) {
            inverses[i] = pose[i];
            inverses[i].Invert();
        }
        if (joint.parent != (unsigned int)-1)
            pose[i].Append(inverses[joint.parent]);
    }
    salloc->DirectFree((const char *)inverses, 0);
}
template <class T0> void CAnimPose::ToJointSpace(T0 *dstpose, const T0 *srcpose, const CSkeletonData &skeleton, const T0 &parent, unsigned int jointidx)
{
    if (jointidx == (unsigned int)-1)
        return;
    ToJointSpace(dstpose, srcpose, skeleton, srcpose[jointidx], skeleton.JointTree()[jointidx].firstchild);
    ToJointSpace(dstpose, srcpose, skeleton, parent, skeleton.JointTree()[jointidx].nextsibling);
    T0 iparent = parent;
    iparent.Invert();
    dstpose[jointidx] = srcpose[jointidx];
    dstpose[jointidx].Append(iparent);
}
}

namespace NRadEngine {
template <class T0> void CAnimPose::ToObjectSpace(T0 *pose, const CSkeletonData &skeleton) {
    for (unsigned __int64 i = 0, iused = skeleton.JointTree().Used(); i < iused; ++i) {
        const unsigned int parent = skeleton.JointTree()[i].parent;
        if (parent != (unsigned int)-1) pose[i].Append(pose[parent]);
    }
}
}

namespace NRadEngine {
inline void CAnimPose::SetJoint(unsigned int index, const CTransfQ &value) {
    RAD_ASSERT(index < CountUsage(eJointTransform));
    RAD_ASSERT(index < CountUsage(eJointTransformNU));
    if (!skeleton->NonUniformJointScale())
        TransformUsage(eJointTransform)[index] = value;
    else
        TransformNUUsage(eJointTransformNU)[index] = CTransfQS(value);
}
}

inline ::NRadEngine::SAnimPoseData & NRadEngine::CAnimPose::Data() { return data; }
inline const ::NRadEngine::SAnimPoseData & NRadEngine::CAnimPose::Data() const { return data; }
