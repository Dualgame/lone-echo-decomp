#include "components/cinputcs.h"
#include "input/cinputlistener.h"
#include "containers/ccompactpool.h"
#include "input/cinputdevice.h"
#include "essentials/cglobal.h"
#include "simulation/cclock.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "components/ccomponentsystem.h"
#include "input/cinputcontext.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/input/cinputcontextstack.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
int CInputCS::InitInputCI(SInputCI &ci, const SInputCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.nextalias = 0;
    ci.listener = RAD_NEW_IN_(*mspace, CInputListener)(&CGlobal<CInputDeviceSet>::Instance()->Gamepad(0));
    ci.listener->RemoveAllBindings();
    CMemory::Fill(ci.devices, 0, sizeof(ci.devices));
    ci.vibrationdisabled = 0;
    ci.shakes.Setup(CMemParmsT<unsigned __int64>(8, 0, mspace));
    ci.actions.Setup(CMemParmsT<unsigned __int64>(128, 0, mspace));
    ci.inputcontextstack.Setup(CMemParmsT<unsigned __int64>(8, 0, mspace));
    CSymbol64 actorname = gamespace->ActorName(compid.actor);
    unsigned __int64 gpidx = (unsigned __int64)-1;
    unsigned __int64 kbidx = (unsigned __int64)-1;
    unsigned __int64 mouidx = (unsigned __int64)-1;
    unsigned __int64 tpidx = (unsigned __int64)-1;
    unsigned __int64 motidx = (unsigned __int64)-1;
    unsigned __int64 mcidx = (unsigned __int64)-1;
    gamespace->GetST()->Game()->InputDevicesForActor(actorname, gpidx, kbidx, mouidx, tpidx, motidx, mcidx);
    SetInputDevices(comphandle, gpidx, kbidx, mouidx, tpidx, motidx, mcidx);
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 CInputCS::FindAlias(SInputCI &ci, unsigned __int64 user, unsigned __int64 useralias) const
{
    unsigned __int64 index = ci.actions.BinarySearch<SInputAction, SInputAction>(SInputAction(user, useralias));
    if (index < ci.actions.Used())
        return ci.actions[index].alias;
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
unsigned __int64 CInputCS::FindAliasWithContext(SInputCI &ci, unsigned __int64 user, unsigned __int64 useralias, CInputContext *context) const
{
    const unsigned __int64 alias = FindAlias(ci, user, useralias);
    const CInputAction *action = ci.listener->Action(alias);
    if (action && !ci.inputcontextstack.CanReadValue(context, action->bindings))
        return (unsigned __int64)-1;
    return alias;
}
}

namespace NRadEngine {
void CInputCS::AddShake(SInputCI &ci, const SControllerShake &shake)
{
    if (shake.data.identifier != kEmptySymbol) {
        if (shake.data.insertiontype == 1) {
            for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
                if (ci.shakes[i].data.identifier == shake.data.identifier) {
                    ci.shakes.Remove(i, 1);
                    --i;
                }
            }
        } else if (shake.data.insertiontype == 2) {
            for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
                if (ci.shakes[i].data.identifier == shake.data.identifier)
                    return;
            }
        }
    }
    unsigned __int64 idx = (unsigned __int64)-1;
    ci.shakes.BinarySearch<SControllerShake, unsigned int>(shake.data.priority, idx);
    if (idx != (unsigned __int64)-1)
        ci.shakes.Insert(idx, shake, 1);
}
}

namespace NRadEngine {
void CInputCS::UpdateMotorState(SInputCI &ci) {
    if (!ci.shakes.Used() || ci.vibrationdisabled) {
        DisableMotor(ci);
    } else {
        SShakeValues values(0.0f);
        for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
            const SControllerShakeData &shake = ci.shakes[i].data;
            values.heavyamp = ApplyShakeValue(values.heavyamp, shake.heavymotor.amplitude, shake.heavymotor.application);
            values.lightamp = ApplyShakeValue(values.lightamp, shake.lightmotor.amplitude, shake.lightmotor.application);
            values.leftbuttonamp = ApplyShakeValue(values.leftbuttonamp, shake.leftbuttonmotor.amplitude, shake.leftbuttonmotor.application);
            values.rightbuttonamp = ApplyShakeValue(values.rightbuttonamp, shake.rightbuttonmotor.amplitude, shake.rightbuttonmotor.application);
        }
        values.Clamp();
        const float total = values.heavyamp + values.lightamp + values.leftbuttonamp + values.rightbuttonamp;
        if (CMath::FuzzyCmpEQ(total, 0.0f, 4.76837158e-07f))
            DisableMotor(ci);
        else
            EnableMotor(ci, values);
    }
}
}

