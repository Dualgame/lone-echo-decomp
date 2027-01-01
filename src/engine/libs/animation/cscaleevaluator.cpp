#include "animation/cscaleevaluator.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/cblender.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
CScaleEvaluator::CScaleEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_)
{
    blendamount = 1.0f;
    blend = 0;
    child = 0;
}
}

namespace NRadEngine {
void CScaleEvaluator::Initialize(CBlender *blender, float minscale, float maxscale, CEvaluator *c, CSymbol64 name_)
{
    name = name_;
    blend = blender;
    scalerange.Set(minscale, maxscale);
    child = c;
    blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 1.0f;
}
}
namespace NRadEngine {
unsigned int CScaleEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    unsigned int result = child->AdvanceUTime(a, b);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}
namespace NRadEngine {
void CScaleEvaluator::UpdateDeltaTransform(unsigned int flags_) {
    child->UpdateDeltaTransform(flags_);
    deltatransform = child->DeltaTransform();
}
}

namespace NRadEngine {
unsigned int CScaleEvaluator::Evaluate(CAnimEvalContext &context) {
    unsigned int result = child->Evaluate(context);
    if (flags.False(4))
        blendamount = blend ? CMath::Clamp(blend->Evaluate(), 0.0f, 1.0f) : 1.0f;
    float scale = CMath::Lerp(blendamount, scalerange.l, scalerange.h);
    if (CMath::FuzzyCmpNE(1.0f, scale, 4.76837158e-07f)) {
        context.cmdbuffer.ScaleTransforms().scale = scale;
        result = 1;
    }
    return result;
}
}

namespace NRadEngine {
unsigned int CScaleEvaluator::SetProgress(float progress, SAnimUpdateContext &context) {
    unsigned int result = child->SetProgress(progress, context);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
float CScaleEvaluator::GetProgress() { return child->GetProgress(); }
__int64 CScaleEvaluator::GetUOverflow() { return child->GetUOverflow(); }
void CScaleEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
unsigned __int64 CScaleEvaluator::UpdateBlendedUDuration(unsigned& a) { return child->UpdateBlendedUDuration(a); }
void CScaleEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
CEvaluator* CScaleEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
