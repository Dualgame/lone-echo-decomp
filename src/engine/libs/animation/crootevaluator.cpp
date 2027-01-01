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
#include "animation/crootevaluator.h"
#include "animation/canimtree.h"
#include "animation/ctransitionmanager.h"
#include "animation/crootevaluator.h"
#include "engine/libs/animation/canimtree.h"
#include "numerics/ctransf.h"
#include "numerics/c3vector.h"
#include "animation/canimsamplemask.h"
#include "numerics/cquaternion.h"
#include "animation/canimcommandbuffer.h"
#include "animation/data/animtypes.h"
#include "animation/data/poseutils.h"
#include "animation/data/skeletontypes.h"
#include "numerics/cmathutil.h"
#include "presence/cpresencefactory.h"

namespace NRadEngine {

void CRootEvaluator::PruneExcessTransitions(CRootEvaluator *root, unsigned __int64 count)
{
    static const unsigned __int64 kMaxTransCount = 5;
    if (!root || !count)
        return;
    unsigned __int64 rootcount = 0;
    CRootEvaluator *nextroot = root;
    while (nextroot) {
        rootcount++;
        if (rootcount >= kMaxTransCount - count) {
            nextroot->KillTransition();
            break;
        }
        CEvaluator *attach = nextroot->Attachment();
        if (attach && attach->EvaluatorType() != 24)
            break;
        nextroot = static_cast<CRootEvaluator *>(attach);
    }
}
void CRootEvaluator::KillTransition()
{
    if (mode == eAttachNone)
        return;
    CAnimTree *t = attachment.GetTree();
    if (t)
        t->Kill();
    mode = eAttachNone;
    samplemask.SetEnabled(0);
}

}
namespace NRadEngine {
CRootEvaluator::CRootEvaluator(const CEvaluatorInit &init_) :
    CEvaluator(init_),
    treename(-1LL),
    treeanimset(-1LL),
    phaseblendutil(),
    anchor(0),
    attachment(),
    transattach(),
    child(0),
    samplemask(),
    refsamplemask(),
    posttransform(C3Vector(0.0f), CQuaternion(), 1.0f)
{
}
}

namespace NRadEngine {
CRootEvaluator::~CRootEvaluator()
{
    child->~CEvaluator();
    RemoveFromLookup();
}
}

namespace NRadEngine {
void CRootEvaluator::Initialize(CEvaluator *child_, const CSkeletonData &skeleton, char *smaskmem, char *rmaskmem)
{
    child = child_;
    mode = (EAttachmentMode)0;
    blendamount = 0.0f;
    utime = 0;
    udurationin = 0;
    udurationout = 0;
    smoothin = 0.0f;
    smoothout = 0.0f;
    anchor = 0;
    posttransjoint = -1;
    samplemask.Initialize(smaskmem, &skeleton);
    refsamplemask.Initialize(rmaskmem, &skeleton);
}
void CRootEvaluator::AttachTo(CAttachment *anchor_)
{
    anchor = anchor_;
}
}

