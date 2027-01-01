#pragma once

#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/animation/cspringblend.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { struct SCurveKeyInst; }
namespace NRadEngine { class CBlender; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CQuantizerInstance; }
namespace NRadEngine {
struct SCurveKeyInst {
public:
    float curvev;
    float deltafromprevinv;
    ::NRadEngine::CEvaluator * child;
    SCurveKeyInst();
    SCurveKeyInst(float, ::NRadEngine::CEvaluator *);
    static __int64 Compare(const ::NRadEngine::SCurveKeyInst &, const float &);
};
}
static_assert(sizeof(::NRadEngine::SCurveKeyInst) == 16, "sizeof NRadEngine::SCurveKeyInst");
static_assert(offsetof(::NRadEngine::SCurveKeyInst, curvev) == 0, "offsetof NRadEngine::SCurveKeyInst::curvev");
static_assert(offsetof(::NRadEngine::SCurveKeyInst, deltafromprevinv) == 4, "offsetof NRadEngine::SCurveKeyInst::deltafromprevinv");
static_assert(offsetof(::NRadEngine::SCurveKeyInst, child) == 8, "offsetof NRadEngine::SCurveKeyInst::child");
namespace NRadEngine {
class CCurveEvaluator : public ::NRadEngine::CEvaluator {
public:
    struct SKeyBlendData {
    public:
        unsigned __int64 lhskeyidx;
        unsigned __int64 rhskeyidx;
        ::NRadEngine::CSpring<float> blendspring;
        float blendouttimer;
        float blendoutv;
        SKeyBlendData();
        unsigned int KeyEvalMask() const;
    };
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CQuantizerInstance curve;
    ::NRadEngine::CBlender * blend;
    ::NRadEngine::CTable<::NRadEngine::SCurveKeyInst> keys;
    unsigned __int64 lasttotaltime;
    unsigned __int64 numkeys;
    unsigned __int64 keyidx;
    float curvev;
    unsigned int atkey;
    float blendv;
    float smoothtime;
    float blendamount;
    unsigned int lerpdeltatransmag;
    ::NRadEngine::CTable<::NRadEngine::CCurveEvaluator::SKeyBlendData> keyblendqueue;
protected:
    __int64 GetKeyBlendUDuration(::NRadEngine::CCurveEvaluator::SKeyBlendData &, unsigned int &);
    float GetKeyBlendPhaseLength(::NRadEngine::CCurveEvaluator::SKeyBlendData &, unsigned __int64);
    unsigned int EvaluateBlend();
public:
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const;
    CCurveEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CCurveEvaluator();
    void Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CBlender *, float, unsigned int);
    void AddKey(float, ::NRadEngine::CEvaluator *);
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &);
    virtual void UpdateDeltaTransform(unsigned int);
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &);
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary();
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers();
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64);
    virtual void SetCurrentUTime(__int64);
    virtual void SetLooping(unsigned int);
    virtual void ResetDeltaTransform();
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &);
    virtual void SetFlag(unsigned int, unsigned int);
    virtual ::NRadEngine::CSymbol64 Name() const;
    float CurveValue() const;
    unsigned __int64 NumKeys() const;
    const ::NRadEngine::SCurveKeyInst & CurveKey(unsigned __int64) const;
    unsigned int AtCurveMin(float) const;
    const ::NRadEngine::CQuantizerInstance & Curve() const;
    virtual unsigned int Looping() const;
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &);
    virtual float GetProgress();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CCurveEvaluator) == 280, "sizeof NRadEngine::CCurveEvaluator");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, name) == 80, "offsetof NRadEngine::CCurveEvaluator::name");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, curve) == 88, "offsetof NRadEngine::CCurveEvaluator::curve");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, blend) == 112, "offsetof NRadEngine::CCurveEvaluator::blend");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, keys) == 120, "offsetof NRadEngine::CCurveEvaluator::keys");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, lasttotaltime) == 176, "offsetof NRadEngine::CCurveEvaluator::lasttotaltime");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, numkeys) == 184, "offsetof NRadEngine::CCurveEvaluator::numkeys");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, keyidx) == 192, "offsetof NRadEngine::CCurveEvaluator::keyidx");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, curvev) == 200, "offsetof NRadEngine::CCurveEvaluator::curvev");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, atkey) == 204, "offsetof NRadEngine::CCurveEvaluator::atkey");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, blendv) == 208, "offsetof NRadEngine::CCurveEvaluator::blendv");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, smoothtime) == 212, "offsetof NRadEngine::CCurveEvaluator::smoothtime");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, blendamount) == 216, "offsetof NRadEngine::CCurveEvaluator::blendamount");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, lerpdeltatransmag) == 220, "offsetof NRadEngine::CCurveEvaluator::lerpdeltatransmag");
static_assert(offsetof(::NRadEngine::CCurveEvaluator, keyblendqueue) == 224, "offsetof NRadEngine::CCurveEvaluator::keyblendqueue");
static_assert(sizeof(::NRadEngine::CCurveEvaluator::SKeyBlendData) == 40, "sizeof NRadEngine::CCurveEvaluator::SKeyBlendData");
static_assert(offsetof(::NRadEngine::CCurveEvaluator::SKeyBlendData, lhskeyidx) == 0, "offsetof NRadEngine::CCurveEvaluator::SKeyBlendData::lhskeyidx");
static_assert(offsetof(::NRadEngine::CCurveEvaluator::SKeyBlendData, rhskeyidx) == 8, "offsetof NRadEngine::CCurveEvaluator::SKeyBlendData::rhskeyidx");
static_assert(offsetof(::NRadEngine::CCurveEvaluator::SKeyBlendData, blendspring) == 16, "offsetof NRadEngine::CCurveEvaluator::SKeyBlendData::blendspring");
static_assert(offsetof(::NRadEngine::CCurveEvaluator::SKeyBlendData, blendouttimer) == 32, "offsetof NRadEngine::CCurveEvaluator::SKeyBlendData::blendouttimer");
static_assert(offsetof(::NRadEngine::CCurveEvaluator::SKeyBlendData, blendoutv) == 36, "offsetof NRadEngine::CCurveEvaluator::SKeyBlendData::blendoutv");

#include <float.h>
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline __int64 SCurveKeyInst::Compare(const SCurveKeyInst &entry, const float &key) {
    if (CMath::FuzzyCmpEQ(entry.curvev, key, 32.0f * FLT_EPSILON))
        return 0;
    return entry.curvev < key ? -1 : 1;
}
}

namespace NRadEngine {
inline CSymbol64 CCurveEvaluator::Name() const { return name; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CCurveEvaluator::SKeyBlendData::SKeyBlendData() : lhskeyidx(0xffffffffffffffff), rhskeyidx(0xffffffffffffffff), blendouttimer(0.0f), blendoutv(0.0f) {}
inline NRadEngine::SCurveKeyInst::SCurveKeyInst() : curvev(3.402823466e+38f), deltafromprevinv(0.0f), child(nullptr) {}

namespace NRadEngine {
inline EEvalType CCurveEvaluator::EvaluatorType() const { return (EEvalType)20; }
}
