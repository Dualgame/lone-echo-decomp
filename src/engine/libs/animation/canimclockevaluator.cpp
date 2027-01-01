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
CAnimClockEvaluator::CAnimClockEvaluator(const CEvaluatorInit &init_) : CEvaluator(init_)
{
    uduration = 0;
    curutime = 0;
    child = 0;
}
}

namespace NRadEngine {
CAnimClockEvaluator::~CAnimClockEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
void CAnimClockEvaluator::Initialize(CEvaluator *c, CSymbol64 name_)
{
    name = name_;
    child = c;
}
}

namespace NRadEngine {
unsigned int CAnimClockEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context)
{
    unsigned int result = 0;
    UpdateBlendedUDuration(result);
    __int64 newuduration = effectiveuduration;
    if (!uduration)
        uduration = newuduration;
    if (!uduration) {
        result = child->SetProgress(0.0f, context) || result;
        return result;
    }
    float ratio = (float)newuduration / (float)uduration;
    __int64 newtime = (__int64)((float)curutime * ratio) + uelapsed;
    unsigned int looping = Looping();
    __int64 numloops = 0;
    if (uelapsed > 0 && newtime >= newuduration) {
        if (looping) {
            numloops = newtime / newuduration;
            newtime = newtime % newuduration;
        } else {
            uoverflow += newtime - newuduration;
            newtime = newuduration;
        }
    }
    if (uelapsed < 0 && newtime < 0) {
        if (looping) {
            numloops = newtime / newuduration;
            while (newtime < 0)
                newtime += newuduration;
        } else {
            uoverflow += -newtime;
            newtime = 0;
        }
    }
    float progress = 0.0f;
    if (uelapsed) {
        if (uelapsed > 0)
            progress = (float)newtime / (float)newuduration + (float)numloops * 1.0f;
        else if (uelapsed < 0)
            progress = (float)(newuduration - newtime) / (float)newuduration * -1.0f + (float)numloops * 1.0f;
        result = child->SetProgress(progress, context) || result;
    }
    uduration = newuduration;
    curutime = newtime;
    flags.SetTo(1, child->IsFinished(), 0);
    flags.SetTo(2, child->flags.True(2), 0);
    return result;
}
}

namespace NRadEngine {
void CAnimClockEvaluator::UpdateDeltaTransform(unsigned int flags_) {
    child->UpdateDeltaTransform(flags_);
    deltatransform = child->DeltaTransform();
}
}

namespace NRadEngine {
unsigned CAnimClockEvaluator::Evaluate(CAnimEvalContext& a) { return child->Evaluate(a); }
void CAnimClockEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
CEvaluator* CAnimClockEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