namespace NRadEngine {
void CRootEvaluator::TransitionFrom(CTarget tree, const STransitionParms &tparms, CAnimSampleMask *mask, CTarget transtree)
{
    udurationin = tparms.udurationin;
    udurationout = tparms.udurationout;
    smoothin = tparms.smoothin;
    smoothout = tparms.smoothout;
    blendcurvep = tparms.blendcurvep;
    blendcurves = tparms.blendcurves;
    transoffset = 0;
    CAnimTree *transt = prcast_<CAnimTree>(transtree.Target_());
    if (transt) {
        unsigned int reeval;
        transt->Root()->UpdateBlendedUDuration(reeval);
        flags.SetTo(0x800, tparms.forcetransdelta);
        if (tparms.transmode == eAnimationSingle && tparms.udurationin == (unsigned __int64)-1) {
            transoffset = transt->Root()->GetPrimary()->CurrentUTime();
            unsigned __int64 dur = transt->Root()->GetEffectiveUDuration() - transoffset;
            udurationin = dur / 2;
            udurationout = dur - udurationin;
        }
    }
    CAnimTree *t = prcast_<CAnimTree>(tree.Target_());
    unsigned __int64 prevudurationout = 0;
    if (t) {
        CRootEvaluator *prevroot = t->Root();
        if (prevroot && !tparms.ignoretransout && tparms.transmode != eAnimationSingle && tparms.transmode != eAnimationLoop)
            prevudurationout = prevroot->UDurationOut();
        if (prevroot) {
            PruneExcessTransitions(prevroot, 1);
            prevroot->SetUseRealTrans(1);
        }
    }
    udurationin = CMath::Max(udurationin, prevudurationout);
    if (mask) {
        samplemask.SetEnabled(1);
        samplemask.Copy(*mask);
    } else {
        samplemask.SetEnabled(0);
    }
    if (udurationin || tparms.transmode != eLinear) {
        mode = eAttachTransition;
        transmode = tparms.transmode;
        numtransphasesinv = tparms.numtransphasesinv;
        numphasesinv = tparms.numphasesinv;
        if (t)
            attachment.Set(t);
        if (!t && transmode != eAnimationSingle && transmode != eAnimationLoop)
            mode = eAttachNone;
        CAnimTree *attacht = attachment.GetTree();
        if (attacht && tparms.transmode == eNewPhase) {
            SAnimUpdateContext context;
            if (!phaseblendutil.Prepare(attacht->Root(), this, tparms.phaseblendlhs, context, tparms.numtransphases, tparms.udurationin))
                transmode = eLinear;
        }
        transattach.Set(transtree);
    } else if (t) {
        t->Kill();
        RAD_ASSERT(transtree.Target_() == 0);
    }
}

unsigned int CRootEvaluator::AdvanceUTime(__int64 uelapsed, SAnimUpdateContext &context)
{
    if (NoSelfUpdate())
        uelapsed = 0;
    CAnimTree *t = attachment.GetTree();
    CAnimTree *transt = transattach.GetTree();
    unsigned int result = 0;
    CRootEvaluator *lhs = t ? t->Root() : 0;
    CRootEvaluator *chs = transt ? transt->Root() : 0;
    CEvaluator *rhs = child;
    if (mode == eAttachNone) {
        if (!ChildPhase())
            result = child->AdvanceUTime(uelapsed, context);
    } else {
        if (UseRealTrans() && (transmode == eLinear || transmode == eDelayedLinear || transmode == eAnimationSingle || transmode == eAnimationLoop))
            utime += context.realelapsed;
        else
            utime += uelapsed;
        float val = 0.0f;
        if (transmode == eLinear || transmode == ePhase) {
            val = (float)CMath::Clamp<__int64>(utime, 0, udurationin) / (float)udurationin;
        } else if (transmode == eDelayedLinear) {
            unsigned __int64 delaytime = udurationout;
            if (delaytime == 0 && lhs) {
                unsigned int reeval;
                delaytime = lhs->UpdateBlendedUDuration(reeval);
                if (delaytime >= udurationin)
                    delaytime -= udurationin;
                else
                    delaytime = udurationin;
            }
            if (utime < delaytime)
                val = 0.0f;
            else
                val = (float)CMath::Clamp<__int64>(utime - delaytime, 0, udurationin) / (float)udurationin;
        } else if (transmode == eAnimationSingle) {
            unsigned __int64 effudur = chs->GetEffectiveUDuration() - transoffset;
            if (utime <= udurationin)
                val = (float)utime / (float)udurationin - 1.0f;
            else if (utime > effudur - udurationout)
                val = (float)(utime - (effudur - udurationout)) / (float)udurationout;
            else
                val = 0.0f;
        } else if (transmode == eAnimationLoop) {
            if (utime <= udurationin)
                val = (float)utime / (float)udurationin - 1.0f;
            else
                val = (float)(utime - udurationin) / (float)(udurationin + udurationout);
        } else if (transmode == eNewPhase) {
            if (!ChildPhase())
                phaseblendutil.TimeStep((float)uelapsed * 1e-6f, lhs, this, context);
            else
                phaseblendutil.BlendTimeStep((float)uelapsed * 1e-6f);
            lhs->AdvanceUTime(uelapsed, context);
            val = phaseblendutil.BlendProg();
        }
        val = CMath::Clamp<float>(val, -1.0f, 1.0f);
        blendamount = val;
        if (CMath::FuzzyCmpNE(smoothin, 0.0f, 4.76837158e-07f) || CMath::FuzzyCmpNE(smoothout, 0.0f, 4.76837158e-07f))
            blendamount = CMathUtil::accelstep_(blendamount, 0.0f, smoothin, 1.0f - smoothout, 1.0f);
        if (blendamount == 1.0f) {
            if (t)
                t->Kill();
            if (transt)
                transt->Kill();
            if (!ChildPhase()) {
                if (transmode == eNewPhase) {
                    RAD_ASSERT(phaseblendutil.Finished());
                    uelapsed = phaseblendutil.UOverflow();
                    rhs->SetFlag(0x20, 1);
                    rhs->AdvanceUTime(uelapsed, context);
                    rhs->SetFlag(0x20, 0);
                } else {
                    rhs->AdvanceUTime(uelapsed, context);
                }
            }
        } else if (transmode == ePhase) {
            unsigned int reeval = 0;
            float transphasetime = (float)udurationin * 1e-6f * numtransphasesinv;
            float rhsphasetime = (float)rhs->UpdateBlendedUDuration(reeval) * 1e-6f * numphasesinv;
            float ratio = 0.0f;
            if (rhsphasetime > 1.1920929e-07f)
                ratio = transphasetime / rhsphasetime;
            lhs->AdvanceUTime((__int64)((float)uelapsed * CMath::Lerp(blendamount, 1.0f, ratio)), context);
            rhs->AdvanceUTime((__int64)((float)uelapsed * CMath::Lerp(blendamount, 1.0f / ratio, 1.0f)), context);
        } else if (transmode != eNewPhase) {
            if (lhs)
                lhs->AdvanceUTime(uelapsed, context);
            if (chs) {
                if (UseRealTrans())
                    chs->AdvanceUTime(context.realelapsed, context);
                else
                    chs->AdvanceUTime(uelapsed, context);
            }
            rhs->AdvanceUTime(uelapsed, context);
        }
        result = 1;
    }
    if (mode == eAttachNone) {
        flags.SetTo(1, rhs->IsFinished());
        flags.SetTo(2, rhs->IsAlmostFinished());
    } else {
        flags.SetTo(1, (!lhs || lhs->IsFinished()) && rhs->IsFinished());
        flags.SetTo(2, (!lhs || lhs->IsAlmostFinished()) && rhs->IsAlmostFinished());
    }
    if (mode == eAttachTransition && (!t || t->IsDead()) && ((transmode != eAnimationSingle && transmode != eAnimationLoop) || !transt || transt->IsDead())) {
        mode = eAttachNone;
        samplemask.SetEnabled(0);
    }
    return result;
}

void CRootEvaluator::UpdateDeltaTransform(unsigned int deltajoint)
{
    CRootEvaluator *lhs = attachment.GetTree() ? (attachment.GetTree()->IsDead() ? 0 : attachment.GetTree()->Root()) : 0;
    CRootEvaluator *chs = transattach.GetTree() ? (transattach.GetTree()->IsDead() ? 0 : transattach.GetTree()->Root()) : 0;
    CEvaluator *rhs = child;
    if (lhs)
        lhs->UpdateDeltaTransform(deltajoint);
    if (chs)
        chs->UpdateDeltaTransform(deltajoint);
    if (rhs)
        rhs->UpdateDeltaTransform(deltajoint);
    deltatransform = rhs->DeltaTransform();
    if (mode == eAttachTransition) {
        const float blend = blendamount;
        CTransfQ start(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (transmode == eAnimationSingle || transmode == eAnimationLoop) {
            if (flags.True(0x800)) {
                deltatransform = chs->DeltaTransform();
            } else {
                float firstblend = blendamount;
                firstblend += 1.0f;
                firstblend = CMath::Clamp<float>(firstblend, 0.0f, 1.0f);
                start = chs->DeltaTransform();
                CTransfQ secondary(C3Vector(0.0f), CQuaternion(), 1.0f);
                if (lhs)
                    secondary = lhs->DeltaTransform();
                else
                    secondary = start;
                if (samplemask.Enabled()) {
                    unsigned int t, r, s;
                    samplemask.TransformUsage((EAnimChannelUsage)0, deltajoint, t, r, s);
                    BlendTransforms(secondary, start, firstblend, t, r, s);
                    BlendTransforms(deltatransform, secondary, 1.0f - blend, t, r, s);
                } else {
                    BlendTransforms(secondary, start, firstblend);
                    BlendTransforms(deltatransform, secondary, 1.0f - blend);
                }
            }
        } else {
            start = lhs->DeltaTransform();
            if (samplemask.Enabled()) {
                unsigned int t, r, s;
                samplemask.TransformUsage((EAnimChannelUsage)0, deltajoint, t, r, s);
                BlendTransforms(deltatransform, start, 1.0f - blend, t, r, s);
            } else {
                BlendTransforms(deltatransform, start, 1.0f - blend);
            }
        }
    }
    if (posttransjoint != (unsigned __int64)-1)
        deltatransform.T() = deltatransform.T() * posttransform;
}

unsigned int CRootEvaluator::Evaluate(CAnimEvalContext &context)
{
    unsigned int result = 0;
    if (mode == eAttachNone) {
        if (samplemask.Enabled()) {
            CAnimSampleMaskContext mc(context.maskstack, &samplemask, &refsamplemask);
            result = child->Evaluate(context);
        } else {
            result = child->Evaluate(context);
        }
    } else {
        CAnimTree *t = attachment.GetTree();
        CRootEvaluator *lhs = t ? t->Root() : 0;
        CEvaluator *rhs = child;
        if (transmode == eAnimationSingle || transmode == eAnimationLoop) {
            CRootEvaluator *chs = transattach.GetTree() ? transattach.GetTree()->Root() : 0;
            float chsblend = CMath::Clamp<float>(1.0f + blendamount, 0.0f, 1.0f);
            float rhsblend = CMath::Clamp<float>(1.0f - blendamount, 0.0f, 1.0f);
            CAnimSampleMaskContext mc(context.maskstack, &samplemask, &refsamplemask);
            if (CMath::FuzzyCmpEQ(rhsblend, 0.0f, 4.76837158e-07f)) {
                result = rhs->Evaluate(context);
            } else if (CMath::FuzzyCmpEQ(rhsblend, 1.0f, 4.76837158e-07f)) {
                if (lhs)
                    result = BlendEvaluators(*chs, *lhs, 1.0f - chsblend, context, 0, 0);
                else
                    result = chs->Evaluate(context);
            } else {
                result = BlendEvaluators(*rhs, *chs, rhsblend, context, 0, 0);
            }
        } else {
            float blend = CMath::Clamp<float>(1.0f - blendamount, 0.0f, 1.0f);
            if (CMath::FuzzyCmpNE(blendcurves, 0.0f, 1.1920929e-07f))
                blend = CMath::ExpBlend<float>(blend, blendcurvep, blendcurves);
            result = BlendEvaluators(*rhs, *lhs, blend, context, &samplemask, &refsamplemask);
        }
    }
    if (posttransjoint != (unsigned __int64)-1) {
        SAnimAppendTransformCmd &cmd = context.cmdbuffer.AppendTransform();
        cmd.transform = posttransform;
        cmd.index = posttransjoint;
        cmd.usage = 0;
    }
    return result;
}

}

namespace NRadEngine {
unsigned int CRootEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    if (transmode == eNewPhase) {
        if (ChildPhase())
            phaseblendutil.SyncMacroPhaseProgress(newprogress);
        CAnimTree *t = attachment.GetTree();
        CRootEvaluator *lhs = t && !t->IsDead() ? t->Root() : 0;
        if (lhs != 0)
            lhs->SetProgress(newprogress, context);
    }
    const unsigned int result = child ? child->SetProgress(newprogress, context) : 0;
    flags.SetTo(1, !child || child->IsFinished());
    flags.SetTo(2, !child || child->IsAlmostFinished());
    return result;
}
}

