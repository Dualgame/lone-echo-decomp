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
#include "animation/csyncevaluator.h"

namespace NRadEngine {
unsigned int CSyncEvaluator::RefreshSyncToEvaluator()
{
    if (syncto.Valid())
        return 1;

    syncto = GetEvaluatorByName(synctoname, (EEvalType)synctotype, 0);
    return syncto.Valid();
}
}

namespace NRadEngine {
unsigned int CSyncEvaluator::RefreshPhaseSyncToEvaluator()
{
    if (!syncto.Valid())
        return 0;

    unsigned int refresh = 0;
    if (synctoattach.Valid()) {
        const unsigned __int64 cursynctoattachchangetag = synctoattach->Attachment().ChangeTag();
        if (lastsynctoattachchangetag != cursynctoattachchangetag) {
            lastsynctoattachchangetag = cursynctoattachchangetag;
            synctoattach = 0;
            phasesyncto = 0;
            refresh = 1;
        }
    } else {
        refresh = 1;
    }

    if (refresh) {
        CEvaluatorIterator iter(syncto.Instance());
        while (iter.Instance()) {
            if (iter.Instance()->EvaluatorType() == eEvalTypeAttachment) {
                CAttachmentEvaluator *attacheval = static_cast<CAttachmentEvaluator *>(iter.Instance());
                synctoattach = attacheval;
                lastsynctoattachchangetag = attacheval->Attachment().ChangeTag();
            } else if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnim) {
                CPhaseAnimEvaluator *phaseeval = static_cast<CPhaseAnimEvaluator *>(iter.Instance());
                phasesyncto = phaseeval;
                if (phasesyncto->InPhaseMode())
                    lastphasenum = phasesyncto->CurPhaseNum();
                break;
            }
            ++iter;
        }
    }

    if (childattach.Valid()) {
        const unsigned __int64 curchildattachchangetag = childattach->Attachment().ChangeTag();
        if (lastchildattachchangetag != curchildattachchangetag) {
            unsigned int childhasphaseevals = 0;
            CEvaluatorIterator iter(childattach.Instance());
            while (iter.Instance()) {
                if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnim) {
                    childhasphaseevals = 1;
                    break;
                }
                ++iter;
            }
            SetChildHasPhaseEvals(childhasphaseevals);

            if (ChildHasPhaseEvals() && syncto.Valid() && phasesyncto.Valid() && phasesyncto->InPhaseMode()) {
                const unsigned __int64 curphasenum = phasesyncto->CurPhaseNum();
                CPhaseBlendUtil::SetInPhaseMode(child, 1, curphasenum, 1, 1, 1, 0);
                lastphasenum = curphasenum;
            }
            lastchildattachchangetag = curchildattachchangetag;
        }
        if (!childattach->Attachment().GetTree())
            return 0;
    }
    return 0;
}
}

namespace NRadEngine {
void CSyncEvaluator::UpdatePhaseSync(SAnimUpdateContext &context)
{
    if (!SupportPhaseSync())
        return;

    RefreshPhaseSyncToEvaluator();
    if (ChildHasPhaseEvals() && syncto.Valid() && phasesyncto.Valid() && phasesyncto->InPhaseMode()) {
        const unsigned __int64 curphasenum = phasesyncto->CurPhaseNum();
        if (!InPhaseMode()) {
            CPhaseBlendUtil::SetInPhaseMode(child, 1, curphasenum, 1, 1, 1, 0);
            SetInPhaseMode(1);
            lastphasenum = curphasenum;
        } else if (lastphasenum != curphasenum) {
            CPhaseBlendUtil::AdvancePhase(child, 1);
            lastphasenum = curphasenum;
        }
    } else if (InPhaseMode()) {
        if (ChildHasPhaseEvals())
            CPhaseBlendUtil::SetInPhaseMode(child, 0, (unsigned __int64)-1, 0, 1, 1, 1);
        SetInPhaseMode(0);
        child->AdvanceUTime(0, context);
    }
}
}

