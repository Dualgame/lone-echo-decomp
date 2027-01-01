#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14headlookcs.h"
#include "game/cgamesavestream.h"
#include "essentials/callocator.h"
#include "animation/clinearblend.h"
#include <new>
#include "engine/libs/animation/clinearblend.h"
#include "engine/libs/essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "containers/ccompactpool.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/ctransf.h"
#include "nodes/ccameranode.h"
#include "components/cmodelcs.h"
#include "numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/components/cmodelcs.h"
#include "components/ccomponentsystem.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 headcomponentname = RAD_SYM("head");
static const CSymbol64 kLeftEyeJoint = RAD_SYM("EXP_L1_Eye1");
static const CSymbol64 kRightEyeJoint = RAD_SYM("EXP_R1_Eye1");
}}
#include "engine/libs/numerics/csimplerandom.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/animation/splayanimspec.h"
#include "components/canimationcs.h"
#include "animation/data/canimpose.h"
#include "animation/data/skeletontypes.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine { namespace NRadGame {
int SHeadLookBlender::SaveLoad(CGameSaveStream & s) {
    int ret = 0;
    s.Copy(leftright);
    s.Copy(updown);
    s.Copy(lrinputrange);
    s.Copy(lroutputrange);
    s.Copy(lrslope);
    s.Copy(udinputrange);
    s.Copy(udoutputrange);
    s.Copy(udslope);
    s.Copy(blenderangles);
    return ret;
}
}}

namespace NRadEngine { namespace NRadGame {
void SHeadLookBlender::Initialize(CAllocator & alloc) {
    updownblend = new (alloc.Alloc(sizeof(CLinearBlend))) CLinearBlend(&updown);
    leftrightblend = new (alloc.Alloc(sizeof(CLinearBlend))) CLinearBlend(&leftright);
}
}}

namespace NRadEngine { namespace NRadGame {

void SHeadLookBlender::Shutdown(CAllocator &alloc)
{
    if (updownblend)
    {
        CAllocator *current = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&alloc);
        alloc.Free(CMemory::Destruct(updownblend));
        CMemoryContext::SetCurrent(current);
        updownblend = nullptr;
    }
    if (leftrightblend)
    {
        CAllocator *current = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&alloc);
        alloc.Free(CMemory::Destruct(leftrightblend));
        CMemoryContext::SetCurrent(current);
        leftrightblend = nullptr;
    }
}

}}

namespace NRadEngine { namespace NRadGame {
static unsigned int kOutputHeadlookBlenderValues;
static unsigned int kOutputEyelookBlenderValues;
static unsigned int kOutputHeadLayerBlends;
static unsigned int kOutputEyeLayerBlends;
static unsigned int kOutputHeadBlenderInputs;
static unsigned int kOutputEyeBlenderInputs;
static float reacquiretimer = 0.0f;
static CTransfQ headjointtoeyecenteroffset(C3Vector(0.0f, -0.01f, 0.077f), CQuaternion());
}}

