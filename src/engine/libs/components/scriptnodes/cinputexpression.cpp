#include "engine/libs/components/scriptnodes/cinputexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
void CInputExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    if (deviceidx == (unsigned __int64)-1) {
        CComponentHandle<CInputCS> hinput;
        SComponentNodeUtils::ComponentHandle(context, hinput, actor, component);
        if (!hinput.Valid()) {
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "InputExpression", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
                } while (0);
            } while (0);
            return;
        }
        unsigned __int64 devtype = (unsigned __int64)-1;
        if (inputdevice == RAD_SYM("Gamepad")) {
            devtype = 0;
        } else if (inputdevice == RAD_SYM("MC")) {
            devtype = 1;
        } else if (inputdevice == RAD_SYM("Keyboard")) {
            devtype = 2;
        } else if (inputdevice == RAD_SYM("TouchPad")) {
            devtype = 4;
        } else if (inputdevice == RAD_SYM("Mouse")) {
            devtype = 3;
        } else if (inputdevice == RAD_SYM("Motion")) {
            devtype = 5;
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "InputExpression encountered an unknown device type: %s",
                                    inputdevice.String());
            } while (0);
            return;
        }
        const CInputCS::MT *ics = hinput.ComponentSystem<CInputCS>();
        output.output = ics->DeviceInputState(hinput.Component(), devtype, inputname);
    } else {
        CGlobal<CInputDeviceSet> devices(nullptr);
        CInputDevice *device = nullptr;
        if (inputdevice == RAD_SYM("Gamepad")) {
            device = &devices->Gamepad(deviceidx);
        } else if (inputdevice == RAD_SYM("Keyboard")) {
            device = &devices->Keyboard(deviceidx);
        } else if (inputdevice == RAD_SYM("Mouse")) {
            device = &devices->Mouse(deviceidx);
        } else if (inputdevice == RAD_SYM("TouchPad")) {
            device = &devices->TouchPad(deviceidx);
        } else if (inputdevice == RAD_SYM("Motion")) {
            device = &devices->Motion(deviceidx);
        } else if (inputdevice == RAD_SYM("MC")) {
            device = &devices->MotionController(deviceidx);
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "InputExpression encountered an unknown device type: %s",
                                    inputdevice.String());
            } while (0);
            return;
        }
        if (device != nullptr) {
            const unsigned __int64 inputid = device->InputID(inputname);
            output.output = device->InputState(inputid);
        }
    }
}
}
