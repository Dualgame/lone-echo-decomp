#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "gs/cglightmapresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgmeshlistresource.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/threading/cmutex.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/resource/cfileresourcetable.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/gs/cggpuparticleeffectinstance.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cgparticlesysteminstance.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/cirange.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/numerics/cnurbscurve.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/numerics/ccolor4f.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/c3lvector.h"
#include "engine/libs/numerics/cplane.h"
#include "engine/libs/gs/cgrendertargetstate.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/containers/cgrid3d.h"
#include "engine/libs/io/serializers.h"
#include "engine/libs/numerics/ccapsule.h"
#include "runtime/cquantizerresource.h"
#include "containers/cflags.h"
#include "essentials/csymbol64.h"
#include "os/input/csysgamepad_win.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "os/input/csysgamepad.h"

#include "gs/compute/cgcomputelighting.h"
#include "gs/cgresourcetracker.h"
#include "gs/compute/cgautoexposurecs.h"
#include "gs/cgshadowmappool.h"
namespace NRadEngine {

SJoystickDevice CSysGamePadWin::devices[12];

void CSysGamepad::Initialize()
{
    CSysGamePadWin::InitDInput();
    CountGamepads();
    CSysGamePadWin::InitXInput();
    CSysGamePadWin::InitDInputFFEffects();
}

void CSysGamepad::Shutdown()
{
    CSysGamePadWin::ShutdownDInput();
    CSysGamePadWin::ShutdownXInput();
}

unsigned int CSysGamepad::PortValid(unsigned __int64 index)
{
    if (CSysGamePadWin::IsPortValid(index)) {
        if (CSysGamePadWin::IsXInputPort(index))
            return CSysGamePadWin::PortValidXInput(index);
        else if (CSysGamePadWin::IsDInputPort(index))
            return CSysGamePadWin::PortValidDInput(index);
    }
    return 0;
}

}
namespace NRadEngine {
CFlagsT<unsigned int, 1> CSysGamepad::PortsValid()
{
    CFlagsT<unsigned int, 1> valid;
    for (unsigned __int64 i = 0; i < CSysGamePadWin::kMaxPorts; ++i) {
        if (CSysGamePadWin::IsXInputPort(i) && CSysGamePadWin::PortValidXInput(i))
            valid.Set_(i);
        if (CSysGamePadWin::IsDInputPort(i) && CSysGamePadWin::PortValidDInput(i))
            valid.Set_(i);
    }
    return valid;
}
}
namespace NRadEngine {

unsigned __int64 CSysGamepad::CountGamepads()
{
    unsigned __int64 count = CSysGamePadWin::CountXInputGamepads();
    count += CSysGamePadWin::CountDInputGamepads();
    return count;
}

EGamepadInputResult CSysGamepad::Update(unsigned __int64 portindex)
{
    if (CSysGamePadWin::IsPortValid(portindex)) {
        if (CSysGamePadWin::IsXInputPort(portindex))
            return CSysGamePadWin::UpdateXInputState(portindex);
        else if (CSysGamePadWin::IsDInputPort(portindex))
            return CSysGamePadWin::UpdateDInputState(portindex);
    }
    return eGamepadInputInvalidParameter;
}

void CSysGamepad::EnableMotor(unsigned __int64 portidx, float heavystrength, float lightstrength, float leftbuttonstrength, float rightbuttonstrength)
{
    (void)leftbuttonstrength; (void)rightbuttonstrength;
    if (CSysGamePadWin::IsPortValid(portidx)) {
        if (CSysGamePadWin::IsXInputPort(portidx))
            CSysGamePadWin::EnableXInputMotor(portidx, heavystrength, lightstrength);
        else if (CSysGamePadWin::IsDInputPort(portidx))
            CSysGamePadWin::EnableDInputMotor(portidx, heavystrength, lightstrength);
    }
}

void CSysGamepad::DisableMotor(unsigned __int64 portidx)
{
    if (CSysGamePadWin::IsPortValid(portidx)) {
        if (CSysGamePadWin::IsXInputPort(portidx))
            CSysGamePadWin::DisableXInputMotor(portidx);
        else if (CSysGamePadWin::IsDInputPort(portidx))
            CSysGamePadWin::DisableDInputMotor(portidx);
    }
}

}