namespace NRadEngine {
void CInputCS::ProcessShakes(SInputCI& ci)
{
    float dt = GameSpaceClock()->RealTimeDelta();
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
        auto& shake = ci.shakes[i];
        shake.timeelapsed += dt;
        if (shake.data.seconds < -1.1920929e-7f)
            continue;
        if (shake.timeelapsed > shake.data.seconds) {
            ci.shakes.Remove(i, 1);
            --i;
        }
    }
}
}

namespace NRadEngine {
float CInputCS::ApplyShakeValue(float current, float value, unsigned __int64 mixmode) {
    switch (mixmode) {
    case 0:
        return current + value;
    case 1:
        return current - value;
    case 2:
        return CMath::Max(current, value);
    case 3:
        return CMath::Min(current, value);
    case 4:
        return value;
    }
    return current;
}
}

namespace NRadEngine {
void CInputCS::BindInput(SInputCI &ci, unsigned __int64 user, const SInputActionData &actiondata, unsigned __int64 action) {
    unsigned __int64 count = actiondata.bindings.Used();
    if (count > 0) {
        for (unsigned __int64 i = 0; i < count; ++i)
            BindInput(ci, user, action, actiondata.bindings[i]);
        unsigned __int64 alias = FindAlias(ci, user, action);
        if (ci.listener->HasDevice(alias)) {
            ci.listener->SetHoldTime(alias, actiondata.holdtime);
            ci.listener->SetValueRange(alias, actiondata.valuerange);
            ci.listener->SetUseRange(alias, actiondata.userange);
        }
    }
}
}

namespace NRadEngine {
void CInputCS::BindInput(SInputCI &ci, unsigned __int64 user, unsigned __int64 useralias, const SInputBindingData &binding) {
    CInputDevice *device = 0;
    if (binding.devicetype == RAD_SYM("Gamepad"))
        device = ci.devices[0];
    else if (binding.devicetype == RAD_SYM("MC"))
        device = ci.devices[1];
    else if (binding.devicetype == RAD_SYM("Keyboard"))
        device = ci.devices[2];
    else if (binding.devicetype == RAD_SYM("TouchPad"))
        device = ci.devices[4];
    else if (binding.devicetype == RAD_SYM("Mouse"))
        device = ci.devices[3];
    else if (binding.devicetype == RAD_SYM("Motion"))
        device = ci.devices[5];
    if (device)
        BindInput(ci, user, useralias, *device, device->InputID(binding.input));
}
}

namespace NRadEngine {
void CInputCS::BindInput(SInputCI &ci, unsigned __int64 user, unsigned __int64 useralias, CInputDevice &device, unsigned __int64 input)
{
    CAllocatorSelect select_(mspace);
    SInputAction action(user, useralias);
    unsigned __int64 index;
    if (!ci.actions.BinarySearch(action, index)) {
        ci.actions.Insert(index, action, 1);
        ci.actions[index].alias = ci.nextalias;
        ++ci.nextalias;
    }
    ci.listener->Bind(ci.actions[index].alias, device, input);
}
}

namespace NRadEngine {
void CInputCS::OnComponentDisabled(SCompactPoolHandle comp) {
    SInputCI &ci = components.Get(comp);
    ci.shakes.RemoveAll();
    UpdateMotorState(ci);
}
}

namespace NRadEngine {
int CInputCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    erval = InitializeComponentsFromData(datatable, components, &CInputCS::InitInputCI, nullptr);
    if (erval)
        return erval;

    nextshakeid = 0;
    return 0;
}
}

namespace NRadEngine {
int CInputCS::Finalize()
{
    int result = CComponentSystem::Finalize();
    if (result)
        return result;
    const unsigned __int64 n = components.numitems;
    for (unsigned __int64 i = 0; i < n; ++i)
        components.entries[i].listener->Refresh(0);
    return 0;
}
}

