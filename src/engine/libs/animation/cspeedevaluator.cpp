#include "animation/cblender.h"
#include "numerics/crange.h"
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

namespace NRadEngine {
CSpeedEvaluator::CSpeedEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_)
{
    blendamount = 0.5f;
    blend = 0;
    child = 0;
}
}

namespace NRadEngine {
void CSpeedEvaluator::Initialize(CBlender *blender, float minspeed, float maxspeed, CEvaluator *c, CSymbol64 name_)
{
    name = name_;
    blend = blender;
    speedrange.Set(minspeed, maxspeed);
    child = c;
}
}

namespace NRadEngine {
unsigned int CSpeedEvaluator::AdvanceUTime(__int64 elapsed, SAnimUpdateContext &context)
{
    if (flags.False(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    int newelapsed = static_cast<int>(CMath::Lerp(blendamount, speedrange.l, speedrange.h) * elapsed);
    unsigned int finished = child->AdvanceUTime(newelapsed, context);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->IsAlmostFinished());
    return finished;
}
}

namespace NRadEngine {
void CSpeedEvaluator::UpdateDeltaTransform(unsigned int flags_) {
    child->UpdateDeltaTransform(flags_);
    deltatransform = child->DeltaTransform();
}
}
namespace NRadEngine {
unsigned CSpeedEvaluator::Evaluate(CAnimEvalContext& a) { return child->Evaluate(a); }
}

namespace NRadEngine {
unsigned int CSpeedEvaluator::SetProgress(float progress, SAnimUpdateContext &context) {
    unsigned int result = child->SetProgress(progress, context);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}
namespace NRadEngine {
float CSpeedEvaluator::GetProgress() { return child->GetProgress(); }
}

namespace NRadEngine {
__int64 CSpeedEvaluator::GetUOverflow() { return child->GetUOverflow(); }
}

namespace NRadEngine {
void CSpeedEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
}

namespace NRadEngine {
unsigned __int64 CSpeedEvaluator::UpdateBlendedUDuration(unsigned int& reeval) {
    effectiveuduration = child->UpdateBlendedUDuration(reeval);
    if (flags.False(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    float rangeval = CMath::Lerp(blendamount, speedrange.l, speedrange.h);
    if (CMath::FuzzyCmpNE(rangeval, 0.0f, 4.76837158203125e-07f)) {
        float speedmodifier = 1.0f / rangeval;
        effectiveuduration = (int)(speedmodifier * effectiveuduration);
        return effectiveuduration;
    }
    return 0x7fffffff;
}
}

namespace NRadEngine {
float CSpeedEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum) {
    float phaselen = child->GetBlendedPhaseLength(phasenum);
    if (flags.False(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    float rangeval = CMath::Lerp(blendamount, speedrange.l, speedrange.h);
    float speedmodifier;
    if (CMath::FuzzyCmpNE(rangeval, 0.0f, 4.76837158203125e-07f))
        speedmodifier = 1.0f / rangeval;
    else
        return 0.0f;
    return phaselen * speedmodifier;
}
}

namespace NRadEngine {
void CSpeedEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
}

namespace NRadEngine {
CEvaluator* CSpeedEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