namespace NRadEngine {
CSyncEvaluator::CSyncEvaluator(const CEvaluatorInit &init_) :
    CEvaluator(init_),
    child(0),
    syncto(0),
    phasesyncto(0),
    childattach(),
    synctoattach(0),
    synctoname(kEmptySymbol),
    synctotype((unsigned int)-1),
    padding(0),
    lastphasenum((unsigned __int64)-1),
    lastchildattachchangetag((unsigned __int64)-1),
    lastsynctoattachchangetag((unsigned __int64)-1)
{
}
}

namespace NRadEngine {
CSyncEvaluator::~CSyncEvaluator() { child->~CEvaluator(); }
}

namespace NRadEngine {
void CSyncEvaluator::Initialize(unsigned int synctotype_, CSymbol64 synctoname_, CEvaluator *child_, unsigned int supportphasesync)
{
    synctotype = synctotype_;
    synctoname = synctoname_;
    child = child_;

    if (supportphasesync) {
        CEvaluatorIterator iter(child);
        while (iter.Instance()) {
            if (iter.Instance()->EvaluatorType() == eEvalTypePhaseAnim) {
                SetChildHasPhaseEvals(1);
                break;
            } else if (iter.Instance()->EvaluatorType() == eEvalTypeAttachment) {
                RAD_ASSERT(!childattach.Valid());
                CAttachmentEvaluator *attacheval = static_cast<CAttachmentEvaluator *>(iter.Instance());
                childattach = attacheval;
                lastchildattachchangetag = attacheval->Attachment().ChangeTag();
            }
            ++iter;
        }
    }
    flags.SetTo(0x100, ChildHasPhaseEvals() || childattach.Valid());
}
}

namespace NRadEngine {
unsigned int CSyncEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context)
{
    unsigned int result = child->AdvanceUTime(uelapsed, context);
    RefreshSyncToEvaluator();
    UpdatePhaseSync(context);

    if (syncto.Valid()) {
        float newprogress = 0.0f;
        __int64 newoverflow = 0;
        if (ChildHasPhaseEvals()) {
            if (phasesyncto.Valid() && phasesyncto->InPhaseMode()) {
                newprogress = phasesyncto->GetPhaseProgressByAnimProgress();
                newoverflow = phasesyncto->GetUOverflow();
                result |= child->SetProgress(newprogress, context);
            }
        } else {
            newprogress = syncto->GetProgress();
            newoverflow = syncto->GetUOverflow();
            result |= child->SetProgress(newprogress, context);
        }
        child->SetUOverflow(newoverflow);
    }

    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->IsAlmostFinished());
    return result;
}
}

namespace NRadEngine {
void CSyncEvaluator::UpdateDeltaTransform(unsigned a) {
    child->UpdateDeltaTransform(a);
    *(CTransfQ*)((char*)this + 0x30) = *(CTransfQ*)((char*)child + 0x30);
}
}

namespace NRadEngine {
unsigned CSyncEvaluator::Evaluate(CAnimEvalContext& a) { return child->Evaluate(a); }
}

namespace NRadEngine {
unsigned int CSyncEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    RefreshSyncToEvaluator();
    UpdatePhaseSync(context);

    __int64 newoverflow = 0;
    if (syncto.Valid()) {
        if (ChildHasPhaseEvals() && phasesyncto.Valid() && phasesyncto->InPhaseMode()) {
            newprogress = phasesyncto->GetPhaseProgressByAnimProgress();
            newoverflow = phasesyncto->GetUOverflow();
        } else {
            newprogress = syncto->GetProgress();
            newoverflow = syncto->GetUOverflow();
        }
    }

    const unsigned int result = child->SetProgress(newprogress, context);
    child->SetUOverflow(newoverflow);
    flags.SetTo(1, child->IsFinished());
    flags.SetTo(2, child->IsAlmostFinished());
    return result;
}
}

namespace NRadEngine {
void CSyncEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
}

namespace NRadEngine {
CEvaluator* CSyncEvaluator::Child(unsigned __int64 i) { return i == 0 ? child : 0; }
}
