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
#include <float.h>
#include <math.h>
#include "numerics/cmath.h"
#include "animation/cblender.h"
#include "animation/cthreewayevaluator.h"
#include "animation/canimsamplemask.h"
#include "animation/cblender.h"
#include "animation/data/skeletontypes.h"
#include "essentials/csymbol64.h"
#include "animation/cthreewayevaluator.h"
#include "animation/data/animtreetypes.h"
#include "numerics/ctransf.h"
#include "animation/canimcommandbuffer.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/animation/data/poseutils.h"
namespace NRadEngine {

}

namespace NRadEngine {
CThreeWayEvaluator::CThreeWayEvaluator(const CEvaluatorInit &init) : CEvaluator(init), name((__int64)-1), samplemask(), refsamplemask()
{
    blendamount = 0.0f;
    blend = 0;
    lhs = 0;
    chs = 0;
    rhs = 0;
    primchildidx = ~0u;
}
}

namespace NRadEngine {
CThreeWayEvaluator::~CThreeWayEvaluator()
{
    lhs->~CEvaluator();
    chs->~CEvaluator();
    rhs->~CEvaluator();
}
}
namespace NRadEngine {

void UnpackMask(char *, const SEvalMask &, CAnimSampleMask &,
                const CSkeletonData &);

void CThreeWayEvaluator::Initialize(CBlender *blender, EAnimBlendMode m, EInterpMode im,
                                   CEvaluator *l, CEvaluator *c, CEvaluator *r,
                                   const SEvalMask &pmask, CSymbol64 name_,
                                   unsigned int primchildidx_,
                                   const CSkeletonData &skeleton, char *smaskmem,
                                   char *rmaskmem) {
    name = name_;
    primchildidx = primchildidx_;
    mode = m;
    blend = blender;
    interpmode = im;
    lhs = l;
    chs = c;
    rhs = r;
    UnpackMask(smaskmem, pmask, samplemask, skeleton);
    if (samplemask.Enabled())
        refsamplemask.Initialize(rmaskmem, &skeleton);
}
}

namespace NRadEngine {
unsigned int CThreeWayEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context) {
    float lastblend = blendamount;
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), -1.0f, 1.0f) : 0.0f;
    unsigned int result = !CMath::FuzzyCmpEQ(lastblend, blendamount, 4.76837158e-07f);
    result = chs->AdvanceUTime(uelapsed, context) || result;
    result = (lhs->AdvanceUTime(uelapsed, context) && blendamount < 0.0f) || result;
    result = (rhs->AdvanceUTime(uelapsed, context) && blendamount > 0.0f) || result;
    flags.SetTo(1, lhs->IsFinished() && chs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->IsAlmostFinished() && chs->IsAlmostFinished() && rhs->IsAlmostFinished());
    return result;
}
}

namespace NRadEngine {
void BlendTransforms(CTransfQ &, const CTransfQ &, float, float, float, float);
void BlendTransforms(CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);
void BlendTransforms(const CTransfQ &, CTransfQ &, const CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);
void BlendTransforms(const CTransfQ &, CTransfQ &, const CTransfQ &, const CTransfQ &, float, float, float, float);
void AddTransforms(CTransfQ &, const CTransfQ &, float);
void AddTransforms(CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);

void CThreeWayEvaluator::UpdateDeltaTransform(unsigned int deltaidx)
{
    lhs->UpdateDeltaTransform(deltaidx);
    chs->UpdateDeltaTransform(deltaidx);
    rhs->UpdateDeltaTransform(deltaidx);

    const float weight = CMath::Abs(blendamount);
    deltatransform = chs->DeltaTransform();
    if (interpmode == 1) {
        const CTransfQ &left = blendamount < 0.0f ? rhs->DeltaTransform() : lhs->DeltaTransform();
        const CTransfQ &right = blendamount < 0.0f ? lhs->DeltaTransform() : rhs->DeltaTransform();
        if (samplemask.Enabled()) {
            unsigned int t, r, s;
            samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
            BlendTransforms(left, deltatransform, right, right, weight, t, r, s);
        } else {
            BlendTransforms(left, deltatransform, right, right, weight, 1.0f, 1.0f, 1.0f);
        }
    } else {
        const CTransfQ &secondary = (blendamount < 0.0f ? lhs : rhs)->DeltaTransform();
        if (mode == eAnimBlendAdditive) {
            if (samplemask.Enabled()) {
                unsigned int t, r, s;
                samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
                AddTransforms(deltatransform, secondary, weight, t, r, s);
            } else {
                AddTransforms(deltatransform, secondary, weight);
            }
        } else {
            RAD_ASSERT(mode == eAnimBlendLinear);
            if (samplemask.Enabled()) {
                unsigned int t, r, s;
                samplemask.TransformUsage(eJointTransform, deltaidx, t, r, s);
                BlendTransforms(deltatransform, secondary, weight, t, r, s);
            } else {
                BlendTransforms(deltatransform, secondary, weight, 1.0f, 1.0f, 1.0f);
            }
        }
    }
}
}

