#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/threading/cmutex.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhCompound; class CSparseGrid; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
struct SPhAttachment {
public:
    ::NRadEngine::CPhTarget item;
    float loadp;
    float sthresh;
    float smin;
    float slim;
    float strain_;
    unsigned int rtag_;
    unsigned short group_;
    unsigned short i_;
    ::NRadEngine::C3Vector geooff_;
    float devacc_;
    float devcnt_;
    struct {
    public:
        unsigned int detacheffect : 1;
        unsigned int detachstatic : 1;
        unsigned int unused : 30;
    } opts;
    unsigned int pad;
    SPhAttachment();
    unsigned int Detached() const;
    void SetDetached();
};
}
static_assert(sizeof(::NRadEngine::SPhAttachment) == 80, "sizeof NRadEngine::SPhAttachment");
static_assert(offsetof(::NRadEngine::SPhAttachment, item) == 0, "offsetof NRadEngine::SPhAttachment::item");
static_assert(offsetof(::NRadEngine::SPhAttachment, loadp) == 24, "offsetof NRadEngine::SPhAttachment::loadp");
static_assert(offsetof(::NRadEngine::SPhAttachment, sthresh) == 28, "offsetof NRadEngine::SPhAttachment::sthresh");
static_assert(offsetof(::NRadEngine::SPhAttachment, smin) == 32, "offsetof NRadEngine::SPhAttachment::smin");
static_assert(offsetof(::NRadEngine::SPhAttachment, slim) == 36, "offsetof NRadEngine::SPhAttachment::slim");
static_assert(offsetof(::NRadEngine::SPhAttachment, strain_) == 40, "offsetof NRadEngine::SPhAttachment::strain_");
static_assert(offsetof(::NRadEngine::SPhAttachment, rtag_) == 44, "offsetof NRadEngine::SPhAttachment::rtag_");
static_assert(offsetof(::NRadEngine::SPhAttachment, group_) == 48, "offsetof NRadEngine::SPhAttachment::group_");
static_assert(offsetof(::NRadEngine::SPhAttachment, i_) == 50, "offsetof NRadEngine::SPhAttachment::i_");
static_assert(offsetof(::NRadEngine::SPhAttachment, geooff_) == 52, "offsetof NRadEngine::SPhAttachment::geooff_");
static_assert(offsetof(::NRadEngine::SPhAttachment, devacc_) == 64, "offsetof NRadEngine::SPhAttachment::devacc_");
static_assert(offsetof(::NRadEngine::SPhAttachment, devcnt_) == 68, "offsetof NRadEngine::SPhAttachment::devcnt_");
static_assert(offsetof(::NRadEngine::SPhAttachment, opts) == 72, "offsetof NRadEngine::SPhAttachment::opts");
static_assert(offsetof(::NRadEngine::SPhAttachment, pad) == 76, "offsetof NRadEngine::SPhAttachment::pad");
namespace NRadEngine {
struct SPhPartRangeAddtl {
public:
    float priority_;
    float strain_;
    float devacc_;
    float devcnt_;
    float sthresh_;
    float smin_;
    float slim_;
    SPhPartRangeAddtl();
    unsigned int Detached() const;
    void SetDetached();
};
}
static_assert(sizeof(::NRadEngine::SPhPartRangeAddtl) == 28, "sizeof NRadEngine::SPhPartRangeAddtl");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, priority_) == 0, "offsetof NRadEngine::SPhPartRangeAddtl::priority_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, strain_) == 4, "offsetof NRadEngine::SPhPartRangeAddtl::strain_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, devacc_) == 8, "offsetof NRadEngine::SPhPartRangeAddtl::devacc_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, devcnt_) == 12, "offsetof NRadEngine::SPhPartRangeAddtl::devcnt_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, sthresh_) == 16, "offsetof NRadEngine::SPhPartRangeAddtl::sthresh_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, smin_) == 20, "offsetof NRadEngine::SPhPartRangeAddtl::smin_");
static_assert(offsetof(::NRadEngine::SPhPartRangeAddtl, slim_) == 24, "offsetof NRadEngine::SPhPartRangeAddtl::slim_");
namespace NRadEngine {
struct SPhAttConn {
public:
    unsigned short a0;
    unsigned short a1;
    unsigned int rtag_;
    SPhAttConn(unsigned short, unsigned short);
    unsigned int Broken() const;
    void Break(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhAttConn) == 8, "sizeof NRadEngine::SPhAttConn");
static_assert(offsetof(::NRadEngine::SPhAttConn, a0) == 0, "offsetof NRadEngine::SPhAttConn::a0");
static_assert(offsetof(::NRadEngine::SPhAttConn, a1) == 2, "offsetof NRadEngine::SPhAttConn::a1");
static_assert(offsetof(::NRadEngine::SPhAttConn, rtag_) == 4, "offsetof NRadEngine::SPhAttConn::rtag_");
namespace NRadEngine {

inline unsigned int SPhAttachment::Detached() const { return strain_ == -1.0f; }

}
namespace NRadEngine {
class CPhCompound : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CGMaterialFX fx;
    ::NRadEngine::CPresence * context;
    ::NRadEngine::CPhTarget compound;
    unsigned short compoundi;
    unsigned short pad0_;
    unsigned int iters;
    unsigned int pad1_;
    float shapek;
    unsigned int residx;
    float connbreak;
    ::NRadEngine::CTable<::NRadEngine::SPhAttConn> conns;
    ::NRadEngine::CTable<::NRadEngine::SPhAttachment> attach;
    float detallp;
    float pad1;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRef> pcdefin;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRange> pconstr;
    ::NRadEngine::CTable<::NRadEngine::SPhPartRangeAddtl> paddtls;
    ::NRadEngine::CPhTarget proxy;
    unsigned __int64 proxidx;
    ::NRadEngine::CMutex mtx;
    struct {
        unsigned int killwhenempty : 1, killcontroller : 1, killdetached : 1, localmode : 1, dynamic : 1, effect : 1,
            fraceffect : 1, sleeping : 1, settingup : 1, mustevaluate : 1, shapematchdata : 1, pointmatchdata : 1,
            hassofteffects : 1, hassphereeffects : 1, unused : 18;
    } opts;
    float priority_;
    ::NRadEngine::C3Vector geocom_;
    ::NRadEngine::C3Vector com_;
    ::NRadEngine::CQuaternion ori_;
    ::NRadEngine::CGeoMath::SEigenBasis eigen;
    unsigned int rtag_;
    ::NRadEngine::C3Vector limpulse_;
protected:
    void GeoCOM(unsigned __int64, float, ::NRadEngine::C3Vector &, float &);
    ::NRadEngine::C3Vector GeoCOM(float);
    void CacheGeoOffset(unsigned __int64, const ::NRadEngine::C3Vector &);
    void CacheGeoOffset(const ::NRadEngine::C3Vector &);
    void InertiaTensor(unsigned __int64, float, const ::NRadEngine::C3Vector &, ::NRadEngine::C33Matrix &);
    void InertiaTensor(float, const ::NRadEngine::C3Vector &, ::NRadEngine::C33Matrix &);
    void PrepareOrientation(unsigned __int64, float, const ::NRadEngine::C3Vector &, ::NRadEngine::C34Matrix &);
    void PrepareOrientation(float, const ::NRadEngine::C3Vector &, ::NRadEngine::C34Matrix &);
    void BeginSubstep(float, unsigned __int64);
    void BeginSubstep(float);
    void ApplyShapeMatching(::NRadEngine::CPhBody &, ::NRadEngine::SPhAttachment &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &, float, float);
    void ApplyShapeMatching(unsigned __int64, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &, float, float);
    void ApplyShapeMatching(const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &, float, float);
    void ApplyImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, unsigned __int64, float, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &);
    void ApplyImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &);