namespace NRadEngine {
namespace NRadGame {
void SHeadLookBlender::SetBlenders(C2Vector angles)
{
    static unsigned int headlookvalues;
    blenderangles = angles;
    blenderangles.x = CMath::Clamp(blenderangles.x, lrinputrange.x, lrinputrange.y);
    leftright = lroutputrange.x + lrslope * (blenderangles.x - lrinputrange.x);
    blenderangles.y = CMath::Clamp(blenderangles.y, udinputrange.x, udinputrange.y);
    updown = udoutputrange.x + udslope * (blenderangles.y - udinputrange.x);
    headlookvalues = headlookvalues == 0;
    if (headlookvalues && kOutputHeadlookBlenderValues)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Head look blender values -- LR: %f, UD: %f", leftright, updown); } while (0);
    if (!headlookvalues && kOutputEyelookBlenderValues)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Eye tracking blender values --  LR: %f, UD: %f", leftright, updown); } while (0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HeadlookCS::InitHeadlookCI(SR14HeadlookCI &ci, const SR14HeadlookCD::SProperties &data, SComponentID compid, SCompactPoolHandle comp, unsigned __int64 dataidx, void *instancedata)
{
    ci.flags.SetTo(1u, 0);
    ci.flags.SetTo(2u, 0);
    ci.flags.SetTo(8u, 0);
    ci.flags.SetTo(0x10u, 0);
    ci.flags.SetTo(4u, 0);
    ci.flags.SetTo(0x20u, 0);
    ci.currentblinktimer = 0.0f;
    ci.currentheadlookstate = eHeadlookIdle;
    ci.headlooktargetpos = C3Vector::zero;
    ci.modelch.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.modelch.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 196, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Headlook because couldn't find the  model component");
    ci.transformch.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.transformch.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 202, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Headlook because couldn't find the  transform component");
    ci.animch.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.animch.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 208, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Headlook because couldn't find the  animation component");
    ci.headmodelch.Find(gamespace, compid.actor, headcomponentname);
    if (ci.headmodelch.Valid())
        ci.hasheadmodel = 1;
    if (!ci.hasheadmodel && (ci.flags.True(2u) || ci.flags.True(4u) || ci.flags.True(8u) || ci.flags.True(0x10u)))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 232, RAD_SYM("RAD:DATA ERROR"), "Attempting to enable eye features on an actor without a head model or animation system.");
    ci.headlooksmoothtimelr = data.headlooktimetotarget;
    ci.headlooksmoothtimeud = data.headlooktimetotarget;
    ci.headlookspringlr.SetSmoothTime(ci.headlooksmoothtimelr);
    ci.headlookspringud.SetSmoothTime(ci.headlooksmoothtimeud);
    ci.headlookspringlr.Reset(ci.headlookneutralleftright);
    ci.headlookspringud.Reset(ci.headlookneutralupdown);
    ci.headlookblender.Initialize(Allocator());
    ci.headlookenableblend = 0.0f;
    ci.headaddspring.SetSmoothTime(data.headlooktimetotarget);
    ci.headaddspring.Reset(0.0f);
    ci.headaddblender = RAD_NEW_IN_(Allocator(), CLinearBlend)(&ci.headaddblendvalue);
    RegisterBlender(comp, data.headlookblenderleftright, ci.headlookblender.leftrightblend, 0);
    RegisterBlender(comp, data.headlookblenderupdown, ci.headlookblender.updownblend, 0);
    ci.headlookblender.SetLRValueRanges(data.headlookleftrightminangleinput, data.headlookleftrightmaxangleinput, data.headlookleftrightminangleoutput, data.headlookleftrightmaxangleoutput);
    ci.headlookblender.SetUDValueRanges(data.headlookupdownminangleinput, data.headlookupdownmaxangleinput, data.headlookupdownminangleoutput, data.headlookupdownmaxangleoutput);
    ci.ResetHeadSpring();
    if (ci.hasheadmodel) {
        ci.headanimch.Find(gamespace, compid.actor, headcomponentname);
        if (!ci.headanimch.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 272, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Headlook because couldn't find the  head animation component.");
        ci.smoothpursuitspringlr.SetSmoothTime(ci.smoothpursuitsmoothtimelr);
        ci.smoothpursuitspringud.SetSmoothTime(ci.smoothpursuitsmoothtimeud);
        ci.smoothpursuitspringlr.Reset(ci.headlookneutralleftright);
        ci.smoothpursuitspringud.Reset(ci.headlookneutralupdown);
        ci.smoothpursuitenableblend.Reset(0.0f);
        ci.smoothpursuitenableblend.SetSmoothTime(data.smoothpursuitblendtime);
        ci.smoothpursuitblender.Initialize(Allocator());
        ci.vergenceblender = RAD_NEW_IN_(Allocator(), CLinearBlend)(&ci.vergenceblendvalue);
        RegisterBlender(comp, data.vergenceblender, ci.vergenceblender, 1);
        RegisterBlender(comp, data.smoothpursuitblenderleftright, ci.smoothpursuitblender.leftrightblend, 1);
        RegisterBlender(comp, data.smoothpursuitblenderupdown, ci.smoothpursuitblender.updownblend, 1);
    }
    ci.dataidx = dataidx;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HeadlookCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14HeadlookCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}
namespace NRadEngine {
namespace NRadGame {
CR14HeadlookCS::CR14HeadlookCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(0)
{
    saveversion = 1;
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14HeadlookCS::~CR14HeadlookCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HeadlookCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14HeadlookCS::InitHeadlookCI, 0);
    if (erval != 0)
        return erval;
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14headlookcs.cpp", 0x151, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Headlook because couldn't find the player nav component");
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14HeadlookCS::Finalize() {
    for(unsigned short i=0;i<components.numitems;++i) {
        auto h=components.HandleFromCompactIndex(i);
        if(components.entries[i].flags.True(1)) {
            auto& ci=components.Get(h);
            auto& data=(*datatable)[ci.dataidx];
            PlayAnimation(h,data.headlookanimset,data.headlookanimation,data.headlookblendtime,3,data.headlooklayer,1);
            ci.currentheadlookstate=eHeadlookIdle;
        }
        if(components.entries[i].flags.True(2) && components.entries[i].hasheadmodel) InitializeEyelookTech(h);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

int CR14HeadlookCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        ::NRadEngine::NRadGame::SR14HeadlookCI &ci = components.entries[i];
        ci.headlookblender.Shutdown(Allocator());
        if (ci.headaddblender)
        {
            ::NRadEngine::CAllocator *current = ::NRadEngine::CMemoryContext::CurrentPtr();
            ::NRadEngine::CMemoryContext::SetCurrent(&Allocator());
            char *mem = ::NRadEngine::CMemory::Destruct(ci.headaddblender);
            Allocator().Free(mem);
            ::NRadEngine::CMemoryContext::SetCurrent(current);
            ci.headaddblender = nullptr;
        }
        if (ci.hasheadmodel)
        {
            ci.smoothpursuitblender.Shutdown(Allocator());
            ::NRadEngine::CAllocator *current = ::NRadEngine::CMemoryContext::CurrentPtr();
            ::NRadEngine::CMemoryContext::SetCurrent(&Allocator());
            char *mem = ::NRadEngine::CMemory::Destruct(ci.vergenceblender);
            Allocator().Free(mem);
            ::NRadEngine::CMemoryContext::SetCurrent(current);
            ci.vergenceblender = nullptr;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    unsigned __int64 idt = GameSpaceClock()->TimeDeltaUs();
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SCompactPoolHandle comp = components.HandleFromCompactIndex(i);
        SR14HeadlookCI &ci = components.entries[i];
        const SR14HeadlookCD::SProperties &data = (*datatable)[components.entries[i].dataidx];
        if (ci.flags.False(1u) && ci.animch.Valid()) {
            CCharacterAnimationCS::MT *acs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
            if (acs->LayerBlend(ci.animch.Component(), data.headlooklayer) < 1.1920929e-07f
                && (!ci.targetplayer || ci.targetactor != kEmptySymbol
                    || ci.targetjoint != kEmptySymbol || ci.targetactorgs != kEmptySymbol)) {
                TargetActor(comp, kEmptySymbol, kEmptySymbol, kEmptySymbol);
                TargetPlayer(comp, 1, 0);
            }
        }
        UpdateTarget(comp);
        UpdateHeadLookBlenders(comp, dt);
        if (ci.flags.True(2u))
            UpdateEyeLookBlenders(comp, dt);
        if (ci.flags.True(4u))
            UpdateVergence(comp);
        if (ci.flags.True(0x10u))
            UpdateBlinks(comp, dt, idt);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetHeadLook(SCompactPoolHandle comp, unsigned int enable) {
    SR14HeadlookCI &ci = components.Get(comp);
    if (enable && !ci.flags.True(1))
        StartHeadlook(comp);
    if (!enable && ci.flags.True(1))
        EndHeadlook(comp);
    ci.flags.SetTo(1, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetSmoothPursuit(SCompactPoolHandle comp, unsigned int enable) {
    SR14HeadlookCI &ci = components.Get(comp);
    if (!ci.hasheadmodel)
        return;
    if (enable && !ci.flags.True(2))
        StartEyelook(comp);
    if (!enable && ci.flags.True(2))
        EndEyelook(comp);
    ci.flags.SetTo(2, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetSaccade(SCompactPoolHandle comp, unsigned int enable) {
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!ci.hasheadmodel)
        return;
    if (enable && !ci.flags.True(8))
        PlayAnimation(comp, data.saccadeanimset, data.saccadeanimation, 0.0f, 1, data.saccadelayer, 0);
    if (!enable && ci.flags.True(8))
        ci.animch.ComponentSystem<CCharacterAnimationCS>()->DeferredClearAnimation(ci.animch.Component(), data.saccadelayer, 0.0f, 0.5f, 0.5f);
    ci.flags.SetTo(8, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetVergence(SCompactPoolHandle comp,unsigned enable) {
    auto& ci=components.Get(comp);
    auto& data=(*datatable)[ci.dataidx];
    if(ci.hasheadmodel) {
        if(enable) {
            if(!ci.flags.True(4)) PlayAnimation(comp,data.vergenceanimset,data.vergenceanimation,0.f,3,data.vergencelayer,0);
        } else if(ci.flags.True(4)) {
            ci.animch.compsys->DeferredClearAnimation(ci.animch.comp,data.vergencelayer,0.f,.5f,.5f);
        }
        ci.flags.SetTo(4,enable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetBlinks(SCompactPoolHandle comp, unsigned int enable) {
    SR14HeadlookCI &ci = components.Get(comp);
    ci.flags.SetTo(0x10, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetAdditiveHeadAnimation(SCompactPoolHandle comp, unsigned int enable) {
    SR14HeadlookCI &ci = components.Get(comp);
    ci.flags.SetTo(0x20, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::SetIgnoreMaxExtent(SCompactPoolHandle comp, unsigned int enable) { components.Get(comp).ignoremaxextent = enable; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::HeadLook(SCompactPoolHandle comp) { return components.Get(comp).flags.True(1); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::SmoothPursuit(SCompactPoolHandle comp) { return components.Get(comp).flags.True(2); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::Vergence(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    if (!ci.hasheadmodel)
        return 0;
    return ci.flags.True(4);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::Saccade(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    if (!ci.hasheadmodel)
        return 0;
    return ci.flags.True(8);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::Blinks(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    if (!ci.hasheadmodel)
        return 0;
    return ci.flags.True(0x10);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HeadlookCS::AdditiveHeadAnimations(SCompactPoolHandle comp) { return components.Get(comp).flags.True(0x20); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::EndHeadlook(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    CCharacterAnimationCS::MT *animcs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
    animcs->DeferredClearAnimation(ci.animch.Component(), data.headlooklayer, 1.25f, 0.5f, 0.5f);
    ci.currentheadlookstate = (EHeadlookStates)3;
    PlayLongBlinkAnimation(comp);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::EndEyelook(SCompactPoolHandle hcomp) {
    NRadGame::SR14HeadlookCI &ci = components.Get(hcomp);
    const NRadGame::SR14HeadlookCD::SProperties &props = (*datatable)[ci.dataidx];
    ci.smoothpursuitenableblend.SetGoal(0.0f);
    ci.animch.ComponentSystem<CCharacterAnimationCS>()->DeferredClearAnimation(ci.animch.Component(), props.smoothpursuitlayer,
                                                                               props.smoothpursuitblendtime, 0.5f, 0.5f);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::InitializeHeadlookTech(SCompactPoolHandle cmpt) {
    NRadGame::SR14HeadlookCI &ci = components.Get(cmpt);
    const NRadGame::SR14HeadlookCD::SProperties &props = (*datatable)[ci.dataidx];
    PlayAnimation(cmpt, props.headlookanimset, props.headlookanimation, props.headlookblendtime, 3, props.headlooklayer, 1);
    ci.currentheadlookstate = NRadGame::eHeadlookIdle;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::InitializeEyelookTech(SCompactPoolHandle comp)
{
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    ci.smoothpursuitblender.SetLRValueRanges(data.smoothpursuitleftrightminangleinput, data.smoothpursuitleftrightmaxangleinput, data.smoothpursuitleftrightminangleoutput, data.smoothpursuitleftrightmaxangleoutput);
    ci.smoothpursuitblender.SetUDValueRanges(data.smoothpursuitupdownminangleinput, data.smoothpursuitupdownmaxangleinput, data.smoothpursuitupdownminangleoutput, data.smoothpursuitupdownmaxangleoutput);
    ci.ResetEyeSpring();
    ci.smoothpursuitenableblend.SetGoal(1.0f);
    PlayAnimation(comp, data.smoothpursuitanimset, data.smoothpursuitanimation, data.smoothpursuitblendtime, 3, data.smoothpursuitlayer, 0);
    ci.smoothpursuitspringlr.SetSmoothTime(ci.smoothpursuitsmoothtimelr);
    ci.smoothpursuitspringud.SetSmoothTime(ci.smoothpursuitsmoothtimeud);
    ci.smoothpursuitspringlr.Reset(ci.headlookneutralleftright);
    ci.smoothpursuitspringud.Reset(ci.headlookneutralupdown);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HeadlookCS::UpdateTarget(SCompactPoolHandle comp)
{
    SR14HeadlookCI &ci = components.Get(comp);
    if (ci.targetplayer) {
        if (hplayernav.Valid()) {
            CR14PlayerNavCS::MT *navcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
            if (ci.targetplayerlefthand)
                ci.headlooktargetpos = navcs->FinalLeftHandTransform(hplayernav.Component(), 1).T();
            else if (ci.targetplayerrighthand)
                ci.headlooktargetpos = navcs->FinalRightHandTransform(hplayernav.Component(), 1).T();
            else
                ci.headlooktargetpos = navcs->FinalTransform(hplayernav.Component()).T();
        }
    } else {
        C3Vector targetposition = C3Vector::zero;
        CncaGameSpace::MT *targetactorgs = ci.targetactorgs != kEmptySymbol ? gamespace->GameSpaceMT(ci.targetactorgs) : gamespace;
        if (ci.targetjoint == kEmptySymbol) {
            CComponentHandle<CTransformCS> targetactortransform;
            targetactortransform.Find(targetactorgs, ci.targetactor, kEmptySymbol);
            if (targetactortransform.Valid()) {
                CTransformCS::MT *tcs = targetactortransform.ComponentSystem<CTransformCS>();
                CTransfQ target = tcs->ComputeLocalToWorldTransfQ(targetactortransform.Component());
                targetposition = target.T();
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14Headlook failed to find transform component on target actor (%s).", ci.targetactor.String()); } while (0);
            }
        } else {
            CComponentHandle<CCharacterAnimationCS> targetactoranimation;
            targetactoranimation.Find(targetactorgs, ci.targetactor, kEmptySymbol);
            if (targetactoranimation.Valid()) {
                CCharacterAnimationCS::MT *animcs = targetactoranimation.ComponentSystem<CCharacterAnimationCS>();
                unsigned int jidx = animcs->Skeleton(targetactoranimation.Component()).JointLookup(ci.targetjoint);
                const CAnimPose &animpose = animcs->CurrentPose(targetactoranimation.Component());
                targetposition = animpose.TransformUsage(eJointTransform)[jidx].T();
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14Headlook failed to find animation component on target actor (%s).", ci.targetactor.String()); } while (0);
            }
        }
        ci.headlooktargetpos = targetposition;
    }
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::UpdateHeadLookBlenders(SCompactPoolHandle comp, float dt)
{
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    C3Vector lookattarget = ci.headlooktargetpos;
    CTransformCS::MT *tcs = ci.transformch.ComponentSystem<CTransformCS>();
    CCharacterAnimationCS::MT *acs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
    if (acs->LayerBlend(ci.animch.Component(), data.headlooklayer) < 1.1920929e-07f && ci.flags.False(1u)
        && (!ci.targetplayer || ci.targetactor != kEmptySymbol || ci.targetjoint != kEmptySymbol)) {
        TargetActor(comp, kEmptySymbol, kEmptySymbol, kEmptySymbol);
        TargetPlayer(comp, 1, 0);
    }
    CTransfQ headtrans = acs->Joint(ci.animch.Component(), RAD_SYM("EXP_C1_Head1"));
    headtrans.Prepend(headjointtoeyecenteroffset);
    CTransfQ loctowortrans = tcs->ComputeLocalToWorldTransfQ(ci.transformch.Component());
    headtrans.Append(loctowortrans);
    C3Vector headpos = headtrans.T();
    C3Vector dirtotarget = lookattarget - headpos;
    float targetdist = dirtotarget.Mag();
    dirtotarget.Normalize();
    float updownblendfactor = ci.headlookneutralupdown;
    float leftrightblendfactor = ci.headlookneutralleftright;
    ci.currentheadlookstate = eHeadlookLooking;
    C3Vector orijointup = ci.Up(data.headlookorientationjoint);
    C3Vector orijointforward = ci.Forward(data.headlookorientationjoint);
    switch (ci.currentheadlookstate) {
    case eHeadlookIdle: {
        dirtotarget = C3Vector::ProjectionOnPlane(dirtotarget, orijointup);
        dirtotarget.Normalize();
        float leftrightangle = C3Vector::AngleBetweenUnit(orijointforward, dirtotarget);
        C3Vector crossresult = C3Vector::Cross(orijointforward, dirtotarget);
        crossresult.Normalize();
        if (crossresult.y > 1.1920929e-07f)
            leftrightangle *= -1.0f;
        updownblendfactor = C3Vector::AngleBetweenUnit(orijointup, dirtotarget);
        leftrightblendfactor = leftrightangle;
        if (ci.ignoremaxextent) {
            ci.currentheadlookstate = eHeadlookHasTarget;
            PlayLongBlinkAnimation(comp);
            break;
        }
        if (leftrightangle < data.headlookleftrightmaxangleinput && leftrightangle > data.headlookleftrightminangleinput && targetdist <= data.headlookenablerange) {
            ci.currentheadlookstate = eHeadlookHasTarget;
            PlayLongBlinkAnimation(comp);
        }
        break;
    }
    case eHeadlookHasTarget: {
        updownblendfactor = C3Vector::AngleBetweenUnit(ci.Up(data.headlookorientationjoint), dirtotarget);
        dirtotarget = C3Vector::ProjectionOnPlane(dirtotarget, ci.Up(data.headlookorientationjoint));
        dirtotarget.Normalize();
        leftrightblendfactor = C3Vector::AngleBetweenUnit(ci.Forward(data.headlookorientationjoint), dirtotarget);
        C3Vector crossresult = C3Vector::Cross(ci.Forward(data.headlookorientationjoint), dirtotarget);
        crossresult.Normalize();
        if (crossresult.y > 1.1920929e-07f)
            leftrightblendfactor *= -1.0f;
        float leftrightang = C3Vector::AngleBetweenUnit(ci.Forward(data.headlookorientationjoint), dirtotarget);
        crossresult.Normalize();
        if (crossresult.y > 1.1920929e-07f)
            leftrightang *= -1.0f;
        if (ci.headlookspringlr.Current() - ci.headlookspringlr.Goal() < 1.1920929e-07f && ci.headlookspringud.Current() - ci.headlookspringud.Goal() < 1.1920929e-07f) {
            ci.currentheadlookstate = eHeadlookLooking;
            PlayLongBlinkAnimation(comp);
        }
        if (ci.ignoremaxextent)
            break;
        if (leftrightang > data.headlookleftrightminangleinput || leftrightang < data.headlookleftrightmaxangleinput || targetdist >= data.headlookdisablerange) {
            reacquiretimer += dt;
            if (reacquiretimer > data.headlooktimeatmaxextent) {
                reacquiretimer = 0.0f;
                ci.currentheadlookstate = eHeadlookLostTarget;
                PlayLongBlinkAnimation(comp);
            }
        } else {
            reacquiretimer = 0.0f;
        }
        break;
    }
    case eHeadlookLooking: {
        updownblendfactor = C3Vector::AngleBetweenUnit(ci.Up(data.headlookorientationjoint), dirtotarget);
        dirtotarget = C3Vector::ProjectionOnPlane(dirtotarget, ci.Up(data.headlookorientationjoint));
        dirtotarget.Normalize();
        leftrightblendfactor = C3Vector::AngleBetweenUnit(ci.Forward(data.headlookorientationjoint), dirtotarget);
        C3Vector crossresult = C3Vector::Cross(ci.Forward(data.headlookorientationjoint), dirtotarget);
        crossresult.Normalize();
        if (crossresult.y > 1.1920929e-07f)
            leftrightblendfactor *= -1.0f;
        if (ci.ignoremaxextent)
            break;
        if (leftrightblendfactor > data.headlookleftrightmaxangleinput || targetdist >= data.headlookdisablerange || leftrightblendfactor < data.headlookleftrightminangleinput) {
            reacquiretimer += dt;
            if (reacquiretimer > data.headlooktimeatmaxextent) {
                reacquiretimer = 0.0f;
                ci.currentheadlookstate = eHeadlookLostTarget;
                updownblendfactor = ci.headlookneutralupdown;
                leftrightblendfactor = ci.headlookneutralleftright;
                PlayLongBlinkAnimation(comp);
            }
        } else {
            reacquiretimer = 0.0f;
        }
        break;
    }
    case eHeadlookLostTarget: {
        float lr = ci.headlookspringlr.Goal() - ci.headlookspringlr.Current();
        float ud = ci.headlookspringud.Goal() - ci.headlookspringud.Current();
        float epsilon = 9.99999975e-05f;
        if (CMath::Abs(lr) < epsilon && CMath::Abs(ud) < epsilon) {
            ci.currentheadlookstate = eHeadlookIdle;
            PlayLongBlinkAnimation(comp);
        }
        break;
    }
    default:
        RAD_ASSERT(0);
        break;
    }
    float leftrightdiff = CMath::Abs(ci.prevleftrightblendfactor - leftrightblendfactor);
    float updowndiff = CMath::Abs(ci.prevupdownblendfactor - updownblendfactor);
    if (leftrightdiff > 5.28318548f) {
        if (kOutputHeadlookBlenderValues)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Headlook lr blend changed from [%f] to [%f], Diff: [%f].  Max is: %f", ci.prevleftrightblendfactor, leftrightblendfactor, leftrightdiff, 5.28318548f); } while (0);
        leftrightblendfactor = ci.prevleftrightblendfactor;
    }
    if (updowndiff > 2.64159274f) {
        if (kOutputHeadlookBlenderValues)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Headlook ud blend changed from [%f] to [%f], Diff: [%f].  Max is: %f", ci.prevleftrightblendfactor, leftrightblendfactor, updowndiff, 2.64159274f); } while (0);
        updownblendfactor = ci.prevupdownblendfactor;
    }
    ci.prevleftrightblendfactor = ci.headlookspringlr.Goal();
    ci.prevupdownblendfactor = ci.headlookspringud.Goal();
    ci.headlookspringlr.SetGoal(leftrightblendfactor);
    ci.headlookspringud.SetGoal(updownblendfactor);
    ci.headlookspringlr.TimeStep(dt);
    ci.headlookspringud.TimeStep(dt);
    ci.headlookenableblend = acs->LayerBlend(ci.animch.Component(), data.headlooklayer);
    if (kOutputHeadLayerBlends && !kOutputHeadBlenderInputs)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Headlook Layer Blend: %f", ci.headlookenableblend); } while (0);
    if (kOutputHeadBlenderInputs && !kOutputHeadLayerBlends)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Headlook Blender input -- GOAL: [LR: %f, UD: %f] | CURRENT: [LR: %f, UD: %f]", leftrightblendfactor, updownblendfactor, ci.headlookspringlr.Current(), ci.headlookspringud.Current()); } while (0);
    if (kOutputHeadLayerBlends && kOutputHeadBlenderInputs)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Headlook Blender input -- GOAL: [LR: %f, UD: %f] | CURRENT: [LR: %f, UD: %f] | LAYER BLEND: [%f]", leftrightblendfactor, updownblendfactor, ci.headlookspringlr.Current(), ci.headlookspringud.Current(), ci.headlookenableblend); } while (0);
    ci.headlookblender.SetBlenders(C2Vector(ci.headlookspringlr.Current(), ci.headlookspringud.Current()));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::UpdateEyeLookBlenders(SCompactPoolHandle comp, float dt)
{
    SR14HeadlookCI &ci = components.Get(comp);
    if (!ci.hasheadmodel)
        return;
    if (ci.flags.False(1u) && ci.currentheadlookstate == eHeadlookIdle)
        ci.currentheadlookstate = eHeadlookLooking;
    CModelCS::MT *mcs = ci.headmodelch.ComponentSystem<CModelCS>();
    C3Vector lookattarget = ci.headlooktargetpos;
    CTransfQ headtrans = mcs->ComputeLocalToWorldTransfQ(ci.headmodelch.Component());
    headtrans.Prepend(headjointtoeyecenteroffset);
    C3Vector dirtotarget = lookattarget - headtrans.T();
    dirtotarget.Normalize();
    float updownblendfactor = ci.headlookneutralupdown;
    float leftrightblendfactor = ci.headlookneutralleftright;
    switch (ci.currentheadlookstate) {
    case eHeadlookIdle:
        break;
    case eHeadlookHasTarget:
    case eHeadlookLooking: {
        updownblendfactor = C3Vector::AngleBetweenUnit(ci.HeadUp(), dirtotarget);
        dirtotarget = C3Vector::ProjectionOnPlane(dirtotarget, ci.HeadUp());
        dirtotarget.Normalize();
        leftrightblendfactor = C3Vector::AngleBetweenUnit(ci.HeadForward(), dirtotarget);
        C3Vector crossresult = C3Vector::Cross(ci.HeadForward(), dirtotarget);
        crossresult.Normalize();
        if (crossresult.y > 1.1920929e-07f)
            leftrightblendfactor *= -1.0f;
        break;
    }
    case eHeadlookLostTarget:
        break;
    default:
        RAD_ASSERT(0);
        break;
    }
    ci.smoothpursuitspringlr.SetGoal(leftrightblendfactor);
    ci.smoothpursuitspringud.SetGoal(updownblendfactor);
    ci.smoothpursuitspringlr.TimeStep(dt);
    ci.smoothpursuitspringud.TimeStep(dt);
    if (kOutputEyeLayerBlends && !kOutputEyeBlenderInputs)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Eyelook Layer Blend: %f", ci.smoothpursuitenableblend.Current()); } while (0);
    if (kOutputEyeBlenderInputs && !kOutputEyeLayerBlends)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Headlook Blender input -- GOAL: [LR: %f, UD: %f] | CURRENT: [LR: %f, UD: %f]", leftrightblendfactor, updownblendfactor, ci.smoothpursuitspringlr.Current(), ci.smoothpursuitspringud.Current()); } while (0);
    if (kOutputEyeLayerBlends && kOutputEyeBlenderInputs)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Headlook Blender input -- GOAL: [LR: %f, UD: %f] | CURRENT: [LR: %f, UD: %f] | LAYER BLEND: [%f]", leftrightblendfactor, updownblendfactor, ci.smoothpursuitspringlr.Current(), ci.smoothpursuitspringud.Current(), ci.headlookenableblend); } while (0);
    ci.smoothpursuitblender.SetBlenders(C2Vector(ci.smoothpursuitspringlr.Current(), ci.smoothpursuitspringud.Current()));
}
}}
namespace NRadEngine { namespace NRadGame {

void CR14HeadlookCS::UpdateVergence(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    if (ci.hasheadmodel) {
        C3Vector lookattarget = ci.headlooktargetpos;
        CTransfQ headtrans = ci.headmodelch.compsys->ComputeLocalToWorldTransfQ(ci.headmodelch.Component());
        headtrans.Prepend(headjointtoeyecenteroffset);
        float focusslope = (lookattarget - headtrans.T()).Mag();
        focusslope = CMath::Clamp(focusslope, data.vergencemindistance, data.vergencemaxdistance);
        float invslope = 1.0f / (data.vergencemaxdistance - data.vergencemindistance);
        ci.vergenceblendvalue = 1.0f - (focusslope - data.vergencemindistance) * invslope;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::UpdateBlinks(SCompactPoolHandle comp, float dt, __int64 idt) {
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!ci.hasheadmodel)
        return;
    ci.currentblinktimer -= dt;
    if (ci.currentblinktimer < 1.1920929e-07f) {
        CSimpleRandom ran((unsigned int)idt);
        ci.currentblinktimer = data.blinkratemin + ran.reals_() * (data.blinkratemax - data.blinkratemin);
        PlayBlinkAnimation(comp);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::TargetPlayer(::NRadEngine::SCompactPoolHandle comp, unsigned int enable, unsigned int targetpos)
{
    ::NRadEngine::NRadGame::SR14HeadlookCI &ci = components.Get(comp);

    ci.targetplayer = enable;

    if (targetpos == 0) {
        ci.targetplayerlefthand = 0;
        ci.targetplayerrighthand = 0;
    } else if (targetpos == 1) {
        ci.targetplayerlefthand = 1;
        ci.targetplayerrighthand = 0;
    } else if (targetpos == 2) {
        ci.targetplayerlefthand = 0;
        ci.targetplayerrighthand = 1;
    }

    if (ci.currentheadlookstate == ::NRadEngine::NRadGame::eHeadlookLooking) {
        ci.currentheadlookstate = ::NRadEngine::NRadGame::eHeadlookHasTarget;
        reacquiretimer = 0.0f;
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HeadlookCS::TargetActor(SCompactPoolHandle comp, CSymbol64 actor, CSymbol64 actorgs, CSymbol64 joint)
{
    SR14HeadlookCI &ci = components.Get(comp);
    ci.targetplayer = 0;
    ci.targetactor = actor;
    ci.targetactorgs = actorgs;
    ci.targetjoint = joint;
    if (ci.currentheadlookstate == eHeadlookLooking)
    {
        ci.currentheadlookstate = eHeadlookHasTarget;
        reacquiretimer = 0.0f;
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14HeadlookCS::PlayAnimation(SCompactPoolHandle comp, CSymbol64 animset, CSymbol64 animname, float blendtime, unsigned int mode, CSymbol64 layer, unsigned int headlook)
{
    SR14HeadlookCI &ci = components.Get(comp);
    unsigned __int64 udur = (unsigned __int64)(blendtime * 33333.0f);
    SPlayAnimSpec spec(animset, udur);
    spec.name = animname;
    spec.transitionparms.udurationin = udur;
    spec.transitionparms.blendcurvep = 0.5f;
    spec.transitionparms.blendcurves = 0.5f;
    spec.treemode = (EAnimTreeMode)mode;
    spec.parentnode = layer;
    CCharacterAnimationCS::MT *acs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
    if (headlook)
        acs->DeferredPlayAnimation(ci.animch.Component(), spec, gamespace->LevelName(), &ci.headlookanimtreetarget);
    else
        acs->DeferredPlayAnimation(ci.animch.Component(), spec, gamespace->LevelName(), 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::PlayBlinkAnimation(SCompactPoolHandle comp)
{
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!ci.hasheadmodel)
        return;
    unsigned __int64 numblinks = data.blinkanimations.Used();
    CRandom ran((unsigned int)GameSpaceClock()->RealTimeDeltaUs());
    unsigned int idx = ran.dice_((unsigned int)numblinks);
    PlayAnimation(comp, data.blinksanimset, data.blinkanimations[idx], 0.0f, 0, data.blinklayer, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HeadlookCS::PlayLongBlinkAnimation(SCompactPoolHandle comp) {
    SR14HeadlookCI &ci = components.Get(comp);
    const SR14HeadlookCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!ci.hasheadmodel)
        return;
    PlayAnimation(comp, data.blinksanimset, data.blinkstatechangeanimation, 0.0f, 0, data.blinklayer, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14HeadlookCS::RegisterBlender(SCompactPoolHandle comp, CSymbol64 blendername, CBlender *blender, unsigned int head)
{
    SR14HeadlookCI &ci = components.Get(comp);
    if (blender) {
        if (head) {
            CAnimationCS::MT *acs = ci.headanimch.ComponentSystem<CAnimationCS>();
            acs->DeferredRegisterBlender(ci.headanimch.Component(), blendername, blender);
        } else {
            CCharacterAnimationCS::MT *acs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
            acs->DeferredRegisterBlender(ci.animch.Component(), blendername, blender);
        }
    }
}

void CR14HeadlookCS::UnregisterBlender(SCompactPoolHandle comp, CSymbol64 blendername, unsigned int head)
{
    SR14HeadlookCI &ci = components.Get(comp);
    if (blendername != kEmptySymbol) {
        if (head) {
            CAnimationCS::MT *acs = ci.headanimch.ComponentSystem<CAnimationCS>();
            acs->DeferredUnregisterBlender(ci.headanimch.Component(), blendername);
        } else {
            CCharacterAnimationCS::MT *acs = ci.animch.ComponentSystem<CCharacterAnimationCS>();
            acs->DeferredUnregisterBlender(ci.animch.Component(), blendername);
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
C3Vector SR14HeadlookCI::Up(CSymbol64 joint)
{
    CCharacterAnimationCS::MT *acs = animch.ComponentSystem<CCharacterAnimationCS>();
    CTransformCS::MT *tcs = transformch.ComponentSystem<CTransformCS>();
    CTransfQ xf = acs->Joint(animch.Component(), joint);
    xf.Append(tcs->ComputeLocalToWorldTransfQ(transformch.Component()));
    return xf.R().LeftMultUnitY();
}
}
}

namespace NRadEngine {
namespace NRadGame {
C3Vector SR14HeadlookCI::Forward(CSymbol64 joint)
{
    CCharacterAnimationCS::MT *acs = animch.ComponentSystem<CCharacterAnimationCS>();
    CTransformCS::MT *tcs = transformch.ComponentSystem<CTransformCS>();
    CTransfQ xf = acs->Joint(animch.Component(), joint);
    xf.Append(tcs->ComputeLocalToWorldTransfQ(transformch.Component()));
    return xf.R().LeftMultUnitZ();
}
}
}

namespace NRadEngine { namespace NRadGame {

C3Vector SR14HeadlookCI::HeadUp() {
    CTransfQ trans = headmodelch.compsys->ComputeLocalToWorldTransfQ(headmodelch.Component());
    trans.Prepend(headjointtoeyecenteroffset);
    const CQuaternion &q = trans.R();
    float tx = q.x + q.x;
    float tz = q.z + q.z;
    float txx = q.x * tx;
    float tyx = q.y * tx;
    float twz = q.w * tz;
    float tyz = q.y * tz;
    float twx = q.w * tx;
    float tzz = q.z * tz;
    return C3Vector(tyx - twz, 1.0f - (txx + tzz), tyz + twx);
}
}}

namespace NRadEngine {
namespace NRadGame {

C3Vector SR14HeadlookCI::HeadForward()
{
    CTransfQ trans = headmodelch.compsys->ComputeLocalToWorldTransfQ(headmodelch.Component());
    trans.Prepend(headjointtoeyecenteroffset);
    const CQuaternion &q = trans.R();
    float tx = q.x + q.x;
    float ty = q.y + q.y;
    return C3Vector(q.z * tx + q.w * ty, q.z * ty - q.w * tx, 1.0f - (q.x * tx + q.y * ty));
}

}
}

namespace NRadEngine { namespace NRadGame {
int SR14HeadlookCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle comp)
{
    if (s.Version() == 0) {
        s.Copy(flags);
        s.Copy(currentblinktimer);
        s.Copy(currentheadlookstate);
        s.Copy(headlooktargetpos);
        s.Copy(targetplayer);
        s.Copy(targetplayerlefthand);
        s.Copy(targetplayerrighthand);
        s.Copy(targetactor);
        s.Copy(targetjoint);
        RAD_CHECK_RETURN(headlookblender.SaveLoad(s));
        s.Copy(vergenceblendvalue);
        s.Copy(headaddblendvalue);
        s.Copy(headlookenableblend);
        s.Copy(hasheadmodel);
        s.Copy(headlookspringlr);
        s.Copy(headlookspringud);
        s.Copy(smoothpursuitenableblend);
        s.Copy(smoothpursuitspringlr);
        s.Copy(smoothpursuitspringud);
        s.Copy(headaddspring);
        s.Copy(headlooksmoothtimelr);
        s.Copy(headlooksmoothtimeud);
        s.Copy(smoothpursuitsmoothtimelr);
        s.Copy(smoothpursuitsmoothtimeud);
        s.Copy(headlookneutralleftright);
        s.Copy(headlookneutralupdown);
        s.Copy(prevleftrightblendfactor);
        s.Copy(prevupdownblendfactor);
        s.Copy(ignoremaxextent);
    }
    if (s.Version() == 1) {
        s.Copy(flags);
        s.Copy(currentblinktimer);
        s.Copy(currentheadlookstate);
        s.Copy(headlooktargetpos);
        s.Copy(targetactor);
        s.Copy(targetactorgs);
        s.Copy(targetjoint);
        s.Copy(targetplayer);
        s.Copy(targetplayerlefthand);
        s.Copy(targetplayerrighthand);
        s.Copy(ignoremaxextent);
        RAD_CHECK_RETURN(headlookblender.SaveLoad(s));
        RAD_CHECK_RETURN(smoothpursuitblender.SaveLoad(s));
        s.Copy(vergenceblendvalue);
        s.Copy(headaddblendvalue);
        s.Copy(headlookenableblend);
        s.Copy(hasheadmodel);
        s.Copy(headlookspringlr);
        s.Copy(headlookspringud);
        s.Copy(smoothpursuitenableblend);
        s.Copy(smoothpursuitspringlr);
        s.Copy(smoothpursuitspringud);
        s.Copy(headaddspring);
        s.Copy(headlooksmoothtimelr);
        s.Copy(headlooksmoothtimeud);
        s.Copy(smoothpursuitsmoothtimelr);
        s.Copy(smoothpursuitsmoothtimeud);
        s.Copy(headlookneutralleftright);
        s.Copy(headlookneutralupdown);
        s.Copy(prevleftrightblendfactor);
        s.Copy(prevupdownblendfactor);
    }
    return 0;
}
}}