namespace NRadEngine {
int CInputCS::Shutdown()
{
    const unsigned __int64 iused = components.numitems;
    for (unsigned __int64 i = 0; i < iused; ++i) {
        SInputCI &ci = components.entries[i];
        if (ci.devices[0])
            static_cast<CGamepadInputDevice *>(ci.devices[0])->DisableMotor();
        RAD_DELETE_IN_(*mspace, ci.listener);
        ci.listener = nullptr;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CInputCS::Update()
{
    const unsigned __int64 dt = GameSpaceMT()->Clock()->realtimedeltaus;
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SInputCI &ci = components.entries[i];
        if (ci.devices[2] && ci.devices[2]->Valid())
            ci.listener->SetDevice(ci.devices[2], 2);
        if (ci.devices[4] && ci.devices[4]->Valid())
            ci.listener->SetDevice(ci.devices[4], 4);
        ci.listener->Refresh(dt);
        ProcessShakes(ci);
        UpdateMotorState(ci);
    }
}
}

namespace NRadEngine {
void CInputCS::SetInputDevices(SCompactPoolHandle component, unsigned __int64 gpidx, unsigned __int64 kbidx, unsigned __int64 mouidx, unsigned __int64 tpidx, unsigned __int64 motidx, unsigned __int64 mcidx)
{
    CGlobal<CInputDeviceSet, 0> dset(nullptr);
    if (dset.Valid())
    {
        SInputCI &ci = components.Get(component);
        if (gpidx != (unsigned __int64)-1 && gpidx < 8)
        {
            ci.devices[0] = &dset->gamepads[gpidx];
            ci.listener->SetDevice(ci.devices[0], 0);
        }
        if (kbidx != (unsigned __int64)-1 && kbidx < 8)
        {
            ci.devices[2] = &dset->keyboards[kbidx];
            ci.listener->SetDevice(ci.devices[2], 2);
        }
        if (mouidx != (unsigned __int64)-1 && mouidx < 8)
        {
            ci.devices[3] = &dset->mice[mouidx];
            ci.listener->SetDevice(ci.devices[3], 3);
        }
        if (tpidx != (unsigned __int64)-1 && tpidx < 2)
        {
            ci.devices[4] = &dset->touchpads[tpidx];
            ci.listener->SetDevice(ci.devices[4], 4);
        }
        if (motidx != (unsigned __int64)-1 && motidx < 1)
        {
            ci.devices[5] = &dset->motions[motidx];
            ci.listener->SetDevice(ci.devices[5], 5);
        }
        if (mcidx != (unsigned __int64)-1 && mcidx < 8)
        {
            ci.devices[1] = &dset->motioncontrollers[mcidx];
            ci.listener->SetDevice(ci.devices[1], 1);
        }
    }
}
}

namespace NRadEngine {
void CInputCS::BindInputs(SCompactPoolHandle component, unsigned __int64 user, const CTableXT<SInputActionData> &actions, unsigned __int64 offset) {
    SInputCI &ci = components.Get(component);
    unsigned __int64 numactions = actions.Count();
    if (ci.actions.Count() + numactions > 0x80) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to register '%llu' input actions, which would put the table limit '%llu' over the max", numactions, ci.actions.Count() + numactions - 0x80); } while (0);
        return;
    }
    for (unsigned __int64 i = 0; i < numactions; ++i)
        BindInput(ci, user, actions[i], offset + i);
}
}

namespace NRadEngine {
void CInputCS::BindInput(SCompactPoolHandle handle, unsigned __int64 user, const SInputActionData *actiondata, unsigned __int64 input) {
    BindInput(components.Get(handle), user, *actiondata, input);
}
}

namespace NRadEngine {
inline SInputAction::SInputAction(unsigned __int64 u, unsigned __int64 ua) : user(u), useralias(ua), alias((unsigned __int64)-1) {}
void CInputCS::ClearBinding(SCompactPoolHandle component, unsigned __int64 user, unsigned __int64 useralias)
{
    SInputCI &ci = components.Get(component);
    unsigned __int64 idx = ci.actions.BinarySearch<SInputAction, SInputAction>(SInputAction(user, useralias));
    if (idx != (unsigned __int64)-1)
    {
        ci.listener->ClearBinding(ci.actions[idx].alias);
        ci.actions.Remove(idx, 1);
    }
}
}