protected:
    void AccumulateAttachmentDeviations();
    void AccumulateDeviation(::NRadEngine::SPhAttachment &);
    unsigned int BreakConnections();
    void PrepareConnectivityGraph(::NRadEngine::CSimpleTable<unsigned short> &);
    void SpawnCompound(const ::NRadEngine::CSimpleTable<unsigned short> &, unsigned short);
    void ProcessConnectedGroup(unsigned short, unsigned short);
    void ProcessConnections();
    void ProcessGlobalStrain(float, unsigned int);
    void ProcessLocalStrain(float);
    void Validate(unsigned __int64);
public:
    void Validate();
protected:
    unsigned __int64 FindBody(::NRadEngine::CPhId) const;
    unsigned __int64 FindCompound(::NRadEngine::CPhId) const;
    void Detach(unsigned __int64, unsigned int);
    void ValidateBodyPlacement(unsigned __int64, ::NRadEngine::CPhBody &);
    void ValidateBodyPlacement(::NRadEngine::CPhBody &);
    void ValidateCompoundPlacement(::NRadEngine::CPhCompound &);
    unsigned int HasEffects(unsigned __int64) const;
public:
    unsigned int HasEffects() const;
protected:
    void SetMode(unsigned __int64, unsigned int, unsigned int);
    void Priority(unsigned __int64, float &) const;
