#include "engine/libs/animation/cphaseblendutil.h"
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
#include "animation/crootevaluator.h"
#include <float.h>
namespace NRadEngine {

}
namespace NRadEngine {
void CPhaseBlendUtil::UpdateBlendProg()
{
    blendprog = (macrophaseprog - iniphaseprog) * macrophaseprogratio;

    if (blendtime > 0)
    {
        blendprog = (float)curtime / (float)blendtime;
    }

    blendprog = CMath::Clamp<float>(blendprog, 0.0f, 1.0f);
}
}

namespace NRadEngine {
CPhaseAnimEvaluator *CPhaseBlendUtil::GetPhaseEval(CRootEvaluator *root, CSymbol64 anim)
{
    CEvaluator *eval = root->GetEvaluatorByName(anim, eEvalTypePhaseAnim, root->ParentTree());
    if (!eval || eval->ParentTree() != root->ParentTree())
        return 0;
    return static_cast<CPhaseAnimEvaluator *>(eval);
}
}

NRadEngine::CPhaseBlendUtil::CPhaseBlendUtil() : numphases(0xffffffffffffffff), iniphasenum(0xffffffffffffffff), curphase(0xffffffffffffffff), blendprog(0.0f), iniphaseprog(0.0f), macrophaseprog(0.0f), macrophaseprogratio(0.0f), uoverflow(-1), finished(0) {}
namespace NRadEngine {
CPhaseBlendUtil::~CPhaseBlendUtil() {}
}
namespace NRadEngine {

}

namespace NRadEngine {

unsigned int CPhaseBlendUtil::Prepare(CRootEvaluator *lhs, CRootEvaluator *rhs, CSymbol64 lhsrefanim, SAnimUpdateContext &context,
                                      unsigned __int64 numtransphases, unsigned __int64 ublendtime)
{
    RAD_ASSERT(lhs != 0 && rhs != 0);
    RAD_ASSERT(lhsrefanim != kEmptySymbol);
    lhs->SetChildPhase(1);
    CPhaseAnimEvaluator *phaseeval = GetPhaseEval(lhs, lhsrefanim);
    if (!phaseeval)
        return 0;
    phaseeval->RemoveFromLookup();
    const unsigned __int64 iniphaseidx = phaseeval->GetPhaseIdxByAnimProgress();
    iniphasenum = phaseeval->animphases[iniphaseidx].phasenum;
    numphases = phaseeval->animphases.Used() - iniphaseidx;
    curtime = 0;
    blendtime = 0;
    if (phaseeval->Looping() || (numtransphases > 0 && numtransphases < numphases)) {
        numphases = numtransphases;
        if (numphases == 0) {
            blendtime = ublendtime;
            RAD_ASSERT(blendtime > 0);
        }
    }
    iniphaseprog = phaseeval->GetPhaseProgressByAnimProgress();
    macrophaseprog = iniphaseprog;
    macrophaseprogratio = 1.0f / ((float)numphases - iniphaseprog);
    curphase = 0;
    blendprog = 0.0f;
    SetInPhaseMode(rhs, 1, iniphasenum, 0, 0, 0, 0);
    SetInPhaseMode(lhs, 1, (unsigned __int64)-1, 1, 0, 0, 0);
    TimeStep(0.0f, lhs, rhs, context);
    rhs->ResetDeltaTransform();
    return 1;
}
}

namespace NRadEngine {
void CPhaseBlendUtil::TimeStep(float dt, CRootEvaluator *lhs, CRootEvaluator *rhs, SAnimUpdateContext &context)
{
    if (finished)
        return;
    RAD_ASSERT(lhs != 0 && rhs != 0);
    float curphaseprogdelta = 0.0f;
    curtime += (unsigned __int64)(dt * 1000000.0f);
    while (dt > FLT_EPSILON) {
        const float curphasedur = GetPhaseDur(iniphasenum + curphase, blendprog, lhs, rhs);
        curphaseprogdelta = dt / curphasedur;
        const float nextphaseboundary = (float)(curphase + 1);
        if (macrophaseprog + curphaseprogdelta > nextphaseboundary - FLT_EPSILON) {
            dt = (curphaseprogdelta - (nextphaseboundary - macrophaseprog)) * curphasedur;
            if (dt < FLT_EPSILON) {
                dt = 0.0f;
                curphaseprogdelta = 0.0f;
            }
            macrophaseprog = nextphaseboundary;
            ++curphase;
            if (curphase == numphases && numphases > 0) {
                finished = 1;
                curphaseprogdelta = 0.0f;
                break;
            }
            AdvancePhase(rhs, 1);
            UpdateBlendProg();
        } else {
            dt = 0.0f;
        }
    }
    if (curtime >= blendtime && blendtime > 0)
        finished = 1;
    if (finished) {
        blendprog = 1.0f;
        if (numphases > 0) {
            rhs->SetProgress(1.0f, context);
            uoverflow = (__int64)(dt * 1000000.0f);
        } else {
            macrophaseprog += curphaseprogdelta;
            UpdateBlendProg();
            rhs->SetProgress(CMath::Clamp<float>(macrophaseprog - CMath::Floor(macrophaseprog), 0.0f, 1.0f), context);
            uoverflow = 0;
        }
    } else {
        macrophaseprog += curphaseprogdelta;
        UpdateBlendProg();
        rhs->SetProgress(CMath::Clamp<float>(macrophaseprog - CMath::Floor(macrophaseprog), 0.0f, 1.0f), context);
    }
}
}

