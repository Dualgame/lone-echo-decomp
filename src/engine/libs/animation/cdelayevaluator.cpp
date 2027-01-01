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
namespace NRadEngine {

}

namespace NRadEngine {
CDelayEvaluator::CDelayEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_), delay(0), startdelay(0), child(0)
{
}
}

namespace NRadEngine {
void CDelayEvaluator::Initialize(unsigned __int64 delay_, CEvaluator *c, CSymbol64 name_)
{
    name = name_;
    delay = delay_;
    startdelay = delay_;
    child = c;
}
}
namespace NRadEngine {
unsigned int CDelayEvaluator::AdvanceUTime(__int64 a, SAnimUpdateContext& b) {
    unsigned __int64 remaining = delay;
    if (remaining && (a <= 0 || (unsigned __int64)a <= remaining)) {
        unsigned __int64 left = remaining - a;
        delay = left < startdelay ? left : startdelay;
        flags.Clear(3);
        return 1;
    }
    unsigned int result = child->AdvanceUTime(a - remaining, b);
    delay = 0;
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->flags.True(2));
    return result;
}
}

namespace NRadEngine {
void CDelayEvaluator::UpdateDeltaTransform(unsigned int flags_) {
    child->UpdateDeltaTransform(flags_);
    deltatransform = child->DeltaTransform();
}
}

namespace NRadEngine {
unsigned int CDelayEvaluator::Evaluate(CAnimEvalContext &context) { return child->Evaluate(context); }
}
namespace NRadEngine {

}
namespace NRadEngine {
unsigned int CDelayEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    unsigned int reeval = 0;
    unsigned __int64 currduration = UpdateBlendedUDuration(reeval);
    float delayfactor = currduration ? (float)((double)startdelay / (double)currduration) : 0.0f;
    unsigned int result;
    if (newprogress >= delayfactor - 1.1920929e-07f)
    {
        newprogress = (newprogress - delayfactor) / (1.0f - delayfactor);
        delay = 0;
        result = child->SetProgress(newprogress, context);
        flags.SetTo(1, child->IsFinished());
        flags.SetTo(2, child->flags.True(2));
    }
    else
    {
        newprogress = 1.0f - (delayfactor - newprogress) / delayfactor;
        delay = (unsigned __int64)CMath::Round(newprogress * (float)startdelay);
        result = 1;
        flags.SetTo(1, 0);
        flags.SetTo(2, 0);
    }
    return result;
}
}

namespace NRadEngine {
float CDelayEvaluator::GetProgress() { return child->GetProgress(); }
}

namespace NRadEngine {
__int64 CDelayEvaluator::GetUOverflow() { return child->GetUOverflow(); }
}

namespace NRadEngine {
void CDelayEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
}
namespace NRadEngine {
unsigned __int64 CDelayEvaluator::UpdateBlendedUDuration(unsigned& a) { return child->UpdateBlendedUDuration(a) + startdelay; }
}

namespace NRadEngine {
void CDelayEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
}

namespace NRadEngine {
CEvaluator *CDelayEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