protected:
    void Mass(unsigned __int64, float, float &) const;
    void COMImmediate(unsigned __int64, float, ::NRadEngine::C3Vector &, float &) const;
public:
    ::NRadEngine::C3Vector COMImmediate() const;
protected:
    void Hull(unsigned __int64, ::NRadEngine::CKDop<3> &) const;
public:
    ::NRadEngine::CKDop<3> Hull() const;
protected:
    void SupportMap(unsigned __int64, const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &) const;
public:
    ::NRadEngine::C3Vector SupportMap(const ::NRadEngine::C3Vector &) const;
protected:
    float Mass(float) const;
    ::NRadEngine::C3Vector COMImmediate(float) const;
    void ResetSimulationStepData();
    void ValidateShapeMatchData();
    void ValidatePointMatchData();
    unsigned int GoToSleep();
    void BeAwake_(unsigned int);
    void ForceAwake_(unsigned int);
    void WakeUp_();
    void WakeUp();
    void ApplyPointMatching(float);
    void ComputeFrame();
    void ApplyShapeMatching(float);
    void InitializePointMatching();
    void ClearAccumulators();
    void ProjectInternalConstraints(float);
    void ProcessStrain(float, unsigned int);
    void DeferredEvaluation();
    void DeferredFinalization();
    void PrepareParticleSkinning(unsigned __int64, ::NRadEngine::C34Matrix &);
    static void PrepareTriangles(const ::NRadEngine::CPhBody &, ::NRadEngine::CSparseGrid *, float);
    static unsigned int AreConnected(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, float);
    static unsigned int AreConnected(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhCompound &, float);
    static unsigned int AreConnected(const ::NRadEngine::CPhCompound &, const ::NRadEngine::CPhCompound &, float);
    static unsigned int AreConnected(const ::NRadEngine::SPhAttachment &, const ::NRadEngine::SPhAttachment &, float);
