#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/cevaluator.h"
#include "animation/caimconstraintevaluator.h"
#include "animation/canimclockevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/cattachmentevaluator.h"
#include "animation/cblenderclockevaluator.h"
#include "animation/cdelayevaluator.h"
#include "animation/cdurationblendevaluator.h"
#include "animation/cemptyevaluator.h"
#include "animation/cjointoffsetevaluator.h"
#include "animation/cmultiplexevaluator.h"
#include "animation/cphaseanimclockevaluator.h"
#include "animation/cphaseanimevaluator.h"
#include "animation/cphysicsevaluator.h"
#include "animation/cscaleevaluator.h"
#include "animation/cspeedevaluator.h"
#include "animation/ctwistjointevaluator.h"
#include "animation/ctwoboneikevaluator.h"
#include "animation/cphaseblendutil.h"
#include "animation/ccurveevaluator.h"
#include "animation/ccurveevaluator.h"
#include "numerics/cmath.h"
#include "animation/cblender.h"
#include "essentials/csymbol64.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "numerics/ctransf.h"

namespace NRadEngine {
__int64 CCurveEvaluator::GetKeyBlendUDuration(SKeyBlendData & data, unsigned int & reeval) {
    SCurveKeyInst & prevkey = keys[data.lhskeyidx];
    SCurveKeyInst & nextkey = keys[data.rhskeyidx];
    __int64 prevkeyduration = prevkey.child->UpdateBlendedUDuration(reeval);
    __int64 nextkeyduration = nextkey.child->UpdateBlendedUDuration(reeval);
    return CMath::Lerp(data.blendspring.c, prevkeyduration, nextkeyduration);
}
}

namespace NRadEngine {
float CCurveEvaluator::GetKeyBlendPhaseLength(SKeyBlendData &data, unsigned __int64 phasenum) {
    SCurveKeyInst &prevkey = keys[data.lhskeyidx];
    SCurveKeyInst &nextkey = keys[data.rhskeyidx];
    float prevkeyphaselength = prevkey.child->GetBlendedPhaseLength(phasenum);
    float nextkeyphaselength = nextkey.child->GetBlendedPhaseLength(phasenum);
    return CMath::Lerp(data.blendspring.c, prevkeyphaselength, nextkeyphaselength);
}
}

