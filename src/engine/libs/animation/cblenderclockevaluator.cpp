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
#include "animation/cblender.h"
namespace NRadEngine {
}

namespace NRadEngine {
CBlenderClockEvaluator::CBlenderClockEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_), blendamount(0.5f), blend(0), child(0)
{
}
}

namespace NRadEngine {
void CBlenderClockEvaluator::Initialize(CBlender *blender, CEvaluator *c, CSymbol64 name_)
{
    name = name_;
    blend = blender;
    child = c;
}
}

namespace NRadEngine {
unsigned int CBlenderClockEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    if ((~(flags.flags[0] >> 2)) & 1)
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 0.5f;
    unsigned int result = child->SetProgress(blendamount, b);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}

namespace NRadEngine {
void CBlenderClockEvaluator::UpdateDeltaTransform(unsigned int flags_) {
    child->UpdateDeltaTransform(flags_);
    deltatransform = child->DeltaTransform();
}
unsigned int CBlenderClockEvaluator::Evaluate(CAnimEvalContext &context) { return child->Evaluate(context); }
unsigned int CBlenderClockEvaluator::SetProgress(float, ::NRadEngine::SAnimUpdateContext &) { return 0; }
float CBlenderClockEvaluator::GetProgress() { return child->GetProgress(); }
__int64 CBlenderClockEvaluator::GetUOverflow() { return child->GetUOverflow(); }
void CBlenderClockEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
unsigned __int64 CBlenderClockEvaluator::UpdateBlendedUDuration(unsigned& a) { return effectiveuduration = child->UpdateBlendedUDuration(a); }
float CBlenderClockEvaluator::GetBlendedPhaseLength(unsigned __int64 a) { return child->GetBlendedPhaseLength(a); }
void CBlenderClockEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
CEvaluator *CBlenderClockEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