public:
    friend class CPhBody;
    friend class CPhZone;
    friend struct SPhBodyCompoundTask;
    static ::NRadEngine::CSymbol64 Type_();
    CPhCompound(::NRadEngine::CSymbol64 = type_);
    void Destruct_();
    ::NRadEngine::CSymbol64 Name() const;
    void SetName(::NRadEngine::CSymbol64);
    const ::NRadEngine::CGMaterialFX & Fx() const;
    void SetFx(::NRadEngine::CSymbol64);
    ::NRadEngine::CPresence * Context() const;
    void SetContext(::NRadEngine::CPresence *);
    void Reset();
    void ApplyImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::CPhTarget);
    unsigned int LocalMode() const;
    unsigned int Asleep() const;
    unsigned int HasValidAttachments() const;
    unsigned __int64 ValidAttachments() const;
    float CurrentAttachPercent() const;
    float DetachAllPercent() const;
    void SetDetachAllPercent(float);
    ::NRadEngine::CPhCompound * Compound() const;
    ::NRadEngine::CPhCompound * Root() const;
    unsigned int IsRoot() const;
    unsigned int HasGlobalModeInTree() const;
    unsigned __int64 Iterations() const;
    void CountIterations();
    void CountIterations(unsigned __int64);
    float Priority() const;
    ::NRadEngine::CBox Bounds() const;
    ::NRadEngine::CSphere BoundingSphere() const;
    unsigned int SettingUp() const;
    unsigned int MustEvaluate() const;
    void SetMustEvaluate();
    unsigned int StaticMode() const;
    unsigned int DynamicMode() const;
    unsigned int EffectCompound() const;
    unsigned int HasSoftEffects() const;
    unsigned int HasSphereEffects() const;
    void SetDynamicMode(unsigned int);
    void SetStaticMode(unsigned int);
    void SetEffectCompound(unsigned int);
    void DetachParticles(::NRadEngine::CPhId, const ::NRadEngine::CGeoMath::SCluster &);
    void DetachBody(::NRadEngine::CPhId, unsigned int);
    void DetachCompound(::NRadEngine::CPhId, unsigned int);
    void DetachParticlesAt(unsigned __int64, const ::NRadEngine::CGeoMath::SCluster &);
    void Recover(unsigned __int64, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C34Matrix &);
    void Recover(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C34Matrix &);
    void DetachBodyAt(unsigned __int64, unsigned int);
    void DetachCompoundAt(unsigned __int64, unsigned int);
    void FailDetachBodyAt(unsigned __int64);
    void FailDetachCompoundAt(unsigned __int64);
    void DetachAll(const ::NRadEngine::C3Vector &, unsigned int);
    void DetachAll(unsigned int);
    void AccumulateStrain(float, ::NRadEngine::CPhTarget);
    const ::NRadEngine::C3Vector & LastAppliedImpulse() const;
    void SetLastAppliedImpulse(const ::NRadEngine::C3Vector &);
    void BeginSetup(unsigned __int64);
    void SetProxy(const ::NRadEngine::CPhTarget &);
    void Attach(unsigned __int64, const ::NRadEngine::SPhAttachment &);
    void SetLocalMode(const ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRef> &, const ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRange> &);
    void EndSetup();
    void PrepareFirst();
    void BeginAutoFracture(float);
    void ResetAutoFracture();
    float ConnectionBreakThreshold() const;
    void SetConnectionBreakThreshold(float);
    unsigned int FractureAsEffect() const;
    void SetFractureAsEffect(unsigned int);
    float ShapeMatchingStrength() const;
    void SetShapeMatchingStrength(float);
    unsigned int CompoundResourceIndex() const;
    void SetCompoundResourceIndex(unsigned int);
    unsigned int KillSelfWhenEmpty() const;
    void SetKillSelfWhenEmpty(unsigned int);
    unsigned int KillControllerWhenDying() const;
    void SetKillControllerWhenDying(unsigned int);
    unsigned int ResetKillsDetached() const;
    void SetResetKillsDetached(unsigned int);
    ::NRadEngine::CPhTarget Proxy() const;
    unsigned __int64 ProxyIndex() const;
    const ::NRadEngine::CTable<::NRadEngine::SPhAttachment> & Attachments() const;
    void Translate_(const ::NRadEngine::C3Vector &);
    unsigned __int64 MemoryUsage() const;
};
static_assert(sizeof(::NRadEngine::CPhCompound) == 864, "sizeof NRadEngine::CPhCompound");
}
static_assert(offsetof(::NRadEngine::CPhCompound, pcdefin) == 0x1d0, "offsetof NRadEngine::CPhCompound::pcdefin");
static_assert(offsetof(::NRadEngine::CPhCompound, pconstr) == 0x208, "offsetof NRadEngine::CPhCompound::pconstr");
static_assert(offsetof(::NRadEngine::CPhCompound, opts) == 0x2a0, "offsetof NRadEngine::CPhCompound::opts");
static_assert(sizeof(::NRadEngine::CPhCompound::opts) == 4, "sizeof NRadEngine::CPhCompound::opts");
namespace NRadEngine {
inline CPhCompound *CPhCompound::Compound() const { return compound.ResolveCompound(); }
inline CPhCompound *CPhCompound::Root() const {
    CPhCompound *parent = Compound();
    CPhCompound *root = const_cast<CPhCompound *>(this);
    while (parent) {
        root = parent;
        parent = parent->Compound();
    }
    return root;
}
inline unsigned int CPhCompound::IsRoot() const { return Root() == this; }
inline unsigned int CPhCompound::LocalMode() const { return opts.localmode; }
inline unsigned int CPhCompound::HasGlobalModeInTree() const {
    const CPhCompound *c = this;
    do {
        if (!c->LocalMode())
            return 1;
        c = c->Compound();
    } while (c);
    return 0;
}
}