#include <float.h>
#include "simulation/cclock.h"
#include "essentials/cglobal.h"
#include "animation/cspringblend.h"
#include "runtime/cquantizerresource.h"
namespace NRadEngine {
unsigned int CCurveEvaluator::EvaluateBlend()
{
    if (flags.False(4))
        blendamount = blend ? blend->Evaluate() : 0.0f;

    if (keyblendqueue.Used() > 0) {
        unsigned __int64 totaltime = CGlobal<CClock>::Instance()->TotalTime();
        float dt = (totaltime - lasttotaltime) * 0.000001f;
        lasttotaltime = totaltime;
        if (dt > FLT_EPSILON) {
            unsigned __int64 idx = 0;
            while (idx < keyblendqueue.Used() - 1) {
                SKeyBlendData &data = keyblendqueue[idx];
                data.blendouttimer += dt;
                if (data.blendouttimer > smoothtime - FLT_EPSILON) {
                    keyblendqueue.Remove(idx);
                } else {
                    data.blendoutv = data.blendouttimer / smoothtime;
                    data.blendoutv = CMath::Clamp(data.blendoutv, 0.0f, 1.0f);
                    idx++;
                }
            }
            RAD_ASSERT(idx == keyblendqueue.Used() - 1);
            keyblendqueue[idx].blendspring.TimeStep(dt);
        }
    }

    if (!CMath::FuzzyCmpEQ(blendv, blendamount, 32.0f * FLT_EPSILON)) {
        unsigned __int64 lastkeyidx = keyidx;
        blendv = blendamount;
        curvev = curve.IsReady() ? curve[blendv] : blendv;
        atkey = keys.BinarySearch<SCurveKeyInst>(curvev, keyidx);
        if (keyidx == 0)
            keyidx++;
        keyidx = CMath::Min(keyidx, keys.Used() - 1);
        const SCurveKeyInst &prevkey = keys[keyidx - 1];
        const SCurveKeyInst &nextkey = keys[keyidx];
        float keyblend = (curvev - prevkey.curvev) * nextkey.deltafromprevinv;
        keyblend = CMath::Clamp(keyblend, 0.0f, 1.0f);
        if (keyidx != lastkeyidx) {
            unsigned __int64 used = keyblendqueue.Used();
            keyblendqueue.Insert(used, SKeyBlendData());
            SKeyBlendData &data = keyblendqueue[used];
            data.lhskeyidx = keyidx - 1;
            data.rhskeyidx = keyidx;
            data.blendspring.Reset(keyblend);
            data.blendspring.SetSmoothTime(smoothtime);
        } else {
            keyblendqueue.GetLast().blendspring.SetGoal(keyblend);
        }
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
CCurveEvaluator::CCurveEvaluator(const CEvaluatorInit & init_)
    : CEvaluator(init_)
    , name()
    , curve()
    , keys(CMemParmsT<unsigned __int64>(0, 0x20))
    , keyidx(-1)
    , blendv(-INFINITY)
    , blendamount(0.0f)
    , lerpdeltatransmag(0)
    , keyblendqueue(CMemParmsT<unsigned __int64>(0, 0x20))
{
}
}

namespace NRadEngine {
CCurveEvaluator::~CCurveEvaluator()
{
    for (unsigned __int64 i = 0; i < numkeys; ++i)
        keys[i].child->~CEvaluator();
    OutputError(curve.UnloadAndShutdown(), NWriteLog::eError);
    RemoveFromLookup();
}
}

namespace NRadEngine {
void CCurveEvaluator::Initialize(CSymbol64 name_, CSymbol64 qtzr, CBlender * b, float smooth, unsigned int lerptransflag) {
    name = name_;
    numkeys = keys.Used();
    if (qtzr != kEmptySymbol) {
        OutputError(curve.LoadAndInit(qtzr, 1), NWriteLog::eError);
    }
    blend = b;
    smoothtime = smooth;
    lerpdeltatransmag = lerptransflag;
    EvaluateBlend();
}
}

namespace NRadEngine {
void CCurveEvaluator::AddKey(float curvev_, CEvaluator *child) {
    keys.Grow(SCurveKeyInst());
    SCurveKeyInst &key = keys.GetLast();
    key.curvev = curvev_;
    key.child = child;
    if (keys.Used() == 1)
        key.deltafromprevinv = 0.0f;
    else
        key.deltafromprevinv = 1.0f / (curvev_ - keys[keys.Last() - 1].curvev);
}
}

namespace NRadEngine {
unsigned int CCurveEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context) {
    unsigned int result = 0;
    unsigned int finished = 0;
    unsigned int almostfinished = 0;
    EvaluateBlend();
    for (unsigned __int64 i = 0; i < numkeys; i++) {
        CEvaluator *child = keys[i].child;
        result = child->AdvanceUTime(uelapsed, context) || result;
        finished = child->IsFinished() && finished;
        almostfinished = child->flags.True(2) && almostfinished;
    }
    flags.SetTo(1, finished);
    flags.SetTo(2, almostfinished);
    return result;
}
}

namespace NRadEngine {
void BlendTransforms(CTransfQ &, const CTransfQ &, float);
void BlendTransformsLerpTMag(CTransfQ &, const CTransfQ &, float);
void CCurveEvaluator::UpdateDeltaTransform(unsigned int deltaidx) {
    if (numkeys == 0) {
        SetDeltaIdentity(deltatransform);
        return;
    }
    void (*blend)(CTransfQ &, const CTransfQ &, float) =
        (lerpdeltatransmag == 0) ? BlendTransforms : BlendTransformsLerpTMag;
    for (unsigned __int64 i = 0; i < numkeys; ++i)
        keys[i].child->UpdateDeltaTransform(deltaidx);
    const SKeyBlendData &kb0 = keyblendqueue[0];
    deltatransform = keys[kb0.lhskeyidx].child->deltatransform;
    blend(deltatransform, keys[kb0.rhskeyidx].child->deltatransform, kb0.blendspring.c);
    unsigned __int64 numkeyblends = keyblendqueue.Used();
    for (unsigned __int64 i = 1; i < numkeyblends; ++i) {
        const SKeyBlendData &kb = keyblendqueue[i];
        CTransfQ curdeltatransform = keys[kb.lhskeyidx].child->deltatransform;
        blend(curdeltatransform, keys[kb.rhskeyidx].child->deltatransform, kb.blendspring.c);
        blend(deltatransform, curdeltatransform, keyblendqueue[i - 1].blendoutv);
    }
}
}

namespace NRadEngine {
void BlendEvaluatorOnPose(CEvaluator &, float, CAnimEvalContext &);

unsigned int CCurveEvaluator::Evaluate(CAnimEvalContext &context)
{
    RAD_ASSERT(keyblendqueue.Used() > 0);
    RAD_ASSERT(numkeys <= 10);
    if (numkeys == 0)
        return 0;

    const unsigned __int64 numblends = keyblendqueue.Used();
    float temp[10];
    for (unsigned __int64 i = 0; i < numkeys; ++i)
        temp[i] = 0.0f;

    const SKeyBlendData &first = keyblendqueue[0];
    const float fblend = first.blendspring.Current();
    temp[first.lhskeyidx] = 1.0f - fblend;
    temp[first.rhskeyidx] = fblend;
    for (unsigned __int64 i = 1; i < numblends; ++i) {
        const SKeyBlendData &data = keyblendqueue[i];
        const float b = data.blendspring.Current();
        const float bo = keyblendqueue[i - 1].blendoutv;
        const float bi = 1.0f - bo;
        for (unsigned __int64 j = 0; j < numkeys; ++j)
            temp[j] *= bi;
        temp[data.lhskeyidx] += (1.0f - b) * bo;
        temp[data.rhskeyidx] += b * bo;
    }

    unsigned __int64 nonzeroidx[10];
    unsigned __int64 numnonzero = 0;
    for (unsigned __int64 i = 0; i < numkeys; ++i) {
        float v = temp[i];
        if (CMath::FuzzyCmpGT(v, 0.0f, 4.0f * FLT_EPSILON)) {
            temp[numnonzero] = v;
            nonzeroidx[numnonzero] = i;
            ++numnonzero;
        }
    }

    unsigned int result = 0;
    if (numnonzero > 2) {
        const __int64 numblends_ = numnonzero - 1;
        float blends[10];
        blends[numblends_ - 1] = temp[numnonzero - 1];
        for (__int64 i = numnonzero - 2; i > 0; --i) {
            float div = 1.0f;
            for (__int64 j = i; j < numblends_; ++j)
                div *= 1.0f - blends[j];
            RAD_ASSERT(div > 0.0f);
            blends[i - 1] = temp[i] / div;
        }

        CEvaluator &first_ = *keys[nonzeroidx[0]].child;
        result = first_.Evaluate(context);
        RAD_ASSERT(result);
        for (__int64 i = 0; i < numblends_; ++i)
            BlendEvaluatorOnPose(*keys[nonzeroidx[i + 1]].child, blends[i], context);
    } else if (numnonzero == 2) {
        CEvaluator &lhs = *keys[nonzeroidx[0]].child;
        CEvaluator &rhs = *keys[nonzeroidx[1]].child;
        result = BlendEvaluators(lhs, rhs, temp[1], context, 0, 0);
    } else if (numnonzero == 1) {
        result = keys[nonzeroidx[0]].child->Evaluate(context);
    }
    return result;
}
}

namespace NRadEngine {
CAnimEvaluator *CCurveEvaluator::GetPrimary() {
    if (numkeys == 0)
        return 0;
    return keys[keyidx - 1].child->GetPrimary();
}
}

namespace NRadEngine {
float CCurveEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum) {
    float blendedlen = GetKeyBlendPhaseLength(keyblendqueue[0], phasenum);
    unsigned __int64 used = keyblendqueue.Used();
    for (unsigned __int64 i = 1; i < used; ++i) {
        float nextblendedlen = GetKeyBlendPhaseLength(keyblendqueue[i], phasenum);
        blendedlen = CMath::Lerp(keyblendqueue[i - 1].blendoutv, blendedlen, nextblendedlen);
    }
    return blendedlen;
}
}