namespace NRadEngine {
unsigned int AddEvaluators(CEvaluator &, CEvaluator &, float, CAnimEvalContext &, const CAnimSampleMask *, CAnimSampleMask *);

unsigned int CThreeWayEvaluator::Evaluate(CAnimEvalContext &context)
{
    const float weight = CMath::Abs(blendamount);
    unsigned int result = 0;
    if (interpmode == 0) {
        CEvaluator &side = *(blendamount < 0.0f ? lhs : rhs);
        if (mode == eAnimBlendLinear) {
            CAnimSampleMaskContext maskcontext(context.maskstack, &samplemask, &refsamplemask);
            result = BlendEvaluators(*chs, side, weight, context, 0, 0);
        } else {
            result = AddEvaluators(*chs, side, weight, context, &samplemask, &refsamplemask);
        }
    } else {
        CAnimSampleMaskContext maskcontext(context.maskstack, &samplemask, &refsamplemask);
        result = chs->Evaluate(context);
        RAD_ASSERT(result);
        unsigned int complexchildren = 0;
        if (blendamount < 0.0f) {
            context.cmdbuffer.PushPose();
            result = rhs->Evaluate(context);
            RAD_ASSERT(result);
            unsigned int lastcmd = context.cmdbuffer.LastCommandType();
            if (lastcmd != 0 && lastcmd != 1)
                complexchildren = 1;
            context.cmdbuffer.PushPose();
            result = lhs->Evaluate(context);
            RAD_ASSERT(result);
            lastcmd = context.cmdbuffer.LastCommandType();
            if (lastcmd != 0 && lastcmd != 1)
                complexchildren = 1;
        } else {
            context.cmdbuffer.PushPose();
            result = lhs->Evaluate(context);
            RAD_ASSERT(result);
            unsigned int lastcmd = context.cmdbuffer.LastCommandType();
            if (lastcmd != 0 && lastcmd != 1)
                complexchildren = 1;
            context.cmdbuffer.PushPose();
            result = rhs->Evaluate(context);
            RAD_ASSERT(result);
            lastcmd = context.cmdbuffer.LastCommandType();
            if (lastcmd != 0 && lastcmd != 1)
                complexchildren = 1;
        }
        SAnimBlendCmd &cmd = context.cmdbuffer.PoseSquadBlend();
        cmd.blend = weight;
        cmd.complexchildren = complexchildren;
    }
    return result;
}
}

namespace NRadEngine {
unsigned int CThreeWayEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    float oldblend = blendamount;
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), -1.0f, 1.0f) : 0.0f;
    float newblend = blendamount;
    unsigned int result = chs->SetProgress(newprogress, context) || fabsf(oldblend - newblend) > 4.0f * FLT_EPSILON;
    result = lhs->SetProgress(newprogress, context) || result;
    result = rhs->SetProgress(newprogress, context) || result;
    flags.SetTo(1, lhs->IsFinished() && chs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->flags.True(2) && chs->flags.True(2) && rhs->flags.True(2));
    return result;
}
}

namespace NRadEngine {
float CThreeWayEvaluator::GetProgress()
{
    if (primchildidx != -1)
        return Child(primchildidx)->GetProgress();
    return chs->GetProgress();
}
}

namespace NRadEngine {
__int64 CThreeWayEvaluator::GetUOverflow()
{
    RAD_ASSERT(lhs != 0 && chs != 0 && rhs != 0);
    if (blendamount < -0.5f)
        return lhs->GetUOverflow();
    else if (blendamount >= -0.5f && blendamount <= 0.5f)
        return chs->GetUOverflow();
    else
        return rhs->GetUOverflow();
}
}

namespace NRadEngine {
void CThreeWayEvaluator::SetUOverflow(__int64 overflow)
{
    RAD_ASSERT(lhs != 0 && chs != 0 && rhs != 0);
    if (blendamount < -0.5f)
        lhs->SetUOverflow(overflow);
    else if (blendamount >= -0.5f && blendamount <= 0.5f)
        chs->SetUOverflow(overflow);
    else
        rhs->SetUOverflow(overflow);
}
}

namespace NRadEngine {
unsigned __int64 CThreeWayEvaluator::UpdateBlendedUDuration(unsigned int &reeval)
{
    unsigned int lreeval = 0;
    unsigned int rreeval = 0;
    unsigned int creeval = 0;
    unsigned __int64 lduration = lhs->UpdateBlendedUDuration(lreeval);
    unsigned __int64 rduration = rhs->UpdateBlendedUDuration(rreeval);
    unsigned __int64 cduration = chs->UpdateBlendedUDuration(creeval);
    float lastblend = blendamount;
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), -1.0f, 1.0f) : 0.0f;
    reeval = !CMath::FuzzyCmpEQ(lastblend, blendamount, 4.76837158e-07f);
    reeval = creeval || reeval;
    reeval = (lreeval && blendamount < 0.0f) || reeval;
    reeval = (rreeval && blendamount > 0.0f) || reeval;
    effectiveuduration = 0;
    float weight = CMath::Abs(blendamount);
    if (blendamount < 0.0f)
        effectiveuduration = CMath::Lerp<float, __int64>(weight, cduration, lduration);
    else
        effectiveuduration = CMath::Lerp<float, __int64>(weight, cduration, rduration);
    return effectiveuduration;
}
}

namespace NRadEngine {
float CThreeWayEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum)
{
    float centerlength = chs->GetBlendedPhaseLength(phasenum);
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), -1.0f, 1.0f) : 0.0f;
    float weight = CMath::Abs(blendamount);
    if (blendamount < 0.0f)
        return CMath::Lerp(weight, centerlength, lhs->GetBlendedPhaseLength(phasenum));
    else
        return CMath::Lerp(weight, centerlength, rhs->GetBlendedPhaseLength(phasenum));
}
}

namespace NRadEngine {
void CThreeWayEvaluator::ShutdownAnimationTriggers() {
    lhs->ShutdownAnimationTriggers();
    chs->ShutdownAnimationTriggers();
    rhs->ShutdownAnimationTriggers();
}
}

namespace NRadEngine {
CEvaluator* CThreeWayEvaluator::Child(unsigned __int64 i) { switch (i) { case 0: return lhs; case 1: return chs; case 2: return rhs; } return 0; }
}