namespace NRadEngine {
void CPhaseBlendUtil::BlendTimeStep(float dt)
{
    if (!finished)
        curtime += (unsigned __int64)(dt * 1000000.0f);
}
}
namespace NRadEngine {
float CPhaseBlendUtil::GetPhaseDur(const unsigned __int64 phasenum, const float blend, CRootEvaluator *lhs, CRootEvaluator *rhs)
{
    RAD_ASSERT(lhs != 0 && rhs != 0);
    float lhscurphasedur = lhs->GetBlendedPhaseLength(phasenum);
    float rhscurphasedur = rhs->GetBlendedPhaseLength(phasenum);
    return CMath::Lerp(blend, lhscurphasedur, rhscurphasedur);
}
}

namespace NRadEngine {
void CPhaseBlendUtil::SyncAdvancePhase(unsigned __int64 phases)
{
    if (finished)
        return;
    curphase += phases;
    macrophaseprog = (float)curphase;
    if ((curphase >= numphases && numphases > 0) || (curtime >= blendtime && blendtime > 0)) {
        finished = 1;
        blendprog = 1.0f;
    } else {
        UpdateBlendProg();
    }
}
}

namespace NRadEngine {
void CPhaseBlendUtil::SyncMacroPhaseProgress(float newphaseprogress)
{
    if (!finished) {
        macrophaseprog = (float)curphase + newphaseprogress;
        UpdateBlendProg();
    }
}
}

namespace NRadEngine {

void CPhaseBlendUtil::AdvancePhase(CEvaluator *root, unsigned __int64 phases)
{
    if (phases == 0)
        return;
    for (CEvaluatorIterator iter(root); iter.Instance(); ++iter) {
        if (iter.Instance()->EvaluatorType() == eEvalTypeRoot) {
            CRootEvaluator *rooteval = static_cast<CRootEvaluator *>(iter.Instance());
            if (rooteval->ChildPhase())
                rooteval->phaseblendutil.SyncAdvancePhase(phases);
        }
        if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnim) {
            CPhaseAnimEvaluator *phaseeval = static_cast<CPhaseAnimEvaluator *>(iter.Instance());
            phaseeval->AdvancePhase(phases, 1);
        }
    }
}
}

namespace NRadEngine {
void CPhaseBlendUtil::SetInPhaseMode(CEvaluator *root, unsigned int inphasemode, unsigned __int64 iniphasenum, unsigned int noadvance,
                                     unsigned int childphase, unsigned int invertclock, unsigned int skipanims)
{
    for (CEvaluatorIterator iter(root); iter.Instance(); ++iter) {
        if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnim && !skipanims) {
            CPhaseAnimEvaluator *phaseeval = static_cast<CPhaseAnimEvaluator *>(iter.Instance());
            if (phaseeval->InPhaseMode() != inphasemode)
                phaseeval->SetInPhaseMode(inphasemode);
            if (inphasemode && iniphasenum != (unsigned __int64)-1)
                phaseeval->SetPhaseByNum(iniphasenum);
            phaseeval->SetNoAdvanceUTime(noadvance);
        } else if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnimClock) {
            CPhaseAnimClockEvaluator *phaseclockeval = static_cast<CPhaseAnimClockEvaluator *>(iter.Instance());
            if (invertclock) {
                if (phaseclockeval->InPhaseMode() == inphasemode)
                    phaseclockeval->SetInPhaseMode(!inphasemode);
            } else {
                if (phaseclockeval->InPhaseMode() != inphasemode)
                    phaseclockeval->SetInPhaseMode(inphasemode);
            }
        } else if (iter.Instance()->EvaluatorType() == eEvalTypeRoot && childphase) {
            CRootEvaluator *rooteval = static_cast<CRootEvaluator *>(iter.Instance());
            if (rooteval->ChildPhase() != inphasemode)
                rooteval->SetChildPhase(inphasemode);
        }
    }
}
}