namespace NRadEngine {
float CRootEvaluator::GetProgress() { if (child) return child->GetProgress(); return 0.0f; }
}

namespace NRadEngine {
unsigned CRootEvaluator::SetOverrideEndTime(__int64 a) { if (child) return child->SetOverrideEndTime(a); return 0; }
}

namespace NRadEngine {
__int64 CRootEvaluator::GetUOverflow() { return child->GetUOverflow(); }
}

namespace NRadEngine {
void CRootEvaluator::SetUOverflow(__int64 a) { child->SetUOverflow(a); }
}

namespace NRadEngine {
unsigned __int64 CRootEvaluator::UpdateBlendedUDuration(unsigned& flag) { unsigned t = 0; unsigned __int64 d = child->UpdateBlendedUDuration(t); flag = t != 0; effectiveuduration = d; return d; }
}

namespace NRadEngine {
CAnimEvaluator* CRootEvaluator::GetPrimary() { if (child) return child->GetPrimary(); return 0; }
}

namespace NRadEngine {
float CRootEvaluator::GetBlendedPhaseLength(unsigned __int64 phasenum)
{
    if (transmode == eNewPhase && flags.False(0x400)) {
        CAnimTree *t = attachment.GetTree();
        CRootEvaluator *lhs = (t && !(t->flags.True(1) || (t->mode == ePlayOnceAndKill && t->root && t->root->flags.True(1)))) ? t->Root() : 0;
        if (lhs != 0) {
            flags.Set(0x400);
            float phasedur = CPhaseBlendUtil::GetPhaseDur(phasenum, blendamount, lhs, this);
            flags.Clear(0x400);
            return phasedur;
        }
    }
    return child ? child->GetBlendedPhaseLength(phasenum) : 0.0f;
}
}

