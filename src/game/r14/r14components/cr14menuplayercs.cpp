#include "game/r14/r14components/cr14menuplayercs.h"
#include "numerics/c3vector.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "containers/ccompactpool.h"
#include "vr/cvr.h"
#include "engine/libs/vr/cvr.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kMenuGamespaces[] = {
    RAD_SYM("mnu_master"),
};
}}
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/viewer/cviewervrcamera.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine { namespace NRadGame {
int CR14MenuPlayerCS::InitMenuPlayerCI(SR14MenuPlayerCI &ci, const SR14MenuPlayerCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.hself.Set(GetMT(), hcomp);
    ci.htransform.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    if (!ci.htransform.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14menuplayercs.cpp", 58, RAD_SYM("RAD:DATA ERROR"), "No CTransformCS found on menuplayer '%llu'", dataidx);
    ci.hmodel.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    if (!ci.hmodel.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14menuplayercs.cpp", 62, RAD_SYM("RAD:DATA ERROR"), "No CModelCS found on menuplayer '%llu'", dataidx);
    ci.hbody.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    if (!ci.hbody.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14menuplayercs.cpp", 66, RAD_SYM("RAD:DATA ERROR"), "No CR14BodyCS found on menuplayer '%llu'", dataidx);
    ci.hanim.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    if (!ci.hanim.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No CAnimationCS component found on menuplayer '%llu'", dataidx); } while (0);
    ci.hinput.Find(GameSpaceMT(), compid.actor, kEmptySymbol);
    if (!ci.hinput.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No CInputCS component found on menuplayer '%llu'", dataidx); } while (0);
    BindInput(ci);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14MenuPlayerCS::ApplyPlayerCamera(SR14MenuPlayerCI &ci)
{
    if (!(*datatable)[ci.dataidx].usecamera)
        return;
    CCameraNode *cameranode = CGlobal<CEngine>(nullptr)->CameraNode(0);
    CTransfQS playerfinaltransf = FinalTransformNoVR(ci.hself.Component());
    CViewerVRCamera *vrcam = CGlobal<CR14Game>(nullptr)->VRCamera();
    if (cameranode && vrcam) {
        CTransfQS transform = playerfinaltransf;
        cameranode->SetT(transform.T());
        cameranode->SetQ(transform.R());
        cameranode->SetNearPlane(vrcam->NearPlane());
        cameranode->SetFarPlane(vrcam->FarPlane());
        C2Vector displaysize(CGlobal<CGDisplay>::Instance()->Size());
        cameranode->SetFieldOfView(static_cast<float>(2.0 * CMath::ArcTan(CMath::Tan(static_cast<double>(vrcam->FovY() * 0.5f)) * displaysize.x / displaysize.y)));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::CalibrateTransform(SR14MenuPlayerCI &ci, const CTransfQ &xf) {
    ci.transform.SetT(xf.T());
    ci.transform.SetR(xf.R());
    ci.transform.SetS(C3Vector::one);
    CVR::CalibrateOrigin();
    ci.vroffset.SetI();
    ci.hbody.ComponentSystem<CR14BodyCS>()->DeferredResetBodySprings(ci.hbody.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::CalibrateTransform(SR14MenuPlayerCI &ci) {
    C3Vector forward = ci.vrtransf.R().LeftMultUnitZ();
    forward.y = 0.0f;
    forward.Normalize();
    float angle = C3Vector::AngleBetween(forward, C3Vector::unitz);
    if (forward.Cross(C3Vector::unitz).y < 0.0f)
        angle *= -1.0f;
    CQuaternion rot;
    rot.FromAngleAxis(angle, C3Vector::unity);
    CTransfQ xf(ci.transform);
    xf.R() = xf.R() * rot.Inverse();
    CalibrateTransform(ci, xf);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::RecenterTransform(SR14MenuPlayerCI &ci)
{
    ci.SetRecentering(1);
    CalibrateTransform(ci);
    UpdateVRTransform(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14MenuPlayerCS::FinalTransformNoVR(SCompactPoolHandle hcomp) const
{
    const SR14MenuPlayerCI &ci = components.Get(hcomp);
    CTransfQS finaltransf = ci.vroffset;
    finaltransf.Append(ci.transform);
    return finaltransf;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::UpdateVRTransform(SR14MenuPlayerCI &ci)
{
    CQuaternion orientation = CVR::Orientation();
    C3Vector position = CVR::Position();
    ci.vrtransf.SetT(position);
    ci.vrtransf.SetR(orientation);
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14MenuPlayerCS::UpdateModels(SR14MenuPlayerCI &ci, float dt, __int64 frame)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    CTransfQS finaltransform = FinalTransform(hpool);
    CTransfQ target;
    CTransfQ wtarget(finaltransform.T(), finaltransform.R());
    CTransformCS *xfcs = ci.htransform.ComponentSystem<CTransformCS>()->GetST();
    CTransfQ wtop = xfcs->ComputeWorldToParentTransfQ(ci.htransform.Component());
    target = CTransfQ::Combine(wtarget, wtop);
    xfcs->SetLocalTransform(ci.htransform.Component(), target);
    CLocalComponentHandle<CR14BodyCS> &hbody = ci.hbody;
    RAD_ASSERT(hbody.Valid());
    CR14BodyCS *bodycs = hbody.ComponentSystem<CR14BodyCS>()->GetST();
    SCompactPoolHandle bodycomp = hbody.Component();
    if (!bodycs->Enabled(bodycomp))
        return;
    CTransfQS finallefthand_ = FinalHandTransform(hpool, eLeftArm, 1);
    CTransfQS finalrighthand_ = FinalHandTransform(hpool, eRightArm, 1);
    CTransfQ lefthand(finallefthand_.T(), finallefthand_.R());
    CTransfQ righthand(finalrighthand_.T(), finalrighthand_.R());
    bodycs->UpdateBodyFacing(bodycomp, ci.transform.R(), finaltransform, CTransfQS(lefthand), CTransfQS(righthand), dt);
    if (!CGlobal<CR14Game>(0)->NoVR())
        bodycs->UpdateAnimation(bodycomp, 0, dt, frame);
    if (CGlobal<CR14Game>(0)->UseTouchControls()) {
        SR14GripSurfaceEstimate fakeestimate;
        bodycs->UpdateTouchArmIK(bodycomp, CTransfQS(lefthand), CTransfQS(righthand), 0, fakeestimate, 0, fakeestimate);
    } else {
        bodycs->UpdateGamepadArmIK(bodycomp, 0, 0, C3Vector::zero, C3Vector::zero);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::BindInput(SR14MenuPlayerCI &ci) {
    const SR14MenuPlayerCD::SProperties &data = (*datatable)[ci.dataidx];
    ci.hinput.ComponentSystem<CInputCS>()->BindInputs(ci.hinput.Component(), (unsigned __int64)&ci, data.inputs, 0);
    ci.inputs.leftinput = data.inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("LeftInput")));
    ci.inputs.rightinput = data.inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RightInput")));
    ci.inputs.leftthumbstick = data.inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("LeftThumbstick")));
    ci.inputs.rightthumbstick = data.inputs.BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RightThumbstick")));
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14MenuPlayerCS::UpdateLaserPointer()
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14MenuPlayerCI &ci = components.entries[i];
        CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
        const SCompactPoolHandle hinput = ci.hinput.Component();
        const unsigned int leftpressed = inputcs->Pressed(hinput, (unsigned __int64)&ci, ci.inputs.leftinput, nullptr);
        const unsigned int rightpressed = inputcs->Pressed(hinput, (unsigned __int64)&ci, ci.inputs.rightinput, nullptr);
        if (activearm == (EArm)1 && leftpressed)
            activearm = (EArm)0;
        else if (activearm == (EArm)0 && rightpressed)
            activearm = (EArm)1;
        const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(i);
        CTransfQS handxf = activearm == (EArm)0 ? FinalLeftHandTransform(hcomp, 1) : FinalRightHandTransform(hcomp, 1);
        menuray = CRay(handxf.T(), handxf.R().LeftMultUnitZ());
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
__int64 CR14MenuPlayerCS::Digital(const SR14MenuPlayerCI &ci, unsigned __int64 input) const
{
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    return inputcs->Digital(ci.hinput.Component(), (unsigned __int64)&ci, input, nullptr);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14MenuPlayerCS::ResetHeld(const SR14MenuPlayerCI &ci) const {
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned int left = inputcs->Held(ci.hinput.Component(), (unsigned __int64)&ci, ci.inputs.leftthumbstick, 1000000, nullptr);
    const unsigned int right = inputcs->Held(ci.hinput.Component(), (unsigned __int64)&ci, ci.inputs.rightthumbstick, 1000000, nullptr);
    return left && right;
}
}}

namespace NRadEngine {
NRadGame::CR14MenuPlayerCS::CR14MenuPlayerCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(0),
      components(),
      menuray(C3Vector(0.0f), C3Vector(0.0f)),
      menuraylength(8.0f),
      activearm((NRadGame::EArm)1)
{
}
}

namespace NRadEngine { namespace NRadGame {
CR14MenuPlayerCS::~CR14MenuPlayerCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14MenuPlayerCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14MenuPlayerCS::InitMenuPlayerCI, 0));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14MenuPlayerCS::Shutdown() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Shutdown());
    return 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14MenuPlayerCS::UpdateBeginFrame()
{
    for (unsigned short compidx = 0; compidx < components.numenabled; compidx++)
    {
        NRadGame::SR14MenuPlayerCI &ci = components.entries[compidx];
        CR14BodyCS *body = ci.hbody.compsys;
        SCompactPoolHandle bodycomp = ci.hbody.Component();
        CTransfQS local = body->ToLocal(bodycomp);
        CQuaternion lorioffset;
        C3Vector lhandpos(0.0f);
        body->ControllerToHandJointOffset(bodycomp, (NRadGame::EArm)1, lhandpos, lorioffset);
        CQuaternion rorioffset;
        C3Vector rhandpos(0.0f);
        body->ControllerToHandJointOffset(bodycomp, (NRadGame::EArm)0, rhandpos, rorioffset);
        CTransfQ left = body->GetLeftHandJoint(bodycomp);
        CTransfQ right = body->GetRightHandJoint(bodycomp);
        left.SetR(left.R() * rorioffset.Inverse());
        left.SetT(left.T() - rhandpos * left.R());
        left.Append(CTransfQ(local.T(), local.R(), local.S().x));
        right.SetR(right.R() * lorioffset.Inverse());
        right.SetT(right.T() - lhandpos * right.R());
        right.Append(CTransfQ(local.T(), local.R(), local.S().x));
    }
}
}

namespace NRadEngine { namespace NRadGame {

void CR14MenuPlayerCS::UpdateBeforeRaycasts()
{
    const unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14MenuPlayerCI &ci = components.entries[compidx];
        UpdateVRTransform(ci);
        const unsigned int recenterrequested = ci.RecenterRequested();
        ci.SetRecenterRequested(ResetHeld(ci));
        if (ci.RecenterRequested() && !recenterrequested)
            RecenterTransform(ci);
        if (ci.Recentering()) {
            const unsigned int leftheld = static_cast<float>(Digital(ci, ci.inputs.leftthumbstick)) > 0.5f;
            const unsigned int rightheld = static_cast<float>(Digital(ci, ci.inputs.rightthumbstick)) > 0.5f;
            if (!leftheld && !rightheld)
                ci.SetRecentering(0);
        }
        if (!CVR::ControllerCalibrated() && usetouchcontrols)
            continue;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::UpdateAfterPlayerPhysics() {
    const CClock *clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    __int64 time = clock->RealTimeDeltaUs();
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14MenuPlayerCI &ci = components.entries[compidx];
        if (!CVR::ControllerCalibrated() && CGlobal<CR14Game>(nullptr)->UseTouchControls())
            continue;
        UpdateModels(ci, dt, time);
        UpdateLaserPointer();
        ApplyPlayerCamera(ci);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::Translate(const C3Vector &translation) {
    for (unsigned short i = 0; i < components.numitems; i++)
    {
        SR14MenuPlayerCI &ci = components.entries[i];
        const SR14MenuPlayerCD::SProperties &props = (*datatable)[ci.dataidx];
        if (props.usecamera)
            ci.transform.OffsetT(-translation);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14MenuPlayerCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &xf)
{
    SR14MenuPlayerCI &ci = components.Get(hcomp);
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToWorld(leveltoworld);
    const CTransfQ worldxf = CTransfQ::Combine(xf, leveltoworld);
    CQuaternion rot;
    rot.FromAngleAxis(3.14159274f, C3Vector::unity);
    ci.transform.SetR(rot);
    CalibrateTransform(ci, worldxf);
    UpdateVRTransform(ci);
    CLocalComponentHandle<CR14BodyCS> &hbody = ci.hbody;
    RAD_ASSERT(hbody.Valid());
    hbody.ComponentSystem<CR14BodyCS>()->DeferredPlayIdle(hbody.Component());
}
}
}

namespace NRadEngine {
CTransfQS NRadGame::CR14MenuPlayerCS::FinalTransform(SCompactPoolHandle hpool) const
{
    const NRadGame::SR14MenuPlayerCI &ci = components.Get(hpool);
    CTransfQS transform(C3Vector(0.0f), CQuaternion(),
                        C3Vector(1.0f));
    transform.SetR(ci.vrtransf.R());
    transform.SetT(ci.vrtransf.T());
    transform.Append(ci.vroffset);
    transform.Append(ci.transform);
    return transform;
}
}

namespace NRadEngine {
CTransfQS NRadGame::CR14MenuPlayerCS::FinalLeftHandTransform(SCompactPoolHandle hpool, unsigned int usePrediction) const
{
    const CTransfQS &handTransform = CTransfQS(CVR::LeftHandPos(usePrediction), CVR::LeftHandOrientation(usePrediction), C3Vector(1.0f));
    const NRadGame::SR14MenuPlayerCI &ci = components.Get(hpool);
    CTransfQS result(handTransform);
    result.Append(ci.vroffset);
    result.Append(ci.transform);
    return result;
}
}

namespace NRadEngine {
CTransfQS NRadGame::CR14MenuPlayerCS::FinalRightHandTransform(SCompactPoolHandle hpool, unsigned int usePrediction) const
{
    const CTransfQS hand(CVR::RightHandPos(usePrediction), CVR::RightHandOrientation(usePrediction), C3Vector(1.0f));
    const NRadGame::SR14MenuPlayerCI &ci = components.Get(hpool);
    CTransfQS result(hand);
    result.Append(ci.vroffset);
    result.Append(ci.transform);
    return result;
}
}
namespace NRadEngine { namespace NRadGame {
CTransfQS CR14MenuPlayerCS::FinalHandTransform(SCompactPoolHandle hpool, EArm arm, unsigned int useprediction) const
{
    return arm == eLeftArm ? FinalLeftHandTransform(hpool, useprediction) : FinalRightHandTransform(hpool, useprediction);
}
}}

namespace NRadEngine { extern const unsigned __int64 kR14CenterOnMenus; }
namespace NRadEngine { namespace NRadGame {
void CR14MenuPlayerCS::OnGamespaceEnabled(CncaGameSpace *gs) {
    if (kR14CenterOnMenus) {
        RAD_ASSERT(gs);
        unsigned int inmenu = 0;
        const unsigned __int64 numloadedgamespaces = gamespace->NumGameSpaces();
        for (unsigned __int64 i = 0; i < 1 && !inmenu; ++i) {
            if (gs->LevelName() == kMenuGamespaces[i] && numloadedgamespaces > 1)
                inmenu = 1;
        }
        if (inmenu) {
            UpdateVRTransform(components.entries[0]);
            CalibrateTransform(components.entries[0]);
        }
    }
}
}}
