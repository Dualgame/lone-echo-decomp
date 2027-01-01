#include "essentials/csymbol64.h"
#include "animation/data/animtypes.h"
#include "animation/data/canimdata.h"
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
#include "animation/canimtrigger.h"
#include "presence/cpresencefactory.h"
#include "engine/libs/animation/canimcommandbuffer.h"
#include "engine/libs/animation/canimsamplemask.h"
#include "engine/libs/animation/ctransitionmanager.h"
#include "engine/libs/animation/data/canimdata.h"
#include "engine/libs/animation/data/skeletontypes.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/threading/clocker.h"
#include "engine/libs/threading/creentrantmutex.h"

namespace NRadEngine {
void CAnimEvaluator::SetTime(__int64 ut, unsigned int jump, SAnimUpdateContext &context)
{
    __int64 uduration = animdata->UDuration();
    if (flags.False(0x20))
        previousutime = utime;
    utime = ut;
    numcompleteloopsthisframe = 0;
    unsigned int looped = 0;
    if (utime < 0 && uduration != 0) {
        if (flags.True(0x200)) {
            __int64 timetoadvance = -utime;
            numcompleteloopsthisframe = int32_((timetoadvance + uduration - 1) / uduration);
            utime += uduration * numcompleteloopsthisframe;
            looped = 1;
            if (numcompleteloopsthisframe > 1)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Possible inconsistency; yanking animation time forward %d complete cycles.", numcompleteloopsthisframe); } while (0);
        } else {
            uoverflow = utime;
            utime = 0;
            if (flags.False(0x1000))
                flags.Set(1);
        }
    }
    if (utime >= uduration) {
        if (flags.True(0x200) && uduration != 0) {
            looped = 1;
            numcompleteloopsthisframe = int32_(utime / uduration - 1);
            utime = utime % uduration;
        } else {
            uoverflow = utime - uduration;
            utime = uduration;
            if (flags.False(0x200) && flags.False(0x1000))
                flags.Set(1);
        }
    }
    if (overrideendutime > 0 && utime >= overrideendutime) {
        uoverflow = utime - overrideendutime;
        utime = overrideendutime;
        if (flags.False(0x200) && flags.False(0x1000))
            flags.Set(1);
    }
    flags.SetTo(0x2000, looped);
    if (jump)
        flags.Set(0x400);
    if (context.triggers) {
        if (triggers.Head()) {
            SPendingTriggerList tlist;
            tlist.first = triggers.Head();
            tlist.utime = utime;
            tlist.wrap = jump || looped;
            context.triggers->Enqueue(tlist);
        }
    } else {
        CLockerT<CReentrantMutex> exclusiveL__(*CGlobal<CReentrantMutex>::Instance(), 1);
        for (CAnimTrigger *iter = triggers.Head(); iter; iter = static_cast<CAnimTrigger *>(iter->Next()))
            iter->JumpToUTime(utime, jump || looped);
    }
}
}

namespace NRadEngine {
int CAnimEvaluator::LoadAnimData()
{
    CAnimSetResource *animset = init.parenttree->ResourceInstance().Resource();
    animdata = animset->FindAnimData(animname);
    if (!animdata)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimevaluator.cpp", 153, RAD_SYM("RAD:DATA ERROR"), "Could not find animation '%s' in animation set '%s'", animname.String(), animset->Name().String());
    flags.SetTo(0x200, animdata->Looping());
    flags.SetTo(0x1000, animdata->NeverFinish());
    if (framehints.ExternalFixed())
        framehints.Reset();
    else
        framehints.RemoveAll();
    const unsigned __int64 numvreals = animdata->VariableRealCount();
    if (numvreals > 0) {
        if (numvreals < 400 && init.shareddata->hintpool) {
            unsigned short *hintmem = init.shareddata->hintpool->GetPool();
            if (hintmem) {
                framehints.SetExternalFixed(hintmem, 400);
                framehints.SetUsed(400, 0);
            }
        }
        if (framehints.Used() == 0)
            framehints.Grow((unsigned short)0, numvreals);
    }
    return 0;
}
}

namespace NRadEngine {
void CAnimEvaluator::BuildSampleContext(SAnimSampleContext &context)
{
    context.interp = InterpolationEnabled() ? eAnimInterpLinear : eAnimInterpNone;
    context.utime = utime;
    context.skeleton = skeleton;
    context.rigidx = rig;
    context.usagediffs = usagediffs;
    context.framehints = framehints.Used() > 0 ? &framehints[0] : 0;
    context.looping = flags.True(0x200);
    animdata->ComputeSamplingInfo(context);
}
}