namespace NRadEngine { inline CSymbol64 CPhCompound::Type_() { return type_; } }
namespace NRadEngine {
inline unsigned int CPhCompound::Asleep() const { return opts.sleeping; }
}

#include <math.h>
#include "engine/libs/numerics/cmath.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline SPhAttachment::SPhAttachment()
    : loadp(0.0f), sthresh(0.0f), smin(0.0f), slim(1.0f), strain_(0.0f), rtag_(0), group_(0xffff), i_(0xffff), geooff_(0.0f), devacc_(0.0f), devcnt_(0.0f) {
    opts.detacheffect = 0;
    opts.detachstatic = 0;
}
inline void SPhAttachment::SetDetached() { strain_ = -1.0f; }
inline unsigned int SPhPartRangeAddtl::Detached() const { return strain_ == -1.0f; }
inline void SPhPartRangeAddtl::SetDetached() { strain_ = -1.0f; }
inline SPhAttConn::SPhAttConn(unsigned short att0, unsigned short att1) : a0(att0), a1(att1), rtag_(0) { RAD_ASSERT(a0 < a1);}
inline unsigned int SPhAttConn::Broken() const { return rtag_ != 0; }

inline unsigned int CPhCompound::StaticMode() const { return !opts.dynamic; }
inline unsigned int CPhCompound::EffectCompound() const { return opts.effect; }
inline unsigned int CPhCompound::ResetKillsDetached() const { return opts.killdetached; }
inline float CPhCompound::DetachAllPercent() const { return detallp; }
inline const C3Vector &CPhCompound::LastAppliedImpulse() const { return limpulse_; }
inline C3Vector CPhCompound::COMImmediate() const { RAD_ASSERT(SettingUp() == false); return COMImmediate(Priority()); }
inline float CPhCompound::CurrentAttachPercent() const {
    const unsigned __int64 cur = ValidAttachments();
    const unsigned __int64 outof = attach.Used();
    RAD_ASSERT(cur <= outof);
    return outof > 0 ? (float)cur / (float)outof : 0.0f;
}
inline void CPhCompound::SetDynamicMode(unsigned int fromroot) {
    RAD_ASSERT(SettingUp() == false);
    if (EffectCompound())
        return;
    CPhCompound *root = fromroot ? Root() : this;
    RAD_ASSERT(root != 0);
    root->opts.dynamic = 1;
    root->opts.effect = 0;
    root->opts.hassphereeffects = 0;
    root->opts.hassofteffects = 0;
    for (unsigned __int64 i = 0; i < root->attach.Used(); ++i)
        root->SetMode(i, 1, 0);
}
inline void CPhCompound::SetStaticMode(unsigned int fromroot) {
    RAD_ASSERT(SettingUp() == false);
    if (EffectCompound())
        return;
    CPhCompound *root = fromroot ? Root() : this;
    RAD_ASSERT(root != 0);
    root->opts.dynamic = 0;
    root->opts.effect = 0;
    root->opts.hassphereeffects = 0;
    root->opts.hassofteffects = 0;
    for (unsigned __int64 i = 0; i < root->attach.Used(); ++i)
        root->SetMode(i, 0, 0);
}
inline void CPhCompound::SetEffectCompound(unsigned int fromroot) {
    RAD_ASSERT(SettingUp() == false);
    CPhCompound *root = fromroot ? Root() : this;
    RAD_ASSERT(root != 0);
    root->opts.dynamic = 1;
    root->opts.effect = 1;
    root->opts.hassphereeffects = 0;
    root->opts.hassofteffects = 0;
    for (unsigned __int64 i = 0; i < root->attach.Used(); ++i)
        root->SetMode(i, 1, 1);
}
inline void CPhCompound::Recover(const C3Vector &com, const C3Vector &lvel, const C3Vector &avel, const C34Matrix &g2z) {
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        Recover(i, com, lvel, avel, g2z);
}
}
namespace NRadEngine {
inline CKDop<3> CPhCompound::Hull() const {
    RAD_ASSERT(SettingUp() == false);
    CKDop<3> hull;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        Hull(i, hull);
    return hull;
}
}

