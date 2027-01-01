#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "components/ccomponentsystem.h"
#include "input/cinputdevice.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/input/cinputdevice.h"
#include "game/cgamesavestream.h"
#include "containers/ccompactpool.h"
#include "engine/libs/error/cerrmsg.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/animation/canimcontroller.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/input/cinputlistener.h"

namespace NRadEngine {
int NRadGame::SR14ToolAbilityManagerCI::SaveLoad(CGameSaveStream& s, CComponentSystem&, SCompactPoolHandle)
{
    s.CopyTable(resources);
    s.Copy(nexttoolpending);
    s.Copy(nexttoolpendingindex);
    s.Copy(newactivationsthisframe);
    s.Copy(pendingactivations);
    s.Copy(itertoolindex);
    s.Copy(abilitymask);
    return 0;
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityManagerCS::InitManagerCI(SR14ToolAbilityManagerCI &ci, const SR14ToolAbilityManagerCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    CSimpleMap<EToolAbilities, SR14ToolAbility> &toolabilities = ToolAbilities(dataidx);
    RAD_ASSERT(toolabilities.Used() == 0);
    ci.abilitymask = 0;
    ci.nodeid = gamespace->GetST()->ActorNodeID(cd.lookup.actorid);
    ci.itertoolindex = 0;
    ci.nexttoolpending = 0;
    ci.cutteridx = (unsigned __int64)-1;
    ci.scanneridx = (unsigned __int64)-1;
    ci.notoolidx = (unsigned __int64)-1;
    ci.dataidx = dataidx;
    ci.hplayernav.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
    if (!ci.hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14toolabilitymanagercs.cpp", 0x4d, RAD_SYM("RAD:CODE ERROR"), "R14ToolAbilityManager unable to find R14PlayerNav.");

    SIterTool notool;
    notool.tool = eNoTool;
    ci.itertools.Grow(notool);
    ci.notoolidx = ci.itertools.Last();

    SIterTool cutter;
    cutter.tool = eCutter;
    cutter.state = CR14CutterToolActiveState::ID();
    ci.itertools.Grow(cutter);
    ci.cutteridx = ci.itertools.Last();

    SIterTool scanningtool;
    scanningtool.tool = eScanningTool;
    scanningtool.state = CR14ScanningToolPointScanState::ID();
    ci.itertools.Grow(scanningtool);
    ci.scanneridx = ci.itertools.Last();

    SIterTool snapshottool;
    snapshottool.tool = eSnapshotTool;
    snapshottool.state = CR14SnapshotToolActiveState::ID();
    ci.itertools.Grow(snapshottool);
    ci.snapshotidx = ci.itertools.Last();

    toolabilities.Init(eToolAbilitiesCount, 0, CMemoryContext::CurrentPtr());
    {
        SR14ToolAbility notool;
        notool.targetresources.bits = 0;
        toolabilities.AddKeySorted(eNoTool, notool);
    }
    for (unsigned __int64 i = 0; i < eToolAbilityResourcesCount; ++i) {
        ci.resources.Grow();
        ci.resources.GetLast().inuse = 0;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::FlushPendingActivation(SCompactPoolHandle ci, const SToolActivation &activation)
{
    SR14ToolAbility &ability = ToolAbilityFromID(ci, activation.tool);
    ability.targetresources = activation.resources;
    if (activation.tool != eNoTool)
        ability.tool.ComponentSystem<CR14ToolAbilityCS>()->GetST()->SwitchToState(ability.tool.Component(), activation.state);
    for (unsigned __int64 resourceidx = 0; resourceidx < eToolAbilityResourcesCount; ++resourceidx) {
        EToolAbilityResources resource = (EToolAbilityResources)resourceidx;
        if (ability.targetresources.True(resource))
            SetResourceInUse(ci, resource, 1, activation.tool);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityManagerCS::SaveLoadInternal(CGameSaveStream &s)
{
    RAD_RETURN_ON_ERROR(CComponentSystem::SaveLoadInternal(s));
    SR14ToolAbility dummyability;
    unsigned __int64 numcitoolabilities = citoolabilities.Used();
    s.Copy(numcitoolabilities);
    for (unsigned __int64 i = 0; i < citoolabilities.Used(); ++i) {
        CSymbol64 actorid = kEmptySymbol;
        CSymbol64 compid = kEmptySymbol;
        CSimpleMap<EToolAbilities, SR14ToolAbility> *abilities = nullptr;
        if (s.Saving()) {
            abilities = &citoolabilities[i];
            actorid = datatable->GetEntry(i)->lookup.actornodeid;
            compid = datatable->GetEntry(i)->lookup.name;
        }
        s.Copy(actorid);
        s.Copy(compid);
        if (s.Loading()) {
            for (unsigned __int64 j = 0; j < citoolabilities.Used(); ++j) {
                if (datatable->GetEntry(j)->lookup.actornodeid == actorid && datatable->GetEntry(j)->lookup.name == compid) {
                    abilities = &citoolabilities[j];
                    break;
                }
            }
        }
        unsigned __int64 numabilities = abilities ? abilities->Used() : 0;
        s.Copy(numabilities);
        for (unsigned __int64 j = 0; j < numabilities; ++j) {
            RAD_ASSERT(abilities);
            EToolAbilities key = eNoTool;
            SR14ToolAbility *ability = nullptr;
            if (s.Saving()) {
                key = abilities->GetKeyID(j);
                ability = &abilities->GetValue(j);
            }
            s.Copy(key);
            if (s.Loading()) {
                unsigned __int64 abilityidx;
                if (abilities && abilities->FindKey(key, abilityidx))
                    ability = &abilities->GetValue(abilityidx);
                else
                    ability = &dummyability;
            }
            RAD_ASSERT(ability != nullptr);
            RAD_RETURN_ON_ERROR(ability->SaveLoad(s));
        }
    }
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, cis));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityManagerCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, cis, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
CR14ToolAbilityManagerCS::CR14ToolAbilityManagerCS(const CComponentSystemInit & init)
    : CComponentSystem(init),
      cis(),
      datatable(0),
      input(&CGlobal<CInputDeviceSet>::Instance()->gamepads[0]),
      citoolabilities(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityManagerCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    unsigned __int64 used = datatable->Used();
    citoolabilities.Setup(CMemParmsT<unsigned __int64>(used, 0, CMemoryContext::CurrentPtr()), 0);
    citoolabilities.GrowAll(0);
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, cis, &CR14ToolAbilityManagerCS::InitManagerCI, 0));
    input.SetDevice(&CGlobal<CInputDeviceSet>::Instance()->gamepads[0], 0);
    input.RemoveAllBindings();
    input.Bind(1, 0x16, 0);
    input.Bind(0, 0x17, 0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14ToolAbilityManagerCS::Shutdown() { return CComponentSystem::Shutdown(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::HandleInput(SCompactPoolHandle hcomp) {
    if (!CGlobal<CR14Game>(0)->UseTouchControls()) {
        SR14ToolAbilityManagerCI &ci = cis.Get(hcomp);
        CR14PlayerNavCS::MT *navcs = ci.hplayernav.ComponentSystem<CR14PlayerNavCS>();
        if (navcs && navcs->IsDying(ci.hplayernav.Component()))
            return;
        input.Refresh(1000);
        if (input.Pressed(1))
            PrevToolAbility(hcomp);
        else if (input.Pressed(0))
            NextToolAbility(hcomp);
    }
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableGrabDuringTouchTools;
extern const unsigned __int64 kAllowIronManDuringTools;
namespace NRadGame {
void CR14ToolAbilityManagerCS::SetResourceInUse(SCompactPoolHandle cihandle, EToolAbilityResources resourceidx, unsigned int inuse, EToolAbilities tool)
{
    RAD_ASSERT(resourceidx < eToolAbilityResourcesCount);
    SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    SToolAbilityResource &resource = ci.resources[resourceidx];
    unsigned int touch = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    if (resource.inuse == inuse)
        return;
    resource.inuse = inuse;
    if (inuse)
        resource.toolusing = tool;
    CR14PlayerNavCS::MT *playernavcs = ci.hplayernav.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayernavpool = ci.hplayernav.Component();
    switch (resourceidx) {
    case eToolResourceRightArm:
        if (!kEnableGrabDuringTouchTools || !touch) {
            unsigned int wasattached = playernavcs->HoldingWall(hplayernavpool);
            playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFGrabRight, eR14PDCToolManager, !inuse);
            playernavcs->DeferredForceReleaseHeldObject(hplayernavpool, (EArm)1, 0);
            if (inuse && wasattached && !playernavcs->HoldingWall(hplayernavpool))
                playernavcs->DeferredSetVelocity(hplayernavpool, C3Vector::zero);
        }
        if (!kAllowIronManDuringTools)
            playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFIronManRight, eR14PDCToolManager, !inuse);
        break;
    case eToolResourceLeftArm:
        if (!kEnableGrabDuringTouchTools || !touch) {
            unsigned int wasattached = playernavcs->HoldingWall(hplayernavpool);
            playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFGrabLeft, eR14PDCToolManager, !inuse);
            playernavcs->DeferredForceReleaseHeldObject(hplayernavpool, (EArm)0, 0);
            if (inuse && wasattached && !playernavcs->HoldingWall(hplayernavpool))
                playernavcs->DeferredSetVelocity(hplayernavpool, C3Vector::zero);
        }
        if (!kAllowIronManDuringTools)
            playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFIronManLeft, eR14PDCToolManager, !inuse);
        break;
    case eToolResourceFaceButton3: break;
    case eToolResourceFaceButton4: break;
    case eToolResourceLeftStickButton:
        playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFSpeedBoost, eR14PDCToolManager, !inuse);
        break;
    case eToolResourceLeftAnalog:
        playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFAnalogLeft, eR14PDCToolManager, !inuse);
        break;
    case eToolResourceRightAnalog:
        playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFAnalogRight, eR14PDCToolManager, !inuse);
        break;
    case eToolResourceLeftShoulder1:
    case eToolResourceRightShoulder1:
        playernavcs->DeferredEnableFeature(hplayernavpool, eR14PCFBumpers, eR14PDCToolManager, !inuse);
        break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::Update()
{
    for (unsigned __int64 i = 0; i < cis.numenabled; ++i) {
        SR14ToolAbilityManagerCI &ci = cis.entries[i];
        CSimpleMap<EToolAbilities, SR14ToolAbility> &toolabilities = ToolAbilities(ci.dataidx);
        SCompactPoolHandle cihandle = cis.HandleFromOwner(cis.owners[i]);
        HandleInput(cihandle);
        if (ci.nexttoolpending) {
            ci.nexttoolpending = 0;
            QueueIterToolActivation(cihandle, ci.nexttoolpendingindex);
        }
        while (ci.newactivationsthisframe.Used() > 0) {
            SToolActivation toolactivation = ci.newactivationsthisframe.GetFirst();
            ci.newactivationsthisframe.Dequeue();
            SR14ToolAbility &ability = ToolAbilityFromID(cihandle, toolactivation.tool);
            CR14ToolAbilityCS::MT *tacs = ability.tool.ComponentSystem<CR14ToolAbilityCS>();
            SToolResourceSet resourcestoactivate;
            if (toolactivation.tool != eNoTool)
                resourcestoactivate = tacs->ResourcesForState(ability.tool.Component(), toolactivation.state);
            else
                resourcestoactivate.ClearAll();
            unsigned int conflict = 0;
            for (unsigned int j = 0; j < ci.pendingactivations.Used(); ++j) {
                SToolActivation &pending = ci.pendingactivations.GetEntry(j);
                if (pending.resources.Any(resourcestoactivate)) {
                    conflict = 1;
                    break;
                }
            }
            if (conflict)
                continue;
            for (unsigned __int64 resourceidx = 0; resourceidx < eToolAbilityResourcesCount; ++resourceidx) {
                EToolAbilityResources resource = (EToolAbilityResources)resourceidx;
                if (toolactivation.tool != eNoTool && !resourcestoactivate.True(resource))
                    continue;
                SToolAbilityResource &toolresource = ci.resources[resource];
                if (toolresource.inuse) {
                    SR14ToolAbility &usingability = ToolAbilityFromID(cihandle, toolresource.toolusing);
                    usingability.targetresources.Clear(resource);
                }
            }
            ci.pendingactivations.Enqueue(toolactivation);
        }
        for (unsigned __int64 toolidx = 0; toolidx < toolabilities.Used(); ++toolidx) {
            if (toolabilities.GetKeyID(toolidx) == eNoTool)
                continue;
            SR14ToolAbility &ability = toolabilities.GetValue(toolidx);
            SToolResourceSet resourcesforactivestate = ability.tool.ComponentSystem<CR14ToolAbilityCS>()->ResourcesForCurrentState(ability.tool.Component());
            if (!ability.targetresources.All(resourcesforactivestate))
                ability.tool.ComponentSystem<CR14ToolAbilityCS>()->GetST()->UpdateShutdownState(ability.tool.Component());
        }
        for (unsigned __int64 resourceidx = 0; resourceidx < eToolAbilityResourcesCount; ++resourceidx) {
            EToolAbilityResources resource = (EToolAbilityResources)resourceidx;
            SToolAbilityResource &toolresource = ci.resources[resource];
            if (toolresource.inuse) {
                SR14ToolAbility &ability = ToolAbilityFromID(cihandle, toolresource.toolusing);
                SToolResourceSet resourcesforactivestate = ability.tool.ComponentSystem<CR14ToolAbilityCS>()->ResourcesForCurrentState(ability.tool.Component());
                if (!resourcesforactivestate.True(resource))
                    SetResourceInUse(cihandle, resource, 0, eNoTool);
            }
        }
        for (unsigned int paidx = 0; paidx < ci.pendingactivations.Used(); ++paidx) {
            SToolActivation &pendingactivation = ci.pendingactivations.GetEntry(paidx);
            unsigned int canactivate = 1;
            for (unsigned __int64 resourceidx = 0; resourceidx < eToolAbilityResourcesCount; ++resourceidx) {
                EToolAbilityResources resource = (EToolAbilityResources)resourceidx;
                if (pendingactivation.resources.True(resource) & ci.resources[resource].inuse) {
                    canactivate = 0;
                    break;
                }
            }
            if (canactivate) {
                FlushPendingActivation(cihandle, pendingactivation);
                ci.pendingactivations.Remove(paidx);
            }
        }
        for (unsigned __int64 toolidx = 0; toolidx < toolabilities.Used(); ++toolidx) {
            if (toolabilities.GetKeyID(toolidx) == eNoTool)
                continue;
            SR14ToolAbility &ability = toolabilities.GetValue(toolidx);
            SToolResourceSet resourcesforactivestate = ability.tool.ComponentSystem<CR14ToolAbilityCS>()->ResourcesForCurrentState(ability.tool.Component());
            if (ability.targetresources.All(resourcesforactivestate))
                ability.tool.ComponentSystem<CR14ToolAbilityCS>()->GetST()->Update(ability.tool.Component());
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::QueueToolActivation(SCompactPoolHandle cihandle, EToolAbilities abilityid, CSymbol64 state)
{
    SToolActivation activation;
    activation.tool = abilityid;
    activation.state = state;
    SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    if (abilityid != eNoTool) {
        SR14ToolAbility &ability = ToolAbilityFromID(cihandle, abilityid);
        if (ability.tool.Valid()) {
            activation.resources = ability.tool.ComponentSystem<CR14ToolAbilityCS>()->ResourcesForState(ability.tool.Component(), state);
        } else {
            RAD_ASSERT(false);
            return;
        }
    } else {
        activation.resources.ClearAll();
    }
    ci.newactivationsthisframe.Enqueue(activation);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14ToolAbilityManagerCS::QueueIterToolActivation(SCompactPoolHandle cihandle, unsigned __int64 idx)
{
    SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    SIterTool itertool = ci.itertools[idx];
    if (IsAbilityAllowed(ci.abilitymask, ToolAbilityFromID(cihandle, itertool.tool).requiredmask)) {
        ci.itertoolindex = idx;
        QueueToolActivation(cihandle, itertool.tool, itertool.state);
        return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::NextToolAbility(SCompactPoolHandle cihandle) {
    NRadGame::SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    unsigned __int64 newitertoolindex = ci.itertoolindex;
    for (unsigned __int64 i = 0; i < ci.itertools.Used(); ++i) {
        newitertoolindex = (newitertoolindex + 1) % ci.itertools.Used();
        if (QueueIterToolActivation(cihandle, newitertoolindex))
            break;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::PrevToolAbility(SCompactPoolHandle cihandle) {
    NRadGame::SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    unsigned __int64 newitertoolindex = ci.itertoolindex;
    for (unsigned __int64 i = 0; i < ci.itertools.Used(); ++i) {
        if (newitertoolindex > 0)
            --newitertoolindex;
        else
            newitertoolindex = ci.itertools.Used() - 1;
        if (QueueIterToolActivation(cihandle, newitertoolindex))
            break;
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14ToolAbilityManagerCS::AddToolAbility(SCompactPoolHandle cihandle, EToolAbilities abilityid, CComponentHandle<CR14ToolAbilityCS> tool)
{
    SR14ToolAbilityManagerCI &ci = cis.Get(cihandle);
    CSimpleMap<EToolAbilities, SR14ToolAbility> &toolabilities = ToolAbilities(ci.dataidx);
    SR14ToolAbility rec;
    rec.tool = tool;
    rec.targetresources.bits = 0;
    switch (abilityid) {
    case eNoTool:
    case eCutter:
    case eScanningTool:
    case eSnapshotTool: rec.requiredmask = 0xffff; break;
    default: rec.requiredmask = 0; break;
    }
    toolabilities.AddKeySorted(abilityid, rec);
}
}}

namespace NRadEngine { namespace NRadGame {
const SToolResourceSet &CR14ToolAbilityManagerCS::TargetResources(SCompactPoolHandle cihandle, EToolAbilities abilityid) {
    CSimpleMap<EToolAbilities, SR14ToolAbility> &toolabilities = ToolAbilities(cis.Get(cihandle).dataidx);
    const unsigned __int64 idx = toolabilities.FindKey(abilityid);
    RAD_ASSERT(idx != (unsigned __int64)-1);
    return toolabilities.GetValue(idx).targetresources;
}
}}