namespace NRadEngine {
void CCurveEvaluator::ShutdownAnimationTriggers() {
    for (unsigned __int64 i = 0; i < numkeys; ++i)
        keys[i].child->ShutdownAnimationTriggers();
}
}

#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
CEvaluator *CCurveEvaluator::Child(unsigned __int64 idx) {
    if (idx >= numkeys)
        return 0;
    return keys[idx].child;
}
}

namespace NRadEngine {
void CCurveEvaluator::SetCurrentUTime(__int64 utm)
{
    for (unsigned __int64 i = 0; i < this->numkeys; i++)
    {
        this->keys[i].child->SetCurrentUTime(utm);
    }
}
}

namespace NRadEngine {
void CCurveEvaluator::SetLooping(unsigned int enabled)
{
    for (unsigned __int64 i = 0; i < this->numkeys; i++)
    {
        this->keys[i].child->SetLooping(enabled);
    }
}
}

namespace NRadEngine {
void CCurveEvaluator::ResetDeltaTransform()
{
    for (unsigned __int64 i = 0; i < numkeys; i++)
        keys[i].child->ResetDeltaTransform();
}
}

namespace NRadEngine {
void CCurveEvaluator::AdjustDeltaTransform(const CTransfQ &trans)
{
    for (unsigned __int64 i = 0; i < numkeys; ++i)
        keys[i].child->AdjustDeltaTransform(trans);
}
}