namespace NRadEngine {
void CRootEvaluator::ShutdownAnimationTriggers() { child->ShutdownAnimationTriggers(); }
}
namespace NRadEngine {
void CRootEvaluator::SetCurrentUTime(__int64 utm)
{
    CAnimTree *t = attachment.GetTree();
    CRootEvaluator *lhs = t && !t->IsDead() ? t->Root() : 0;
    CEvaluator *rhs = child;
    utime = utm;
    if (lhs != 0)
        lhs->SetCurrentUTime(utm);
    rhs->SetCurrentUTime(utm);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CRootEvaluator::SetLooping(unsigned enabled)
{
    CAnimTree *t = attachment.GetTree();
    CRootEvaluator *lhs = (t && !(t->flags.True(1) || (t->mode == ePlayOnceAndKill && t->root && t->root->flags.True(1)))) ? t->root : 0;
    CEvaluator *rhs = child;
    if (lhs)
        lhs->SetLooping(enabled);
    rhs->SetLooping(enabled);
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CRootEvaluator::ResetDeltaTransform()
{
    CAnimTree *t = attachment.GetTree();
    CRootEvaluator *lhs;
    if (t != NULL && !t->flags.True(1) &&
        !(t->mode == ePlayOnceAndKill && t->root != NULL && t->root->IsFinished()))
        lhs = t->root;
    else
        lhs = NULL;
    CEvaluator *rhs = child;
    if (lhs != NULL)
        lhs->ResetDeltaTransform();
    rhs->ResetDeltaTransform();
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CRootEvaluator::AdjustDeltaTransform(const CTransfQ &trans)
{
    deltatransform.Prepend(trans);
    CAnimTree *t = attachment.GetTree();
    CRootEvaluator *lhs;
    if (t != NULL && !t->flags.True(1) &&
        !(t->mode == ePlayOnceAndKill && t->root != NULL && t->root->IsFinished()))
        lhs = t->root;
    else
        lhs = NULL;
    CEvaluator *rhs = child;
    if (lhs != NULL)
        lhs->AdjustDeltaTransform(trans);
    rhs->AdjustDeltaTransform(trans);
}
}
namespace NRadEngine {

unsigned CRootEvaluator::Looping() const { if (child) return child->Looping(); return 0; }
}

namespace NRadEngine {
CEvaluator *CRootEvaluator::Attachment() const
{
    CAnimTree *t = attachment.GetTree();
    return t && !t->IsDead() ? t->Root() : 0;
}
}
namespace NRadEngine {
CEvaluator* CRootEvaluator::Child(unsigned __int64 idx)
{
    if (transmode == eNewPhase && idx == 1)
    {
        CAnimTree* t = attachment.GetTree();
        CRootEvaluator* lhs;
        if (t && !t->flags.True(1) && !(t->mode == ePlayOnceAndKill && t->root && t->root->flags.True(1)))
            lhs = t->root;
        else
            lhs = 0;
        return lhs;
    }
    if (idx == 0)
        return child;
    return 0;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
inline CEvaluator *CRootEvaluator::TransitionAttachment() const
{
    CAnimTree *t = transattach.GetTree();
    return t && !t->IsDead() ? t->Root() : 0;
}
void CRootEvaluator::SetFlag(unsigned int name, unsigned int value)
{
    CAnimTree *t = attachment.GetTree();
    CRootEvaluator *lhs = t && !t->IsDead() ? t->Root() : 0;
    CEvaluator *chs = child;
    CEvaluator *rhs = TransitionAttachment();
    CEvaluator::SetFlag(name, value);
    if (lhs)
        lhs->SetFlag(name, value);
    if (rhs)
        rhs->SetFlag(name, value);
    chs->SetFlag(name, value);
}
}
namespace NRadEngine {
__int64 CRootEvaluator::CurrentUTime() const { return utime; }
}
namespace NRadEngine {

}