namespace NRadEngine {
void CInputCS::ClearAllBindingsForUser(SCompactPoolHandle component, unsigned __int64 user)
{
    SInputCI &ci = components.Get(component);
    for (unsigned __int64 idx = 0; idx < ci.actions.Used(); ++idx) {
        SInputAction &action = ci.actions[idx];
        if (action.user == user) {
            ci.listener->ClearBinding(action.alias);
            ci.actions.Remove(idx, 1);
            --idx;
        }
    }
}
}

namespace NRadEngine {
__int64 CInputCS::Digital(SCompactPoolHandle component, unsigned __int64 user, unsigned __int64 useralias, CInputContext *context) const
{
    SInputCI &ci = components.Get(component);
    return ci.listener->Digital(FindAliasWithContext(ci, user, useralias, context));
}
}

namespace NRadEngine {
float CInputCS::Analog(SCompactPoolHandle component, unsigned __int64 user, unsigned __int64 useralias, CInputContext *context) const {
    SInputCI &ci = components.Get(component);
    return ci.listener->Analog(FindAliasWithContext(ci, user, useralias, context));
}
}

namespace NRadEngine {
unsigned int CInputCS::Pressed(SCompactPoolHandle hcomp, unsigned __int64 alias, unsigned __int64 fallback, CInputContext *context) const {
    SInputCI &ci = components.Get(hcomp);
    return ci.listener->Pressed(FindAliasWithContext(ci, alias, fallback, context));
}
}

namespace NRadEngine {
unsigned int CInputCS::Released(SCompactPoolHandle cmpt, unsigned __int64 a, unsigned __int64 b, CInputContext *context) const {
    SInputCI &ci = components.Get(cmpt);
    return ci.listener->Released(FindAliasWithContext(ci, a, b, context));
}
}

namespace NRadEngine {
unsigned int CInputCS::Held(SCompactPoolHandle component, unsigned __int64 user, unsigned __int64 useralias, unsigned __int64 elapsed, CInputContext *context) const
{
    SInputCI &ci = components.Get(component);
    return ci.listener->Held(FindAliasWithContext(ci, user, useralias, context), elapsed);
}
}

namespace NRadEngine {
float CInputCS::DeviceInputState(SCompactPoolHandle component, unsigned __int64 devidx, CSymbol64 inputname) const {
    const SInputCI &ci = components.Get(component);
    if (ci.devices[devidx]) {
        const unsigned __int64 inputid = ci.devices[devidx]->InputID(inputname);
        return ci.devices[devidx]->InputState(inputid);
    }
    return 0.0f;
}
}

namespace NRadEngine {
unsigned __int64 CInputCS::Shake(SCompactPoolHandle component, SControllerShakeData shake)
{
    if (CMath::FuzzyCmpEQ(shake.seconds, 0.0f, 1.1920929e-07f))
        return (unsigned __int64)-1;
    SControllerShake sshake(shake);
    sshake.id = nextshakeid++;
    AddShake(components.Get(component), sshake);
    return sshake.id;
}
}

namespace NRadEngine {
void CInputCS::RemoveShake(SCompactPoolHandle component, unsigned __int64 id)
{
    SInputCI &ci = components.Get(component);
    if (ci.shakes.Used() == 0)
        return;
    bool removed = false;
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i) {
        if (ci.shakes[i].id == id) {
            ci.shakes.Remove(i, 1);
            --i;
            removed = true;
            break;
        }
    }
    if (removed && ci.shakes.Used() == 0)
        UpdateMotorState(ci);
}
}

namespace NRadEngine {
unsigned int CInputCS::IsShakeActive(SCompactPoolHandle component, unsigned __int64 id) {
    const SInputCI &ci = components.Get(component);
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); ++i)
        if (ci.shakes[i].id == id)
            return 1;
    return 0;
}
}

namespace NRadEngine {
void CInputCS::UpdateShake(SCompactPoolHandle cmpt, unsigned __int64 id, SControllerShakeData data) {
    SInputCI &ci = components.Get(cmpt);
    for (unsigned __int64 i = 0; i < ci.shakes.Used(); i++) {
        SControllerShake &shake = ci.shakes[i];
        if (shake.id == id) {
            shake.data.heavymotor = data.heavymotor;
            shake.data.lightmotor = data.lightmotor;
            shake.data.leftbuttonmotor = data.leftbuttonmotor;
            shake.data.rightbuttonmotor = data.rightbuttonmotor;
            break;
        }
    }
}
}
