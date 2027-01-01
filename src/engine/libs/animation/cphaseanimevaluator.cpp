#include "animation/cphaseanimevaluator.h"
#include "animation/canimevaluator.h"
#include "animation/cevaluator.h"
#include "animation/data/animtreetypes.h"
#include "numerics/cmath.h"

namespace NRadEngine {
int CPhaseAnimEvaluator::Initialize(CSymbol64 animname_, const CSkeletonData &skeleton, CSymbol64 name_, const char *phasedata, unsigned __int64 phasecount)
{
    RAD_RETURN_ON_ERROR(CAnimEvaluator::Initialize(animname_, skeleton, name_));
    animphases.SetExternalReadOnly(phasedata, phasecount);
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhaseAnimEvaluator::AdvanceUTime(__int64 elapsed, SAnimUpdateContext &context)
{
    if (flags.True(0x10000))
        return 0;
    unsigned int result = CAnimEvaluator::AdvanceUTime(elapsed, context);
    __int64 uduration = UDuration();
    float progress = uduration == 0 ? 1.0f : (float)utime / (float)uduration;
    curphaseidx = GetPhaseIdxByAnimProgress(progress);
    return result;
}
}

namespace NRadEngine {
unsigned int CPhaseAnimEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    if (!flags.True(0x8000) || !animphases.Used())
        return CAnimEvaluator::SetProgress(newprogress, context);

    const SPhaseData &animphase = animphases[curphaseidx];
    float phaseprogress = newprogress * animphase.progdiff + animphase.progini;
    if (progcorrect > 1.1920929e-07f) {
        phaseprogress += progcorrect;
        progcorrect = 0.0f;
    }
    return CAnimEvaluator::SetProgress(phaseprogress, context);
}
}

namespace NRadEngine {
unsigned __int64 CPhaseAnimEvaluator::UpdateBlendedUDuration(unsigned int &reeval) {
    if (flags.True(0x8000) && animphases.Used()) {
        return animphases[curphaseidx].udur;
    }
    return CAnimEvaluator::UpdateBlendedUDuration(reeval);
}
}

namespace NRadEngine {
float CPhaseAnimEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum) {
    unsigned __int64 phaseidx = (phasenum - animphases[0].phasenum) % animphases.iused;
    return (float)animphases[phaseidx].udur * 0.000001f;
}
}

namespace NRadEngine {
unsigned __int64 CPhaseAnimEvaluator::AdvancePhase(unsigned __int64 numphasestoadvance, unsigned int useprogcorrect)
{
    if (!numphasestoadvance || !animphases.Used())
        return 0;

    curphaseidx += numphasestoadvance;
    if (curphaseidx < animphases.Used())
        return 0;

    if (Looping()) {
        unsigned __int64 numloops = curphaseidx / animphases.Used();
        curphaseidx -= numloops * animphases.Used();
        if (useprogcorrect)
            progcorrect += (float)numloops;
        return numloops;
    }

    curphaseidx = animphases.Used() - 1;
    return 0;
}
}

namespace NRadEngine {
void CPhaseAnimEvaluator::SetPhaseByAnimProgress(float progress)
{
    curphaseidx = GetPhaseIdxByAnimProgress(progress);
}
}

namespace NRadEngine {
float CPhaseAnimEvaluator::GetPhaseProgressByAnimProgress()
{
    if (!animphases.Used())
        return 0.0f;

    float progress = GetProgress();
    unsigned __int64 idx = GetPhaseIdxByAnimProgress();
    float phaseprogress = 0.0f;
    if (Looping() && progress < 1.1920929e-07f && idx == animphases.Used() - 1) {
        phaseprogress = 1.0f;
    } else {
        const SPhaseData &animphase = animphases[idx];
        phaseprogress = (progress - animphase.progini) / animphase.progdiff;
    }
    return CMath::Clamp(phaseprogress, 0.0f, 1.0f);
}
}

namespace NRadEngine {
unsigned __int64 CPhaseAnimEvaluator::GetPhaseNumByIdx(unsigned __int64 phaseidx) const {
    RAD_ASSERT(phaseidx < animphases.Used());
    return animphases[phaseidx].phasenum;
}

const SPhaseData &CPhaseAnimEvaluator::GetPhaseByIdx(unsigned __int64 phaseidx) const {
    RAD_ASSERT(phaseidx < animphases.Used());
    return animphases[phaseidx];
}
}

namespace NRadEngine {
void CPhaseAnimEvaluator::SetPhaseByNum(unsigned __int64 phasenum)
{
    curphaseidx = (phasenum - animphases[0].phasenum) % animphases.Used();
}
}

namespace NRadEngine {
unsigned __int64 CPhaseAnimEvaluator::GetPhaseIdxByAnimProgress() {
    if (InPhaseMode()) return curphaseidx;
    return GetPhaseIdxByAnimProgress(CAnimEvaluator::GetProgress());
}
}

namespace NRadEngine {
unsigned __int64 CPhaseAnimEvaluator::GetPhaseIdxByAnimProgress(float progress) const {
    RAD_ASSERT(animphases.Used() > 0 && (animphases.Used() == 1 || animphases[0].progfin < animphases.GetLast().progfin));
    unsigned __int64 idx = (unsigned __int64)-1;
    animphases.BinarySearch<SPhaseDataCompare>(progress, idx);
    if (idx >= animphases.Used())
        idx = animphases.Used() - 1;
    return idx;
}
}
