#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "numerics/c3vector.h"
#include "components/cinputcs.h"
#include "containers/ccompactpool.h"

#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/r14/r14utils/cr14scanrenderer.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
void CR14SnapshotToolActiveState::Enter() { skiptoggle = 1; }
}}
namespace NRadEngine { namespace NRadGame {
void CR14SnapshotToolActiveState::Exit() {}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14SnapshotToolActiveState::Update(float)
{
    CR14SnapshotToolCS *stcs = handle.compsys;
    SR14SnapshotToolCI &ci = stcs->snapshotcis.Get(handle.Component());
    CInputCS *inputcs = ci.input.compsys;
    if (skiptoggle)
        skiptoggle = 0;
    else if (stcs->scanrenderer->HasCapture() && inputcs->Pressed(ci.input.Component(), (unsigned __int64)stcs, ci.inputs.toggle, nullptr)) {
        CR14ToolAbilityManagerCS *tamcs = sm->toolabilitymanager.ComponentSystem<CR14ToolAbilityManagerCS>()->GetST();
        tamcs->QueueToolActivation(handle.Component(), (EToolAbilities)6, CR14SnapshotToolViewingState::ID());
    } else if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)stcs, ci.inputs.takesnapshot, nullptr)) {
        ci.capturequeued = 1;
        CR14ToolAbilityManagerCS *tamcs = sm->toolabilitymanager.ComponentSystem<CR14ToolAbilityManagerCS>()->GetST();
        tamcs->QueueToolActivation(handle.Component(), (EToolAbilities)6, CR14SnapshotToolViewingState::ID());
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SnapshotToolActiveState::UpdateShutdownState(SToolResourceSet)
{
    sm->SwitchToState(CR14SnapshotToolInactiveState::ID());
}
}
}

