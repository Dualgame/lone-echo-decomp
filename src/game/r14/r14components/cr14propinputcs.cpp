#include "input/cinputcontext.h"
#include "components/sactor.h"
#include "containers/ccompactpool.h"
#include "game/cncagame.h"
#include "input/cinputcontextstack.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "game/r14/r14utils/cr14utils.h"
#include "components/canimationcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14syncgrabcs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include <stddef.h>
#include "game/r14/r14components/cr14propinputcs.h"
#include "components/ccomponentsystem.h"
#include "components/cinputcs.h"
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { namespace NRadGame { class CR14SyncGrabCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitPropInputCI {
public:
    ::NRadEngine::CAnimationCS * acs;
    ::NRadEngine::NRadGame::CR14SyncGrabCS * sgcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitPropInputCI) == 24, "sizeof NRadEngine::NRadGame::SInitPropInputCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPropInputCI, acs) == 0, "offsetof NRadEngine::NRadGame::SInitPropInputCI::acs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPropInputCI, sgcs) == 8, "offsetof NRadEngine::NRadGame::SInitPropInputCI::sgcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitPropInputCI, tics) == 16, "offsetof NRadEngine::NRadGame::SInitPropInputCI::tics");
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine { namespace NRadGame {
int SR14PropInputCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(flags);
    s.Copy(action);
    if (s.Loading() && action != (unsigned __int64)-1)
        static_cast<CR14PropInputCS &>(cs).SaveLoadBind(*this);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PropInputCS::OnComponentDisabled(SCompactPoolHandle hcomponent)
{
    SR14PropInputCI& ci = components.Get(hcomponent);
    if (ci.flags.True(1))
    {
        if (ci.flags.True(2))
        {
            unsigned __int64 action = ci.action;
            CInputCS* ics = inputhandle.ComponentSystem<CInputCS>();
            ics->DeferredClearBinding(inputhandle.Component(), (unsigned __int64)this, ci.action);
            ics->DeferredPopInputContext(inputhandle.Component(), action == 0 ? ci.lhcontext : ci.rhcontext);
            ci.action = (unsigned __int64)-1;
            const SR14PropInputCD::SRuntimeData& rd = data->runtimedatatable[ci.dataidx];
            if (ci.flags.True(4) && rd.releasedevent != kEmptySymbol)
            {
                SComponentID compid = components.Owner(hcomponent);
                gamespace->SendComponentEvent(rd.releasedevent, compid.actor, compid.componentname);
            }
            CR14TouchAnimBlendersCS* tabcs = touchblenders.ComponentSystem<CR14TouchAnimBlendersCS>();
            if (rd.useindex)
                tabcs->DeferredSetManualControl(!action ? 1 : 4, 0);
            if (rd.usethumb)
                tabcs->DeferredSetManualControl(!action ? 0 : 3, 0);
            if (rd.usehand)
                tabcs->DeferredSetManualControl(!action ? 2 : 5, 0);
        }
        ci.flags = 0;
    }
}
}}

namespace NRadEngine {
extern const float kIndexFingerSmoothTime;
extern const float kThumbSmoothTime;
extern const float kHandTriggerSmoothTime;
namespace NRadGame {
int CR14PropInputCS::InitPropInputCI(SR14PropInputCI &ci, const SR14PropInputCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitPropInputCI *init = static_cast<const SInitPropInputCI *>(context);
    ci.dataidx = dataidx;
    ci.action = (unsigned __int64)-1;
    ci.flags = 0;
    ci.indexspring.SetSmoothTime(kIndexFingerSmoothTime);
    ci.thumbspring.SetSmoothTime(kThumbSmoothTime);
    ci.handspring.SetSmoothTime(kHandTriggerSmoothTime);
    ci.tih = init->tics->Component(compid.actor, kEmptySymbol);
    if (init->sgcs)
        ci.sgh = init->sgcs->Component(compid.actor, kEmptySymbol);

    const SR14PropInputCD::SInitData &id = cd.initdatatable[ci.dataidx];
    ci.lhcontext = RAD_NEW_IN_(*mspace, CInputContext)(CInputContext::DefaultInit());
    ci.lhcontext->Initialize(id.lhcontext);
    ci.rhcontext = RAD_NEW_IN_(*mspace, CInputContext)(CInputContext::DefaultInit());
    ci.rhcontext->Initialize(id.rhcontext);

    const SR14PropInputCD::SRuntimeData &rd = cd.runtimedatatable[ci.dataidx];
    if (rd.blendername != kEmptySymbol) {
        if (!init->acs)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14propinputcs.cpp", 154, RAD_SYM("RAD:DATA ERROR"), "No valid animation component system for gamespace %s", gamespace->LevelNameStr());
        ci.ah = init->acs->Component(compid.actor, kEmptySymbol);
        if (!init->acs->IsComponentValid(ci.ah))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14propinputcs.cpp", 159, RAD_SYM("RAD:DATA ERROR"), "Invalid animation component for actor %s", gamespace->ActorName(compid.actor).String());
    }
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14PropInputCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PropInputCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PropInputCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    inputhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    animhandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    touchblenders.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    SInitPropInputCI init;
    init.sgcs = gamespace->GetST()->FindComponentSystem<CR14SyncGrabCS>();
    init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
    init.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    return InitializeComponentsFromData(data, components, &CR14PropInputCS::InitPropInputCI, &init);
}
}}

namespace NRadEngine { namespace NRadGame {

int CR14PropInputCS::RemoveReferences()
{
    CComponentHandle<CInputCS> *h = &inputhandle;
    if (h->Valid()) {
        CInputCS *input = h->ComponentSystem<CInputCS>();
        input->ClearAllBindingsForUser(h->Component(), (unsigned __int64)this);
        for (unsigned short i = 0; i < components.numitems; ++i) {
            SR14PropInputCI &ci = components.entries[i];
            if (ci.action != ~0ull) {
                input->PopInputContext(h->Component(), ci.action == 0 ? ci.lhcontext : ci.rhcontext);
            }
        }
    }
    return CComponentSystem::RemoveReferences();
}

}}

namespace NRadEngine { namespace NRadGame {

int CR14PropInputCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        SR14PropInputCI &ci = components.entries[i];
        CAllocator *allocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(mspace);
        mspace->Free(CMemory::Destruct(ci.lhcontext));
        CMemoryContext::SetCurrent(allocator);
        allocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(mspace);
        mspace->Free(CMemory::Destruct(ci.rhcontext));
        CMemoryContext::SetCurrent(allocator);
    }
    components.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}

}}

