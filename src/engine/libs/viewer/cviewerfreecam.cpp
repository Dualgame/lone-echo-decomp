#include "viewer/cviewerfreecam.h"
#include "essentials/cglobal.h"
#include "input/cinputdevice.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"

#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgdisplay.h"
namespace NRadEngine {
void CViewerFreeCam::BindInput(CInputListener& listener)
{
    listener.SetDevice(&CGlobal<CInputDeviceSet>::Instance()->gamepads[viewportidx], 0);
    listener.actions.RemoveAll();
    listener.Bind(1, 22, 0);
    listener.Bind(2, 23, 0);
    listener.Bind(3, 20, 0);
    listener.Bind(5, 21, 0);
    listener.Bind(7, 17, 0);
    listener.Bind(8, 19, 0);
    listener.Bind(9, 1, 0);
    listener.Bind(10, 0, 0);
    listener.Bind(11, 9, 0);
    listener.Bind(12, 8, 0);
}
}

#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/profile/ctimer.h"
namespace NRadEngine {
void CViewerFreeCam::HandleInput(CInputListener &in)
{
    if (!timer.SavedMilliSeconds())
        timer.RememberMilliSeconds();
    float dt = timer.DeltaSecondsF();
    timer.RememberSecondsF();
    if (!enableinput)
        return;
    const unsigned int modifier = 0;
    C34Matrix view(transform);
    C3Vector right = view.Row0();
    C3Vector up = view.Row1();
    C3Vector forward = view.Row2();
    C3Vector pos = view.Row3();
    const float speedup = 60.0f * dt;
    float speedfactor = in.Analog(8) != 0.0f ? 10.0f : 2.0f;
    if (in.Analog(7) != 0.0f)
        speedfactor *= 0.25f;
    speedfactor *= speedmultiplier;
    __int64 val = modifier ? 0 : in.Digital(1) - in.Digital(2);
    pos += right * (((float)val - in.Analog(0xa)) * speed) * speedup * speedfactor;
    if (!modifier)
        val = in.Digital(3) - in.Digital(5) + in.Digital(4) - in.Digital(6);
    pos += up * ((float)val * speed) * speedup * speedfactor;
    pos += forward * (in.Analog(9) * speed) * speedup * speedfactor;
    transform.SetT(pos);
    CQuaternion qh;
    CQuaternion qv;
    qh.FromAngleAxis(-in.Analog(0xc) * rotationalspeed * speedup, C3Vector::unity);
    qv.FromAngleAxis(-in.Analog(0xb) * rotationalspeed * speedup, C3Vector::unitx);
    CQuaternion rot = transform.Q();
    rot = qh * rot * qv;
    if (transform.Q() != rot) {
        rot.Normalize();
        transform.SetQ(rot);
    }
}
}

namespace NRadEngine {
CViewerFreeCam::CViewerFreeCam(unsigned int index)
    : CViewerCamera(index), input(&CGlobal<CInputDeviceSet, 0>::Instance()->gamepads[0]),
      timer(), speedmultiplier(1.0f), padding() {
    BindInput(input);
}
}

namespace NRadEngine {
void CViewerFreeCam::Update(unsigned int handleinput)
{
    input.Refresh(1000);
    if (handleinput)
        HandleInput(input);
    if (display)
        SetAspectRatio(CGRenderConfig::ViewportAspectRatio(viewportidx, display->Size()));
    else
        SetAspectRatio(1.0f);
}
}
