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
#include "numerics/cmath.h"
#include "numerics/ctransf.h"
namespace NRadEngine {

}

namespace NRadEngine {
CDurationBlendEvaluator::CDurationBlendEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_), name(kEmptySymbol), lhs(0), rhs(0), utime(0), udur(0), udurinv(0.0f), blendamount(0.0f), primchildidx(0xffffffff)
{
}
}

namespace NRadEngine {
void CDurationBlendEvaluator::Initialize(CEvaluator *l, CEvaluator *r, __int64 udur_, CSymbol64 name_, unsigned int primchildidx_)
{
    name = name_;
    primchildidx = primchildidx_;
    lhs = l;
    rhs = r;
    udur = udur_;
    udurinv = udur > 0 ? 1.0f / (float)udur : 0.0f;
}
}
namespace NRadEngine {
unsigned int CDurationBlendEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    utime += a;
    float lastblend = blendamount;
    float newblend = CMath::Clamp((float)utime * udurinv, 0.0f, 1.0f);
    blendamount = newblend;
    unsigned int reeval = lhs->AdvanceUTime(a, b) || CMath::FuzzyCmpNE(lastblend, newblend, 4.76837158203125e-07f);
    unsigned int result = rhs->AdvanceUTime(a, b) || reeval;
    flags.SetTo(1, lhs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->flags.True(2) && rhs->flags.True(2));
    return result;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void BlendTransforms(::NRadEngine::CTransfQ &, const ::NRadEngine::CTransfQ &, float, float, float, float);
void CDurationBlendEvaluator::UpdateDeltaTransform(unsigned int deltajoint) {
    lhs->UpdateDeltaTransform(deltajoint);
    rhs->UpdateDeltaTransform(deltajoint);
    deltatransform = lhs->deltatransform;
    BlendTransforms(deltatransform, rhs->deltatransform, blendamount, 1.0f, 1.0f, 1.0f);
}
}
namespace NRadEngine {

}

namespace NRadEngine {
unsigned int CDurationBlendEvaluator::Evaluate(CAnimEvalContext &c) { return BlendEvaluators(*lhs, *rhs, blendamount, c, 0, 0); }
}

namespace NRadEngine {
unsigned int CDurationBlendEvaluator::SetProgress(float a, SAnimUpdateContext& b) {
    float lastblend = blendamount;
    unsigned int reeval = lhs->SetProgress(a, b) || CMath::FuzzyCmpNE(lastblend, a, 4.76837158203125e-07f);
    unsigned int result = rhs->SetProgress(a, b) || reeval;
    blendamount = CMath::Clamp(a, 0.0f, 1.0f);
    utime = (__int64)((float)udur * blendamount);
    flags.SetTo(1, lhs->IsFinished() && rhs->IsFinished());
    flags.SetTo(2, lhs->flags.True(2) && rhs->flags.True(2));
    return result;
}
}
namespace NRadEngine {
float CDurationBlendEvaluator::GetProgress() {
    if (primchildidx != (unsigned int)-1)
        return Child(primchildidx)->GetProgress();
    return blendamount;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
__int64 CDurationBlendEvaluator::GetUOverflow() {
    if (blendamount > 0.5f) {
        if (rhs)
            return rhs->GetUOverflow();
    }
    if (blendamount <= 0.5f) {
        if (lhs)
            return lhs->GetUOverflow();
    }
    return 0;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CDurationBlendEvaluator::SetUOverflow(__int64 u)
{
    if (blendamount > 0.5f)
    {
        if (rhs)
        {
            rhs->SetUOverflow(u);
            return;
        }
    }
    if (blendamount <= 0.5f)
    {
        if (lhs)
            lhs->SetUOverflow(u);
    }
}
}
namespace NRadEngine {

}
namespace NRadEngine {
#define c0 lhs
#define c1 rhs
unsigned __int64 CDurationBlendEvaluator::UpdateBlendedUDuration(unsigned int &reeval) {
    unsigned int reevalleft = 0;
    unsigned int reevalright = 0;
    __int64 leftduration = lhs->UpdateBlendedUDuration(reevalleft);
    __int64 rightduration = rhs->UpdateBlendedUDuration(reevalright);
    reeval = reevalleft || reeval;
    reeval = reevalright || reeval;
    return effectiveuduration = CMath::Lerp(blendamount, leftduration, rightduration);
}
}

namespace NRadEngine {
float CDurationBlendEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return CMath::Lerp(blendamount, lhs->GetBlendedPhaseLength(a), rhs->GetBlendedPhaseLength(a)); }
}

namespace NRadEngine {
void CDurationBlendEvaluator::ShutdownAnimationTriggers() {
    lhs->ShutdownAnimationTriggers();
    rhs->ShutdownAnimationTriggers();
}
}
namespace NRadEngine {
CEvaluator* CDurationBlendEvaluator::Child(unsigned __int64 i) { switch (i) { case 0: return c0; case 1: return c1; } return 0; }
}