namespace NRadEngine {
void CCurveEvaluator::SetFlag(unsigned int name_, unsigned int value) {
    CEvaluator::SetFlag(name_, value);
    for (unsigned __int64 i = 0; i < numkeys; i++)
        keys[i].child->SetFlag(name_, value);
}
}

namespace NRadEngine {
unsigned int CCurveEvaluator::Looping() const
{
    for (unsigned __int64 i = 0; i < numkeys; i++)
    {
        if (keys[i].child->Looping())
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CCurveEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context) {
    unsigned int finished = 0;
    unsigned int almostfinished = 0;
    unsigned int result = EvaluateBlend();
    for (unsigned __int64 i = 0; i < numkeys; i++) {
        CEvaluator *child = keys[i].child;
        result = child->SetProgress(newprogress, context) || result;
        finished = child->IsFinished() && finished;
        almostfinished = child->flags.True(2) && almostfinished;
    }
    flags.SetTo(1, finished);
    flags.SetTo(2, almostfinished);
    return result;
}
}

namespace NRadEngine {
float CCurveEvaluator::GetProgress()
{
    return GetPrimary()->GetProgress();
}
}

namespace NRadEngine {
__int64 CCurveEvaluator::GetUOverflow()
{
    return GetPrimary()->GetUOverflow();
}
}

namespace NRadEngine {
void CCurveEvaluator::SetUOverflow(__int64 u)
{
    GetPrimary()->SetUOverflow(u);
}
}

namespace NRadEngine {
unsigned __int64 CCurveEvaluator::UpdateBlendedUDuration(unsigned int & reeval)
{
    __int64 blendeddur = GetKeyBlendUDuration(keyblendqueue[0], reeval);
    unsigned __int64 used = keyblendqueue.Used();
    for (unsigned __int64 i = 1; i < used; i++)
    {
        blendeddur = CMath::Lerp(keyblendqueue[i - 1].blendoutv, blendeddur, GetKeyBlendUDuration(keyblendqueue[i], reeval));
    }
    return blendeddur;
}
}

#include "engine/libs/animation/data/poseutils.h"
