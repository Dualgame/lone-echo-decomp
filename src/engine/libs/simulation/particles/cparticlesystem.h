#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/clinkedlist.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cimvector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/simulation/particles/cparticlesystemdata.h"
#include <stddef.h>
namespace NRadEngine { class CGParticleSystemInstance; }
namespace NRadEngine { class CParticleCycle; }
namespace NRadEngine { class CParticleSystemCyclePool; }
namespace NRadEngine { class CRandom; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CRange; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CImVector; }
namespace NRadEngine { class CParticleSystem; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CParticleSystemData; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CVxPcAttractablesParms; }
namespace NRadEngine { class CParticle; }
namespace NRadEngine { class CParticleState; }
namespace NRadEngine {
class CParticleSystem : public ::NRadEngine::CPresence {
public:
    struct SParticleOptimizer;
    struct SParticleOptimizer {
    public:
        unsigned int speedscale;
        unsigned int forcesx;
        unsigned int forcesy;
        unsigned int forcesz;
        unsigned int redd;
        unsigned int greend;
        unsigned int blued;
        unsigned int alphad;
        unsigned int imass;
        unsigned int scale;
        unsigned int uvminx;
        unsigned int uvminy;
        unsigned int uvmaxx;
        unsigned int uvmaxy;
        unsigned int uvscale;
        unsigned int uvangle;
        unsigned int unused;
    };
    enum EOpts : int { eAutoDeleteData = 0x1, eStopped = 0x2, eNoEmission = 0x4, eOverrideColor = 0x8, eOverrideCOffset = 0x10, eBursted = 0x20, eSingleBeatRequest = 0x40, eDisableFadingRange = 0x80, eDisableFog = 0x100, eAttractable = 0x200, eAmbientScale = 0x400, eInitialized = 0x800, eRotateRM = 0x1000, eDirectRM = 0x2000, eUseSubsetIntegration = 0x4000, eDisableAnimations = 0x8000, eDisableInterpolat = 0x10000, eSceneInstance = 0x20000 };
    ::NRadEngine::CTransfQS trs;
    ::NRadEngine::C34Matrix strs;
    ::NRadEngine::C3Vector campos;
    float fadefact;
    float sqdistnc;
    ::NRadEngine::SPad<4> padding1;
    ::NRadEngine::CGParticleSystemInstance * psinstance;
    ::NRadEngine::CParticleCycle * pscycl;
    ::NRadEngine::CParticleSystemCyclePool * pspool;
    unsigned int expansion;
    unsigned int lelapsed;
    float lscale;
    float lratio;
    float agelifei;
    float sillifei;
    float introleft;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CImVector ambscale;
    ::NRadEngine::CImVector ovrcolor;
    float ovrscale;
    float ovrcoffset;
    float malpha;
    int amask;
    float ascale;
    ::NRadEngine::CFlagsT<unsigned int,1> opts;
    ::NRadEngine::CParticleSystem::SParticleOptimizer popti;
    ::NRadEngine::C3Vector eorient;
    ::NRadEngine::C3Vector eangvel;
    ::NRadEngine::C3Vector agv;
    ::NRadEngine::C3Vector ovel;
    unsigned int usebounds;
    unsigned int canspawn;
    unsigned int tlcvalid;
    ::NRadEngine::C34Matrix tolocal;
    float olelapsed;
    float lelapsedsq;
    float llscale;
    ::NRadEngine::SParticleSignalTransform pst[5];
protected:
    const ::NRadEngine::CQuantizer & Quantizer(unsigned __int64) const;
public:
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CRandom * random_;
protected:
    float Q_(::NRadEngine::CParticleSystemData::EParm, float) const;
    float Qv(::NRadEngine::CParticleSystemData::EParm) const;
    float Qm(::NRadEngine::CParticleSystemData::EParm, float, float) const;
    const ::NRadEngine::CRandom & RandomObj() const;
    ::NRadEngine::CRandom & RandomObj();
    float Random() const;
    void FullReset();
    void UpdateFuncOfArray();
    void UpdateSignalTransforms(unsigned int);
    unsigned int SpawnFilter() const;
    unsigned int AgeSpawnFilter(float, float) const;
    unsigned int AddParticle();
    void RemoveParticle(unsigned __int64);
    void AddToBounds(const ::NRadEngine::C3Vector &);
    void Integrate(unsigned __int64, const ::NRadEngine::C3Vector &);
    void IntegrateSubset(unsigned __int64, const ::NRadEngine::C3Vector &);
    void Collide(unsigned __int64);
    void InitOptimizer();
    unsigned int CanUseSubsetIntegration();
    void ComputeInitialDirection(::NRadEngine::C3Vector &, float);
    void SubEmitParticles(unsigned __int64, const ::NRadEngine::CRange &, const ::NRadEngine::CRange &);
    void SubEmitParticles();
    void EmitParticles();
    void EvolveParticles();
    ::NRadEngine::CGParticleSystemInstance * CreateSpawnSystemData(::NRadEngine::CSymbol64);
    void Evolve(unsigned __int64, unsigned int);
    void SpawnSystem(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::CImVector &, float);
    void UpdateInertialFrame();
public:
    virtual unsigned int OnSimulation(float);
    void OnProcessBasicsCopy(::NRadEngine::CParticleSystem *);
    unsigned int OnProcessBasics();
    virtual unsigned int OnProcess();
    unsigned int ShouldRender() const;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const {
        return (cat == RAD_SYM("CPresence") && id == RAD_SYM("CParticleSystem")) || cat == RAD_SYM("CPresence") && id == RAD_SYM("CPresence");
    }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CParticleSystem(const ::NRadEngine::CPresenceInit &);
    virtual ~CParticleSystem();
    unsigned __int64 ElapsedMs() const;
    float Elapsed() const;
    float CurrentTimeScale() const;
    float CurrentTimeRatio() const;
    unsigned int HasData() const;
    unsigned int HasCycleData() const;
    ::NRadEngine::CParticleSystemCyclePool * AssociatedPool() const;
    ::NRadEngine::CGParticleSystemInstance * AssociatedResource() const;
    ::NRadEngine::CParticleCycle * AssociatedCycle() const;
    const ::NRadEngine::CParticleSystemData & Data() const;
    unsigned int AutoDeleteData() const;
    unsigned __int64 ExpansionFactor() const;
    unsigned int IsInitialized() const;
    unsigned int IsStopped() const;
    unsigned int NoEmission() const;
    unsigned int DisableFadingRange() const;
    unsigned int DisableFog() const;
    unsigned int DisableAnimations() const;
    unsigned int DisableEmissionInterpolation() const;
    unsigned int SceneInstance() const;
    float Emitted() const;
    unsigned int InIntro() const;
    unsigned int InCycle() const;
    unsigned int InSilence() const;
    unsigned int Bursted() const;
    unsigned int SingleBeatRequested() const;
    unsigned int HasActivity() const;
    unsigned int EndOfCycle() const;
    float IntroTimeLeft() const;
    float CycleAge() const;
    float CycleAgeS() const;
    float TotalCycleS() const;
    float TotalCycleS_() const;
    float SilenceAge() const;
    float SilenceAgeS() const;
    float TotalSilenceS() const;
    float TotalSilenceS_() const;
    unsigned int UseOverrideColor() const;
    const ::NRadEngine::CImVector & OverrideColor() const;
    unsigned int UseAmbientScale() const;
    const ::NRadEngine::CImVector & AmbientScale() const;
    unsigned int UseOverrideCollisionPlaneOffset() const;
    float OverrideCollisionPlaneOffset() const;
    unsigned int Attractable() const;
    int AttractableMask() const;
    float AttractableStrengthScale() const;
    float OverrideScale() const;
    float MaterialAlpha() const;
    unsigned int HasActiveSpawns() const;
    const ::NRadEngine::CLinkedList<::NRadEngine::CParticleSystem> & Spawns() const;
    unsigned int CanSpawn() const;
    unsigned __int64 LiveParticles() const;
    const ::NRadEngine::CTransfQS & ToLocal() const;
    ::NRadEngine::CTransfQS & ToLocal();
    const ::NRadEngine::C34Matrix & ToScene() const;
    ::NRadEngine::C34Matrix & ToScene();
    void SetCameraPos(const ::NRadEngine::C3Vector &);
    void SetResource(::NRadEngine::CGParticleSystemInstance *);
    void EvaluateSubsetIntegration();
    void SetAutoDeleteData(unsigned int);
    void SetIsStopped(unsigned int);
    void SetNoEmission(unsigned int);
    void SetDisableFadingRange(unsigned int);
    void SetDisableFog(unsigned int);
    void SetDisableAnimations(unsigned int);
    void SetDisableEmissionInterpolation(unsigned int);
    void SetSceneInstance(unsigned int);
    void SetHasBursted(unsigned int);
    void SetSingleBeatRequested(unsigned int);
    void ResetActivityMonitor();
    void SetExpansionFactor(unsigned __int64);
    void ResetCycleData();
    void TouchCycleData();
    unsigned int ValidateCycleData();
    void StartCycle(unsigned int, unsigned int);
    void RemoveAllParticles(unsigned int);
    void RemoveAllSpawns();
    void SetUseOverrideColor(unsigned int);
    void SetOverrideColor(const ::NRadEngine::CImVector &);
    void SetUseAmbientScale(unsigned int);
    void SetAmbientScale(::NRadEngine::CImVector);
    void SetUseOverrideCollisionPlaneOffset(unsigned int);
    void SetOverrideCollisionPlaneOffset(float);
    void SetAttractable(unsigned int);
    void SetAttractableMask(int);
    void SetAttractableStrengthScale(float);
    void SetOverrideScale(float);
    void SetMaterialAlpha(float);
    void EvaluateAttractable(unsigned int);
    void EvaluateAttractor(::NRadEngine::CVxPcAttractablesParms &);
    void Reset();
    void ApplyInitialFlipbook(::NRadEngine::CParticle &, ::NRadEngine::CParticleState &);
};
}
static_assert(sizeof(::NRadEngine::CParticleSystem) == 704, "sizeof NRadEngine::CParticleSystem");
static_assert(offsetof(::NRadEngine::CParticleSystem, trs) == 56, "offsetof NRadEngine::CParticleSystem::trs");
static_assert(offsetof(::NRadEngine::CParticleSystem, strs) == 104, "offsetof NRadEngine::CParticleSystem::strs");
static_assert(offsetof(::NRadEngine::CParticleSystem, campos) == 152, "offsetof NRadEngine::CParticleSystem::campos");
static_assert(offsetof(::NRadEngine::CParticleSystem, fadefact) == 164, "offsetof NRadEngine::CParticleSystem::fadefact");
static_assert(offsetof(::NRadEngine::CParticleSystem, sqdistnc) == 168, "offsetof NRadEngine::CParticleSystem::sqdistnc");
static_assert(offsetof(::NRadEngine::CParticleSystem, padding1) == 172, "offsetof NRadEngine::CParticleSystem::padding1");
static_assert(offsetof(::NRadEngine::CParticleSystem, psinstance) == 176, "offsetof NRadEngine::CParticleSystem::psinstance");
static_assert(offsetof(::NRadEngine::CParticleSystem, pscycl) == 184, "offsetof NRadEngine::CParticleSystem::pscycl");
static_assert(offsetof(::NRadEngine::CParticleSystem, pspool) == 192, "offsetof NRadEngine::CParticleSystem::pspool");
static_assert(offsetof(::NRadEngine::CParticleSystem, expansion) == 200, "offsetof NRadEngine::CParticleSystem::expansion");
static_assert(offsetof(::NRadEngine::CParticleSystem, lelapsed) == 204, "offsetof NRadEngine::CParticleSystem::lelapsed");
static_assert(offsetof(::NRadEngine::CParticleSystem, lscale) == 208, "offsetof NRadEngine::CParticleSystem::lscale");
static_assert(offsetof(::NRadEngine::CParticleSystem, lratio) == 212, "offsetof NRadEngine::CParticleSystem::lratio");
static_assert(offsetof(::NRadEngine::CParticleSystem, agelifei) == 216, "offsetof NRadEngine::CParticleSystem::agelifei");
static_assert(offsetof(::NRadEngine::CParticleSystem, sillifei) == 220, "offsetof NRadEngine::CParticleSystem::sillifei");
static_assert(offsetof(::NRadEngine::CParticleSystem, introleft) == 224, "offsetof NRadEngine::CParticleSystem::introleft");
static_assert(offsetof(::NRadEngine::CParticleSystem, padding) == 228, "offsetof NRadEngine::CParticleSystem::padding");
static_assert(offsetof(::NRadEngine::CParticleSystem, ambscale) == 232, "offsetof NRadEngine::CParticleSystem::ambscale");
static_assert(offsetof(::NRadEngine::CParticleSystem, ovrcolor) == 236, "offsetof NRadEngine::CParticleSystem::ovrcolor");
static_assert(offsetof(::NRadEngine::CParticleSystem, ovrscale) == 240, "offsetof NRadEngine::CParticleSystem::ovrscale");
static_assert(offsetof(::NRadEngine::CParticleSystem, ovrcoffset) == 244, "offsetof NRadEngine::CParticleSystem::ovrcoffset");
static_assert(offsetof(::NRadEngine::CParticleSystem, malpha) == 248, "offsetof NRadEngine::CParticleSystem::malpha");
static_assert(offsetof(::NRadEngine::CParticleSystem, amask) == 252, "offsetof NRadEngine::CParticleSystem::amask");
static_assert(offsetof(::NRadEngine::CParticleSystem, ascale) == 256, "offsetof NRadEngine::CParticleSystem::ascale");
static_assert(offsetof(::NRadEngine::CParticleSystem, opts) == 260, "offsetof NRadEngine::CParticleSystem::opts");
static_assert(offsetof(::NRadEngine::CParticleSystem, popti) == 264, "offsetof NRadEngine::CParticleSystem::popti");
static_assert(offsetof(::NRadEngine::CParticleSystem, eorient) == 332, "offsetof NRadEngine::CParticleSystem::eorient");
static_assert(offsetof(::NRadEngine::CParticleSystem, eangvel) == 344, "offsetof NRadEngine::CParticleSystem::eangvel");
static_assert(offsetof(::NRadEngine::CParticleSystem, agv) == 356, "offsetof NRadEngine::CParticleSystem::agv");
static_assert(offsetof(::NRadEngine::CParticleSystem, ovel) == 368, "offsetof NRadEngine::CParticleSystem::ovel");
static_assert(offsetof(::NRadEngine::CParticleSystem, usebounds) == 380, "offsetof NRadEngine::CParticleSystem::usebounds");
static_assert(offsetof(::NRadEngine::CParticleSystem, canspawn) == 384, "offsetof NRadEngine::CParticleSystem::canspawn");
static_assert(offsetof(::NRadEngine::CParticleSystem, tlcvalid) == 388, "offsetof NRadEngine::CParticleSystem::tlcvalid");
static_assert(offsetof(::NRadEngine::CParticleSystem, tolocal) == 392, "offsetof NRadEngine::CParticleSystem::tolocal");
static_assert(offsetof(::NRadEngine::CParticleSystem, olelapsed) == 440, "offsetof NRadEngine::CParticleSystem::olelapsed");
static_assert(offsetof(::NRadEngine::CParticleSystem, lelapsedsq) == 444, "offsetof NRadEngine::CParticleSystem::lelapsedsq");
static_assert(offsetof(::NRadEngine::CParticleSystem, llscale) == 448, "offsetof NRadEngine::CParticleSystem::llscale");
static_assert(offsetof(::NRadEngine::CParticleSystem, pst) == 452, "offsetof NRadEngine::CParticleSystem::pst");
static_assert(offsetof(::NRadEngine::CParticleSystem, pad_) == 692, "offsetof NRadEngine::CParticleSystem::pad_");
static_assert(offsetof(::NRadEngine::CParticleSystem, random_) == 696, "offsetof NRadEngine::CParticleSystem::random_");
static_assert(sizeof(::NRadEngine::CParticleSystem::SParticleOptimizer) == 68, "sizeof NRadEngine::CParticleSystem::SParticleOptimizer");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, speedscale) == 0, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::speedscale");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, forcesx) == 4, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::forcesx");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, forcesy) == 8, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::forcesy");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, forcesz) == 12, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::forcesz");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, redd) == 16, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::redd");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, greend) == 20, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::greend");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, blued) == 24, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::blued");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, alphad) == 28, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::alphad");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, imass) == 32, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::imass");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, scale) == 36, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::scale");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvminx) == 40, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvminx");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvminy) == 44, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvminy");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvmaxx) == 48, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvmaxx");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvmaxy) == 52, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvmaxy");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvscale) == 56, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvscale");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, uvangle) == 60, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::uvangle");
static_assert(offsetof(::NRadEngine::CParticleSystem::SParticleOptimizer, unused) == 64, "offsetof NRadEngine::CParticleSystem::SParticleOptimizer::unused");
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/simulation/particles/cparticlesystemcyclepool.h"
namespace NRadEngine {
inline float CParticleSystem::Q_(CParticleSystemData::EParm p, float base) const { return Qm(p, base, Qv(p)); }
inline CRandom &CParticleSystem::RandomObj() { RAD_ASSERT(random_ != 0); return *random_; }
inline unsigned int CParticleSystem::HasCycleData() const { return pscycl ? 1 : 0; }
inline unsigned int CParticleSystem::InIntro() const { return introleft > 0.0f ? 1 : 0; }
inline unsigned int CParticleSystem::HasActivity() const { return pscycl && pscycl->noactivity <= 16 ? 1 : 0; }
inline unsigned int CParticleSystem::HasActiveSpawns() const { return pscycl && pscycl->spawns.Head(); }
inline float CParticleSystem::CycleAge() const { return pscycl ? pscycl->age : 0.0f; }
inline float CParticleSystem::SilenceAge() const { return pscycl ? pscycl->sil : 0.0f; }
inline unsigned int CParticleSystem::IsStopped() const { return opts.True(eStopped); }
inline unsigned int CParticleSystem::NoEmission() const { return opts.True(eNoEmission); }
inline unsigned int CParticleSystem::Bursted() const { return opts.True(eBursted); }
inline unsigned int CParticleSystem::SingleBeatRequested() const { return opts.True(eSingleBeatRequest); }
inline unsigned int CParticleSystem::DisableEmissionInterpolation() const { return opts.True(eDisableInterpolat); }
inline unsigned int CParticleSystem::UseAmbientScale() const { return opts.True(eAmbientScale); }
inline unsigned int CParticleSystem::UseOverrideCollisionPlaneOffset() const { return opts.True(eOverrideCOffset); }
inline unsigned int CParticleSystem::Attractable() const { return opts.True(eAttractable); }
inline float CParticleSystem::OverrideCollisionPlaneOffset() const { return ovrcoffset; }
inline const CImVector &CParticleSystem::AmbientScale() const { return ambscale; }
inline CTransfQS &CParticleSystem::ToLocal() { return trs; }
inline void CParticleSystem::SetOverrideColor(const CImVector &color) { ovrcolor = color; }
inline void CParticleSystem::SetOverrideScale(float scale) { ovrscale = scale; }
inline void CParticleSystem::SetIsStopped(unsigned int on) { opts.SetTo(eStopped, on); }
inline void CParticleSystem::SetHasBursted(unsigned int on) { opts.SetTo(eBursted, on); }
inline void CParticleSystem::SetSingleBeatRequested(unsigned int on) { opts.SetTo(eSingleBeatRequest, on); }
inline void CParticleSystem::SetDisableFadingRange(unsigned int on) { opts.SetTo(eDisableFadingRange, on); }
inline void CParticleSystem::SetDisableEmissionInterpolation(unsigned int on) { opts.SetTo(eDisableInterpolat, on); }
inline void CParticleSystem::SetUseOverrideColor(unsigned int on) { opts.SetTo(eOverrideColor, on); }
inline void CParticleSystem::SetUseAmbientScale(unsigned int on) { opts.SetTo(eAmbientScale, on); }
}