namespace NRadEngine {
inline unsigned int CPhCompound::DynamicMode() const { return opts.dynamic; }
inline void CPhCompound::ResetSimulationStepData() {
    RAD_ASSERT(SettingUp() == false);
    opts.pointmatchdata = 0;
    opts.shapematchdata = 0;
}
}

namespace NRadEngine {
inline void CPhCompound::SetLastAppliedImpulse(const C3Vector &v) { limpulse_ = v; }
inline const CTable<SPhAttachment> &CPhCompound::Attachments() const { return attach; }
}

namespace NRadEngine {
inline unsigned int CPhCompound::MustEvaluate() const { return opts.mustevaluate; }
}

namespace NRadEngine {
inline void CPhCompound::SetMustEvaluate() { opts.mustevaluate = 1; }
inline void CPhCompound::ProcessStrain(float elapseds, unsigned int events) {
    RAD_ASSERT(Active() && IsRoot());
    RAD_ASSERT(LocalMode() == false || StaticMode());
    if (LocalMode() && DynamicMode())
        ProcessLocalStrain(elapseds);
    else
        ProcessGlobalStrain(elapseds, events);
}
}

namespace NRadEngine {
inline void CPhCompound::Translate_(const C3Vector &offset) { com_ += offset; }
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline void CPhCompound::SetKillControllerWhenDying(unsigned int on) { opts.killcontroller = on; }
inline void CPhCompound::SetCompoundResourceIndex(unsigned int v) { residx = v; }
inline void CPhCompound::SetDetachAllPercent(float v) { detallp = CMath::Saturate(v); }
inline unsigned __int64 CPhCompound::ProxyIndex() const { return proxidx; }
inline unsigned int CPhCompound::HasEffects() const {
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        if (HasEffects(i))
            return 1;
    return 0;
}
inline void SPhAttConn::Break(unsigned int tag) {
    RAD_ASSERT(tag != 0);
    rtag_ = tag;
}
inline C3Vector CPhCompound::SupportMap(const C3Vector &axis) const {
    RAD_ASSERT(!SettingUp());
    C3Vector support = COMImmediate();
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        SupportMap(i, axis, support);
    return support;
}
inline unsigned int CPhCompound::HasSphereEffects() const { return opts.hassphereeffects; }
inline unsigned int CPhCompound::SettingUp() const { return opts.settingup; }
inline CPresence *CPhCompound::Context() const { return context; }
inline void CPhCompound::SetContext(CPresence *c) { context = c; }
inline void CPhCompound::CountIterations() {
    iters = 0;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        CountIterations(i);
}
inline unsigned __int64 CPhCompound::Iterations() const { return iters; }
inline float CPhCompound::ConnectionBreakThreshold() const { return connbreak; }
inline void CPhCompound::SetConnectionBreakThreshold(float t) { connbreak = CMath::Saturate(t); }
inline unsigned int CPhCompound::FractureAsEffect() const { return opts.fraceffect; }
inline void CPhCompound::SetFractureAsEffect(unsigned int on) { opts.fraceffect = on; }
inline float CPhCompound::ShapeMatchingStrength() const { return shapek; }
inline void CPhCompound::SetShapeMatchingStrength(float k) { shapek = k; }
inline unsigned int CPhCompound::KillSelfWhenEmpty() const { return opts.killwhenempty; }
inline void CPhCompound::SetKillSelfWhenEmpty(unsigned int on) { opts.killwhenempty = on; }
inline unsigned int CPhCompound::KillControllerWhenDying() const { return opts.killcontroller; }
inline void CPhCompound::SetResetKillsDetached(unsigned int on) { opts.killdetached = on; }
inline void CPhCompound::ResetAutoFracture() { conns.Reset(); }
}