namespace NRadEngine {
namespace NRadGame {
void CR14PropInputCS::Update()
{
    CInputCS::MT *ics = inputhandle.ComponentSystem<CInputCS>();
    CAnimationCS::MT *pacs = animhandle.ComponentSystem<CAnimationCS>();
    CR14TouchAnimBlendersCS::MT *tabcs = touchblenders.ComponentSystem<CR14TouchAnimBlendersCS>();
    CAnimationCS::MT *acs = gamespace->FindComponentSystemMT<CAnimationCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CR14SyncGrabCS::MT *sgcs = gamespace->FindComponentSystemMT<CR14SyncGrabCS>();
    float dt = GameSpaceClock()->TimeDelta();

    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14PropInputCI &ci = components.entries[i];
        const SR14PropInputCD::SRuntimeData &rd = data->runtimedatatable[ci.dataidx];
        const unsigned int held = tics->Held(ci.tih);
        unsigned __int64 action = tics->GrabbedByArm(ci.tih, eLeftArm) ? 0 : 1;
        unsigned int lefthand = action == 0;
        if (!held) {
            if (ci.flags.True(1)) {
                if (ci.flags.True(2)) {
                    lefthand = ci.action == 0;
                    ics->DeferredClearBinding(inputhandle.Component(), (unsigned __int64)this, ci.action);
                    ics->DeferredPopInputContext(inputhandle.Component(), lefthand ? ci.lhcontext : ci.rhcontext);
                    ci.action = (unsigned __int64)-1;
                    if (ci.flags.True(4) && rd.releasedevent != kEmptySymbol) {
                        SComponentID compid = components.owners[i];
                        gamespace->SendComponentEvent(rd.releasedevent, compid.actor, compid.componentname);
                    }
                    if (rd.useindex)
                        tabcs->DeferredSetManualControl(lefthand ? 1 : 4, 0);
                    if (rd.usethumb)
                        tabcs->DeferredSetManualControl(lefthand ? 0 : 3, 0);
                    if (rd.usehand)
                        tabcs->DeferredSetManualControl(lefthand ? 2 : 5, 0);
                }
                ci.flags = 0;
            }
            continue;
        }
        if (ci.flags.False(1)) {
            ci.flags.Set(1);
            if (sgcs && sgcs->IsComponentValid(ci.sgh) && sgcs->ActiveGrab(ci.sgh) != rd.grabname)
                continue;
            ci.flags.Set(2);
            ci.action = lefthand ? 0 : 1;
            ics->DeferredBindInput(inputhandle.Component(), (unsigned __int64)this, lefthand ? &rd.lhaction : &rd.rhaction, ci.action);
            ics->DeferredPushInputContext(inputhandle.Component(), lefthand ? ci.lhcontext : ci.rhcontext);
            ci.indexspring.SetGoal(0.0f);
            ci.indexspring.ResetCurrent();
            ci.thumbspring.SetGoal(0.0f);
            ci.thumbspring.ResetCurrent();
            ci.handspring.SetGoal(0.0f);
            ci.handspring.ResetCurrent();
            if (rd.useindex)
                tabcs->DeferredSetManualControl(lefthand ? 1 : 4, 1);
            if (rd.usethumb)
                tabcs->DeferredSetManualControl(lefthand ? 0 : 3, 1);
            if (rd.usehand)
                tabcs->DeferredSetManualControl(lefthand ? 2 : 5, 1);
        }
        if (ci.flags.False(2))
            continue;

        SComponentID compid = components.owners[i];
        CInputContext *context = ci.action == 0 ? ci.lhcontext : ci.rhcontext;
        if (rd.pressedevent != kEmptySymbol && ics->Pressed(inputhandle.Component(), (unsigned __int64)this, ci.action, context)) {
            gamespace->SendComponentEvent(rd.pressedevent, compid.actor, compid.componentname);
            ci.flags.Set(4);
        }
        if (rd.releasedevent != kEmptySymbol && ics->Released(inputhandle.Component(), (unsigned __int64)this, ci.action, context)) {
            gamespace->SendComponentEvent(rd.releasedevent, compid.actor, compid.componentname);
            ci.flags.Clear(4);
        }
        float val = ics->Analog(inputhandle.Component(), (unsigned __int64)this, ci.action, context);
        ci.indexspring.SetGoal(val);
        ci.thumbspring.SetGoal(val);
        ci.handspring.SetGoal(val);
        ci.indexspring.TimeStep(dt);
        ci.thumbspring.TimeStep(dt);
        ci.handspring.TimeStep(dt);
        if (rd.blendername != kEmptySymbol)
            acs->DeferredSetBlenderValue(ci.ah, rd.blendername, ci.indexspring.Current());
        const SR14PropInputCD::SPropHandBlenders &blenders = lefthand ? rd.lhblenders : rd.rhblenders;
        if (blenders.index != kEmptySymbol)
            pacs->DeferredSetBlenderValue(animhandle.Component(), blenders.index, ci.indexspring.Current());
        if (blenders.thumb != kEmptySymbol)
            pacs->DeferredSetBlenderValue(animhandle.Component(), blenders.thumb, ci.thumbspring.Current());
        if (blenders.hand != kEmptySymbol)
            pacs->DeferredSetBlenderValue(animhandle.Component(), blenders.hand, ci.handspring.Current());
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PropInputCS::SaveLoadBind(SR14PropInputCI& ci)
{
    CInputCS* ics = inputhandle.ComponentSystem<CInputCS>();
    const SR14PropInputCD::SRuntimeData& rd = data->runtimedatatable[ci.dataidx];
    const unsigned int lefthand = ci.action == 0;
    const SInputActionData* actiondata = lefthand ? &rd.lhaction : &rd.rhaction;
    ics->BindInput(inputhandle.Component(), (unsigned __int64)this, actiondata, ci.action);
    ics->PushInputContext(inputhandle.Component(), lefthand ? ci.lhcontext : ci.rhcontext);
}
}}
