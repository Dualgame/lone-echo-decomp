#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/clinearramp.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAttachmentEvaluator; }
namespace NRadEngine { class CAutoLayerEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { enum EAnimBlendMode : int; }
namespace NRadEngine { class CLayerInst; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { struct SLayer; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CLayerInst {
public:
    ::NRadEngine::CFlagsT<unsigned __int64,1> flags;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 lastrootname;
    ::NRadEngine::CEvaluator * child;
    ::NRadEngine::CEvaluator * attachchild;
    ::NRadEngine::EEvalType childtype;
    ::NRadEngine::EEvalType attachchildtype;
    unsigned int hasdeltajoint;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CAnimSampleMask samplemask;
    ::NRadEngine::CAnimSampleMask refsamplemask;
    ::NRadEngine::EAnimBlendMode mode;
    float lastblend;
    float lastnonzerodt;
    float blendouttimeinsec;
    float blendoutputmax;
    float blendcurvep;
    float blendcurves;
    ::NRadEngine::CLinearRamp<float> blendramp;
    ::NRadEngine::CBlender * blender;
    unsigned __int64 lastattachchangetag;
    CLayerInst();
    ::NRadEngine::CSymbol64 Name() const;
    ::NRadEngine::CEvaluator * Child() const;
    ::NRadEngine::CEvaluator * AttachChild() const;
    ::NRadEngine::CAttachmentEvaluator * AttachChildAsAttachEval() const;
    ::NRadEngine::CAutoLayerEvaluator * AttachChildAsAutoLayerEval() const;
    ::NRadEngine::EEvalType ChildType() const;
    ::NRadEngine::EEvalType AttachChildType() const;
    ::NRadEngine::EAnimBlendMode Mode() const;
    float Blend() const;
    float OutputBlend() const;
    float BlendCurveP() const;
    float BlendCurveS() const;
    unsigned int IsBlendingIn() const;
    unsigned int IsBlenderActive() const;
    unsigned int IsDisabled() const;
    unsigned int IsPaused() const;
    unsigned int IsAttachDirty() const;
    void SnapBlend(float);
    void SetBlender(::NRadEngine::CBlender *, unsigned int);
    void SetBlenderActive(unsigned int);
    void SetIsBlendingIn(unsigned int, float);
    void SetIsDisabled(unsigned int);
    void SetIsPaused(unsigned int);
    void SetBlendOutputMax(float);
    void SetBlendCurve(float, float);
    void RefreshBlend();
};
}
static_assert(sizeof(::NRadEngine::CLayerInst) == 464, "sizeof NRadEngine::CLayerInst");
static_assert(offsetof(::NRadEngine::CLayerInst, flags) == 0, "offsetof NRadEngine::CLayerInst::flags");
static_assert(offsetof(::NRadEngine::CLayerInst, name) == 8, "offsetof NRadEngine::CLayerInst::name");
static_assert(offsetof(::NRadEngine::CLayerInst, lastrootname) == 16, "offsetof NRadEngine::CLayerInst::lastrootname");
static_assert(offsetof(::NRadEngine::CLayerInst, child) == 24, "offsetof NRadEngine::CLayerInst::child");
static_assert(offsetof(::NRadEngine::CLayerInst, attachchild) == 32, "offsetof NRadEngine::CLayerInst::attachchild");
static_assert(offsetof(::NRadEngine::CLayerInst, childtype) == 40, "offsetof NRadEngine::CLayerInst::childtype");
static_assert(offsetof(::NRadEngine::CLayerInst, attachchildtype) == 44, "offsetof NRadEngine::CLayerInst::attachchildtype");
static_assert(offsetof(::NRadEngine::CLayerInst, hasdeltajoint) == 48, "offsetof NRadEngine::CLayerInst::hasdeltajoint");
static_assert(offsetof(::NRadEngine::CLayerInst, padding) == 52, "offsetof NRadEngine::CLayerInst::padding");
static_assert(offsetof(::NRadEngine::CLayerInst, samplemask) == 56, "offsetof NRadEngine::CLayerInst::samplemask");
static_assert(offsetof(::NRadEngine::CLayerInst, refsamplemask) == 232, "offsetof NRadEngine::CLayerInst::refsamplemask");
static_assert(offsetof(::NRadEngine::CLayerInst, mode) == 408, "offsetof NRadEngine::CLayerInst::mode");
static_assert(offsetof(::NRadEngine::CLayerInst, lastblend) == 412, "offsetof NRadEngine::CLayerInst::lastblend");
static_assert(offsetof(::NRadEngine::CLayerInst, lastnonzerodt) == 416, "offsetof NRadEngine::CLayerInst::lastnonzerodt");
static_assert(offsetof(::NRadEngine::CLayerInst, blendouttimeinsec) == 420, "offsetof NRadEngine::CLayerInst::blendouttimeinsec");
static_assert(offsetof(::NRadEngine::CLayerInst, blendoutputmax) == 424, "offsetof NRadEngine::CLayerInst::blendoutputmax");
static_assert(offsetof(::NRadEngine::CLayerInst, blendcurvep) == 428, "offsetof NRadEngine::CLayerInst::blendcurvep");
static_assert(offsetof(::NRadEngine::CLayerInst, blendcurves) == 432, "offsetof NRadEngine::CLayerInst::blendcurves");
static_assert(offsetof(::NRadEngine::CLayerInst, blendramp) == 436, "offsetof NRadEngine::CLayerInst::blendramp");
static_assert(offsetof(::NRadEngine::CLayerInst, blender) == 448, "offsetof NRadEngine::CLayerInst::blender");
static_assert(offsetof(::NRadEngine::CLayerInst, lastattachchangetag) == 456, "offsetof NRadEngine::CLayerInst::lastattachchangetag");
namespace NRadEngine {
class CLayerEvaluator : public ::NRadEngine::CEvaluator {
public:
    struct SLayerCallback {
    public:
        void (* callback)(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
        void *context;
        unsigned __int64 layer;
        static __int64 Compare(const ::NRadEngine::CLayerEvaluator::SLayerCallback &, const ::NRadEngine::CLayerEvaluator::SLayerCallback &);
    };
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSimpleTable<::NRadEngine::CLayerInst> layers;
    ::NRadEngine::CTable<::NRadEngine::CLayerEvaluator::SLayerCallback> callbacks;
    unsigned int numlayers;
    unsigned int primlayeridx;
protected:
    unsigned int EvaluateLayerBlend(unsigned __int64, unsigned int, float);
    virtual unsigned int KillChildTree(unsigned __int64, ::NRadEngine::CAnimTree *);
    virtual unsigned __int64 GetNextLayerIndexFromIter(unsigned __int64 &);
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual EEvalType EvaluatorType() const { return (EEvalType)18; }
    CLayerEvaluator(const ::NRadEngine::CEvaluatorInit &, unsigned int);
    virtual ~CLayerEvaluator();
    void Initialize(::NRadEngine::CSymbol64, unsigned int);
    void AddLayer(const ::NRadEngine::SLayer &, ::NRadEngine::CEvaluator *, ::NRadEngine::CBlender *, const ::NRadEngine::CSkeletonData &, char *, char *);
    virtual void AddLayerCallback(void (*)(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64), unsigned int, void *);
    virtual void RemoveLayerCallback(void (*)(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64), unsigned int, void *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void ClearLayer(unsigned __int64, float, float, float);
    virtual void ClearLayer(::NRadEngine::CSymbol64, float, float, float);
    virtual void SetLayerPaused(unsigned __int64, unsigned int);
    virtual void SetLayerPaused(::NRadEngine::CSymbol64, unsigned int);
    unsigned __int64 LayerIdx(::NRadEngine::CSymbol64) const;
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned int, unsigned int);
    virtual CSymbol64 Name() const { return name; }
    unsigned __int64 NumLayers() const;
    const ::NRadEngine::CLayerInst & Layer(unsigned __int64) const;
    ::NRadEngine::CLayerInst & Layer(unsigned __int64);
    virtual unsigned int HasRoot() const;
    virtual unsigned int Looping() const;
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual float GetLayerProgress(::NRadEngine::CSymbol64) const;
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CLayerEvaluator) == 184, "sizeof NRadEngine::CLayerEvaluator");
static_assert(offsetof(::NRadEngine::CLayerEvaluator, name) == 80, "offsetof NRadEngine::CLayerEvaluator::name");
static_assert(offsetof(::NRadEngine::CLayerEvaluator, layers) == 88, "offsetof NRadEngine::CLayerEvaluator::layers");
static_assert(offsetof(::NRadEngine::CLayerEvaluator, callbacks) == 120, "offsetof NRadEngine::CLayerEvaluator::callbacks");
static_assert(offsetof(::NRadEngine::CLayerEvaluator, numlayers) == 176, "offsetof NRadEngine::CLayerEvaluator::numlayers");
static_assert(offsetof(::NRadEngine::CLayerEvaluator, primlayeridx) == 180, "offsetof NRadEngine::CLayerEvaluator::primlayeridx");
static_assert(sizeof(::NRadEngine::CLayerEvaluator::SLayerCallback) == 24, "sizeof NRadEngine::CLayerEvaluator::SLayerCallback");
static_assert(offsetof(::NRadEngine::CLayerEvaluator::SLayerCallback, callback) == 0, "offsetof NRadEngine::CLayerEvaluator::SLayerCallback::callback");
static_assert(offsetof(::NRadEngine::CLayerEvaluator::SLayerCallback, context) == 8, "offsetof NRadEngine::CLayerEvaluator::SLayerCallback::context");
static_assert(offsetof(::NRadEngine::CLayerEvaluator::SLayerCallback, layer) == 16, "offsetof NRadEngine::CLayerEvaluator::SLayerCallback::layer");

namespace NRadEngine {
inline CSymbol64 CLayerInst::Name() const { return name; }
inline CEvaluator *CLayerInst::AttachChild() const { return attachchild; }
inline EEvalType CLayerInst::AttachChildType() const { return attachchildtype; }
inline unsigned __int64 CLayerEvaluator::NumLayers() const { return numlayers; }
inline const CLayerInst &CLayerEvaluator::Layer(unsigned __int64 idx) const { return layers[idx]; }
inline CLayerInst &CLayerEvaluator::Layer(unsigned __int64 idx) { RAD_ASSERT(idx < numlayers); return layers[idx]; }
}

namespace NRadEngine {
inline void CLayerInst::SetBlenderActive(unsigned int active) { flags.SetTo(0x2, active); }
inline void CLayerInst::SetBlender(CBlender *blend, unsigned int initactive) {
    RAD_ASSERT(initactive == false || blend != 0);
    blender = blend;
    SetBlenderActive(initactive);
}
}

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/clinearramp.h"
namespace NRadEngine {
inline float CLayerInst::Blend() const { return blendramp.Current(); }
inline float CLayerInst::OutputBlend() const {
    const float blend = CMath::ExpBlend<float>(Blend(), blendcurvep, blendcurves);
    return CMath::Clamp<float>(blend, 0.0f, blendoutputmax);
}
inline void CLayerInst::SnapBlend(float blend) {
    blendramp.Reset(CMath::Clamp<float>(blend, -1.0f, 1.0f));
    lastblend = blend;
    lastnonzerodt = 0.0f;
}
}

namespace NRadEngine {
inline void CLayerInst::SetIsBlendingIn(unsigned int blendin, float blendtimeinsec) {
    flags.SetTo(1, blendin);
    blendramp.SetInverseSpeed(blendtimeinsec);
    blendramp.SetGoal(blendin ? 1.0f : 0.0f);
}
inline void CLayerInst::SetBlendCurve(float p, float s) {
    blendcurvep = p;
    blendcurves = s;
}
}

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/cevaluatorlookups.h"
namespace NRadEngine {
inline CLayerInst::CLayerInst()
    : flags(0), name(kEmptySymbol), lastrootname(kEmptySymbol), child(nullptr), attachchild(nullptr), childtype(eNumEvalTypes), attachchildtype(eNumEvalTypes), padding(0), samplemask(),
      refsamplemask(), mode(eAnimBlendLinear), lastblend(0.0f), lastnonzerodt(0.0f), blendouttimeinsec(0.0f), blendoutputmax(1.0f), blendcurvep(0.0f), blendcurves(0.0f), blendramp(0.0f, 0.0f, 0.0f),
      blender(nullptr), lastattachchangetag(0) {}
}

namespace NRadEngine {
}

inline ::NRadEngine::CEvaluator * NRadEngine::CLayerInst::Child() const { return child; }
inline unsigned int NRadEngine::CLayerInst::IsBlenderActive() const { return flags.True(2); }
inline unsigned int NRadEngine::CLayerInst::IsBlendingIn() const { return flags.True(1); }
inline unsigned int NRadEngine::CLayerInst::IsDisabled() const { return flags.True(4); }
inline unsigned int NRadEngine::CLayerInst::IsPaused() const { return flags.True(8); }
inline ::NRadEngine::EAnimBlendMode NRadEngine::CLayerInst::Mode() const { return mode; }
inline void NRadEngine::CLayerInst::SetBlendOutputMax(float a0) { blendoutputmax = a0; }
inline void NRadEngine::CLayerInst::SetIsDisabled(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::CLayerInst::SetIsPaused(unsigned int a0) { flags.SetTo(8, a0); }

namespace NRadEngine {
inline unsigned int CLayerEvaluator::HasRoot() const { return 1; }
}