namespace NRadEngine {
inline float CPhCompound::Mass(float priority) const {
    RAD_ASSERT(!SettingUp());
    float mass = 0.0f;
    for (unsigned __int64 i = 0; i < attach.Used(); ++i)
        Mass(i, priority, mass);
    return mass;
}
}

inline void NRadEngine::CPhCompound::Destruct_() {
    Reset();
    ::NRadEngine::CPhItem::Destruct_();
}

namespace NRadEngine {
inline C3Vector CPhCompound::COMImmediate(float priority) const
{
    RAD_ASSERT(SettingUp() == false);
    C3Vector com(0.0f);
    float counter = 0.0f;
    for (unsigned __int64 i = 0; i < attach.Used(); i++)
        COMImmediate(i, priority, com, counter);
    return counter > 1.1920929e-07f ? com * (1.0f / counter) : com_;
}
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
inline CPhCompound::CPhCompound(CSymbol64 type)
    : CPhItem(type), name(kEmptySymbol), context(0), compoundi(0xffff), iters(0), shapek(1.0f), residx(0xffffffff), connbreak(1.0f),
      conns(CMemParmsT<unsigned __int64>(0, 0x80)), attach(CMemParmsT<unsigned __int64>(0, 1)), detallp(0.0f), pad1(0.0f),
      pcdefin(CMemParmsT<unsigned __int64>(0, 1)), pconstr(CMemParmsT<unsigned __int64>(0, 1)), paddtls(CMemParmsT<unsigned __int64>(0, 1)),
      proxidx((unsigned __int64)-1), priority_(0.0f), geocom_(0.0f), com_(0.0f), rtag_(0), limpulse_(0.0f) {
    opts.killwhenempty = 1;
    opts.hassphereeffects = 0;
    opts.hassofteffects = 0;
    opts.pointmatchdata = 0;
    opts.shapematchdata = 0;
    opts.mustevaluate = 0;
    opts.settingup = 0;
    opts.sleeping = 0;
    opts.fraceffect = 0;
    opts.effect = 0;
    opts.dynamic = 0;
    opts.localmode = 0;
    opts.killdetached = 0;
    opts.killcontroller = 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SPhPartRangeAddtl::SPhPartRangeAddtl() : priority_(0.0f), strain_(0.0f), devacc_(0.0f), devcnt_(0.0f), sthresh_(0.0f), smin_(0.0f), slim_(1.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CPhCompound::Name() const { return name; }
inline void NRadEngine::CPhCompound::SetName(::NRadEngine::CSymbol64 a0) { name = a0; }
inline void NRadEngine::CPhCompound::WakeUp() { BeAwake_(1); }
inline void NRadEngine::CPhCompound::WakeUp_() { BeAwake_(0); }
