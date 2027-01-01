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
#include "animation/ctwowayevaluator.h"
#include "animation/canimsamplemask.h"
#include "animation/cblender.h"
#include <float.h>
#include "numerics/cmath.h"
#include "animation/data/skeletontypes.h"
#include "essentials/csymbol64.h"
#include "animation/ctwowayevaluator.h"
#include "animation/data/animtreetypes.h"
#include "numerics/ctransf.h"
#include "engine/libs/animation/data/poseutils.h"
namespace NRadEngine {

}

namespace NRadEngine {
CTwoWayEvaluator::CTwoWayEvaluator(const CEvaluatorInit &init) : CEvaluator(init), name((__int64)-1), samplemask(), refsamplemask() {
    blendamount = 0.0f;
    blend = 0;
    lhs = 0;
    rhs = 0;
    primchildidx = -1;
}
}

namespace NRadEngine {
CTwoWayEvaluator::~CTwoWayEvaluator()
{
    lhs->~CEvaluator();
    rhs->~CEvaluator();
}
}
namespace NRadEngine {

void UnpackMask(char *, const SEvalMask &, CAnimSampleMask &, const CSkeletonData &);

void CTwoWayEvaluator::Initialize(CBlender *blender, EAnimBlendMode m, CEvaluator *l, CEvaluator *r, const SEvalMask &pmask, CSymbol64 name_, unsigned int primchildidx_, const CSkeletonData &skeleton, char *smaskmem, char *rmaskmem)
{
    name = name_;
    primchildidx = primchildidx_;
    mode = m;
    blend = blender;
    lhs = l;
    rhs = r;
    UnpackMask(smaskmem, pmask, samplemask, skeleton);
    if (samplemask.enabled)
        refsamplemask.Initialize(rmaskmem, &skeleton);
}
}

namespace NRadEngine {
unsigned int CTwoWayEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context) {
    float lastblend = blendamount;
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : (mode == 0 ? 0.5f : 1.0f);
    unsigned int result = !CMath::FuzzyCmpEQ(lastblend, blendamount, 4.76837158e-07f);
    result = lhs->AdvanceUTime(uelapsed, context) || result;
    result = rhs->AdvanceUTime(uelapsed, context) || result;
    flags.SetTo(1, lhs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->IsAlmostFinished() && rhs->IsAlmostFinished());
    return result;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void BlendTransforms(CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);
void BlendTransforms(CTransfQ &, const CTransfQ &, float, float, float, float);
void AddTransforms(CTransfQ &, const CTransfQ &, float, unsigned int, unsigned int, unsigned int);
void AddTransforms(CTransfQ &, const CTransfQ &, float);

void CTwoWayEvaluator::UpdateDeltaTransform(unsigned int deltaidx)
{
    lhs->UpdateDeltaTransform(deltaidx);
    rhs->UpdateDeltaTransform(deltaidx);

    deltatransform = lhs->deltatransform;

    const CTransfQ &secondary = rhs->deltatransform;

    if (mode == eAnimBlendLinear)
    {
        if (samplemask.enabled)
        {
            unsigned __int64 typeidx = samplemask.skeleton->UsageOffset(0) + deltaidx;
            unsigned int tusage = (samplemask.masks.transfts.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            unsigned int rusage = (samplemask.masks.transfrs.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            unsigned int susage = (samplemask.masks.transfss.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            BlendTransforms(deltatransform, secondary, blendamount, tusage, rusage, susage);
        }
        else
        {
            BlendTransforms(deltatransform, secondary, blendamount, 1.0f, 1.0f, 1.0f);
        }
    }
    else
    {
        if (samplemask.enabled)
        {
            unsigned __int64 typeidx = samplemask.skeleton->UsageOffset(0) + deltaidx;
            unsigned int tusage = (samplemask.masks.transfts.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            unsigned int rusage = (samplemask.masks.transfrs.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            unsigned int susage = (samplemask.masks.transfss.data[typeidx >> 5] & (1u << (typeidx & 31))) != 0;
            AddTransforms(deltatransform, secondary, blendamount, tusage, rusage, susage);
        }
        else
        {
            AddTransforms(deltatransform, secondary, blendamount);
        }
    }
}
}

namespace NRadEngine {
unsigned int CTwoWayEvaluator::Evaluate(CAnimEvalContext &c) {
    if (mode == eAnimBlendLinear) return BlendEvaluators(*lhs, *rhs, blendamount, c, &samplemask, &refsamplemask);
    return AddEvaluators(*lhs, *rhs, blendamount, c, &samplemask, &refsamplemask);
}
}

namespace NRadEngine {
unsigned int CTwoWayEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    float lastblend = blendamount;
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), -1.0f, 1.0f) : 0.0f;
    unsigned int result = !CMath::FuzzyCmpEQ(lastblend, blendamount, 4.0f * FLT_EPSILON);
    if (primchildidx != -1) {
        result = Child(primchildidx)->SetProgress(newprogress, context) || result;
    } else {
        result = lhs->SetProgress(newprogress, context) || result;
        result = rhs->SetProgress(newprogress, context) || result;
    }
    flags.SetTo(1, lhs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->flags.True(2) && rhs->flags.True(2));
    return result;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
float CTwoWayEvaluator::GetProgress()
{
    if (primchildidx != (unsigned int)-1)
        return Child(primchildidx)->GetProgress();
    return lhs->GetProgress();
}
}
namespace NRadEngine {

}
namespace NRadEngine {
__int64 CTwoWayEvaluator::GetUOverflow()
{
    if (blendamount > 0.5f && rhs)
        return rhs->GetUOverflow();
    if (blendamount > 0.5f || !lhs)
        return 0;
    return lhs->GetUOverflow();
}
}

namespace NRadEngine {
void CTwoWayEvaluator::SetUOverflow(__int64 a) {
    if (blendamount > 0.5f && rhs)
        rhs->SetUOverflow(a);
    else if (blendamount <= 0.5f && lhs)
        lhs->SetUOverflow(a);
}
}

namespace NRadEngine {
unsigned __int64 CTwoWayEvaluator::UpdateBlendedUDuration(unsigned int &reeval) {
    unsigned int reevallhs = 0;
    unsigned int reevalrhs = 0;
    const __int64 lhsduration = lhs->UpdateBlendedUDuration(reevallhs);
    const __int64 rhsduration = rhs->UpdateBlendedUDuration(reevalrhs);
    const float prevblend = blendamount;
    if (!BlendersFrozen())
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    reeval = !CMath::FuzzyCmpEQ(prevblend, blendamount, 4.76837158203125e-07f);
    reeval = reevallhs || reeval;
    reeval = reevalrhs || reeval;
    effectiveuduration = CMath::Lerp(blendamount, lhsduration, rhsduration);
    return effectiveuduration;
}
}

namespace NRadEngine {
float CTwoWayEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum) {
    if (!flags.True(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    return CMath::Lerp(blendamount, lhs->GetBlendedPhaseLength(phasenum), rhs->GetBlendedPhaseLength(phasenum));
}
}

namespace NRadEngine {
void CTwoWayEvaluator::ShutdownAnimationTriggers() {
    lhs->ShutdownAnimationTriggers();
    rhs->ShutdownAnimationTriggers();
}
}
namespace NRadEngine {
CEvaluator* CTwoWayEvaluator::Child(unsigned __int64 i) { switch (i) { case 0: return lhs; case 1: return rhs; } return 0; }
}