namespace NRadEngine {
void NRadGame::CR14SnapshotToolViewingState::HandleManipulation(float dt)
{
    NRadGame::CR14SnapshotToolCS * stcs = handle.compsys;
    NRadGame::SR14SnapshotToolCI & ci = stcs->snapshotcis.Get(handle.Component());
    const NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData & ssd = stcs->data->snapshotdatatable[ci.dataidx];
    CInputCS * inputcs = ci.input.compsys;
    SCompactPoolHandle ih = ci.input.Component();
    if (inputcs->Pressed(ih, (unsigned __int64)stcs, ci.inputs.center, nullptr)) {
        ci.screenoffset = C3Vector::zero;
        ci.scale = ssd.defaultzoom;
        ci.yaw = 0.0f;
    }
    C3Vector translation(
        -inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.translatex, nullptr),
        inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.translatey, nullptr),
        inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.translatez, nullptr));
    translation *= ssd.translatespeed * dt;
    ci.screenoffset -= translation;
    ci.yaw += inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.yaw, nullptr) * ssd.rotationspeed * dt;
    float zoomin = inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.zoomin, nullptr);
    float zoomout = inputcs->Analog(ih, (unsigned __int64)stcs, ci.inputs.zoomout, nullptr);
    ci.scale += (zoomin - zoomout) * (ssd.zoomrate * dt);
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SnapshotToolViewingState::Enter() {
    skiptoggle = 1;
    handle.ComponentSystem<CR14SnapshotToolCS>()->GetST()->scanrenderer->EnableRendering(1);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SnapshotToolViewingState::Exit()
{
    CR14SnapshotToolCS *stcs = handle.ComponentSystem<CR14SnapshotToolCS>()->GetST();
    stcs->scanrenderer->EnableRendering(0);
    SR14SnapshotToolCI &ci = stcs->snapshotcis.Get(handle.Component());
    ci.capturequeued = 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14SnapshotToolViewingState::Update(float dt)
{
    CR14SnapshotToolCS *stcs = handle.ComponentSystem<CR14SnapshotToolCS>()->GetST();
    SR14SnapshotToolCI &ci = stcs->snapshotcis.Get(handle.Component());
    CInputCS::MT *inputcs = ci.input.ComponentSystem<CInputCS>();
    if (skiptoggle)
        skiptoggle = 0;
    else if (inputcs->Pressed(ci.input.Component(), (unsigned __int64)stcs, ci.inputs.toggle, nullptr)) {
        sm->SwitchToState(CR14SnapshotToolActiveState::ID());
        return;
    }
    if (ci.capturequeued || inputcs->Pressed(ci.input.Component(), (unsigned __int64)stcs, ci.inputs.takesnapshot, nullptr)) {
        stcs->scanrenderer->TriggerCapture();
        stcs->scanrenderer->EnableRendering(1);
        ci.capturequeued = 0;
    }
    if (stcs->scanrenderer->RenderingEnabled()) {
        HandleManipulation(dt);
        const float kVisorOffset = -0.25f;
        const CTransfQS &visor = ci.playernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(ci.playernav.Component());
        CTransfQ visortransf(visor.T(), visor.Q(), visor.S().x);
        visortransf.OffsetT(C3Vector::unitz * kVisorOffset * visor.Q());
        CTransfQ trans;
        trans.R().FromEulerAngles(ci.yaw * 0.0174532924f, 0.0f, 0.0f);
        trans.S() = ci.scale;
        trans.Append(visortransf);
        trans.Append(CTransfQ(-ci.screenoffset * visor.Q()));
        stcs->scanrenderer->RenderingTransform() = trans;
    }
}
}
}
namespace NRadEngine { namespace NRadGame {
void CR14SnapshotToolViewingState::UpdateShutdownState(SToolResourceSet) { sm->SwitchToState(CR14SnapshotToolInactiveState::ID()); }
}}
namespace NRadEngine {
namespace NRadGame {
int SR14SnapshotToolCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(screenoffset);
    s.Copy(yaw);
    s.Copy(scale);
    s.Copy(capturequeued);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14SnapshotToolCS::InitSnapshotCI(SR14SnapshotToolCI &ci, const SR14SnapshotToolCD::SResource &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.screenoffset = C3Vector::zero;
    ci.yaw = 0.0f;
    ci.scale = cd.snapshotdatatable[dataidx].defaultzoom;
    ci.capturequeued = 0;
    ci.input.Find(gamespace, compid.actor, kEmptySymbol);
    ci.playernav.Find(gamespace, compid.actor, kEmptySymbol);
    const SncaComponentData::SLookupData &lookup = cd.lookuptable[dataidx];
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14snapshottoolcs.cpp", 246, RAD_SYM("RAD:DATA ERROR"), "Invalid input component on actor %s!", gamespace->ActorName(lookup.actorid).String());
    if (!ci.input.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14snapshottoolcs.cpp", 250, RAD_SYM("RAD:DATA ERROR"), "Invalid input component on actor %s!", gamespace->ActorName(lookup.actorid).String());
    const CTableXT<SInputActionData> &inputs = cd.inputtable[dataidx];
    ci.input.ComponentSystem<CInputCS>()->GetST()->BindInputs(ci.input.Component(), (unsigned __int64)this, inputs, 0);
    ci.inputs.toggle = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Toggle")));
    ci.inputs.takesnapshot = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("TakeSnapshot")));
    ci.inputs.center = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Center")));
    ci.inputs.translatex = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("TranslateX")));
    ci.inputs.translatey = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("TranslateY")));
    ci.inputs.translatez = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("TranslateZ")));
    ci.inputs.yaw = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Yaw")));
    ci.inputs.zoomin = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ZoomIn")));
    ci.inputs.zoomout = inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ZoomOut")));
    ci.activestate.resources.Set(eToolResourceFaceButton4);
    ci.activestate.handle.Set(GetMT(), comphandle);
    ci.activestate.skiptoggle = 0;
    ci.viewingstate.resources.Set(eToolResourceLeftArm);
    ci.viewingstate.resources.Set(eToolResourceRightArm);
    ci.viewingstate.resources.Set(eToolResourceLeftAnalog);
    ci.viewingstate.resources.Set(eToolResourceRightAnalog);
    ci.viewingstate.resources.Set(eToolResourceFaceButton4);
    ci.viewingstate.resources.Set(eToolResourceFaceButton3);
    ci.viewingstate.resources.Set(eToolResourceLeftStickButton);
    ci.viewingstate.handle.Set(GetMT(), comphandle);
    RAD_RETURN_ON_ERROR(InitializeToolData(comphandle, eSnapshotTool, CR14SnapshotToolInactiveState::ID(), &ci.inactivestate, CR14SnapshotToolActiveState::ID(), &ci.activestate, CR14SnapshotToolViewingState::ID(), &ci.viewingstate));
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14SnapshotToolCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(CR14ToolAbilityCS::SaveLoadInternal(s));
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, snapshotcis));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SnapshotToolCS::SaveLoadComponentInternal(CGameSaveStream& s, SComponentID compid) {
    RAD_RETURN_ON_ERROR(CR14ToolAbilityCS::SaveLoadComponentInternal(s, compid));
    return SaveLoadComponentInstance(s, snapshotcis, compid);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14SnapshotToolCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CR14ToolAbilityCS::Initialize());
    scanrenderer = CGlobal<CR14Game>(nullptr)->ScanRenderer();
    if (!scanrenderer)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14snapshottoolcs.cpp", 315, RAD_SYM("RAD:DATA ERROR"), "Failed to intialize the snapshot tool because couldn't find the scan rendering system on the game");
    RAD_CHECK_RETURN(InitializeBufferFromData(data, cis, snapshotcis, &CR14SnapshotToolCS::InitSnapshotCI, nullptr));
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14SnapshotToolCS::InitUI() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SnapshotToolCS::Shutdown() {
    snapshotcis.Shutdown();
    data = nullptr;
    return CComponentSystem::Shutdown();
}
}}