namespace NRadEngine {
void CAnimEvaluator::CleanupAnimData()
{
    ShutdownAnimationTriggers();
    if (framehints.ExternalFixed()) {
        init.shareddata->hintpool->FreePool(framehints.Get());
        framehints.Reset();
    } else {
        framehints.Reset();
    }
}
}

namespace NRadEngine {
CAnimEvaluator::~CAnimEvaluator()
{
    CleanupAnimData();
}
}

namespace NRadEngine {
int CAnimEvaluator::Initialize(CSymbol64 animname_, const CSkeletonData &skeleton_, CSymbol64 name_)
{
    RAD_ASSERT(animdata == 0);
    uoverflow = 0;
    animname = animname_;
    name = name_;
    skeleton = &skeleton_;
    RAD_RETURN_ON_ERROR(LoadAnimData());
    for (__int64 i = skeleton->Rigs().Last(); i >= 0; i--) {
        rig = animdata->rigs.FindKey(skeleton->Rigs()[i].name);
        if (rig != (unsigned __int64)-1)
            break;
    }
    if (rig == (unsigned __int64)-1) {
        CFixedStringT<1024> skelrigs(skeleton->Rigs()[0].name.String());
        for (unsigned __int64 i = 1; i < skeleton->Rigs().Used(); i++) {
            skelrigs += ", ";
            skelrigs += skeleton->Rigs()[i].name.String();
        }
        CFixedStringT<1024> animrigs(animdata->rigs.GetKeyID(0).String());
        for (unsigned __int64 i = 1; i < animdata->rigs.Used(); i++) {
            animrigs += ", ";
            animrigs += animdata->rigs.GetKeyID(i).String();
        }
        CleanupAnimData();
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimevaluator.cpp", 305, RAD_SYM("RAD:DATA ERROR"), "Cannot play animation '%s' on current skeleton as they do not share a common rig. Skeleton rigs: %s. Animation rigs: %s", animname.String(), skelrigs.Ascii(), animrigs.Ascii());
    }
    const CAnimData::SRig &animrig = animdata->rigs.GetValue(rig);
    for (unsigned __int64 u = 0; u < 14; u++) {
        if (skeleton->CountUsage(u) > animrig.usagecounts[u])
            usagediffs[u] = uint32_(skeleton->CountUsage(u)) - animrig.usagecounts[u];
        else
            usagediffs[u] = 0;
    }
    deltajointchnlidx = 0xffffffff;
    deltajoint = skeleton->ZeroJoint();
    if (deltajoint != 0xffffffff) {
        deltajointchnlidx = animdata->ChannelIndex((EAnimChannelUsage)0, deltajoint);
        if (deltajointchnlidx != 0xffffffff) {
            cachedobjtransform = animdata->ZeroJointFirst();
            SetDeltaIdentity(deltatransform);
            cachedutime = 0;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CAnimEvaluator::AdvanceUTime(__int64 elapsed, SAnimUpdateContext &context)
{
    if (!flags.True(0x10))
        return 1;
    if (flags.True(0x4000) || !elapsed)
        return 0;
    SetTime(utime + elapsed, 0, context);
    if (flags.False(0x200) && flags.False(0x1000)) {
        if ((elapsed > 0 && (__int64)animdata->UDuration() - utime <= elapsed) || (elapsed < 0 && utime <= -elapsed))
            flags.Set(2);
    }
    return animdata->framecount > 1;
}
}

namespace NRadEngine {
unsigned int CAnimEvaluator::SetProgress(float newprogress, SAnimUpdateContext &context)
{
    if (newprogress < 0.0f)
        flags.Set(0x800);
    else
        flags.Clear(0x800);
    __int64 newutime = 0;
    __int64 delta = 0;
    if (newprogress < 0.0f) {
        newutime = (__int64)(UDuration() * (1.0f + (newprogress - (int)newprogress)));
        delta = newutime - utime > 0 ? -1 * (UDuration() - newutime + utime) : newutime - utime;
    } else {
        newutime = (int)(UDuration() * newprogress);
        delta = newutime - utime;
    }
    SetTime(utime + delta, 0, context);
    return delta != 0 && animdata->FrameCount() > 1;
}
}

namespace NRadEngine {
void CAnimEvaluator::UpdateDeltaTransform(unsigned int newdeltajoint)
{
    if (flags.True(0x80))
        return;
    RAD_ASSERT(newdeltajoint == deltajoint);
    SAnimSampleContext context;
    BuildSampleContext(context);
    CTransfQ prevtransform = cachedobjtransform;
    if (deltajointchnlidx != 0xffffffff)
        animdata->EvaluateTransform(deltajointchnlidx, context, cachedobjtransform);
    float prevs = prevtransform.S();
    float curs = cachedobjtransform.S();
    prevtransform.SetS(1.0f);
    cachedobjtransform.SetS(1.0f);
    if (numcompleteloopsthisframe == 0 && ((cachedutime <= utime && flags.False(0x800)) || (cachedutime >= utime && flags.True(0x800)))) {
        deltatransform = prevtransform;
        deltatransform.Invert();
        deltatransform.Prepend(cachedobjtransform);
        deltatransform.SetS(curs / prevs);
    } else {
        unsigned int reverse = flags.True(0x800);
        CTransfQ start(C3Vector(0.0f), CQuaternion(), 1.0f);
        CTransfQ end(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (deltajointchnlidx != 0xffffffff) {
            if (!reverse) {
                start = animdata->ZeroJointFirst();
                end = animdata->ZeroJointLast();
            } else {
                end = animdata->ZeroJointFirst();
                start = animdata->ZeroJointLast();
            }
        }
        float starts = start.S();
        float ends = end.S();
        start.SetS(1.0f);
        end.SetS(1.0f);
        float firsts = 1.0f;
        float loops = 1.0f;
        float lasts = 1.0f;
        CTransfQ first = prevtransform;
        first.Invert();
        first.Prepend(end);
        firsts = ends / prevs;
        deltatransform = first;
        if (numcompleteloopsthisframe != 0) {
            CTransfQ loop = start;
            loop.Invert();
            loop.Prepend(end);
            float deltas = ends / starts;
            for (int i = 0; i < numcompleteloopsthisframe; i++) {
                deltatransform.Prepend(loop);
                loops *= deltas;
            }
        }
        CTransfQ last = start;
        last.Invert();
        last.Prepend(cachedobjtransform);
        lasts = curs / starts;
        deltatransform.Prepend(last);
        deltatransform.SetS(firsts * loops * lasts);
    }
    cachedobjtransform.SetS(curs);
    cachedutime = utime;
    if (flags.True(0x400)) {
        deltatransform = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
        flags.Clear(0x400);
    }
}
}

namespace NRadEngine {
unsigned int CAnimEvaluator::Evaluate(CAnimEvalContext &context)
{
    RAD_ASSERT(&context.skeleton == skeleton);
    SAnimSampleCmd &cmd = context.cmdbuffer.AnimSample();
    cmd.anim = animdata;
    cmd.samplemask = context.maskstack.Current();
    RAD_ASSERT(cmd.samplemask == 0 || cmd.samplemask->Enabled());
    BuildSampleContext(cmd.context);
    return 1;
}
}
namespace NRadEngine {
unsigned CAnimEvaluator::SetOverrideEndTime(__int64 a) { overrideendutime = a; return 1; }
}

namespace NRadEngine {
void CAnimEvaluator::ShutdownAnimationTriggers() {
    while (triggers.Head()) {
        triggers.Head()->ShutDown();
        ReleasePresence(triggers.Head());
    }
}
}

namespace NRadEngine {
::NRadEngine::CEvaluator *CAnimEvaluator::Child(unsigned __int64) { return nullptr; }
}

namespace NRadEngine {
void CAnimEvaluator::ResetDeltaTransform()
{
    if (deltajointchnlidx != 0xffffffff) {
        SAnimSampleContext context;
        BuildSampleContext(context);
        animdata->EvaluateTransform(deltajointchnlidx, context, cachedobjtransform);
        SetDeltaIdentity(deltatransform);
        previousutime = utime;
        cachedutime = utime;
    }
}
}

namespace NRadEngine {
void CAnimEvaluator::AdjustDeltaTransform(const CTransfQ &trans)
{
    cachedobjtransform.Prepend(trans);
    deltatransform.Prepend(trans);
}
}
