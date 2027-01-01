#include "game/r14/r14components/cr14toolabilitycs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitToolCI {
public:
    ::NRadEngine::NRadGame::CR14ToolAbilityManagerCS::MT * tamcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitToolCI) == 8, "sizeof NRadEngine::NRadGame::SInitToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitToolCI, tamcs) == 0, "offsetof NRadEngine::NRadGame::SInitToolCI::tamcs");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine { namespace NRadGame {
int SR14ToolAbilityCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    CSymbol64 currstate = kEmptySymbol;
    for (unsigned __int64 i = 0; i < sm.toolresourcestates.Used(); ++i) {
        if (sm.toolresourcestates.GetValue(i) == sm.cur) {
            currstate = sm.toolresourcestates.GetKeyID(i);
            break;
        }
    }
    CSymbol64 newstate = currstate;
    s.Copy(newstate);
    if (s.Loading() && newstate != currstate)
        sm.cur = sm.FindState(newstate);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityResourceStateMachine::AddState(CSymbol64 id, CR14ToolAbilityResourceState *state) {
    toolresourcestates.AddKeySorted(id, state);
    state->sm = this;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityResourceStateMachine::SwitchToState(CSymbol64 newstate) {
    CR14ToolAbilityResourceState *state = FindState(newstate);
    if (state) {
        RAD_ASSERT(target.All(newstateresources));
        if (cur)
            cur->Exit();
        cur = state;
        cur->Enter();
        toolability.ComponentSystem<CR14ToolAbilityCS>()->OnSwitchedState(cur);
    } else {
        RAD_ASSERT(0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityResourceStateMachine::UpdateShutdownState() {
    CR14ToolAbilityManagerCS::MT *tamcs = toolabilitymanager.ComponentSystem<CR14ToolAbilityManagerCS>();
    SToolResourceSet target = tamcs->TargetResources(toolabilitymanager.Component(), toolid);
    if (cur && !target.All(cur->resources))
        cur->UpdateShutdownState(target);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityCS::InitToolCI(SR14ToolAbilityCI &ci, const SR14ToolAbilityCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    CR14ToolAbilityManagerCS::MT *const &mcs = *static_cast<CR14ToolAbilityManagerCS::MT **>(context);
    ci.sm.cur = nullptr;
    ci.sm.toolabilitymanager.Set(mcs, mcs->Component(compid.actor, kEmptySymbol));
    ci.sm.toolability.Set(GetMT(), comphandle);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, cis); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, cis, compid); }
}}

namespace NRadEngine {
NRadEngine::NRadGame::CR14ToolAbilityCS::CR14ToolAbilityCS(const NRadEngine::CComponentSystemInit &init)
    : NRadEngine::CComponentSystem(init), data(nullptr), cis() {}
}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitToolCI init;
    init.tamcs = gamespace->FindComponentSystemMT<CR14ToolAbilityManagerCS>();
    if (!init.tamcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14toolabilitycs.cpp", 0xb9, RAD_SYM("RAD:DATA ERROR"), "Tool ability failed to find Tool Ability Manager so it can't initialize");
    return InitializeComponentsFromData(data, cis, &CR14ToolAbilityCS::InitToolCI, &init);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ToolAbilityCS::Finalize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Finalize());
    InitUI();
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
SToolResourceSet CR14ToolAbilityCS::ResourcesForState(SCompactPoolHandle cihandle, CSymbol64 state) const {
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    if (ci.sm.FindState(state)) {
        return ci.sm.FindState(state)->resources;
    } else {
        RAD_ASSERT(0);
        SToolResourceSet empty;
        empty.ClearAll();
        return empty;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
SToolResourceSet CR14ToolAbilityCS::ResourcesForCurrentState(SCompactPoolHandle cihandle) const {
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    if (ci.sm.cur)
        return ci.sm.cur->resources;
    SToolResourceSet none;
    none.bits = 0;
    return none;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityCS::SwitchToState(SCompactPoolHandle cihandle, CSymbol64 state) {
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    ci.sm.SwitchToState(state);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityCS::Update(SCompactPoolHandle cihandle) {
    SR14ToolAbilityCI &ci = cis.Get(cihandle);
    ci.sm.Update(GameSpaceClock()->TimeDelta());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityCS::UpdateShutdownState(SCompactPoolHandle cihandle) { cis.Get(cihandle).sm.UpdateShutdownState(); }
}}