inline void NRadEngine::CParticleSystem::SetSceneInstance(unsigned int on) { opts.SetTo(0x20000, on); }

inline ::NRadEngine::CParticleCycle * NRadEngine::CParticleSystem::AssociatedCycle() const { return pscycl; }

inline void NRadEngine::CParticleSystem::SetNoEmission(unsigned int on) { opts.SetTo(eNoEmission, on); }
inline void NRadEngine::CParticleSystem::SetCameraPos(const ::NRadEngine::C3Vector &pos) { campos = pos; }
inline ::NRadEngine::C34Matrix & NRadEngine::CParticleSystem::ToScene() { return strs; }

namespace NRadEngine {
inline void CParticleSystem::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystem::Category_() { return ::NRadEngine::CPresence::Category_(); }
inline ::NRadEngine::CGParticleSystemInstance * NRadEngine::CParticleSystem::CreateSpawnSystemData(::NRadEngine::CSymbol64) { return nullptr; }
inline unsigned int NRadEngine::CParticleSystem::DisableFadingRange() const { return 1; }
inline void NRadEngine::CParticleSystem::EvaluateAttractor(::NRadEngine::CVxPcAttractablesParms &) {}
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystem::Identity_() { return RAD_SYM("CParticleSystem"); }
inline void NRadEngine::CParticleSystem::Reset() { FullReset(); }
inline unsigned int NRadEngine::CParticleSystem::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CParticleSystem::Category_() && a1 == ::NRadEngine::CParticleSystem::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }
inline void NRadEngine::CParticleSystem::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }
