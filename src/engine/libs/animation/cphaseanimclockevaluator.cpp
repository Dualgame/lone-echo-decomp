#include "engine/libs/animation/cphaseanimclockevaluator.h"
#include "engine/libs/animation/cphaseanimevaluator.h"
namespace NRadEngine {
float CPhaseAnimClockEvaluator::GetProgress() {
    if (InPhaseMode()) {
        for (CEvaluatorIterator iter(child); iter.Instance(); ++iter) {
            CEvaluator *eval = iter.Instance();
            if (eval->EvaluatorType() == 0x16) {
                CPhaseAnimEvaluator *phaseeval = static_cast<CPhaseAnimEvaluator *>(iter.Instance());
                return phaseeval->GetPhaseProgressByAnimProgress();
            }
        }
        RAD_ASSERT(false);
    }
    return CAnimClockEvaluator::GetProgress();
}
}

#include "engine/libs/animation/cphaseanimclockevaluator.h"
#include "engine/libs/animation/cphaseanimevaluator.h"
#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
unsigned int CPhaseAnimClockEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context)
{
    unsigned int result = 0;
    UpdateBlendedUDuration(result);
    __int64 newuduration = effectiveuduration;
    if (uduration == 0)
        uduration = newuduration;
    if (uduration == 0)
        return 0;
    const float scale = (float)newuduration / (float)uduration;
    __int64 newtime = (__int64)((float)curutime * scale);
    newtime += uelapsed;
    const unsigned int looping = Looping();
    __int64 numloops = 0;
    if (uelapsed > 0 && newtime >= newuduration) {
        uoverflow += newtime - newuduration;
        if (looping) {
            numloops = newtime / newuduration;
            newtime = newtime % newuduration;
        } else {
            newtime = newuduration;
        }
    }
    if (uelapsed < 0 && newtime < 0) {
        uoverflow += -newtime;
        if (looping) {
            numloops = newtime / newuduration;
            while (newtime < 0)
                newtime += newuduration;
        } else {
            newtime = 0;
        }
    }
    if (InPhaseMode() && (uoverflow != 0 || numloops > 0)) {
        CEvaluatorIterator iter(child);
        while (iter.Instance()) {
            if (iter.Instance()->EvaluatorType() == (EEvalType)0x16) {
                CPhaseAnimEvaluator *phaseeval = static_cast<CPhaseAnimEvaluator *>(iter.Instance());
                phaseeval->AdvancePhase(1, 0);
            }
            ++iter;
        }
        unsigned int reeval = 0;
        UpdateBlendedUDuration(reeval);
        flags.Set(0x100);
        newtime = uoverflow;
        newuduration = effectiveuduration;
        const float progress = (float)uoverflow / (float)effectiveuduration;
        uoverflow = 0;
        result = SetProgress(progress, context);
        flags.Clear(0x100);
    } else {
        float progress = 0.0f;
        if (uelapsed != 0) {
            if (uelapsed > 0)
                progress = (float)newtime / (float)newuduration + 1.0f * (float)numloops;
            else if (uelapsed < 0)
                progress = (float)(newuduration - newtime) / (float)newuduration * -1.0f + 1.0f * (float)numloops;
            result = child->SetProgress(progress, context) || result;
        }
    }
    uduration = newuduration;
    curutime = newtime;
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->IsAlmostFinished());
    return result;
}
}
