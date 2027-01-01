#include "viewer/cviewervrcamera.h"
#include "input/cinputdevice.h"
#include "input/cinputlistener.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/essentials/cglobal.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "vr/cvr.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"

#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/profile/ctimer.h"

namespace NRadEngine {
static float SignedPress(const CInputListener &in, unsigned __int64 action) { return in.Pressed(action) ? CMath::Sign(in.Analog(action)) : 0.0f; }
}
namespace NRadEngine {
void NRadEngine::CViewerVRCamera::BindInput(NRadEngine::CInputListener &in) {
    in.SetDevice(&NRadEngine::CGlobal<NRadEngine::CInputDeviceSet, 0>::Instance()->gamepads[0], 0);
    in.actions.RemoveAll();
    in.Bind(0, 0x16, 0);
    in.Bind(1, 0x17, 0);
    in.Bind(2, 0x14, 0);
    in.Bind(4, 0x15, 0);
    in.Bind(6, 0x11, 0);
    in.Bind(7, 0x13, 0);
    in.Bind(8, 1, 0);
    in.Bind(9, 0, 0);
    in.Bind(0xa, 9, 0);
    in.Bind(0xb, 8, 0);
    in.Bind(0xc, 0x1e, 0);
}
}

namespace NRadEngine {
void CViewerVRCamera::UpdateVRTransform()
{
    CQuaternion rot = CVR::Orientation();
    C3Vector headoffset = CVR::Position();
    headoffset += cameraoffset;
    vrtransf.SetT(headoffset);
    vrtransf.SetR(rot);
}
}

namespace NRadEngine {

void CViewerVRCamera::HandleInput(CInputListener &in)
{
    if (!timer.SavedMilliSeconds())
        timer.RememberMilliSeconds();
    const float dt = CMath::Min(timer.DeltaSecondsF(), 0.016666f);
    timer.RememberSecondsF();
    UpdateVRTransform();
    if (!enableinput)
        return;
    if (in.Pressed(0xc))
        cameraoffset = -CVR::Position();
    const unsigned int modifier = 0;
    CTransfQS fulltransform = vrtransf;
    fulltransform.Append(transform);
    C34Matrix view(fulltransform);
    C3Vector right = view.Row0();
    C3Vector up = view.Row1();
    C3Vector forward = view.Row2();
    C3Vector pos = transform.T();
    const float speedup = 60.0f * dt;
    float speedfactor = in.Analog(7) != 0.0f ? 10.0f : 2.0f;
    if (in.Analog(6) != 0.0f)
        speedfactor *= 0.25f;
    speedfactor *= speedmultiplier;
    __int64 val = modifier ? 0 : in.Digital(0) - in.Digital(1);
    pos += right * (((float)val - in.Analog(9)) * speed) * speedup * speedfactor;
    if (!modifier)
        val = in.Digital(2) - in.Digital(4) + in.Digital(3) - in.Digital(5);
    pos += up * ((float)val * speed) * speedup * speedfactor;
    pos += forward * (in.Analog(8) * speed) * speedup * speedfactor;
    transform.SetT(pos);
    float rotx = SignedPress(in, 0xb) * -30.0f * 0.0174532924f;
    float roty = SignedPress(in, 0xa) * -30.0f * 0.0174532924f;
    CQuaternion qh;
    CQuaternion qv;
    qh.FromAngleAxis(rotx, C3Vector::unity);
    qv.FromAngleAxis(roty, C3Vector::unitx);
    CQuaternion rot = fulltransform.Q();
    rot = qh * rot * qv;
    if (fulltransform.Q() != rot) {
        rot = rot.Normalized() * vrtransf.Q().Inverse();
        transform.SetQ(rot);
    }
}
}

namespace NRadEngine {
CViewerVRCamera::CViewerVRCamera(unsigned int viewport)
    : CViewerCamera(viewport)
    , input(&CGlobal<CInputDeviceSet>::Instance()->Gamepad(0))
    , speedmultiplier(1.0f)
    , cameraoffset(0.0f)
{
    SetFovy(CVR::LeftEyeFovy());
    BindInput(input);
    CQuaternion q;
    q.FromAngleAxis(3.14159274f, C3Vector::unity);
    transform.SetR(q);
}
}

namespace NRadEngine {
void CViewerVRCamera::Update(unsigned int handleinput)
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
