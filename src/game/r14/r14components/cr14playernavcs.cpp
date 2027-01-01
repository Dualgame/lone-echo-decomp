#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "components/cinputcs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14prencasystems/cr14handcontroller.h"
#include "numerics/c3vector.h"
#include "containers/ccompactpool.h"
#include "game/r14/r14components/cr14playerphysics.h"
#include "numerics/ctransf.h"
#include "vr/cvr.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14game/r14settings.h"
#include "numerics/cmath.h"
#include "game/r14/r14prencasystems/r14playercontroller/splayerforce.h"
#include "numerics/cquaternion.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "components/cactorlodcs.h"
#include "components/sactor.h"
#include "game/cncagame.h"
#include "essentials/csymbol64.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "nodes/ccameranode.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/simulation/cclock.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/archive/carchiveinstance.h"
#include "game/r14/r14prencasystems/cr14touchinteractquery.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/viewer/cviewervrcamera.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14prencasystems/cmodelloader.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14components/cr14rotationconstraintcs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include <limits>
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/audio/csoundlistenerlocator.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/script/cscriptinstance.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/numerics/ccolor4f.h"
#include "threading/cthreaddata.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine { namespace NRadGame {
static unsigned int kEnableSmartPushDir = 1;
static unsigned __int64 kEnableYawControls = 1;
static unsigned __int64 kEnablePitchControls = 1;
static float kDiscreteRotateYawAmt;
static unsigned __int64 kEnableRollControls = 1;
static float kDiscreteRotatePitchAmt;
static float kDiscreteRotateTime;
static float kPushMaxSpeedTouch;
static SR14IronmanMultipliers immultipliers;
static float kPushAlongDistThresh = 0.4f;
static float kXYMaxFreeCamVelocity = 0.33f;
static float kSpeedBoostAccel;
static float kSpeedBoostPowerCost;
static float kPushedModeMinVelocity = 0.7f;
static float kHorizAccel = 0.5f;
static float kZAccel = 5.0f;
static float kZDeAccel = 2.0f;
static float kZDeAccelStopped = 0.66f;
static float kLungeGrabDistOffset = 0.15f;
static float kCollisionAccel = 0.7f;
static float kRollSpeed = 15.0f;
static float kRollWaitTime = 0.3f;
static float kDecellThreshold = 0.2f;
static float kBlinkTime = 0.06f;
static float kLungeVelocity = 0.6f;
static float kLungeAccel = 4.5f;
static float kLungeStopDist = 0.5f;
static float kThrusterActiveThreshold = 0.1f;
static float kSpeedBoostTime;
static float kSpeedBoostMaxVel;
static float kIronManPowerCostPerSecond;
static float kIronManSingleHandMaxVel;
static float kIronManTwoHandsMaxVel;
static float kIronManAccel;
static float kSpeedBoostRechargeTime;
static float kSpeedBrakePowerDrainRate;
static float kSpeedBrakeMinForceAcceleration;
static float kSpeedBrakeForceAccelerationPercentage;
static unsigned int kDebugGlobalDecel = 0;
static unsigned __int64 kEnableBigChinBounce = 0;
static unsigned __int64 kEnableBigChinRaise = 0;
static unsigned int kEnableRotationBlink = 0;
static unsigned int kDisablePosTracking = 0;
static unsigned int gSmoothRotationNoAccel = 0;
static float gSmoothRotationAccelMod = 1.0f;
static const CSymbol64 kLeftControllerModelName = RAD_SYM("tst_gpl_touch_left_controller");
static const CSymbol64 kRightControllerModelName = RAD_SYM("tst_gpl_touch_right_controller");
static const CSymbol64 kLeftControllerModelNameHologram = RAD_SYM("tst_gpl_touch_left_controller_hologram");
static const CSymbol64 kRightControllerModelNameHologram = RAD_SYM("tst_gpl_touch_right_controller_hologram");
static const CSymbol64 kIronManStartLeftEvent = RAD_SYM("IronManStartLeftEvent");
static const CSymbol64 kIronManStopLeftEvent = RAD_SYM("IronManStopLeftEvent");
static const CSymbol64 kIronManStartRightEvent = RAD_SYM("IronManStartRightEvent");
static const CSymbol64 kIronManStopRightEvent = RAD_SYM("IronManStopRightEvent");
static const CSymbol64 kCameraShakeComp = RAD_SYM("vr_camera");
static const CSymbol64 kCameraShakeJoint = RAD_SYM("synchJoint");
static const CSymbol64 emissivechannels[6] = {
    RAD_SYM("materialreal:ply_l1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
    RAD_SYM("materialreal:ply_l1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
    RAD_SYM("materialreal:ply_l1_hand1shape__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
    RAD_SYM("materialreal:ply_r1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
    RAD_SYM("materialreal:ply_r1_hand1shape__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
    RAD_SYM("materialreal:ply_r1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer0_emissive_intensity"),
};
static const CSymbol64 rimchannels[6] = {
    RAD_SYM("materialreal:ply_l1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
    RAD_SYM("materialreal:ply_l1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
    RAD_SYM("materialreal:ply_l1_hand1shape__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
    RAD_SYM("materialreal:ply_r1_hand1shape__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
    RAD_SYM("materialreal:ply_r1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
    RAD_SYM("materialreal:ply_r1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer0_rim_intensity"),
};
static const CSymbol64 blendmaskscalechannels[6] = {
    RAD_SYM("materialreal:ply_l1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
    RAD_SYM("materialreal:ply_l1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
    RAD_SYM("materialreal:ply_l1_hand1shape__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
    RAD_SYM("materialreal:ply_r1_shouldershape1__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
    RAD_SYM("materialreal:ply_r1_hand1shape__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
    RAD_SYM("materialreal:ply_r1_forearm1shape__0__radanim__ui_arm_ghost_hands__layer1_blend_mask_scale"),
};
}}

namespace NRadEngine { namespace NRadGame {
static CQuaternion YawOnlyRotation(const CQuaternion& rot)
{
    CQuaternion q = rot;
    float yaw, pitch, roll;
    q.ToEulerAngles(yaw, pitch, roll);
    q.FromEulerAngles(yaw, 0.0f, 0.0f);
    return q;
}
}}

namespace NRadEngine { namespace NRadGame {
SR14PlayerNavCI::SR14PlayerNavCI()
    : playerphysics(nullptr)
    , previousdanger(SR14DangerUtils::ER14BioDanger(0))
    , ciflags(0)
    , velocity(0.0f)
    , complexrotatetimer(0.0f)
    , braketimer(0.0f)
    , brakestartspeed(0.0f)
    , shooterpitchaxis(0.0f)
    , rotlast(0.0f)
    , extramomentum(0.0f)
    , loader(nullptr)
    , soundplayer(nullptr)
    , listenerhandle(nullptr)
    , listenerlocatorhandle(nullptr)
    , cursorpos(0.0f)
    , cursorposoffset(0.0f)
    , cursoroffset(0.0f)
    , cursoroffsetmin(0.1f)
    , cursoroffsetmax(10.0f)
    , cursoroffsetdistance(0.0f)
    , cursornormal(0.0f)
    , lungedir(0.0f)
    , handcontroller(nullptr)
    , playerstate(eFreeFloat)
{
    touchcontrollermodels[eLeftArm] = nullptr;
    touchcontrollermodels[eRightArm] = nullptr;
    complexrotatehandstart = CVR::LeftHandOrientation(1);
    for (unsigned __int64 feature = 0; feature < eR14PCFCount; ++feature)
        featurestates[feature].disabled = 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int SR14PlayerNavCI::SaveLoad(CGameSaveStream& s, CComponentSystem&, SCompactPoolHandle)
{
    s.Copy(previousdanger);
    s.Copy(deathrecord);
    RAD_RETURN_ON_ERROR(playerphysics->SaveLoad(s));
    s.Copy(ciflags);
    s.Copy(inputs);
    s.Copy(debugtransform);
    s.Copy(transform);
    s.Copy(vrtransf);
    s.Copy(vroffset);
    if (s.Loading())
    {
        CTransfQS combined(vrtransf.T(), CQuaternion(), C3Vector::one);
        combined.Append(vroffset);
        combined.Append(transform);
        float yaw, pitch, roll;
        transform.R().ToEulerAngles(yaw, pitch, roll);
        transform.R().FromEulerAngles(yaw, 0.0f, 0.0f);
        transform = combined;
        CVR::CalibrateOrigin();
        vrtransf = CTransfQS(CVR::Position(), CVR::Orientation(), C3Vector(1.0f));
        vroffset.SetI();
        SetEnablingAfterLoad(1);
    }
    s.CopyBuffer(prevhandtransf, sizeof(prevhandtransf));
    s.Copy(velocity);
    s.Copy(braketimer);
    s.Copy(brakestartspeed);
    s.Copy(pushforce);
    s.Copy(boostforce);
    s.Copy(thrustupforce);
    s.Copy(thrustleftforce);
    s.Copy(ironmanforce);
    s.Copy(brakingforce);
    s.CopyTable(externalforces);
    s.CopyBuffer(ironmantimer, sizeof(ironmantimer));
    s.CopyBuffer(ironmanrechargetimer, sizeof(ironmanrechargetimer));
    s.Copy(boosttimer);
    s.Copy(boostrechargetimer);
    s.Copy(shooterpitchang);
    s.Copy(shooterpitchaxis);
    s.Copy(timetillrotate);
    s.Copy(rotspeedroll);
    s.Copy(rotspeedyaw);
    s.Copy(rotspeedpitch);
    s.Copy(rotlast);
    s.Copy(complexrotatetimer);
    s.Copy(complexrotatehandstart);
    s.Copy(pushmaxspeed);
    s.Copy(extramomentum);
    s.Copy(lastrefvel);
    s.Copy(playerstate);
    s.Copy(cursorpos);
    s.Copy(cursorposoffset);
    s.Copy(cursoroffset);
    s.Copy(cursoroffsetmin);
    s.Copy(cursoroffsetmax);
    s.Copy(cursornormal);
    s.Copy(lungedir);
    s.Copy(blinktimer);
    for (unsigned __int64 i = 0; i < eR14PCFCount; ++i)
        s.Copy(featurestates[i].disabled);
    s.CopyBuffer(ghostblenddata.emissiveanimators, sizeof(ghostblenddata.emissiveanimators));
    s.CopyBuffer(ghostblenddata.rimanimators, sizeof(ghostblenddata.rimanimators));
    s.CopyBuffer(ghostblenddata.blendmaskscaleanimators, sizeof(ghostblenddata.blendmaskscaleanimators));

    CGlobal<CEngine> engine(nullptr);
    CPhZone* zone = engine->RootNode3D()->Zone().ResolveZone();
    C3Vector zonetrans = zone->ContentsTranslation();
    s.Copy(zonetrans);
    if (s.Loading())
    {
        C3Vector delta = zone->ContentsTranslation() - zonetrans;
        debugtransform.T() += delta;
        transform.T() += delta;
    }
    return 0;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableGhostHands;
extern const unsigned __int64 kGhostHandsDrawHands;
extern const unsigned __int64 kGhostHandsDrawForearms;
extern const unsigned __int64 kGhostHandsDrawShoulders;
extern const unsigned __int64 kDrawTouchHandsAsControllers;
extern const unsigned __int64 kDrawTouchHandsAsHoloControllers;
extern const float kPushMaxSpeed;
namespace NRadGame {

int CR14PlayerNavCS::InitPlayerNavCI(SR14PlayerNavCI& ci, const SR14PlayerNavCD::SProperties& cd, SComponentID compid, SCompactPoolHandle hpool, unsigned __int64 dataidx, void*)
{
    ci.dataidx = dataidx;
    ci.SetDebugCamOn(0);
    ci.playeractor = SActor(cd.lookup.actorid);
    ci.hself.Set(static_cast<MT*>(this), hpool);
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    ci.hrumble.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
    ci.hvrcamera.Find(gamespace, cd.lookup.actornodeid, kCameraShakeComp);
    ci.vrcamerajoint = 0xffffffff;
    if (ci.hvrcamera.Valid())
        ci.vrcamerajoint = ci.hvrcamera.ComponentSystem<CAnimationCS>()->JointIndex(ci.hvrcamera.Component(), kCameraShakeJoint);

    ci.playerphysics = RAD_NEW(CR14PlayerPhysics)();
    RAD_CHECK_RETURN(ci.playerphysics->Initialize(gamespace, ci.playeractor, cd.defaultdrivername));

    EnableSmoothRotation(ci, CGlobal<CR14Game>(nullptr)->EnableSmoothRotation());
    EnableSmoothRoll(ci, CGlobal<CR14Game>(nullptr)->EnableSmoothRoll());
    CTransfQ initialxf = cd.initialxf;
    ci.pushmaxspeed = usetouchcontrols ? kPushMaxSpeedTouch : kPushMaxSpeed;
    ci.loader = loader;
    ci.hphysics.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);

    ci.handcontroller = RAD_NEW(CR14HandController)();
    RAD_CHECK_RETURN(ci.handcontroller->Initialize(gamespace));
    ci.handcontroller->SetPlayerNav(ci.hself);
    ci.handcontroller->SetRumble(ci.hrumble);

    ci.htransform.Find(gamespace, compid.actor, kEmptySymbol);
    do
    {
        if (!ci.htransform.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 609, RAD_SYM("RAD:DATA ERROR"), "No CTransformCS found on player '%llu'", dataidx);
    } while (0);
    ci.hmodel.Find(gamespace, compid.actor, kEmptySymbol);
    do
    {
        if (!ci.hmodel.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 613, RAD_SYM("RAD:DATA ERROR"), "No CModelCS found on player '%llu'", dataidx);
    } while (0);
    ci.hinput.Find(gamespace, compid.actor, kEmptySymbol);
    do
    {
        if (!ci.hinput.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 617, RAD_SYM("RAD:DATA ERROR"), "No CInputCS found on player '%llu'", dataidx);
    } while (0);
    ci.hbody.Find(gamespace, compid.actor, kEmptySymbol);
    do
    {
        if (!ci.hbody.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 621, RAD_SYM("RAD:DATA ERROR"), "No CR14BodyCS found on player '%llu'", dataidx);
    } while (0);

    if (kEnableGhostHands)
    {
        for (unsigned __int64 i = 0; i < 6; ++i)
        {
            ci.ghostblenddata.emissiveanimators[i] = 0xffffffffffffffff;
            ci.ghostblenddata.rimanimators[i] = 0xffffffffffffffff;
            ci.ghostblenddata.blendmaskscaleanimators[i] = 0xffffffffffffffff;
        }

        ci.ghostxform.Find(gamespace, ci.playeractor, RAD_SYM("ghost"));
        do
        {
            if (!ci.ghostxform.Valid())
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No ghost xform found on player '%llu'", dataidx); } while (0);
        } while (0);
        ci.ghostmodel.Find(gamespace, ci.playeractor, RAD_SYM("ghost"));
        do
        {
            if (!ci.ghostmodel.Valid())
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No ghost model found on player '%llu'", dataidx); } while (0);
        } while (0);
        do
        {
            if (ci.ghostmodel.Valid())
            {
                CModelCS* mcs = ci.ghostmodel.compsys;
                SCompactPoolHandle mcomp = ci.ghostmodel.Component();
                if (!kGhostHandsDrawHands)
                {
                    unsigned int handsetidx = mcs->LookupSceneSetSet(mcomp, RAD_SYM("mesh_hand"));
                    if (handsetidx != 0xffffffff)
                        mcs->DeactivateSceneSet(mcomp, handsetidx, 0, 0xffffffff);
                    else
                        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not find ghost hands scene set 'mesh_hand'"); } while (0);
                }
                if (!kGhostHandsDrawForearms)
                {
                    unsigned int forearmsetidx = mcs->LookupSceneSetSet(mcomp, RAD_SYM("mesh_forearm"));
                    if (forearmsetidx != 0xffffffff)
                        mcs->DeactivateSceneSet(mcomp, forearmsetidx, 0, 0xffffffff);
                    else
                        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not find ghost hands scene set 'mesh_forearm'"); } while (0);
                }
                if (!kGhostHandsDrawShoulders)
                {
                    unsigned int shouldersetidx = mcs->LookupSceneSetSet(mcomp, RAD_SYM("mesh_shoulder"));
                    if (shouldersetidx != 0xffffffff)
                        mcs->DeactivateSceneSet(mcomp, shouldersetidx, 0, 0xffffffff);
                    else
                        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Could not find ghost hands scene set 'mesh_shoulder'"); } while (0);
                }
            }
        } while (0);
        ci.ghostbody.Find(gamespace, ci.playeractor, RAD_SYM("ghost"));
        do
        {
            if (!ci.ghostbody.Valid())
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No ghost body found on player '%llu'", dataidx); } while (0);
        } while (0);
        ci.ghostanim.Find(gamespace, ci.playeractor, RAD_SYM("ghost"));
        do
        {
            if (!ci.ghostanim.Valid())
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No ghost anim component found on player '%llu'", dataidx); } while (0);
        } while (0);
        GenerateRealAnims(ci);
    }

    ci.ghosthanddist[eLeftArm] = 0.0f;
    ci.ghosthanddist[eRightArm] = 0.0f;
    ci.ghosthandoffset[eRightArm] = C3Vector::zero;
    ci.ghosthandoffset[eLeftArm] = C3Vector::zero;

    ci.toolmodel[eLeftArm].Find(gamespace, compid.actor, RAD_SYM("jck_arm_tool_left"));
    ci.toolmodel[eRightArm].Find(gamespace, compid.actor, RAD_SYM("jck_arm_tool_right"));
    ci.hbattery.Find(gamespace, cd.lookup.actornodeid, kEmptySymbol);
    do
    {
        if (!ci.hbattery.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 691, RAD_SYM("RAD:DATA ERROR"), "No CR14BatteryPackCS found on player '%llu'", dataidx);
    } while (0);
    ci.hcursortransform.Find(gamespace, compid.actor, cd.cursortransform);
    do
    {
        if (!ci.hcursortransform.Valid())
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14playernavcs.cpp", 695, RAD_SYM("RAD:DATA ERROR"), "No cursor transform found on player '%llu'", dataidx);
    } while (0);

    ci.socketdynamiclinearpositionconstraint[eLeftArm].Find(gamespace, ci.playeractor, RAD_SYM("SocketDynamicLinearPositionLeft"));
    ci.socketdynamiclinearpositionconstraint[eRightArm].Find(gamespace, ci.playeractor, RAD_SYM("SocketDynamicLinearPositionRight"));
    ci.socketdynamicorientationconstraint[eLeftArm].Find(gamespace, ci.playeractor, RAD_SYM("SocketDynamicOrientationLeft"));
    ci.socketdynamicorientationconstraint[eRightArm].Find(gamespace, ci.playeractor, RAD_SYM("SocketDynamicOrientationRight"));

    const CTableXT<SInputActionData>* inputdata = &cd.inputs;
    BindInput(ci, ci.hinput, inputdata);
    ResetPlayer(hpool, initialxf);
    CGlobal<CEngine> engine(nullptr);
    RAD_CHECK_RETURN(SetupSoundListeners(ci, engine->RootNode3D()));
    ci.externalforces.Reserve(16);
    ci.externalforces.SetExpansion(0);
    ci.clampmaxspeed = 1000.0f;

    if (usetouchcontrols)
    {
        if (kDrawTouchHandsAsHoloControllers || kDrawTouchHandsAsControllers)
        {
            for (unsigned int arm = 0; arm < eArmCount; ++arm)
            {
                CSymbol64 modelname;
                if (kDrawTouchHandsAsHoloControllers)
                    modelname = arm == eLeftArm ? kLeftControllerModelNameHologram : kRightControllerModelNameHologram;
                else
                    modelname = arm == eLeftArm ? kLeftControllerModelName : kRightControllerModelName;
                ci.touchcontrollermodels[arm] = RAD_NEW(SModelEntry)();
                RAD_CHECK_RETURN(ci.loader->LoadModel(ci.touchcontrollermodels[arm]->model, modelname, *ci.touchcontrollermodels[arm], 0, CGlobal<CR14Game>(nullptr)->GameDataArchive()));
                ci.touchcontrollermodels[arm]->model->Scene().SetUseActorVis(0);
            }
        }
    }
    else if (ci.SmoothRotation())
    {
        ci.SetSmoothRotationNoAccel(1);
    }

    if (CGlobal<CR14Game>(nullptr)->NoVR())
    {
        kDiscreteRotateYawAmt *= 2.0f;
        kDiscreteRotatePitchAmt *= 2.0f;
        kRollSpeed *= 2.0f;
    }

    ci.holdingstate[eLeftArm].attachlocked = ci.holdingstate[eRightArm].attachlocked = 0;
    ci.SetKilledThisFrame(0);
    ci.cursoroffsetmin = cd.cursoroffsetmin;
    ci.cursoroffsetmax = cd.cursoroffsetmax;
    ci.ciflags.Set(0x8000);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerNavCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::ApplyPlayerCamera(SR14PlayerNavCI& ci)
{
    CCameraNode* cameranode = CGlobal<CEngine>(nullptr)->CameraNode(0);
    CTransfQS playerfinaltransf = FinalTransformNoVR(ci.hself.Component());
    if (ci.CameraDisabled())
        return;
    CViewerVRCamera* vrcam = CGlobal<CR14Game>(nullptr)->VRCamera();
    if (cameranode && vrcam)
    {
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
CR14PlayerNavCS::CR14PlayerNavCS(const CComponentSystemInit& init)
    : CComponentSystem(init)
    , datatable(nullptr)
    , eventcbid((unsigned __int64)-1)
    , loader(nullptr)
{
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerNavCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    loader = RAD_NEW(CModelLoader)();
    loader->Initialize(CGlobal<CEngine>(nullptr)->RootNode3D());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14PlayerNavCS::InitPlayerNavCI, nullptr));
    eventcbid = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14PlayerNavCS, &CR14PlayerNavCS::EventCB>(this, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

int CR14PlayerNavCS::Finalize()
{
    int result = CComponentSystem::Finalize();
    if (result)
        return result;
    for (unsigned short compidx = 0; compidx < components.numitems; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        ci.hshields.Find(gamespace, components.Owner(ci.hself.Component()).actor, kEmptySymbol);
        RAD_CHECK_RETURN(ci.playerphysics->Finalize());
    }
    if (loader)
        RAD_DELETE(loader);
    loader = nullptr;
    const CR14Game* game = static_cast<const CR14Game*>(static_cast<CncaGame*>(gamespace->GameMT()));
    SetSmoothRotationNoAccel(game->GameSettings().EnableSmoothRotation());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

int CR14PlayerNavCS::RemoveReferences()
{
    for (unsigned short compidx = 0; compidx < components.numitems; ++compidx)
    {
        RAD_RETURN_ON_ERROR(components.entries[compidx].playerphysics->RemoveReferences());
    }
    return CComponentSystem::RemoveReferences();
}

}}

namespace NRadEngine { namespace NRadGame {

int CR14PlayerNavCS::Shutdown()
{
    if (eventcbid != (unsigned __int64)-1)
    {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventcbid);
        eventcbid = (unsigned __int64)-1;
    }
    for (unsigned short compidx = 0; compidx < components.numitems; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        RAD_CHECK_RETURN(ci.playerphysics->Shutdown());
        RAD_DELETE(ci.playerphysics);
        for (unsigned __int64 handidx = 0; handidx < 2; ++handidx)
        {
            if (ci.touchcontrollermodels[handidx])
            {
                ci.loader->UnloadModel(ci.touchcontrollermodels[handidx]);
                RAD_DELETE(ci.touchcontrollermodels[handidx]);
                ci.touchcontrollermodels[handidx] = nullptr;
            }
        }
        if (ci.handcontroller)
            RAD_CHECK_RETURN(ci.handcontroller->Shutdown());
        RAD_DELETE(ci.handcontroller);
        ci.handcontroller = nullptr;
        RAD_CHECK_RETURN(ShutdownSoundListeners(ci));
    }
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OnEnabledBeforeComponents()
{
    RegisterExclusiveUpdate(&CR14PlayerNavCS::RegisterPhysicsConstraintUpdateExclusive, eExclusiveUpdatePriorityNormal);
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::RegisterPhysicsConstraintUpdateExclusive()
{
    for (unsigned __int64 compidx = 0; compidx < components.numitems; ++compidx)
    {
        components.entries[compidx].playerphysics->RegisterConstraint();
    }
}

}}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::OnDisabledAfterComponents()
{
    for (unsigned __int64 compidx = 0; compidx < components.numitems; ++compidx)
        components.entries[compidx].playerphysics->UnregisterConstraint();
}
}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    SR14PlayerNavCI& ci = components.Get(hcomp);
    ci.playerphysics->OnEnabled();
    if (ci.EnablingAfterLoad())
    {
        ci.SetEnablingAfterLoad(0);
        FreeArms(ci);
        UpdateVRTransform(ci);
        SActor playeractor;
        gamespace->LocalActor(CR14Utils::kActorIDPlayer, playeractor);
        gamespace->GetST()->WorldTeleport(playeractor, CTransfQ(ci.transform));
        RemoveAllGrabOffsets(ci.hself.Component(), eLeftArm);
        RemoveAllGrabOffsets(ci.hself.Component(), eRightArm);
    }
    ApplyPlayerCamera(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OnComponentDisabled(SCompactPoolHandle hpool)
{
    CR14Game* game = static_cast<CR14Game*>(GameSpaceMT()->UnsafeGetST()->Game());
    SR14ConstraintUtils::SPlayerData& playerdata = game->GameplayConstraintSolver().playerdata;
    playerdata.heldbodies[eLeftArm] = CPhTarget();
    playerdata.heldbodies[eRightArm] = CPhTarget();
    components.Get(hpool).playerphysics->OnDisabled();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::UpdateBeginFrame()
{
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        ci.SetKilledThisFrame(0);
        ci.handcontroller->UpdateBeginFrame();

        CR14BodyCS* body = ci.hbody.compsys;
        SCompactPoolHandle bodycomp = ci.hbody.Component();
        CTransfQS bodytrans = body->ToLocal(bodycomp);

        CQuaternion rorioffset;
        C3Vector rposoffset(0.0f);
        body->ControllerToHandJointOffset(bodycomp, eRightArm, rposoffset, rorioffset);
        CQuaternion lorioffset;
        C3Vector lposoffset(0.0f);
        body->ControllerToHandJointOffset(bodycomp, eLeftArm, lposoffset, lorioffset);

        CTransfQ lefthandtrans = body->GetLeftHandJoint(bodycomp);
        CTransfQ righthandtrans = body->GetRightHandJoint(bodycomp);
        lefthandtrans.SetR(lefthandtrans.R() * lorioffset.Inverse());
        lefthandtrans.SetT(lefthandtrans.T() - lposoffset * lefthandtrans.R());
        lefthandtrans.Append(CTransfQ(bodytrans));
        righthandtrans.SetR(righthandtrans.R() * rorioffset.Inverse());
        righthandtrans.SetT(righthandtrans.T() - rposoffset * righthandtrans.R());
        righthandtrans.Append(CTransfQ(bodytrans));

        C3Vector rprevtrans = ci.prevhandtransf[eRightArm].T();
        C3Vector lprevtrans = ci.prevhandtransf[eLeftArm].T();
        ci.ghosthanddist[eLeftArm] = (lefthandtrans.T() - lprevtrans).Mag();
        ci.ghosthanddist[eRightArm] = (righthandtrans.T() - rprevtrans).Mag();
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::UpdateBeforeRaycasts()
{
    const CClock* clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        UpdateVRTransform(ci);
        if (!ci.DebugCamOn() && CGlobal<CR14Game>(nullptr)->DebugCamEnabled())
            ci.debugtransform = ci.transform;
        ci.SetDebugCamOn(CGlobal<CR14Game>(nullptr)->DebugCamEnabled());

        unsigned int wasrequested = ci.RecenterRequested();
        ci.SetRecenterRequested(Pressed(ci, ci.inputs.calibrate) || ResetHeld(ci));
        if (ci.RecenterRequested() && !wasrequested)
            RecenterTransform(ci);

        if (ci.Recentering())
        {
            unsigned int leftheld = Digital(ci, ci.inputs.thrusterspeedboost) > 0.5f;
            unsigned int rightheld = Digital(ci, ci.inputs.thrusterspeedbrake) > 0.5f;
            if (!leftheld && !rightheld)
                ci.SetRecentering(0);
        }

        if (!CVR::ControllerCalibrated() && usetouchcontrols)
            continue;
        UpdatePlayerMovementBeforeRaycasts(ci, dt);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static CTransfQ AttachedHandTransform(CR14HandController* hc, EArm arm, CTransfQS finalxform)
{
    CTransfQS finalhand(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    if (hc->IsHoldingObject(arm))
    {
        CComponentHandle<CR14TouchInteractCS> ti = hc->HoldableObject(arm);
        CR14TouchInteractCS::MT* tics = ti.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle ticomp = ti.Component();
        CPhBody* body = tics->PhBody(ticomp);
        CTransfQ localtoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (body)
        {
            if (body->EffectBody())
            {
                body->UpdateCachedMassProperties(0, 1, 0);
                body->UpdateCachedOrientation();
            }
            localtoworld = CTransfQ(body->PosImmediate(), body->OrientImmediate(), 1.0f);
        }
        else
        {
            localtoworld = tics->ComputeLocalToWorldTransfQ(ticomp);
        }
        finalhand = CTransfQS(CTransfQ::Combine(CTransfQ(hc->AttachObjectToHandTransform(arm).Inverse().T(), CQuaternion(), 1.0f), localtoworld));
        finalhand.SetR(finalxform.R());
    }
    else
    {
        finalhand = finalxform;
    }
    return CTransfQ(finalhand.T(), finalhand.R(), 1.0f);
}
}}

namespace NRadEngine {
extern const unsigned __int64 kPalmFistRequireWholeGesture;
extern const unsigned __int64 kEnablePalmBody;
extern const unsigned __int64 kEnablePalmPushBack;
extern const unsigned __int64 kDoPalmOnlyWhileFist;
namespace NRadGame {
void CR14PlayerNavCS::UpdateAfterRaycasts()
{
    const CClock* clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    CGlobal<CEngine> engine(nullptr);
    CPhZone* zone = engine->RootNode3D()->Zone().ResolveZone();
    unsigned int ismultiplayer = static_cast<CR14Game*>(static_cast<CncaGame*>(GameSpaceMT()->GameMT()))->Multiplayer();
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        SCompactPoolHandle hpool = ci.hself.Component();
        UpdatePlayerMovementAfterRaycasts(ci, dt);
        CTransfQS combinedtransf = FinalTransform(hpool);
        C34Matrix view(combinedtransf);
        C3Vector finalvel = ci.velocity;
        ci.playerphysics->SetPosition(combinedtransf.T());
        ci.playerphysics->SetRotation(combinedtransf.R());
        ci.playerphysics->SetVelocity(finalvel);

        {
            CR14GameplayConstraintSolver& solver = static_cast<CR14Game*>(GameSpaceMT()->UnsafeGetST()->Game())->GameplayConstraintSolver();
            SR14ConstraintUtils::SPlayerData& playerdata = solver.playerdata;
            CComponentHandle<CR14HandGestureOverrideCS> gesture;
            gesture.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
            for (unsigned __int64 handidx = 0; handidx < eArmCount; ++handidx)
            {
                EArm arm = static_cast<EArm>(handidx);
                CFlagsT<unsigned int, 1>& handflags = playerdata.handflags[arm];
                handflags.SetTo(0x1, ci.handcontroller->IsHoldingObject(arm));
                handflags.SetTo(0x2, ci.handcontroller->IsHoldingMoveableObject(arm));
                if (kPalmFistRequireWholeGesture)
                    handflags.SetTo(0x20, gesture.Valid() && gesture.ComponentSystem<CR14HandGestureOverrideCS>()->FistGesture(arm));
                else
                    handflags.SetTo(0x20, ci.handcontroller->ArmGrabInput(arm) > 0.5f);
                handflags.SetTo(0x8, handflags.True(0x4));
                handflags.Clear(0x4);
                CComponentHandle<CR14TouchInteractCS> obj = ci.handcontroller->HoldableObject(arm);
                if (obj.Valid())
                    handflags.SetTo(0x40, obj.ComponentSystem<CR14TouchInteractCS>()->CanMovePlayer(obj.Component()));
                if (handflags.False(0x8))
                    playerdata.firstcontestedframe[arm] = 0xffffffffffffffff;
                playerdata.physicspriority[arm] = 0.0f;
                playerdata.maxlinkedpriority[arm] = 0.0f;
                playerdata.attachedmoveablepriority[arm] = 0;
                playerdata.heldbodies[handidx] = CPhTarget();
                if (handflags.True(0x1))
                {
                    CPhTarget heldtgt = ci.handcontroller->HoldableObjectBodyTarget(arm);
                    CPhBody* heldbody = heldtgt.ResolveBody();
                    if (heldbody && heldbody->Alive())
                    {
                        playerdata.heldbodies[handidx] = heldtgt;
                        if (heldbody->StaticMode())
                        {
                            playerdata.physicspriority[arm] = std::numeric_limits<float>::infinity();
                            playerdata.maxlinkedpriority[arm] = std::numeric_limits<float>::infinity();
                        }
                        else
                        {
                            playerdata.physicspriority[arm] = heldbody->Priority();
                            playerdata.maxlinkedpriority[arm] = solver.MaxConnectedPriority(heldtgt.Id());
                        }
                    }
                    else
                    {
                        playerdata.physicspriority[arm] = std::numeric_limits<float>::infinity();
                        playerdata.maxlinkedpriority[arm] = std::numeric_limits<float>::infinity();
                    }
                    playerdata.attachedmoveablepriority[arm] = ci.handcontroller->MoveablePriority(arm);
                }
                else if (kEnablePalmBody && !ismultiplayer)
                {
                    CPhBody* palmbody = zone->BodyIfAlive(playerdata.palmbodies[handidx].Id());
                    if (kEnablePalmPushBack)
                    {
                        playerdata.physicspriority[arm] = palmbody->Priority();
                        playerdata.maxlinkedpriority[arm] = solver.MaxConnectedPriority(playerdata.handbodies[handidx].Id());
                        playerdata.attachedmoveablepriority[arm] = 0;
                        handflags.SetTo(0x2, 1);
                    }
                    if (kDoPalmOnlyWhileFist)
                        palmbody->SetCollides(handflags.True(0x20));
                }
            }

            playerdata.allowtwohandedgrab = 0;
            if (playerdata.heldbodies[eLeftArm] == playerdata.heldbodies[eRightArm])
            {
                CComponentHandle<CR14TouchInteractCS> heldobj = ci.handcontroller->HoldableObject(eLeftArm);
                if (heldobj.Valid())
                    playerdata.allowtwohandedgrab = heldobj.ComponentSystem<CR14TouchInteractCS>()->SupportsTwoHandedGrab(heldobj.Component());
            }
            playerdata.mostrecentattached = ci.handcontroller->NewestAttachedHand();
            playerdata.headcontested = 0;
            playerdata.attachedbodiesconnected = 0;
            if (playerdata.handflags[eLeftArm].True(0x1) && playerdata.handflags[eRightArm].True(0x1))
            {
                CPhTarget lefttarget = ci.handcontroller->HoldableObjectBodyTarget(eLeftArm);
                CPhTarget righttarget = ci.handcontroller->HoldableObjectBodyTarget(eRightArm);
                playerdata.attachedbodiesconnected = solver.Connected(lefttarget.Id(), righttarget.Id());
            }
        }

        {
            CTransfQ ft(FinalTransform(hpool));
            CTransfQ left(FinalLeftHandTransform(hpool, 1));
            CTransfQ right(FinalRightHandTransform(hpool, 1));
            ci.playerphysics->Update(dt, ft, left, right);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::UpdateCursorRaycasts() { for (unsigned short i = 0; i < components.numenabled; ++i) UpdateCursorRaycast(components.entries[i]); }
}}

namespace NRadEngine {
extern const float kHeadCollisionDuration;
extern const float kHeadCollisionVelocityScalar;
extern const float kHeadCollisionMinAmplitude;
extern const float kMaxPlayerAccelPhysicsConstraints;
extern const float kBreakGrabDistance;
extern const float kBreakGrabAngle;
extern const float kBreakGrabRumbleSeconds;
extern const float kBreakGrabRumbleAmplitude;
extern const unsigned __int64 kEnableGhostOcclusionOutline;
extern const float kGhostOutlineIntensity;
extern const float kGhostOutlineRed;
extern const float kGhostOutlineGreen;
extern const float kGhostOutlineBlue;
extern const float kGhostFadeRangeLow;
extern const float kGhostFadeRangeHigh;
namespace NRadGame {
void CR14PlayerNavCS::UpdateAfterPlayerPhysics()
{
    const CClock* clock = GameSpaceClock();
    float dt = clock->TimeDelta();
    __int64 idt = clock->RealTimeDeltaUs();
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(compidx);
        UpdateDanger(ci);
        C3Vector headtoplayer = Transform(hpool).T() - FinalTransform(hpool).T();
        ci.playerphysics->UpdateAfterPhysics(headtoplayer, ci.transform.T(), 1.0f / dt);
        if (!CVR::ControllerCalibrated() && CGlobal<CR14Game>(nullptr)->UseTouchControls())
            continue;

        ci.playerphysics->SyncToPhysicsSystem();
        {
            CTransfQS combinedtransf = FinalTransform(hpool);
            C3Vector collisionpos = ci.playerphysics->Position();
            ci.transform.SetT(ci.transform.T() + (collisionpos - combinedtransf.T()));
            SetVelocity(hpool, ci.playerphysics->Velocity());
            if (ci.velocity == C3Vector::zero)
                ci.pushforce.state = SPlayerForce::eNone;
            if (ci.playerphysics->Collided())
            {
                SetNewPushDir(ci, ci.velocity);
                ci.pushforce.state = SPlayerForce::eNone;
                ci.pushforce.accel = kCollisionAccel;
                ci.pushforce.maxvel = ci.velocity.Mag();
                gamespace->SendComponentEvent(RAD_SYM("event_sound_player_collision"), SActor(), kEmptySymbol);
                SR14RumbleData sdata;
                sdata.seconds = kHeadCollisionDuration;
                sdata.priority = 10;
                float speedscale = CMath::Saturate(ci.velocity.Mag() * kHeadCollisionVelocityScalar);
                sdata.lefttouchmotor.amplitude = CMath::Max(speedscale, kHeadCollisionMinAmplitude);
                sdata.lefttouchmotor.application = 4;
                sdata.righttouchmotor = sdata.lefttouchmotor;
                CR14RumbleCS::MT* rcs = ci.hrumble.ComponentSystem<CR14RumbleCS>();
                rcs->DeferredShake(ci.hrumble.Component(), sdata);
            }
        }

        CR14GameplayConstraintSolver::MT* solver = gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT();
        if (solver->AnchorContested())
        {
            C3Vector simvel = ci.playerphysics->SimulationVelocity();
            if (ci.handcontroller->IsHoldingStaticObject(eLeftArm) || ci.handcontroller->IsHoldingStaticObject(eRightArm))
            {
                SetVelocity(hpool, simvel);
            }
            else if (solver->AnchorBodyPart() == SR14ConstraintUtils::eHead)
            {
                if (!ci.playerphysics->LastCollisionStatic())
                {
                    C3Vector totalprevvel = ci.velocity;
                    float maximpulse = kMaxPlayerAccelPhysicsConstraints * dt;
                    if (simvel.Mag() > 1.1920929e-07f && simvel.Mag() - totalprevvel.Mag() > maximpulse)
                    {
                        C3Vector newvel = (totalprevvel.Mag() + maximpulse) * simvel.Normalized();
                        SetVelocity(hpool, newvel);
                    }
                    else
                    {
                        SetVelocity(hpool, simvel);
                    }
                }
            }
            else
            {
                C3Vector totalprevvel = ci.velocity + ci.lastrefvel[solver->AnchorBodyPart()];
                float maximpulse = kMaxPlayerAccelPhysicsConstraints * dt;
                if (simvel.Mag() > 1.1920929e-07f && simvel.Mag() - totalprevvel.Mag() > maximpulse)
                {
                    C3Vector newvel = (totalprevvel.Mag() + maximpulse) * simvel.Normalized();
                    SetVelocity(hpool, newvel);
                }
                else
                {
                    SetVelocity(hpool, simvel);
                }
            }
        }

        ci.handcontroller->UpdateAfterPhysics();
        for (unsigned __int64 i = 0; i < eArmCount; ++i)
        {
            EArm arm = static_cast<EArm>(i);
            if (ci.handcontroller->IsHoldingObject(arm) && !ci.handcontroller->GripBreakDisabled(arm))
            {
                unsigned int breakdist = ci.ghosthanddist[arm] > kBreakGrabDistance;
                unsigned int breakrotation = 0;
                CQuaternion rotfromattach = FinalHandTransform(hpool, arm, 1).R() * ci.handcontroller->AttachHandWorldTransform(arm).R().Inverse();
                rotfromattach.Normalize();
                C3Vector rotfromattachangleaxis(0.0f);
                rotfromattach.ToAngleAxis(rotfromattachangleaxis);
                float breakangle = kBreakGrabAngle;
                CComponentHandle<CR14TouchInteractCS> heldobj = ci.handcontroller->HoldableObject(arm);
                if (heldobj.Valid())
                    breakangle = heldobj.ComponentSystem<CR14TouchInteractCS>()->GripBreakAngle(heldobj.Component());
                breakrotation = rotfromattachangleaxis.Mag() > 0.0174532924f * breakangle;
                if (breakdist || breakrotation)
                {
                    SR14RumbleData sdata;
                    sdata.seconds = kBreakGrabRumbleSeconds;
                    if (arm == eLeftArm)
                    {
                        sdata.lefttouchmotor.amplitude = kBreakGrabRumbleAmplitude;
                        sdata.lefttouchmotor.application = 4;
                    }
                    else
                    {
                        sdata.righttouchmotor.amplitude = kBreakGrabRumbleAmplitude;
                        sdata.righttouchmotor.application = 4;
                    }
                    ci.hrumble.ComponentSystem<CR14RumbleCS>()->DeferredShake(ci.hrumble.Component(), sdata);
                    ForceReleaseHeldObject(hpool, arm, 0);
                    EArm otherarm = CR14HandController::OtherArm(arm);
                    unsigned int isonlyattachedhand = !ci.handcontroller->IsHoldingObject(otherarm);
                    if (isonlyattachedhand)
                        ci.velocity = ci.lastrefvel[arm];
                }
            }
        }

        UpdatePlayerListeners(ci);
        UpdateModels(ci, dt, idt);
        CTransfQS shaketrans = ci.hvrcamera.ComponentSystem<CAnimationCS>()->JointTransfQS(ci.hvrcamera.Component(), ci.vrcamerajoint);
        ci.vrtransf.Prepend(shaketrans);
        ci.prevhandtransf[eLeftArm] = FinalHandTransform(hpool, eLeftArm, 1);
        ci.prevhandtransf[eRightArm] = FinalHandTransform(hpool, eRightArm, 1);
        for (unsigned __int64 i = 0; i < eArmCount; ++i)
        {
            if (!ci.RefVelOverrided())
            {
                ci.lastrefvel[i] = C3Vector::zero;
                EArm arm = static_cast<EArm>(i);
                unsigned int isholding = ci.handcontroller->IsHoldingObject(arm);
                if (isholding)
                    ci.lastrefvel[arm] = ci.handcontroller->ReferenceMotionWorld(arm) * (1.0f / dt);
            }
        }
        ci.SetRefVelOverrided(0);
        ApplyPlayerCamera(ci);

        if (kEnableGhostOcclusionOutline)
        {
            unsigned int enableoutline = ci.ciflags.True(0x8000);
            unsigned int showside[2] = { enableoutline && !IsHoldingObject(ci, eLeftArm), enableoutline && !IsHoldingObject(ci, eRightArm) };
            if (ci.hmodel.Valid())
            {
                CModelCS::MT* bodymcs = ci.hmodel.ComponentSystem<CModelCS>();
                SCompactPoolHandle bodymcomp = ci.hmodel.Component();
                unsigned int ssindices[2];
                ssindices[0] = bodymcs->LookupSceneSetSet(bodymcomp, RAD_SYM("mesh_outline_left"));
                ssindices[1] = bodymcs->LookupSceneSetSet(bodymcomp, RAD_SYM("mesh_outline_right"));
                for (unsigned __int64 k = 0; k < 2; ++k)
                {
                    if (ssindices[k] != 0xffffffff)
                    {
                        if (showside[k])
                            bodymcs->DeferredShowOutlineMeshesInSet(bodymcomp, ssindices[k], 1);
                        else
                            bodymcs->DeferredShowOutlineMeshesInSet(bodymcomp, ssindices[k], 0);
                    }
                }
            }
            for (unsigned __int64 i = 0; i < 2; ++i)
            {
                if (ci.toolmodel[i].Valid())
                {
                    CModelCS::MT* toolmcs = ci.toolmodel[i].ComponentSystem<CModelCS>();
                    SCompactPoolHandle toolmcomp = ci.toolmodel[i].Component();
                    unsigned int ssindex = toolmcs->LookupSceneSetSet(toolmcomp, RAD_SYM("mesh_outline"));
                    if (ssindex != 0xffffffff)
                    {
                        if (showside[i])
                            toolmcs->DeferredShowOutlineMeshesInSet(toolmcomp, ssindex, 1);
                        else
                            toolmcs->DeferredShowOutlineMeshesInSet(toolmcomp, ssindex, 0);
                    }
                }
            }
        }

        CTransfQ camtrans(FinalTransform(hpool));
        CTable<CRxRespawnCS::MT*> respawns(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
        if (gamespace->GlobalFindComponentSystemMT<CRxRespawnCS>(&respawns))
        {
            for (unsigned __int64 k = 0; k < respawns.Used(); ++k)
                respawns[k]->DeferredSetCameraTransform(camtrans);
        }
        CTable<CRxRespawnTargetCS::MT*> respawntgts(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
        if (gamespace->GlobalFindComponentSystemMT<CRxRespawnTargetCS>(&respawntgts))
        {
            for (unsigned __int64 k = 0; k < respawntgts.Used(); ++k)
                respawntgts[k]->DeferredSetCameraTransform(camtrans);
        }
    }

    if (kEnableGhostOcclusionOutline)
    {
        CGlobal<CGFullScreenEffectSettings> settings(nullptr);
        if (!gamespace->GameMT<CR14Game>()->Multiplayer() && settings.Valid())
        {
            COutlineParams& outline = settings->outline;
            outline.intensity = kGhostOutlineIntensity;
            outline.channel0 = CColor4f(kGhostOutlineRed, kGhostOutlineGreen, kGhostOutlineBlue, 1.0f);
            outline.channel0fade.l = kGhostFadeRangeLow;
            outline.channel0fade.h = kGhostFadeRangeHigh;
            outline.channel1 = CColor4f(kGhostOutlineRed, kGhostOutlineGreen, kGhostOutlineBlue, 1.0f);
            outline.channel1fade.l = kGhostFadeRangeLow;
            outline.channel1fade.h = kGhostFadeRangeHigh;
            outline.channel2.a = 0.0f;
            outline.channel3.a = 0.0f;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::UpdateDanger(SR14PlayerNavCI& ci)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    SR14DangerUtils::ER14BioDanger head = ci.playerphysics->Danger();
    SR14DangerUtils::ER14BioDanger larm = Danger(ci, eLeftArm);
    SR14DangerUtils::ER14BioDanger rarm = Danger(ci, eRightArm);
    SR14DangerUtils::ER14BioDanger combined = head | larm | rarm;
    SR14DangerUtils::ER14BioDanger changed = (ci.previousdanger ^ combined) & combined;

    if (!IsDying(hpool) && !ci.Invulnerable() &&
        !(ci.hshields.Valid() && ci.hshields.compsys->Invulnerable(ci.hshields.Component())))
    {
        const SR14PlayerNavCD::SProperties& cd = (*datatable)[ci.dataidx];
        if (changed & SR14DangerUtils::eBDInactiveCreep)
        {
            gamespace->SendComponentEventGlobal(cd.eventnames.touchedinactivecreep, SActor(), kEmptySymbol);
            EmitTouchedInactiveCreep(hpool);
        }
        if (changed & SR14DangerUtils::eBDActiveCreep)
        {
            gamespace->SendComponentEventGlobal(cd.eventnames.touchedactivecreep, SActor(), kEmptySymbol);
            EmitTouchedActiveCreep(hpool);
        }
        if (changed & SR14DangerUtils::eBDInactiveCyst)
        {
            gamespace->SendComponentEventGlobal(cd.eventnames.touchedinactivecyst, SActor(), kEmptySymbol);
            EmitTouchedInactiveCyst(hpool);
        }
        if (changed & SR14DangerUtils::eBDActiveCyst)
        {
            gamespace->SendComponentEventGlobal(cd.eventnames.touchedactivecyst, SActor(), kEmptySymbol);
            EmitTouchedActiveCyst(hpool);
        }

        CSymbol64 gs = gamespace->LevelName();
        if (ci.playerphysics->CollidedHighImpact())
            DeferredKillPlayer(hpool, eDTVelocity, eDLBody, ci.playerphysics->HighImpactGamespace());
        else if (SR14DangerUtils::ActiveDanger(head))
            DeferredKillPlayer(hpool, eDTCreep, eDLHead, gs);
        else if (SR14DangerUtils::ActiveDanger(larm))
            DeferredKillPlayer(hpool, eDTCreep, eDLLeftArm, gs);
        else if (SR14DangerUtils::ActiveDanger(rarm))
            DeferredKillPlayer(hpool, eDTCreep, eDLRightArm, gs);
    }
    ci.previousdanger = combined;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OnGamespaceUnload(CncaGameSpace *gs) {
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        SR14PlayerNavCI &ci = components.entries[compidx];
        ci.handcontroller->OnGamespaceUnload(gs);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OnGamespaceDisabled(CncaGameSpace *gs) {
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx) {
        NRadGame::SR14PlayerNavCI &ci = components.entries[compidx];
        ci.handcontroller->OnGamespaceDisabled(gs);
    }
}
}}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::SetVelocity(SCompactPoolHandle hpool, C3Vector velocity)
{
    PH_VALIDATE(velocity);
    auto& ci = components.Get(hpool);
    ci.velocity = velocity;
    ci.playerphysics->SetVelocity(velocity);
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerNavCS::SetClampMaxSpeed(SCompactPoolHandle h, float speed) { components.Get(h).clampmaxspeed = speed; }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::AddExternalForce(SCompactPoolHandle hpool, SActor actor, C3Vector forcedir, float maxvelocity, float accel, float maxtime)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    if (ci.externalforces.Used() < 16)
    {
        SPlayerForce force;
        force.dir = forcedir;
        force.maxvel = maxvelocity;
        force.state = SPlayerForce::eStart;
        force.accel = accel;
        force.remainingtime = maxtime;
        ci.externalforces.Grow(CPair<SActor, SPlayerForce>(actor, force));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::RemoveExternalForce(SCompactPoolHandle hpool, SActor actor)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    unsigned __int64 iused = ci.externalforces.Used();
    for (unsigned __int64 i = 0; i < iused; ++i)
    {
        if (ci.externalforces[i].first == actor)
        {
            ci.externalforces.SwapEntries(i, ci.externalforces.Last());
            ci.externalforces.SetUsed(iused - 1, 0);
            break;
        }
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14PlayerNavCS::UpdateExternalForce(SCompactPoolHandle hcomponent, SActor actor, C3Vector dir, float maxvel, float accel, float time) {
    SR14PlayerNavCI &ci = components.Get(hcomponent);
    for (unsigned __int64 i = 0, n = ci.externalforces.Used(); i < n; i++) {
        if (ci.externalforces[i].first == actor) {
            SPlayerForce &force = ci.externalforces[i].second;
            force.dir = dir;
            force.maxvel = maxvel;
            force.state = SPlayerForce::eStart;
            force.accel = accel;
            force.remainingtime = time;
            return;
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OverrideRefVelocity(SCompactPoolHandle cmpt, NRadGame::EArm arm, C3Vector vel) {
    NRadGame::SR14PlayerNavCI &ci = components.Get(cmpt);
    ci.lastrefvel[arm] = vel;
    ci.SetRefVelOverrided(1);
}
}}

namespace NRadEngine { namespace NRadGame {
const C3Vector &CR14PlayerNavCS::ReferenceVelocity(SCompactPoolHandle hcomponent) const {
    return components.Get(hcomponent).lastrefvel[gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT()->AnchorBodyPart()];
}
}}

namespace NRadEngine {
extern const unsigned __int64 kR14EnableDeathLog;

void NRadGame::CR14PlayerNavCS::KillPlayer(SCompactPoolHandle hpool, NRadGame::ER14DamageType damagetype, NRadGame::ER14DamageLimb limb, CSymbol64 gs_)
{
    NRadGame::SR14PlayerNavCI& ci = components.Get(hpool);
    if (ci.ciflags.True(0x2000) || ci.ciflags.True(0x1000))
        return;
    ci.ciflags.SetTo(0x2, 1);
    ci.ciflags.SetTo(0x2000, 1);
    UpdateDeathRecord(hpool, damagetype, limb, gs_);
    if (kR14EnableDeathLog) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "You have died from %s to the %s.",
                            NRadGame::kR14DamageTypeNames[damagetype].String(), NRadGame::kR14DamageLimbNames[limb].String()); } while (0);
    }
    NRadGame::SR14PlayerNavCD::SProperties& props = (*datatable)[ci.dataidx];
    gamespace->SendComponentEventGlobal(props.eventnames.killplayer, SActor(), kEmptySymbol);
    EmitKilled(hpool);
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandVelWorld(SCompactPoolHandle hpool, EArm handidx, float avgvelduration, unsigned int useprediction) const
{
    C3Vector vel = handidx == eLeftArm ? CVR::LeftHandVel(avgvelduration, useprediction) : CVR::RightHandVel(avgvelduration, useprediction);
    vel = vel * Transform(hpool).R();
    vel = vel + Velocity(hpool);
    return vel;
}
}}

namespace NRadEngine {
C3Vector NRadGame::CR14PlayerNavCS::HandAngVelWorld(SCompactPoolHandle hpool, EArm handidx, float dur, unsigned int useprediction) const
{
    C3Vector angvel = handidx == NRadGame::eLeftArm ? CVR::LeftHandAngularVel(dur, useprediction) : CVR::RightHandAngularVel(dur, useprediction);
    CTransfQS xf = components.Get(hpool).transform;
    angvel = angvel * xf.R();
    return angvel;
}
}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandVel(SCompactPoolHandle, EArm arm, float dt, unsigned int predicted) const { return arm == eLeftArm ? CVR::LeftHandVel(dt, predicted) : CVR::RightHandVel(dt, predicted); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandPalmDirWorld(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->HandPalmDir(arm); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandThumbDirWorld(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->HandThumbDir(arm); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandFingerDirWorld(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->HandFingerDir(arm); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::HandPosWorld(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->HandPos(arm); }
}}

namespace NRadEngine {
extern const float kPushMaxSpeedTouchConfig;
extern const float kIronManPowerCostPerSecondConfig;
extern const float kIronManSingleHandMaxVelConfig;
extern const float kIronManTwoHandsMaxVelConfig;
extern const float kIronManAccelConfig;
extern const float kSpeedBoostAccelConfig;
extern const float kSpeedBoostPowerCostConfig;
extern const float kSpeedBoostTimeConfig;
extern const float kSpeedBoostRechargeTimeConfig;
extern const float kSpeedBoostMaxVelConfig;
extern const float kSpeedBrakePowerDrainRateConfig;
extern const float kSpeedBrakeMinForceAccelerationConfig;
extern const float kSpeedBrakeForceAccelerationPercentageConfig;
extern const unsigned __int64 kEnablePitchControlsConfig;
extern const unsigned __int64 kEnableRollControlsConfig;
extern const float kDiscreteRotateYawAmtConfig;
extern const float kDiscreteRotatePitchAmtConfig;
extern const float kDiscreteRotateTimeConfig;
extern const unsigned __int64 kEnableBigChinBounceConfig;
extern const unsigned __int64 kEnableBigChinRaiseConfig;
namespace NRadGame {

void CR14PlayerNavCS::InitializeTweaks()
{
    kPushMaxSpeedTouch = kPushMaxSpeedTouchConfig;
    kIronManPowerCostPerSecond = kIronManPowerCostPerSecondConfig;
    kIronManSingleHandMaxVel = kIronManSingleHandMaxVelConfig;
    kIronManTwoHandsMaxVel = kIronManTwoHandsMaxVelConfig;
    kIronManAccel = kIronManAccelConfig;
    kSpeedBoostAccel = kSpeedBoostAccelConfig;
    kSpeedBoostPowerCost = kSpeedBoostPowerCostConfig;
    kSpeedBoostTime = kSpeedBoostTimeConfig;
    kSpeedBoostMaxVel = kSpeedBoostMaxVelConfig;
    kSpeedBoostRechargeTime = kSpeedBoostRechargeTimeConfig;
    kSpeedBrakePowerDrainRate = kSpeedBrakePowerDrainRateConfig;
    kSpeedBrakeMinForceAcceleration = kSpeedBrakeMinForceAccelerationConfig;
    kSpeedBrakeForceAccelerationPercentage = kSpeedBrakeForceAccelerationPercentageConfig;
    kEnablePitchControls = kEnablePitchControlsConfig;
    kEnableRollControls = kEnableRollControlsConfig;
    kDiscreteRotateYawAmt = kDiscreteRotateYawAmtConfig;
    kDiscreteRotatePitchAmt = kDiscreteRotatePitchAmtConfig;
    kDiscreteRotateTime = kDiscreteRotateTimeConfig;
    kEnableBigChinBounce = kEnableBigChinBounceConfig;
    kEnableBigChinRaise = kEnableBigChinRaiseConfig;
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14PlayerNavCS::OverrideTweaks(const SR14MovementSettings& m)
{
    kPushMaxSpeedTouch = m.pushmaxspeedtouch;
    kIronManPowerCostPerSecond = m.ironmanpowercostpersecond;
    kIronManSingleHandMaxVel = m.ironmansinglehandmaxvel;
    kIronManTwoHandsMaxVel = m.ironmantwohandsmaxvel;
    kIronManAccel = m.ironmanaccel;
    kSpeedBoostAccel = m.boostaccel;
    kSpeedBoostPowerCost = m.boostpowercost;
    kSpeedBoostTime = m.boosttime;
    kSpeedBoostRechargeTime = m.boostrechargetime;
    kSpeedBoostMaxVel = m.boostmaxvel;
    kSpeedBrakePowerDrainRate = m.brakepowerdrainrate;
    kSpeedBrakeMinForceAcceleration = m.brakeminforceaccel;
    kSpeedBrakeForceAccelerationPercentage = m.brakeforceaccelpercentage;
    kEnableBigChinBounce = m.enablebigchinbounce;
    kEnableBigChinRaise = m.enablebigchinraise;
    kDiscreteRotateYawAmt = m.discreterotateyawamt;
    kDiscreteRotatePitchAmt = m.discreterotatepitchamt;
    kDiscreteRotateTime = m.discreterotatetime;
}

}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::OverrideMovementControls(unsigned int yaw, unsigned int pitch, unsigned int roll) {
    kEnableYawControls = yaw;
    kEnablePitchControls = pitch;
    kEnableRollControls = roll;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::IronManMultipliers(SR14IronmanMultipliers &multipliers) {
    multipliers.singlehandmaxvel[0] = immultipliers.singlehandmaxvel[0];
    multipliers.doublehandmaxvel[0] = immultipliers.doublehandmaxvel[0];
    multipliers.accel[0] = immultipliers.accel[0];
    multipliers.singlehandmaxvel[1] = immultipliers.singlehandmaxvel[1];
    multipliers.doublehandmaxvel[1] = immultipliers.doublehandmaxvel[1];
    multipliers.accel[1] = immultipliers.accel[1];
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::SetIronManMultipliers(const SR14IronmanMultipliers &multipliers) {
    immultipliers.singlehandmaxvel[0] = multipliers.singlehandmaxvel[0];
    immultipliers.doublehandmaxvel[0] = multipliers.doublehandmaxvel[0];
    immultipliers.accel[0] = multipliers.accel[0];
    immultipliers.singlehandmaxvel[1] = multipliers.singlehandmaxvel[1];
    immultipliers.doublehandmaxvel[1] = multipliers.doublehandmaxvel[1];
    immultipliers.accel[1] = multipliers.accel[1];
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::SetSmoothRotationNoAccel(unsigned int on)
{
    gSmoothRotationNoAccel = on;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::SetSmoothRotationSpeed(float speed) { gSmoothRotationAccelMod = speed; }
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableGenericGrabOnStatics;
extern const unsigned __int64 kEnableGenericGrabOnDynamics;
extern const unsigned __int64 kEnableGenericGrabOnProps;
extern const unsigned __int64 kEnableGenericGrabOnRotConstraints;
extern const unsigned __int64 kEnableGenericGrabOnFury;
namespace NRadGame {
unsigned int CR14PlayerNavCS::IsGenericGripAllowedOnBody(CPhBody* heldbody)
{
    unsigned int enablegenericgrab = 0;
    unsigned int holdingstatic = !heldbody || heldbody->StaticMode();
    unsigned int holdingprop = heldbody && !holdingstatic && heldbody->BodyType().True(0x2);
    unsigned int holdingignoredtype = 0;
    if (holdingprop)
    {
        SActorGUID actorid = CPhysicsCS::ActorFromBody(heldbody);
        if (actorid.Valid() && actorid.gamespace == RAD_SYM("tut_hands"))
            holdingignoredtype = 1;
    }
    if (!kEnableGenericGrabOnRotConstraints && heldbody)
    {
        SActorGUID actorid = CPhysicsCS::ActorFromBody(heldbody);
        CComponentHandle<CPhysicsCS> hphysics = CPhysicsCS::ComponentFromBody(heldbody);
        CR14RotationConstraintCS* rotcs = nullptr;
        SCompactPoolHandle rotcomp;
        if (actorid.actor.Valid() && hphysics.Valid())
        {
            FindAnyCompSystemAndPoolHandlePreferEnabled<CR14RotationConstraintCS>(rotcs, rotcomp, hphysics.GamespaceMT(), actorid.actor);
            if (rotcomp.Valid())
                holdingignoredtype = 1;
        }
    }
    unsigned int holdingcuttable = heldbody && heldbody->Context() && heldbody->Context()->IsType<CR14FutureCuttableCS>() && heldbody->DynamicMode();
    if (holdingcuttable)
        holdingignoredtype = 1;
    if (!kEnableGenericGrabOnFury && heldbody && heldbody->BodyType().True(0x400))
        holdingignoredtype = 1;
    enablegenericgrab = (holdingstatic && kEnableGenericGrabOnStatics) ||
                        (!holdingstatic && kEnableGenericGrabOnDynamics && (!holdingprop || kEnableGenericGrabOnProps));
    enablegenericgrab = enablegenericgrab && !holdingignoredtype;
    return enablegenericgrab;
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::GenerateRealAnims(SR14PlayerNavCI& ci)
{
    if (!ci.ghostanim.Valid())
        return;
    CAnimationCS* acs = ci.ghostanim.compsys;
    const CAnimController::EAnimatorType type = CAnimController::EAnimatorType(0);
    SCompactPoolHandle acomp = ci.ghostanim.Component();
    for (unsigned __int64 i = 0; i < 6; ++i)
    {
        unsigned __int64& emissive = ci.ghostblenddata.emissiveanimators[i];
        unsigned __int64& rim = ci.ghostblenddata.rimanimators[i];
        unsigned __int64& blendmaskscale = ci.ghostblenddata.blendmaskscaleanimators[i];
        emissive = acs->GenerateRealAnimator(acomp, emissivechannels[i], type, 0.0f, 0.0f, 1);
        rim = acs->GenerateRealAnimator(acomp, rimchannels[i], type, 0.0f, 0.0f, 1);
        blendmaskscale = acs->GenerateRealAnimator(acomp, blendmaskscalechannels[i], type, 0.0f, 0.0f, 1);
        if (emissive == (unsigned __int64)-1)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Player '%llu' couldn't find ghost animated channel '%s'", ci.dataidx, emissivechannels[i].String()); } while (0);
        if (rim == (unsigned __int64)-1)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Player '%llu' couldn't find ghost animated channel '%s'", ci.dataidx, rimchannels[i].String()); } while (0);
        if (blendmaskscale == (unsigned __int64)-1)
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Player '%llu' couldn't find ghost animated channel '%s'", ci.dataidx, blendmaskscalechannels[i].String()); } while (0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::UpdateDeathRecord(SCompactPoolHandle hpool, ER14DamageType damagetype, ER14DamageLimb limb, CSymbol64 gs_)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    SR14DeathRecord& death = ci.deathrecord;
    death.reason = damagetype;
    death.limb = limb;
    death.headworldtf = FinalTransform(hpool);
    death.handworldtf[eLeftArm] = FinalLeftHandTransform(hpool, 1);
    death.handworldtf[eRightArm] = FinalRightHandTransform(hpool, 1);
    death.gamespace = gs_;
    death.worldvelocity = Velocity(hpool);

    if (damagetype == eDTCreep)
    {
        if (limb == eDLBody || limb == eDLHead || limb == eDLNonSpecific)
            death.hit = ci.playerphysics->DangerHit();
        else
            death.hit = ci.handcontroller->BestDangerMeshHit(limb == eDLLeftArm ? eLeftArm : eRightArm);
        death.gamespace = death.hit.gamespace;

        CncaGameSpace::MT* targetgs = gamespace->GameSpaceMT(death.gamespace);
        if (targetgs)
        {
            CTransfQ leveltoworld;
            targetgs->ComputeLevelToWorld(leveltoworld);
            death.hit.phhitresult.colpt *= leveltoworld;
            death.hit.phhitresult.colnml *= static_cast<C33Matrix>(leveltoworld.R());
            death.hit.phhitresult.colnml.Normalize();
        }

        CComponentHandle<CR14CreepyBioCS> hcreep;
        hcreep = CR14CreepyBioCS::GetTarget(death.hit);
        death.creepsize = hcreep.Valid() ? hcreep.ComponentSystem<CR14CreepyBioCS>()->Radius(hcreep.Component()) : 0.0f;
        CR14CreepyBioCS::SetLastHit(hcreep);
    }
    death.husknodeid = kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::BindInput(SR14PlayerNavCI& ci, CLocalComponentHandle<CInputCS>& inputcomp, const CTableXT<SInputActionData>* inputdata)
{
    inputcomp.compsys->BindInputs(inputcomp.Component(), reinterpret_cast<unsigned __int64>(&ci), *inputdata, 0);
    ci.inputs.thrusterspeedboost = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterSpeedBoost")));
    ci.inputs.thrusterspeedbrake = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterSpeedBrake")));
    ci.inputs.thrusterironmanleft = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("IronManThrusterLeft")));
    ci.inputs.thrusterironmanright = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("IronManThrusterRight")));
    ci.inputs.thrustervert = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterVert")));
    ci.inputs.thrustergamepadup = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterGamepadUp")));
    ci.inputs.thrustergamepaddown = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterGamepadDown")));
    ci.inputs.thrusterhoriz = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterHoriz")));
    ci.inputs.thrusterforward = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ThrusterForward")));
    ci.inputs.rotcampitchup = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RotCamPitchUp")));
    ci.inputs.rotcampitchdown = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RotCamPitchDown")));
    ci.inputs.rotcamyawleft = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RotCamYawLeft")));
    ci.inputs.rotcamyawright = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("RotCamYawRight")));
    ci.inputs.headrotatecam = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("HeadRotateCam")));
    ci.inputs.complexrotatecam = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ComplexRotatecam")));
    ci.inputs.barrelrollleft = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("BarrelRollLeft")));
    ci.inputs.barrelrollright = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("BarrelRollRight")));
    ci.inputs.barrelrollgamepadleft = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("BarrelRollGamepadLeft")));
    ci.inputs.barrelrollgamepadright = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("BarrelRollGamepadRight")));
    ci.inputs.pushoffleft = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("PushOffLeft")));
    ci.inputs.pushoffright = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("PushOffRight")));
    ci.inputs.releasewall = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("ReleaseWall")));
    ci.inputs.calibrate = inputdata->BinarySearch<SInputActionData>(CSymbol64(RAD_SYM("Calibrate")));
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::Pressed(const SR14PlayerNavCI& ci, unsigned __int64 action) const
{
    if (!FeatureEnabled(ci.hself.Component(), eR14PCFAll) && !ci.DebugCamOn())
        return 0;
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    return inputcs->Pressed(ci.hinput.Component(), userid, action, nullptr);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::Released(const NRadGame::SR14PlayerNavCI &ci, unsigned __int64 action) const {
    if (!FeatureEnabled(ci.hself.Component(), NRadGame::eR14PCFAll) && !ci.DebugCamOn())
        return 0;
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    return inputcs->Released(ci.hinput.Component(), userid, action, nullptr);
}
}}

namespace NRadEngine {
__int64 NRadGame::CR14PlayerNavCS::Digital(const SR14PlayerNavCI& ci, unsigned __int64 action) const
{
    if (!FeatureEnabled(ci.hself.Component(), static_cast<ER14PlayerFeature>(0)) && !ci.DebugCamOn())
        return 0;
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    return inputcs->Digital(ci.hinput.Component(), userid, action, nullptr);
}
}

namespace NRadEngine {
float NRadGame::CR14PlayerNavCS::Analog(const SR14PlayerNavCI& ci, unsigned __int64 action) const
{
    if (!FeatureEnabled(ci.hself.Component(), static_cast<ER14PlayerFeature>(0)) && !ci.DebugCamOn())
        return 0.0f;
    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    return inputcs->Analog(ci.hinput.Component(), userid, action, nullptr);
}
}

namespace NRadEngine {
extern const float kMaxCursorRange;

void NRadGame::CR14PlayerNavCS::UpdateCursorRaycast(SR14PlayerNavCI& ci)
{
    CTransfQS combinedtransf = FinalTransform(ci.hself.Component());
    C3Vector camerapos = combinedtransf.T();

    CRay r(C3Vector(0.0f), C3Vector(0.0f));
    r.origin = camerapos;
    r.dir = combinedtransf.R().LeftMultUnitZ() * kMaxCursorRange;

    ci.cursornormal = C3Vector::unitz * -1.0f * combinedtransf.R();
    float dist = kMaxCursorRange;

    SBVHHit hit;
    CncaGameSpace::MT* hitgs;
    if (gamespace->StaticRaycast(r, hit, hitgs))
    {
        dist = hit.t * kMaxCursorRange;
        ci.cursornormal = hit.n.Normalized();
    }

    SDynRayQueryResults dynhitresult;
    float raymag = CMath::Max<float>(dist, 1.0f);
    r.dir *= raymag / kMaxCursorRange;
    if (ci.playerphysics->IntersectDynamicBody(r, dynhitresult))
    {
        raymag *= dynhitresult.toc;
        if (raymag < dist)
        {
            dist = raymag;
            ci.cursornormal = dynhitresult.colnml;
        }
    }

    ci.cursorpos = camerapos + C3Vector::unitz * dist * combinedtransf.R();
    ci.cursoroffsetdistance = dist + ci.cursoroffset;
    if (ci.cursoroffsetdistance < ci.cursoroffsetmin)
        ci.cursoroffsetdistance = ci.cursoroffsetmin;
    else if (ci.cursoroffsetdistance > ci.cursoroffsetmax)
        ci.cursoroffsetdistance = ci.cursoroffsetmax;
    ci.cursorposoffset = camerapos + C3Vector::unitz * ci.cursoroffsetdistance * combinedtransf.R();
}
}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::SetNewPushDir(SR14PlayerNavCI& ci, C3Vector newdir)
{
    if (newdir.Mag() > 2.38418579e-07f)
    {
        newdir.Normalize();
        ci.pushforce.dir = newdir;
    }
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::FreeArms(SR14PlayerNavCI& ci)
{
    RAD_ASSERT(ci.handcontroller != nullptr);
    ci.handcontroller->ForceReleaseHeldObjects(0);
    ci.holdingstate[eRightArm].attachlocked = 0;
    ci.holdingstate[eLeftArm].attachlocked = 0;
}
}}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::RotatePlayer(SCompactPoolHandle hpool, CQuaternion rot, unsigned int teleportheldobjects)
{
    SR14PlayerNavCI &ci = components.Get(hpool);
    CTransfQS finalstart = FinalTransform(hpool);
    if (ci.DebugCamOn())
    {
        ci.debugtransform.SetR(rot * ci.debugtransform.r);
        ci.debugtransform.r.Normalize();
    }
    else
    {
        ci.transform.SetR(rot * ci.transform.r);
        ci.transform.r.Normalize();
    }
    CTransfQS finalend = FinalTransform(hpool);
    C3Vector headoffset = (finalstart.T() - finalend.T()) * (ci.DebugCamOn() ? ci.debugtransform.r.Inverse() : ci.transform.r.Inverse());
    ci.vroffset.SetT(ci.vroffset.T() + headoffset);
    if (teleportheldobjects)
        ci.handcontroller->TeleportHeldObjectsToHands();
}
}

namespace NRadEngine {extern const unsigned __int64 kEnableShooterPitchControls;
extern const unsigned __int64 kComplexRotateEnabled;
extern const float kComplexRotateMaxSpeed;
extern const float kYawAccel;
extern const float kYawDeAccel;
extern const float kPitchAccel;
extern const float kPitchDeAccel;
namespace NRadGame {

void CR14PlayerNavCS::HandleRotation(SR14PlayerNavCI& ci, float dt, ERotateDir controltype)
{
    const float kDegToRad = 0.0174532924f;

    SCompactPoolHandle hpool = ci.hself.Component();
    if (kEnableShooterPitchControls && CGlobal<CR14Game>(nullptr)->UseTouchControls() && !CGlobal<CR14Game>(nullptr)->NoVR())
    {
        HandleShooterRotation(ci, dt, controltype);
        return;
    }

    CTransfQS vrfinal = ci.vrtransf;
    vrfinal.Append(ci.vroffset);
    C34Matrix view(vrfinal);
    C3Vector xaxis = view.Row0();
    C3Vector yaxis = view.Row1();
    C3Vector unitx = C3Vector::unitx;
    C3Vector unity = C3Vector::unity;
    C3Vector unitz = C3Vector::unitz;
    xaxis = (C3Vector::Dot(xaxis, unitx) * unitx + C3Vector::Dot(xaxis, unitz) * unitz).Normalized();
    yaxis = unity;
    view.Row0() = xaxis;
    view.Row1() = yaxis;
    view.Row2() = C3Vector::Cross(xaxis, yaxis).Normalized();

    C34Matrix combinedtransf = view * (ci.DebugCamOn() ? C34Matrix(ci.debugtransform.R()) : C34Matrix(ci.transform.R()));
    xaxis = combinedtransf.Row0().Normalized();
    yaxis = combinedtransf.Row1().Normalized();

    CQuaternion qh;
    CQuaternion qv;
    if (ci.SmoothRotation() || gSmoothRotationNoAccel)
        ci.timetillrotate = 0.0f;
    if (ci.timetillrotate <= 0.0f)
    {
        float amt = RotateInput(ci, controltype);
        if (!kComplexRotateEnabled)
            amt = amt > 0.0f ? 1.0f : (amt < 0.0f ? -1.0f : 0.0f);
        amt *= controltype == eRotCamYaw ? -1.0f : 1.0f;

        float accel = controltype == eRotCamYaw ? kYawAccel : kPitchAccel;
        float deaccel = controltype == eRotCamYaw ? kYawDeAccel : kPitchDeAccel;
        accel *= dt * kDegToRad;
        deaccel *= dt * kDegToRad;
        float maxspeed = kComplexRotateEnabled ? CMath::Abs(amt) * kComplexRotateMaxSpeed
                                               : (controltype == eRotCamYaw ? kDiscreteRotateYawAmt * kDegToRad : kDiscreteRotatePitchAmt * kDegToRad);
        float smoothamount = controltype == eRotCamYaw ? gSmoothRotationAccelMod : gSmoothRotationAccelMod * 2.0f;
        C3Vector axis(0.0f);
        if (controltype == eRotCamYaw)
            axis = yaxis;
        else
            axis = -xaxis;
        float* rotspeedptr = controltype == eRotCamYaw ? &ci.rotspeedyaw : &ci.rotspeedpitch;

        if (amt != 0.0f)
        {
            *rotspeedptr += amt * accel;
            float dir = CMath::Sign(*rotspeedptr);
            *rotspeedptr = gSmoothRotationNoAccel ? maxspeed * dir * smoothamount : CMath::Min(CMath::Abs(*rotspeedptr), maxspeed) * dir;
        }
        else if (*rotspeedptr != 0.0f)
        {
            float dir = CMath::Sign(*rotspeedptr);
            *rotspeedptr -= dir * deaccel;
            if (gSmoothRotationNoAccel)
                *rotspeedptr = 0.0f;
            if (dir < 0.0f && *rotspeedptr >= 0.0f)
                *rotspeedptr = 0.0f;
            if (dir > 0.0f && *rotspeedptr <= 0.0f)
                *rotspeedptr = 0.0f;
        }

        if (*rotspeedptr != 0.0f)
        {
            if (!ci.SmoothRotation() && !gSmoothRotationNoAccel)
                *rotspeedptr = (maxspeed / dt) * CMath::Sign(amt);
            qh.FromAngleAxis(*rotspeedptr * dt, axis);
            RotatePlayer(hpool, qh, !ci.SmoothRotation());
            ci.timetillrotate = kDiscreteRotateTime;
            if (kEnableRotationBlink && *rotspeedptr != 0.0f)
                ci.blinktimer = 0.0f;
        }
    }
}
}}

namespace NRadEngine {
extern const unsigned __int64 kDrawTouchHandPos;
extern const float kComplexRotateTapTime;
void NRadGame::CR14PlayerNavCS::HandleShooterRotation(SR14PlayerNavCI &ci, float dt, ERotateDir controltype) {
    SCompactPoolHandle hpool = ci.hself.Component();
    if (ci.timetillrotate <= 1.1920929e-07f) {
        float angsize = (controltype == eRotCamYaw ? kDiscreteRotateYawAmt : kDiscreteRotatePitchAmt) * 0.0174532924f;
        float amt = RotateInput(ci, controltype);
        if (CMath::Abs(amt) >= 0.6f) {
            amt = amt > 0.6f ? 1.0f : amt < -0.6f ? -1.0f : 0.0f;
            amt *= controltype == eRotCamYaw ? -1.0f : 1.0f;
            float maxspeed = CMath::Sign(amt) * angsize;
            if (controltype == eRotCamYaw) {
                C3Vector rotaxis = C3Vector::unity;
                CQuaternion rotateYaw;
                rotateYaw.FromAngleAxis(maxspeed, rotaxis);
                RotatePlayer(hpool, rotateYaw, 0);
                ci.shooterpitchaxis = ci.shooterpitchaxis * rotateYaw;
                ci.timetillrotate = kDiscreteRotateTime;
            } else if (controltype == eRotCamPitch) {
                CQuaternion currlookrot = ci.DebugCamOn() ? FinalDebugTransform(hpool).R() : FinalTransform(hpool).R();
                C3Vector rotaxis = currlookrot.LeftMultUnitX();
                rotaxis = rotaxis - rotaxis.Dot(C3Vector::unity) * C3Vector::unity;
                if (rotaxis.SquaredMag() < 9.53674316e-07f) return;
                rotaxis.Normalize();
                C3Vector pitchnormal = ci.DebugCamOn() ? ci.debugtransform.R().LeftMultUnitY() : ci.transform.R().LeftMultUnitY();
                C3Vector lookdir = currlookrot.LeftMultUnitZ();
                C3Vector lookdironpitchplane = lookdir - lookdir.Dot(pitchnormal) * pitchnormal;
                C3Vector lookdirflat = lookdir - lookdir.Dot(C3Vector::unity) * C3Vector::unity;
                if (lookdironpitchplane.SquaredMag() < 9.53674316e-07f || lookdirflat.SquaredMag() < 9.53674316e-07f) return;
                lookdirflat.Normalize();
                lookdironpitchplane.Normalize();
                float currlookpitch = C3Vector::AngleBetween(lookdirflat, lookdironpitchplane);
                if (lookdirflat.Cross(lookdironpitchplane).Dot(rotaxis) < 0.0f) currlookpitch *= -1.0f;
                maxspeed = -maxspeed;
                const float kPitchMaxAng = angsize * 4.0f;
                const float kPitchMinDelta = angsize * 0.05f;
                if (CMath::Abs(currlookpitch) > kPitchMaxAng - kPitchMinDelta && CMath::Sign(currlookpitch) == CMath::Sign(maxspeed)) return;
                CQuaternion undoPitch;
                undoPitch.FromAngleAxis(-ci.shooterpitchang, ci.shooterpitchaxis);
                RotatePlayer(hpool, undoPitch, 0);
                float prevpitch = ci.shooterpitchang;
                ci.shooterpitchang = currlookpitch;
                unsigned int atzero = ci.shooterpitchang < 4.76837158e-07f && ci.shooterpitchang > -4.76837158e-07f;
                if (CMath::Sign(ci.shooterpitchang) != CMath::Sign(maxspeed) && !atzero)
                    ci.shooterpitchang += maxspeed - maxspeed * 0.1f;
                else
                    ci.shooterpitchang += maxspeed + maxspeed * 0.1f;
                ci.shooterpitchang -= CMath::Mod(ci.shooterpitchang + 4.76837158e-07f, angsize);
                if (CMath::Abs(ci.shooterpitchang) >= kPitchMaxAng + 0.01f) ci.shooterpitchang = CMath::Sign(ci.shooterpitchang) * kPitchMaxAng;
                if (CMath::Abs(prevpitch) > 9.53674316e-07f && CMath::Abs(ci.shooterpitchang) > 9.53674316e-07f && CMath::Abs(currlookpitch) < angsize + 9.53674316e-07f &&
                    CMath::Sign(prevpitch) != CMath::Sign(ci.shooterpitchang))
                    ci.shooterpitchang = 0.0f;
                CQuaternion doPitch;
                doPitch.FromAngleAxis(ci.shooterpitchang, rotaxis);
                RotatePlayer(hpool, doPitch, 0);
                if (CMath::Abs(ci.shooterpitchang) < 0.001f) {
                    ci.shooterpitchang = 0.0f;
                    ci.transform.R().x = 0.0f;
                    ci.transform.R().z = 0.0f;
                    ci.transform.R().Normalize();
                }
                ci.shooterpitchaxis = rotaxis;
                ci.timetillrotate = kDiscreteRotateTime;
            }
        }
    }
}
void NRadGame::CR14PlayerNavCS::HandleComplexRotation(SR14PlayerNavCI &ci, float dt) {
    if (Released(ci, ci.inputs.complexrotatecam)) {
        if (!ci.ComplexRotateActive()) {
            CTransfQS desttransf = FinalLeftHandTransform(ci.hself.Component(), 1);
            ci.transform.SetQ(desttransf.Q());
        }
        ci.SetComplexRotateActive(0);
        ci.complexrotatetimer = 0.0f;
    } else {
        if (Digital(ci, ci.inputs.complexrotatecam) > 0.5f) ci.complexrotatetimer += dt;
        if (kComplexRotateTapTime < ci.complexrotatetimer) ci.SetComplexRotateActive(1);
    }
}
}

namespace NRadEngine {
extern const unsigned __int64 kDisableRollInput;
extern const unsigned __int64 kComplexRotateEnabled;
extern const float kComplexRotateMaxSpeed;
extern const float kRollAccel;
extern const float kRollDeAccel;
namespace NRadGame {

void CR14PlayerNavCS::HandlePlayerRoll(SR14PlayerNavCI& ci, float dt)
{
    const float kDegToRad = 0.0174532924f;

    SCompactPoolHandle hpool = ci.hself.Component();
    if (!FeatureEnabled(hpool, eR14PCFBumpers) && !FeatureEnabled(hpool, eR14PCFAnalogLeft))
        return;
    if (kDisableRollInput && (ci.SmoothRotation() || gSmoothRotationNoAccel))
        return;

    float amt = RotateInput(ci, eRotCamRoll);
    float maxspeed = kComplexRotateEnabled ? CMath::Abs(amt) * kComplexRotateMaxSpeed : kRollSpeed * kDegToRad;
    unsigned int smooth = ci.SmoothRotation() || ci.SmoothRoll() || gSmoothRotationNoAccel;
    CTransfQS combinedtransf = ci.DebugCamOn() ? FinalDebugTransform(hpool) : FinalTransform(hpool);
    C34Matrix view(combinedtransf);
    C3Vector axis = view.Row2();
    float rotationamt = 0.0f;
    if (amt != 0.0f)
    {
        float accel = kRollAccel * dt * kDegToRad;
        ci.rotspeedroll += accel * CMath::Sign(amt);
        float dir = CMath::Sign(ci.rotspeedroll);
        if (dir == 0.0f)
            dir = CMath::Sign(amt);
        ci.rotspeedroll = CMath::Min(CMath::Abs(ci.rotspeedroll), maxspeed) * dir;
        if (gSmoothRotationNoAccel)
            ci.rotspeedroll = maxspeed * dir * gSmoothRotationAccelMod;
        else if (kRollAccel == 0.0f)
            ci.rotspeedroll = maxspeed * dir;
        rotationamt = ci.rotspeedroll * dt;
        if (!smooth)
        {
            ci.rotspeedroll = 0.0f;
            rotationamt = 0.0f;
            if (ci.timetillrotate < 0.0f)
            {
                rotationamt = maxspeed * CMath::Sign(amt);
                ci.timetillrotate = kRollWaitTime;
            }
            else
                return;
        }
    }
    else
    {
        if (gSmoothRotationNoAccel)
            ci.rotspeedroll = 0.0f;
        if (ci.rotspeedroll == 0.0f || !smooth)
            return;
        float dir = CMath::Sign(ci.rotspeedroll);
        float deaccel = 0.0f;
        if (kRollDeAccel == 0.0f)
        {
            ci.rotspeedroll = 0.0f;
            return;
        }
        deaccel = kRollDeAccel * dt * kDegToRad;
        ci.rotspeedroll -= deaccel * dir;
        if (dir < 0.0f && ci.rotspeedroll >= 0.0f)
            ci.rotspeedroll = 0.0f;
        if (dir > 0.0f && ci.rotspeedroll <= 0.0f)
            ci.rotspeedroll = 0.0f;
        rotationamt = ci.rotspeedroll * dt;
    }
    CQuaternion q;
    q.FromAngleAxis(rotationamt, axis);
    RotatePlayer(hpool, q, !smooth);
}
}}

namespace NRadEngine {
extern const float kArmLength;
void NRadGame::CR14PlayerNavCS::BeginWallLunge(SR14PlayerNavCI &ci, EArm arm, const C3Vector &aimdir, const C3Vector &, const C3Vector &bodypos)
{
    SHoldingState &holding = ci.holdingstate[arm];
    C3Vector handpos = ci.handcontroller->AttachedPosition(arm);
    C3Vector otherhandpos = ci.handcontroller->AttachedPosition(OtherHand(arm));
    C3Vector dir = handpos - bodypos;
    float walldist = dir.Dot(holding.trinormal) * -1.0f;
    dir -= dir.Dot(holding.trinormal) * holding.trinormal;
    float dist = dir.Mag();
    dir.Normalize();
    if (dir.Dot(handpos - otherhandpos) < 0.0f) {
        dir = handpos - otherhandpos;
        if (dir.Dot(aimdir) < 0.0f)
            dir *= -1.0f;
        dir -= dir.Dot(holding.trinormal) * holding.trinormal;
        dir.Normalize();
        ci.lungedir = dir;
    } else {
        ci.lungedir = C3Vector::zero;
    }
    const float kMinWallDist = 0.33f;
    const float kPushOutScale = 1.0f;
    const float kTargetWallDist = 0.33f;
    float maxwalldist = kArmLength - kLungeGrabDistOffset;
    if ((walldist < kMinWallDist || walldist > maxwalldist) && dist > 1.1920929e-07f) {
        float target = CMath::Min(kTargetWallDist, maxwalldist);
        float delta = target - walldist;
        float scale = delta / dist;
        scale *= kPushOutScale;
        dir += holding.trinormal * scale;
        dir.Normalize();
    }
    SetNewPushDir(ci, dir);
    ci.pushforce.maxvel = kLungeVelocity;
    ci.pushforce.accel = kLungeAccel;
    ci.pushforce.state = SPlayerForce::eStart;
    ci.holdingstate[eLeftArm].hasstopped = 0;
    ci.holdingstate[eRightArm].hasstopped = 0;
}
}

namespace NRadEngine {
extern const float kArmLength;

void NRadGame::CR14PlayerNavCS::ControllerArmDistanceConstraints(SR14PlayerNavCI& ci, float dt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    C3Vector camerapos = FinalTransform(hpool).T();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();

    for (unsigned __int64 j = 0; j < eArmCount; ++j)
    {
        EArm arm = static_cast<EArm>(j);
        C3Vector velocity = ci.velocity;
        C3Vector newcamerapos = camerapos + velocity * dt;
        C3Vector pushdir = ci.handcontroller->AttachedPosition(arm) - newcamerapos;
        EArm newattchedhand = ci.handcontroller->NewestAttachedHand();
        if (ci.handcontroller->IsHoldingStaticObject(arm) && arm == newattchedhand && pushdir.Mag() > kArmLength && !usetouchcontrols)
        {
            C3Vector clampedpos = ci.handcontroller->AttachedPosition(arm) - pushdir.Normalized() * kArmLength;
            SetVelocity(hpool, (clampedpos - camerapos) / dt);
            C3Vector newpushdir = ci.velocity.Normalized();
            SetNewPushDir(ci, newpushdir);
        }
    }
}
}

namespace NRadEngine {
extern const float kGlobalVelClamp;
extern const unsigned __int64 kEnableRightStickRotation;
extern const unsigned __int64 kComplexRotateEnabled;
extern const unsigned __int64 kEnableIronManHands;
extern const unsigned __int64 kEnableAnalogStickSwim;
namespace NRadGame {
void CR14PlayerNavCS::UpdatePlayerMovementBeforeRaycasts(SR14PlayerNavCI& ci, float dt)
{
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    unsigned int novr = CGlobal<CR14Game>(nullptr)->NoVR();
    SCompactPoolHandle hpool = ci.hself.Component();
    if (ci.blinktimer < 3.402823466e+38f && kEnableRotationBlink)
    {
        ci.blinktimer += dt;
        float pct = ci.blinktimer / kBlinkTime;
        pct = CMath::Clamp(pct, 0.0f, 1.0f);
        CGlobal<CGFullScreenEffectSettings> settings(nullptr);
        if (pct < 0.999999523f)
        {
            if (settings.Valid())
                settings->exposure.exposure = CMath::Lerp(pct, -1.0f, 0.0f);
        }
        else
        {
            if (settings.Valid())
                settings->exposure.exposure = 0.0f;
            ci.blinktimer = 3.402823466e+38f;
        }
    }

    unsigned int enablestickrotation = (!ci.DisableInputRotation() && kEnableRightStickRotation) || !CVR::Initialized() || ci.DebugCamOn();
    if (kComplexRotateEnabled)
        HandleComplexRotation(ci, dt);
    if (enablestickrotation)
    {
        if (kEnableYawControls)
            HandleRotation(ci, dt, eRotCamYaw);
        if (kEnablePitchControls || novr || !usetouchcontrols || ci.DebugCamOn())
            HandleRotation(ci, dt, eRotCamPitch);
    }
    if (kEnableRollControls || ci.DebugCamOn())
        HandlePlayerRoll(ci, dt);

    ci.timetillrotate -= dt;
    float totalrotinput = CMath::Abs(RotateInput(ci, eRotCamYaw)) + CMath::Abs(RotateInput(ci, eRotCamPitch)) + CMath::Abs(RotateInput(ci, eRotCamRoll));
    if (totalrotinput < 9.53674316e-07f)
        ci.timetillrotate = -1.0f;

    for (unsigned __int64 j = 0; j < eArmCount; ++j)
    {
        EArm arm = static_cast<EArm>(j);
        if (ArmGrabInput(ci, arm) > 0.0f)
            ci.holdingstate[j].holdtriggertime += dt;
        else
            ci.holdingstate[j].holdtriggertime = 0.0f;
        if (AttachedToCollision(ci, arm))
            ci.holdingstate[j].holdwalltime += dt;
        else
            ci.holdingstate[j].holdwalltime = 0.0f;
    }

    ControllerArmDistanceConstraints(ci, dt);
    UpdatePlayerState(ci, ci.playerstate, dt);
    ApplyBrake(ci, dt);
    float speed = ci.velocity.Mag();
    if (speed != 0.0f && speed > ci.clampmaxspeed)
        SetVelocity(hpool, ci.velocity.Normalized() * ci.clampmaxspeed);
    if (!ci.BrakeActive())
    {
        if (kEnableIronManHands && usetouchcontrols)
            ApplyIronManThrusterForce(ci, dt);
        if (kEnableAnalogStickSwim || !usetouchcontrols)
            ApplyThrusterForce(ci, dt);
    }
    ApplyBoostForce(ci, dt);
    SetVelocity(hpool, ci.pushforce.Integrate(1.0f, ci.velocity, dt));
    const __int64 numforces = ci.externalforces.Used();
    for (__int64 forcei = numforces - 1; forcei >= 0; --forcei)
    {
        SPlayerForce& force = ci.externalforces[forcei].second;
        SetVelocity(hpool, force.Integrate(1.0f, ci.velocity, dt));
        if (force.state != SPlayerForce::eStart)
        {
            ci.externalforces.SwapEntries(forcei, ci.externalforces.Last());
            ci.externalforces.RemoveLast();
        }
    }
    if (ci.velocity.Mag() > 2.38418579e-07f)
    {
        float vmag = ci.velocity.Mag();
        if (vmag > kGlobalVelClamp)
        {
            float maxvel = kGlobalVelClamp;
            SetVelocity(hpool, ci.velocity.Normalized() * maxvel);
        }
    }

    if (AttachedToCollision(ci) && !usetouchcontrols)
    {
        EArm newesthold = NewestAttachedHand(ci);
        if (kDecellThreshold < ci.holdingstate[newesthold].holdtriggertime && !ci.ThrusterActive())
        {
            SHoldingState& holdstate = ci.holdingstate[newesthold];
            C3Vector newvel = holdstate.UpdateState(dt, FinalTransform(hpool).T(), ci.velocity, kZDeAccel, kZDeAccelStopped);
            SetVelocity(hpool, newvel);
        }
    }
    ApplyBigChin(ci);
    if (kDebugGlobalDecel && !AttachedToCollision(ci))
    {
        float deaccel = kHorizAccel * 0.5f * dt;
        float vmag = ci.velocity.Mag();
        if (vmag > 4.76837158e-07f)
        {
            vmag = CMath::Max(vmag - deaccel, 0.0f);
            SetVelocity(hpool, ci.velocity.Normalized() * vmag);
        }
    }

    {
        CTransfQS combinedtransf = FinalTransform(hpool);
        C34Matrix view = combinedtransf;
        C3Vector left = view.Row0();
        C3Vector forward = view.Row2();
        CR14BodyCS::MT* bodycs = ci.hbody.ComponentSystem<CR14BodyCS>();
        SCompactPoolHandle bodycomp = ci.hbody.Component();
        SPlayerState playerstate = { combinedtransf.T(), left, forward,
            { FinalHandTransform(hpool, eLeftArm, 1), FinalHandTransform(hpool, eRightArm, 1) },
            { ArmGrabInput(ci, eLeftArm), ArmGrabInput(ci, eRightArm) },
            bodycs->ToLocal(bodycomp).R() };
        ci.handcontroller->UpdateBeforePhysicsBeforeRaycasts(playerstate, dt, GetUpdateGroup());
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::UpdatePlayerMovementAfterRaycasts(SR14PlayerNavCI& ci, float dt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    CTransfQS combinedtransf = FinalTransform(hpool);
    C34Matrix view(combinedtransf);
    C3Vector left = view.Row0();
    C3Vector forward = view.Row2();
    CR14BodyCS* bodycs = ci.hbody.compsys;
    SCompactPoolHandle bodycomp = ci.hbody.Component();

    SPlayerState playerstate = {
        combinedtransf.T(),
        left,
        forward,
        { FinalHandTransform(hpool, eLeftArm, 1), FinalHandTransform(hpool, eRightArm, 1) },
        { ArmGrabInput(ci, eLeftArm), ArmGrabInput(ci, eRightArm) },
        bodycs->ToLocal(bodycomp).R(),
        SPad<4>(0),
    };
    ci.handcontroller->UpdateBeforePhysicsAfterRaycasts(playerstate, dt);

    const SR14PlayerNavCD::SProperties& cd = (*datatable)[ci.dataidx];
    ci.soundplayer->SetParameter(cd.soundnames.playerspeed, ci.velocity.Mag(), 0.0f);

    if (!FeatureEnabled(hpool, eR14PCFMovement) && !IsDying(hpool))
        SetVelocity(hpool, C3Vector::zero);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::UpdatePlayerListeners(SR14PlayerNavCI& ci)
{
    CncaGameSpace::MT* gs = static_cast<CR14Game*>(static_cast<CncaGame*>(GameSpaceMT()->GameMT()))->GlobalGameSpaceMT();
    if (gs)
    {
        CTransfQS finaltransform(FinalTransformLevelSpace(ci.hself.Component(), gs));
        if (ci.listenerhandle && ci.listenerhandle->Valid())
        {
            CSoundListener* plrlistener = ci.listenerhandle->listener;
            plrlistener->SetT(finaltransform.T());
            plrlistener->SetQ(finaltransform.R());
        }
        if (ci.listenerlocatorhandle && ci.listenerlocatorhandle->Valid())
        {
            CSoundListenerLocator* plrlocator = ci.listenerlocatorhandle->listenerlocator;
            plrlocator->SetT(finaltransform.T());
            plrlocator->SetQ(finaltransform.R());
        }
    }
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableKillVelocityButton;
extern const float kMomentumDecayRate;
extern const float kArmLength;
namespace NRadGame {

void CR14PlayerNavCS::UpdatePlayerState(SR14PlayerNavCI& ci, SR14PlayerNavCI::EPlayerState newstate, float dt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    CTransfQS finalxf = FinalTransform(hpool);
    C34Matrix view(finalxf);
    C3Vector xaxis = view.Row0();
    C3Vector yaxis = view.Row1();
    C3Vector zaxis = view.Row2();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    unsigned int allowkillvelocity = kEnableKillVelocityButton || !usetouchcontrols;
    if (allowkillvelocity && ReleaseWallButtonHeld(ci) && ci.velocity != C3Vector::zero)
    {
        SetVelocity(hpool, C3Vector::zero);
        UpdatePlayerState(ci, SR14PlayerNavCI::eFreeFloat, dt);
    }

    switch (newstate)
    {
    case SR14PlayerNavCI::ePushedOffWall:
        ci.extramomentum = ci.velocity;
        if (AttachedToCollision(ci))
        {
            ci.playerstate = SR14PlayerNavCI::eHoldingWall;
            UpdatePlayerState(ci, SR14PlayerNavCI::eHoldingWall, dt);
        }
        else if (ci.velocity.SquaredMag() < kPushedModeMinVelocity * kPushedModeMinVelocity && ci.pushforce.state != SPlayerForce::eStart && ci.boostforce.state != SPlayerForce::eStart)
        {
            ci.playerstate = SR14PlayerNavCI::eFreeFloat;
            UpdatePlayerState(ci, SR14PlayerNavCI::eFreeFloat, dt);
        }
        break;

    case SR14PlayerNavCI::eFreeFloat:
        ci.extramomentum = ci.velocity;
        if (AttachedToCollision(ci))
        {
            ci.playerstate = SR14PlayerNavCI::eHoldingWall;
            UpdatePlayerState(ci, SR14PlayerNavCI::eHoldingWall, dt);
        }
        else if (ci.pushforce.state == SPlayerForce::eStart || ci.boostforce.state == SPlayerForce::eStart)
        {
            ci.playerstate = SR14PlayerNavCI::ePushedOffWall;
            UpdatePlayerState(ci, SR14PlayerNavCI::ePushedOffWall, dt);
        }
        break;

    case SR14PlayerNavCI::eHoldingWall:
    case SR14PlayerNavCI::eHoldingWallLunging:
        if (ci.velocity.SquaredMag() > 9.53674316e-07f && ci.extramomentum.SquaredMag() > 9.53674316e-07f)
        {
            float speed = ci.velocity.Dot(ci.extramomentum.Normalized());
            float momentum = ci.extramomentum.Mag();
            if (speed < momentum)
                momentum = CMath::Max(speed, momentum - kMomentumDecayRate * dt);
            ci.extramomentum = momentum * ci.extramomentum.Normalized();
        }
        else
        {
            ci.extramomentum = C3Vector::zero;
        }

        if (ReleaseWallButtonHeld(ci))
        {
            for (unsigned __int64 armidx = 0; armidx < eArmCount; ++armidx)
            {
                EArm arm = static_cast<EArm>(armidx);
                if (ci.handcontroller->IsHoldingStaticObject(arm))
                {
                    ci.handcontroller->ForceReleaseHeldObject(arm, 0, 0);
                    ci.playerstate = SR14PlayerNavCI::ePushedOffWall;
                    UpdatePlayerState(ci, SR14PlayerNavCI::ePushedOffWall, dt);
                    return;
                }
            }
        }

        for (unsigned __int64 armidx = 0; armidx < eArmCount; ++armidx)
        {
            EArm arm = static_cast<EArm>(armidx);
            unsigned int released = ArmGrabInputReleased(ci, arm);
            if (released)
            {
                unsigned int pushoff = !BothHandsAttachedToStatic(ci) && ci.handcontroller->IsHoldingStaticObject(arm);
                if (!pushoff && BothHandsAttachedToStatic(ci) && ArmGrabInputReleased(ci, OtherHand(arm)) && NewestAttachedHand(ci) == arm)
                {
                    pushoff = 1;
                    ci.handcontroller->ForceReleaseHeldObject(OtherHand(arm), 0, 1);
                }
                if (pushoff)
                {
                    BeginWallPushOff(ci, zaxis, -xaxis, yaxis, finalxf.T());
                    if (armidx == eLeftArm)
                        gamespace->SendComponentEvent(RAD_SYM("event_sound_hand_push_left"), SActor(), kEmptySymbol);
                    else if (armidx == eRightArm)
                        gamespace->SendComponentEvent(RAD_SYM("event_sound_hand_push_right"), SActor(), kEmptySymbol);
                    ci.handcontroller->ForceReleaseHeldObject(arm, 0, 1);
                    ci.playerstate = SR14PlayerNavCI::ePushedOffWall;
                    UpdatePlayerState(ci, SR14PlayerNavCI::ePushedOffWall, dt);
                    return;
                }
            }
        }

        if (ci.playerstate == SR14PlayerNavCI::eHoldingWallLunging)
        {
            ci.holdingstate[eLeftArm].hasstopped = 0;
            ci.holdingstate[eRightArm].hasstopped = 0;
            ci.pushforce.state = SPlayerForce::eStart;
            EArm newestarm = ci.handcontroller->NewestAttachedHand();
            C3Vector camerapos = finalxf.T();
            C3Vector grabdir = ci.handcontroller->AttachedPosition(newestarm) - camerapos;
            float grabdist = grabdir.Mag();
            grabdir.Normalize();
            if (grabdist <= kArmLength - kLungeGrabDistOffset || ci.pushforce.dir.Dot(grabdir) <= 1.1920929e-07f)
            {
                if (ci.lungedir.SquaredMag() > 1.1920929e-07f)
                {
                    C3Vector deltapos = ci.handcontroller->AttachedPosition(newestarm) - finalxf.T();
                    float lungedist = deltapos.Dot(ci.lungedir);
                    C3Vector startpos = -ci.holdingstate[newestarm].deltacampos;
                    float startdist = startpos.Dot(ci.lungedir);
                    if (CMath::Abs(lungedist - startdist) > CMath::Abs(startdist * kLungeStopDist))
                    {
                        ci.pushforce.state = SPlayerForce::eNone;
                        ci.playerstate = SR14PlayerNavCI::eHoldingWall;
                    }
                }
                else
                {
                    C3Vector deltapos = ci.handcontroller->AttachedPosition(newestarm) - finalxf.T();
                    float normaldist = deltapos.Dot(ci.holdingstate[newestarm].trinormal);
                    deltapos -= normaldist * ci.holdingstate[newestarm].trinormal;
                    float planedist = deltapos.Mag();
                    C3Vector startpos = -ci.holdingstate[newestarm].deltacampos;
                    float startnormaldist = startpos.Dot(ci.holdingstate[newestarm].trinormal);
                    startpos -= startnormaldist * ci.holdingstate[newestarm].trinormal;
                    float startplanedist = startpos.Mag();
                    if (planedist < startplanedist * kLungeStopDist)
                    {
                        ci.pushforce.state = SPlayerForce::eNone;
                        ci.playerstate = SR14PlayerNavCI::eHoldingWall;
                    }
                }
            }
        }
        break;

    default:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Bad player state '%u'", ci.playerstate); } while (0);
        break;
    }
}
}}

namespace NRadEngine {
extern const float kSwimPowerCostPerSecond;
extern const unsigned __int64 kCancelSwimUpAlongPush;

void NRadGame::CR14PlayerNavCS::ApplyThrusterForce(SR14PlayerNavCI& ci, float dt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    float requiredpower = kSwimPowerCostPerSecond * dt;
    unsigned int haspower = 0;
    CR14BatteryPackCS::MT* batterycs = ci.hbattery.ComponentSystem<CR14BatteryPackCS>();
    if (!ci.hbattery.Valid() || kSwimPowerCostPerSecond < 4.76837158e-07f || batterycs->TotalPower(ci.hbattery.Component()) > requiredpower)
        haspower = 1;

    SPlayerForce thrustforwardforce;
    const float maxvel = kXYMaxFreeCamVelocity;
    const float accel = kHorizAccel;
    ci.thrustupforce.maxvel = maxvel;
    ci.thrustupforce.accel = accel;
    ci.thrustleftforce.maxvel = maxvel;
    ci.thrustleftforce.accel = accel;
    thrustforwardforce.maxvel = maxvel;
    thrustforwardforce.accel = accel;

    CTransfQS combinedtransf = FinalTransform(hpool);
    C34Matrix view(combinedtransf);
    C3Vector left = view.Row0();
    C3Vector up = view.Row1();
    C3Vector forward = view.Row2();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();

    float inputup = 0.0f;
    if (usetouchcontrols)
    {
        inputup = ThrusterInput(ci, eThrusterVert);
    }
    else
    {
        float downamt = ThrusterInput(ci, eThrusterGamepadDown);
        float upamt = ThrusterInput(ci, eThrusterGamepadUp);
        if (upamt > 0.1f)
            inputup = upamt;
        if (downamt > 0.1f)
            inputup = -downamt;
    }
    float inputhoriz = ThrusterInput(ci, eThrusterHoriz);
    float inputforward = ThrusterInput(ci, eThrusterForward);
    if (!haspower)
    {
        inputup = 0.0f;
        inputhoriz = 0.0f;
        inputforward = 0.0f;
    }

    const float threshold = kThrusterActiveThreshold;
    if (CMath::Abs(inputup) > threshold)
        ci.thrustupforce.state = SPlayerForce::eStart;
    else
        ci.thrustupforce.state = SPlayerForce::eNone;
    if (CMath::Abs(inputhoriz) > threshold)
        ci.thrustleftforce.state = SPlayerForce::eStart;
    else
        ci.thrustleftforce.state = SPlayerForce::eNone;
    if (!usetouchcontrols)
    {
        if (CMath::Abs(inputforward) > threshold)
            thrustforwardforce.state = SPlayerForce::eStart;
        else
            thrustforwardforce.state = SPlayerForce::eNone;
    }

    if (ci.thrustupforce.state == SPlayerForce::eStart || ci.thrustleftforce.state == SPlayerForce::eStart ||
        thrustforwardforce.state == SPlayerForce::eStart)
    {
        float thrustamt = CMath::Abs(inputup) + CMath::Abs(inputhoriz) + CMath::Abs(inputforward);
        thrustamt = CMath::Clamp(thrustamt, 0.0f, 1.0f);
        if (kSwimPowerCostPerSecond > 4.76837158e-07f)
            DrainBattery(ci, requiredpower * thrustamt, 0);
        ci.SetThrusterActive(1);
    }
    else
    {
        ci.SetThrusterActive(0);
    }

    ci.thrustupforce.dir = up;
    if (ci.playerstate == SR14PlayerNavCI::ePushedOffWall && kCancelSwimUpAlongPush)
        ci.thrustupforce.perpaxis = ci.pushforce.dir;
    else
        ci.thrustupforce.perpaxis = C3Vector::zero;
    ci.thrustleftforce.dir = -left;
    ci.thrustleftforce.perpaxis = C3Vector::zero;
    thrustforwardforce.dir = forward;

    SetVelocity(hpool, ci.thrustupforce.Integrate(inputup, ci.velocity, dt));
    SetVelocity(hpool, ci.thrustleftforce.Integrate(inputhoriz, ci.velocity, dt));
    if (!usetouchcontrols)
        SetVelocity(hpool, thrustforwardforce.Integrate(inputforward, ci.velocity, dt));
}
}

namespace NRadEngine {
extern const float kIronManHandsDirX;
extern const float kIronManHandsDirY;
extern const float kIronManHandsDirZ;
extern const float kIronManBoostDuration;
extern const float kIronManRechargeDuration;
extern const float kIronManNoPowerMultiplier;
extern const float kIronManParachuteMaxStopTime;
extern const float kIronManParachuteExtraDecel;
extern const float kIronManTwoHandsCostScale;
extern const unsigned __int64 kEnableIronManBoostCancel;
extern const unsigned __int64 kEnableIronManParachute;
extern const unsigned __int64 kEnableIronManQuickTurns;
namespace NRadGame {

void CR14PlayerNavCS::ApplyIronManThrusterForce(SR14PlayerNavCI& ci, float dt)
{
    float requiredpower = kIronManPowerCostPerSecond * dt;
    SCompactPoolHandle hpool = ci.hself.Component();
    const unsigned short entryidx = components.GetEntryIndex(hpool);
    SComponentID compid = components.owners[entryidx];
    CR14BatteryPackCS::MT* batterycs = ci.hbattery.ComponentSystem<CR14BatteryPackCS>();
    unsigned int haspower = !ci.hbattery.Valid() || kIronManPowerCostPerSecond < 4.76837158e-07f || batterycs->TotalPower(ci.hbattery.Component()) > requiredpower;
    C3Vector basedir(kIronManHandsDirX, kIronManHandsDirY, kIronManHandsDirZ);

    __int64 ironmanleftinput = ci.ironmantimer[eLeftArm] < kIronManBoostDuration && (!kEnableIronManBoostCancel || Digital(ci, ci.inputs.thrusterironmanleft)) && FeatureEnabled(hpool, eR14PCFIronManLeft);
    __int64 ironmanrightinput = ci.ironmantimer[eRightArm] < kIronManBoostDuration && (!kEnableIronManBoostCancel || Digital(ci, ci.inputs.thrusterironmanright)) && FeatureEnabled(hpool, eR14PCFIronManRight);
    C3Vector ironmanleftmaxvel = C3Vector::zero;
    C3Vector ironmanrightmaxvel = C3Vector::zero;

    if (Pressed(ci, ci.inputs.thrusterironmanleft) && ci.ironmanrechargetimer[eLeftArm] > kIronManRechargeDuration)
        ci.ironmantimer[eLeftArm] = 0.0f;
    if (!FeatureEnabled(hpool, eR14PCFIronManLeft))
        ci.ironmantimer[eLeftArm] = kIronManBoostDuration + 4.76837158e-07f;
    if (ironmanleftinput)
    {
        if (ci.ironmantimer[eLeftArm] < 1.1920929e-07f)
            gamespace->SendComponentEvent(kIronManStartLeftEvent, ci.playeractor, compid.componentname);
        ironmanleftmaxvel = (basedir * FinalLeftHandTransform(hpool, 1).R()).Normalized();
        ironmanleftmaxvel *= ironmanrightinput ? kIronManTwoHandsMaxVel * immultipliers.doublehandmaxvel[eLeftArm] : kIronManSingleHandMaxVel * immultipliers.singlehandmaxvel[eLeftArm];
        ci.ironmantimer[eLeftArm] += dt;
        ci.ironmanrechargetimer[eLeftArm] = 0.0f;
    }
    else
    {
        if (ci.ironmanrechargetimer[eLeftArm] < 1.1920929e-07f)
            gamespace->SendComponentEvent(kIronManStopLeftEvent, ci.playeractor, compid.componentname);
        ci.ironmanrechargetimer[eLeftArm] += dt;
    }

    if (Pressed(ci, ci.inputs.thrusterironmanright) && ci.ironmanrechargetimer[eRightArm] > kIronManRechargeDuration)
        ci.ironmantimer[eRightArm] = 0.0f;
    if (!FeatureEnabled(hpool, eR14PCFIronManRight))
        ci.ironmantimer[eRightArm] = kIronManBoostDuration + 4.76837158e-07f;
    if (ironmanrightinput)
    {
        if (ci.ironmantimer[eRightArm] < 1.1920929e-07f)
            gamespace->SendComponentEvent(kIronManStartRightEvent, ci.playeractor, compid.componentname);
        C3Vector rightbase = basedir;
        rightbase.x *= -1.0f;
        ironmanrightmaxvel = (rightbase * FinalRightHandTransform(hpool, 1).R()).Normalized();
        ironmanrightmaxvel *= ironmanleftinput ? kIronManTwoHandsMaxVel * immultipliers.doublehandmaxvel[eRightArm] : kIronManSingleHandMaxVel * immultipliers.singlehandmaxvel[eRightArm];
        ci.ironmantimer[eRightArm] += dt;
        ci.ironmanrechargetimer[eRightArm] = 0.0f;
    }
    else
    {
        if (ci.ironmanrechargetimer[eRightArm] < 1.1920929e-07f)
            gamespace->SendComponentEvent(kIronManStopRightEvent, ci.playeractor, compid.componentname);
        ci.ironmanrechargetimer[eRightArm] += dt;
    }

    C3Vector ironmanmaxvel = ironmanleftmaxvel + ironmanrightmaxvel;
    if (!haspower)
        ironmanmaxvel *= kIronManNoPowerMultiplier;
    if (ironmanmaxvel.SquaredMag() > 4.76837158e-07f && (ironmanrightinput || ironmanleftinput))
    {
        C3Vector ironmandir = ironmanmaxvel.Normalized();
        if (kEnableIronManParachute)
        {
            float currveldot = ci.velocity.Dot(ironmandir);
            if (currveldot < 9.53674316e-07f)
            {
                C3Vector ironmandirvel = ci.velocity.Dot(ironmandir) * ironmandir;
                C3Vector nonironmandirvel = ci.velocity - ironmandirvel;
                float ironmandirvelmag = ironmandirvel.Mag();
                        float decel = CMath::Max(kIronManParachuteExtraDecel, ironmandirvelmag / kIronManParachuteMaxStopTime);
                float decelmag = ironmandirvelmag - decel * dt;
                if (decelmag < 1.1920929e-07f)
                    SetVelocity(hpool, nonironmandirvel);
                else
                    SetVelocity(hpool, nonironmandirvel + ironmandirvel.Normalized() * decelmag);
            }
        }

        float costscale = 1.0f;
        float baseaccel = 0.0f;
        if (ironmanleftinput)
            baseaccel += kIronManAccel * immultipliers.accel[eLeftArm];
        if (ironmanrightinput)
            baseaccel += kIronManAccel * immultipliers.accel[eRightArm];
        if (ironmanrightinput && ironmanleftinput)
        {
            float absmaxvel = kIronManTwoHandsMaxVel * (immultipliers.doublehandmaxvel[eLeftArm] + immultipliers.doublehandmaxvel[eRightArm]);
            float maxvelmag = CMath::Min(ironmanmaxvel.Mag(), absmaxvel);
            ironmanmaxvel = ironmandir * maxvelmag;
            costscale = kIronManTwoHandsCostScale;
        }
        if (kIronManPowerCostPerSecond > 4.76837158e-07f)
            DrainBattery(ci, requiredpower * costscale, 0);

        ci.ironmanforce.state = SPlayerForce::eStart;
        ci.ironmanforce.accel = baseaccel;
        ci.ironmanforce.dir = ironmandir;
        ci.ironmanforce.maxvel = ironmanmaxvel.Mag();
        ci.ironmanforce.perpaxis = C3Vector::zero;
        C3Vector newvelocity = ci.ironmanforce.Integrate(1.0f, ci.velocity, dt);
        if (newvelocity.Mag() < ci.velocity.Mag() || newvelocity.Mag() < ci.ironmanforce.maxvel)
        {
            SetVelocity(hpool, newvelocity);
        }
        else
        {
            float finalmag = ci.velocity.Mag();
            C3Vector finaldir = newvelocity.Normalized();
            PH_VALIDATE(finaldir);
            if (kEnableIronManQuickTurns && CMath::FuzzyCmpGT(finalmag, 0.0f, 4.76837158e-07f))
            {
                float dot = ci.velocity.Normalized().Dot(ironmanmaxvel.Normalized());
                if (dot < 0.0f)
                    dot = 0.0f;
                dot += 1.0f;
                ci.ironmanforce.state = SPlayerForce::eStart;
                ci.ironmanforce.accel = baseaccel * dot;
                ci.ironmanforce.maxvel = finalmag;
                C3Vector quickturnvel = ci.ironmanforce.Integrate(1.0f, ci.velocity, dt);
                PH_VALIDATE(quickturnvel);
                finaldir = quickturnvel.Normalized();
                PH_VALIDATE(finaldir);
            }
            else if (CMath::FuzzyCmpGT(finalmag, 0.0f, 4.76837158e-07f))
            {
                ci.ironmanforce.maxvel = 3.402823466e+38f;
                ci.ironmanforce.state = SPlayerForce::eStart;
                C3Vector newvel = ci.ironmanforce.Integrate(1.0f, ci.velocity, dt);
                if (newvel.SquaredMag() > 1.1920929e-07f)
                    finaldir = newvel.Normalized();
            }
            C3Vector clampedvel = finaldir * finalmag;
            SetVelocity(hpool, clampedvel);
        }
    }
    else
    {
        ci.ironmanforce.state = SPlayerForce::eNone;
    }
}
}}

namespace NRadEngine {extern const unsigned __int64 kDisableBoostInput;
extern const unsigned __int64 kEnableSpeedBoostAbility;
extern const unsigned __int64 kBoostRequiresButtonHeld;
extern const unsigned __int64 kBoostRequiresButtonPress;
extern const unsigned __int64 kEnableBoostParachute;
extern const unsigned __int64 kEnableBoostDirChange;
extern const float kSpeedBoostCostPerSecond;
extern const float kBoostParachuteMaxStopTime;
extern const float kBoostParachuteExtraDecel;
namespace NRadGame {

void CR14PlayerNavCS::ApplyBoostForce(SR14PlayerNavCI& ci, float dt)
{
    const SR14PlayerNavCD::SProperties& cd = (*datatable)[ci.dataidx];
    SCompactPoolHandle hpool = ci.hself.Component();
    if (kDisableBoostInput || !kEnableSpeedBoostAbility)
        return;

    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    const unsigned int threshold = 100000;
    unsigned int boostheld = inputcs->Held(ci.hinput.Component(), userid, ci.inputs.thrusterspeedboost, threshold, nullptr) && !ci.Recentering();
    unsigned int brakepressed = Digital(ci, ci.inputs.thrusterspeedbrake) > 0.5f;
    unsigned int tryingtoboost = boostheld && !brakepressed && !ci.Recentering();
    unsigned int boostpressed = tryingtoboost && !ci.BoostRequested();
    if (boostpressed)
        ci.SetBoostRequested(1);
    if (Released(ci, ci.inputs.thrusterspeedboost))
        ci.SetBoostRequested(0);

    if ((!kBoostRequiresButtonHeld || tryingtoboost) && kSpeedBoostTime > ci.boosttimer && !AttachedToStaticCollision(ci) && !ci.BrakeActive() &&
        FeatureEnabled(hpool, eR14PCFSpeedBoost))
    {
        CR14BatteryPackCS::MT* batterycs = ci.hbattery.ComponentSystem<CR14BatteryPackCS>();
        unsigned int hasstartenergy = !ci.hbattery.Valid() || batterycs->TotalPower(ci.hbattery.Component()) >= kSpeedBoostPowerCost;
        float maintenancecost = kSpeedBoostCostPerSecond * dt;
        unsigned int hasmaintenanceenergy =
            !ci.hbattery.Valid() || kSpeedBoostCostPerSecond < 4.76837158e-07f || batterycs->TotalPower(ci.hbattery.Component()) >= maintenancecost;
        unsigned int isboosting = ci.boosttimer > 0.0f;
        unsigned int canstartboosting = hasstartenergy && (!kBoostRequiresButtonPress || boostpressed);
        if ((isboosting || canstartboosting) && hasmaintenanceenergy)
        {
            ci.boostforce.maxvel = kSpeedBoostMaxVel;
            ci.boostforce.accel = kSpeedBoostAccel;
            ci.boostforce.state = SPlayerForce::eStart;
            CTransfQS combinedtransf = FinalTransform(hpool);
            C34Matrix view(combinedtransf);
            ci.boostforce.dir = view.Row2();

            if (kEnableBoostParachute)
            {
                float currveldot = ci.velocity.Dot(ci.boostforce.dir);
                if (currveldot < 9.53674316e-07f)
                {
                    C3Vector boostdirvel = ci.velocity.Dot(ci.boostforce.dir) * ci.boostforce.dir;
                    C3Vector nonboostdirvel = ci.velocity - boostdirvel;
                    float boostdirspeed = boostdirvel.Mag();
                    float decelmag = CMath::Max(kBoostParachuteExtraDecel, boostdirspeed / kBoostParachuteMaxStopTime);
                    float newspeed = boostdirspeed - decelmag * dt;
                    if (newspeed < 1.1920929e-07f)
                        SetVelocity(hpool, nonboostdirvel);
                    else
                        SetVelocity(hpool, nonboostdirvel + boostdirvel.Normalized() * newspeed);
                }
            }

            if (ci.boosttimer == 0.0f)
            {
                if (kSpeedBoostPowerCost > 4.76837158e-07f)
                    DrainBattery(ci, kSpeedBoostPowerCost, 0);
                gamespace->SendComponentEvent(RAD_SYM("event_sound_player_boost"), SActor(), kEmptySymbol);
                ci.hbody.compsys->DeferredPlayBoost(ci.hbody.Component());
            }
            ci.boostrechargetimer = 0.0f;
            ci.boosttimer += dt;
            if (kSpeedBoostCostPerSecond > 4.76837158e-07f)
                DrainBattery(ci, maintenancecost, 0);

            if (kEnableBoostDirChange)
            {
                C3Vector newvel = ci.boostforce.Integrate(1.0f, ci.velocity, dt);
                if (newvel.Mag() + 4.76837158e-07f < ci.boostforce.maxvel || newvel.Mag() + 4.76837158e-07f < ci.velocity.Mag() ||
                    newvel.SquaredMag() < 4.76837158e-07f)
                {
                    SetVelocity(hpool, newvel);
                }
                else
                {
                    float maxvel = ci.boostforce.maxvel;
                    ci.boostforce.maxvel = 3.402823466e+38f;
                    ci.boostforce.state = SPlayerForce::eStart;
                    newvel = ci.boostforce.Integrate(1.0f, ci.velocity, dt);
                    ci.boostforce.maxvel = maxvel;
                    float finalmag = ci.velocity.Mag();
                    C3Vector finaldir = newvel.Normalized();
                    C3Vector clampedvel = finaldir * finalmag;
                    SetVelocity(hpool, clampedvel);
                }
            }
            else
            {
                SetVelocity(hpool, ci.boostforce.Integrate(1.0f, ci.velocity, dt));
            }
            if (!ci.BoostActive())
                EmitBoostOn(hpool);
            ci.SetBoostActive(1);
        }
        else
        {
            if (boostpressed)
            {
                gamespace->SendComponentEventGlobal(cd.eventnames.cannotboost, SActor(), kEmptySymbol);
                EmitBoostFailed(hpool);
            }
            ci.SetBoostActive(0);
        }
    }
    else
    {
        if (ci.boostrechargetimer == 0.0f)
        {
            ci.boostforce.accel = 0.0f;
            ci.boostforce.state = SPlayerForce::eNone;
            EmitBoostOff(hpool);
            ci.SetBoostActive(0);
        }
        ci.boostrechargetimer += dt;
        if (ci.boostrechargetimer > kSpeedBoostRechargeTime)
            ci.boosttimer = 0.0f;
        else
            ci.boosttimer = kSpeedBoostTime + 4.76837158e-07f;
        if (!tryingtoboost)
            ci.SetBoostRequested(0);
    }
}
}}

namespace NRadEngine {extern const unsigned __int64 kSpeedBrakeMethod;
extern const float kSpeedBrakeTime;
extern const float kSpeedBrakeFixedRate;
extern const float kSpeedBrakeNoPowerMultiplier;
namespace NRadGame {

void CR14PlayerNavCS::ApplyBrake(SR14PlayerNavCI& ci, float dt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    if (!FeatureEnabled(hpool, eR14PCFBrake))
        return;

    float requiredpower = kSpeedBrakePowerDrainRate * dt;
    unsigned int wasbraking = ci.BrakeActive();
    CR14BatteryPackCS::MT* batterycs = ci.hbattery.ComponentSystem<CR14BatteryPackCS>();
    unsigned int haspower = !ci.hbattery.Valid() || batterycs->TotalPower(ci.hbattery.Component()) > requiredpower;
    float oldspeed = ci.velocity.Mag();

    if (Released(ci, ci.inputs.thrusterspeedbrake) || CMath::FuzzyCmpEQ(oldspeed, 0.0f, 4.76837158e-07f))
    {
        ci.SetBrakeActive(0);
        ci.braketimer = 0.0f;
        ci.brakingforce.state = SPlayerForce::eNone;
        return;
    }

    const CInputCS::MT *inputcs = ci.hinput.ComponentSystem<CInputCS>();
    const unsigned __int64 userid = reinterpret_cast<unsigned __int64>(&ci);
    const unsigned int threshold = 100000;
    unsigned int brakeheld = inputcs->Held(ci.hinput.Component(), userid, ci.inputs.thrusterspeedbrake, threshold, nullptr) && !ci.Recentering();
    unsigned int boostpressed = Digital(ci, ci.inputs.thrusterspeedboost) > 0.5f;
    unsigned int startingbrake = !wasbraking && brakeheld && !boostpressed && !ci.Recentering() && !ci.BrakeRequested();
    ci.SetBrakeRequested(brakeheld && !boostpressed);
    if (startingbrake)
        gamespace->SendComponentEvent(RAD_SYM("event_sound_player_brake"), SActor(), kEmptySymbol);

    switch (kSpeedBrakeMethod)
    {
    case 0:
        break;
    case 1:
        if (startingbrake)
        {
            ci.braketimer = kSpeedBrakeTime;
            ci.brakestartspeed = oldspeed;
            ci.SetBrakeActive(1);
            float rate = oldspeed / kSpeedBrakeTime;
            ci.SetUseFixedRate(rate <= kSpeedBrakeFixedRate);
        }
        else
        {
            ci.braketimer = CMath::Clamp(ci.braketimer - dt, 0.0f, kSpeedBrakeTime);
        }
        if (ci.BrakeActive())
        {
            float newspeed = ci.UseFixedRate() ? oldspeed - kSpeedBrakeFixedRate * dt : ci.brakestartspeed * (ci.braketimer / kSpeedBrakeTime);
            newspeed = CMath::Min(oldspeed, newspeed);
            if (newspeed < 0.0f)
                newspeed = 0.0f;
            SetVelocity(hpool, ci.velocity.Normalized() * newspeed);
        }
        break;
    case 2:
        if (startingbrake)
        {
            ci.SetBrakeActive(1);
            ci.brakingforce.state = SPlayerForce::eStart;
        }
        if (ci.BrakeActive())
        {
            ci.brakingforce.maxvel = oldspeed;
            ci.brakingforce.accel = CMath::Max(kSpeedBrakeMinForceAcceleration, oldspeed * kSpeedBrakeForceAccelerationPercentage);
            if (!haspower)
                ci.brakingforce.accel *= kSpeedBrakeNoPowerMultiplier;
            ci.brakingforce.dir = -ci.velocity;
            C3Vector newvelocity = ci.brakingforce.Integrate(1.0f, ci.velocity, dt);
            if (newvelocity.Dot(ci.velocity) < 0.0f)
                SetVelocity(hpool, 0.0f);
            else
                SetVelocity(hpool, newvelocity);
        }
        break;
    default:
        do
        {
        } while (0);
        break;
    }

    if (ci.BrakeActive() && ci.hbattery.Valid())
        DrainBattery(ci, requiredpower, 0);
}
}}

namespace NRadEngine {extern const float kPushMinSpeedDist;
extern const float kPushMaxSpeedDist;
extern const float kPushMinSpeed;
extern const float kFaceplantDotThresh;
extern const float kFaceplantDistThresh;
extern const float kFaceplantPushAlongDistThresh;
extern const float kFaceplantPushInSpeed;
extern const float kFaceplantPushAlongSpeed;
namespace NRadGame {

void CR14PlayerNavCS::BeginWallPushOff(SR14PlayerNavCI& ci, const C3Vector& at, const C3Vector&, const C3Vector&, const C3Vector& camerapos)
{
    if (kEnableSmartPushDir)
    {
        C3Vector cursortocamera = camerapos - ci.cursorpos;
        float camoffset = cursortocamera.Dot(ci.cursornormal);
        float camdot = at.Normalized().Dot(ci.cursornormal * -1.0f);
        float distance = cursortocamera.Mag();
        float distamount = CMath::Clamp((distance - kPushMinSpeedDist) / (kPushMaxSpeedDist - kPushMinSpeedDist), 0.0f, 1.0f);
        float distbasedspeed = CMath::Lerp(distamount, kPushMinSpeed, ci.pushmaxspeed);

        if (camdot > kFaceplantDotThresh && (camerapos - ci.cursorpos).Mag() < kFaceplantDistThresh)
        {
            if (camoffset > kFaceplantPushAlongDistThresh)
            {
                ci.pushforce.dir = -cursortocamera;
                ci.pushforce.maxvel = kFaceplantPushInSpeed;
            }
            else
            {
                ci.pushforce.dir = ci.cursorpos + ci.cursornormal * camoffset - camerapos;
                float alongamount = CMath::Abs(C3Vector::Cross(at, ci.cursornormal * -1.0f).Mag());
                ci.pushforce.maxvel = kFaceplantPushAlongSpeed * alongamount;
            }
        }
        else if (camoffset < kPushAlongDistThresh)
        {
            ci.pushforce.dir = ci.cursorpos + ci.cursornormal * camoffset - camerapos;
            ci.pushforce.maxvel = distbasedspeed;
        }
        else
        {
            ci.pushforce.dir = ci.cursorpos + ci.cursornormal * 0.3f - camerapos;
            ci.pushforce.maxvel = distbasedspeed;
        }

        if (ci.pushforce.dir.Mag() > 0.0f)
            ci.pushforce.dir.Normalize();
        else
            ci.pushforce.dir = ci.cursornormal;

        float currentspeed = CMath::Clamp(ci.velocity.Mag(), 0.0f, ci.pushmaxspeed);
        ci.pushforce.maxvel = CMath::Max(ci.pushforce.maxvel, currentspeed);
        SetNewPushDir(ci, ci.pushforce.dir);
    }
    else
    {
        ci.pushforce.dir = at;
        ci.pushforce.maxvel = ci.pushmaxspeed;
    }
    ci.pushforce.accel = kZAccel;
    ci.pushforce.state = SPlayerForce::eStart;

    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    if (usetouchcontrols)
        TouchControlAdjustWallPushOff(ci, NewestAttachedHand(ci));
}
}}

namespace NRadEngine {
extern const float kBigChinFloorRayOffset;
extern const float kBigChinMinDistFromFloor;
extern const float kBigChinRaiseSpeed;
namespace NRadGame {

void CR14PlayerNavCS::ApplyBigChin(SR14PlayerNavCI& ci)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    if (!kEnableBigChinBounce && !kEnableBigChinRaise)
        return;
    unsigned int leftholdingstatic = ci.handcontroller->IsHoldingObject(eLeftArm) && !ci.handcontroller->IsHoldingMoveableObject(eLeftArm);
    unsigned int rightholdingstatic = ci.handcontroller->IsHoldingObject(eRightArm) && !ci.handcontroller->IsHoldingMoveableObject(eRightArm);
    if (leftholdingstatic || rightholdingstatic)
        return;

    C3Vector floornormal = C3Vector::zero;
    unsigned int danger = 0;
    SMeshHit dangerhit;
    SMeshHit hit;
    C3Vector headpos = FinalTransform(hpool).T();
    CRay downray(headpos, -Transform(hpool).R().LeftMultUnitY());
    float toc;
    if (!CR14TouchInteractQuery::RayQueryStatic(GameSpaceMT(), downray, hit, toc))
        return;
    if (SR14DangerUtils::QueryDanger(hit) & SR14DangerUtils::eBDActive)
    {
        danger = 1;
        dangerhit = hit;
    }
    C3Vector normal = hit.phhitresult.colnml;
    if (normal.Dot(downray.dir) > -CMath::Cos(0.785398185f))
        return;
    CRay normalray(headpos, -normal);
    if (!CR14TouchInteractQuery::RayQueryStatic(GameSpaceMT(), normalray, hit, toc))
        return;
    if (normal.Dot(hit.phhitresult.colnml) < CMath::Cos(0.392699093f))
        return;

    C3Vector perp0(0.0f, -normal.z, normal.y);
    C3Vector perp1 = C3Vector::Cross(perp0, normal);
    C3Vector offsets[4] = {
        kBigChinFloorRayOffset * perp0,
        -kBigChinFloorRayOffset * perp0,
        kBigChinFloorRayOffset * perp1,
        -kBigChinFloorRayOffset * perp1,
    };
    C3Vector normalsum = normal;
    float hitcount = 1.0f;
    float tocsum = toc;
    float tocs[3] = { toc, 0.0f, 0.0f };
    unsigned __int64 counts[3] = { 1, 0, 0 };
    for (unsigned __int64 i = 0; i < 4; ++i)
    {
        CRay offsetray(headpos + offsets[i], -normal);
        if (!CR14TouchInteractQuery::RayQueryStatic(GameSpaceMT(), offsetray, hit, toc))
            continue;
        if (normal.Dot(hit.phhitresult.colnml) < CMath::Cos(0.785398185f))
            return;
        hitcount += 1.0f;
        normalsum += hit.phhitresult.colnml;
        tocsum += toc;
        for (unsigned __int64 j = 0; j < 3; ++j)
        {
            if (counts[j] == 0.0f || CMath::Abs(tocs[j] - toc) < 0.01f)
            {
                tocs[j] = toc;
                ++counts[j];
                break;
            }
        }
    }
    float scale = 1.0f / hitcount;
    floornormal = scale * normalsum;
    toc = scale * tocsum;
    for (unsigned __int64 j = 0; j < 3; ++j)
    {
        if (counts[j] >= 3)
        {
            toc = tocs[j];
            break;
        }
    }

    if (floornormal != C3Vector::zero)
    {
        C3Vector floorvel = -floornormal * ci.velocity.Dot(-floornormal);
        C3Vector tangentvel = ci.velocity - floorvel;
        unsigned int movingdown = !(floorvel.Dot(floornormal) > 0.0f);
        unsigned int tooclose = toc <= kBigChinMinDistFromFloor;
        unsigned int raising = ci.BigChinRaising();
        if (tooclose)
        {
            if (danger)
            {
                ci.playerphysics->SetDangerHit(dangerhit);
                DeferredKillPlayer(hpool, ER14DamageType(0), ER14DamageLimb(1), dangerhit.gamespace);
                return;
            }
            if (kEnableBigChinRaise)
            {
                if (movingdown || floorvel.Mag() < kBigChinRaiseSpeed)
                {
                    SetVelocity(hpool, tangentvel + floornormal * kBigChinRaiseSpeed);
                    ci.SetBigChinRaising(1);
                }
            }
            return;
        }
        if (kEnableBigChinBounce && movingdown && toc < kBigChinMinDistFromFloor + 0.04f)
        {
            if (danger)
            {
                ci.playerphysics->SetDangerHit(dangerhit);
                DeferredKillPlayer(hpool, ER14DamageType(0), ER14DamageLimb(1), dangerhit.gamespace);
                ci.SetBigChinRaising(0);
                return;
            }
            C3Vector bouncevel = floorvel.Mag() > 0.1f ? -floorvel * 0.25f : C3Vector(0.0f);
            SetVelocity(hpool, tangentvel + bouncevel);
        }
        if (raising)
            SetVelocity(hpool, tangentvel);
        ci.SetBigChinRaising(0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14PlayerNavCS::ArmGrabInputControl(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(arm < eArmCount);
    return arm == eLeftArm ? ci.inputs.pushoffleft : ci.inputs.pushoffright;
}

float CR14PlayerNavCS::ArmGrabInput(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(arm < eArmCount);
    SCompactPoolHandle hpool = ci.hself.Component();
    if ((arm == eLeftArm && !FeatureEnabled(hpool, eR14PCFGrabLeft)) || (arm == eRightArm && !FeatureEnabled(hpool, eR14PCFGrabRight)))
        return 0.0f;
    return static_cast<float>(Digital(ci, ArmGrabInputControl(ci, arm)));
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::ArmGrabInputReleased(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(arm < eArmCount);
    return !ci.holdingstate[arm].attachlocked && Released(ci, ArmGrabInputControl(ci, arm));
}
}}

namespace NRadEngine {
float NRadGame::CR14PlayerNavCS::ThrusterInput(const SR14PlayerNavCI& ci, EThrustDir dir) const
{
    if (!FeatureEnabled(ci.hself.Component(), eR14PCFAnalogLeft))
        return 0.0f;

    if (dir == eThrusterVert)
        return Analog(ci, ci.inputs.thrustervert);
    else if (dir == eThrusterGamepadUp)
        return Analog(ci, ci.inputs.thrustergamepadup);
    else if (dir == eThrusterGamepadDown)
        return Analog(ci, ci.inputs.thrustergamepaddown);
    else if (dir == eThrusterHoriz)
        return Analog(ci, ci.inputs.thrusterhoriz);
    else if (dir == eThrusterForward)
        return Analog(ci, ci.inputs.thrusterforward);
    return 0.0f;
}
}

namespace NRadEngine {
extern const unsigned __int64 kComplexRotateEnabled;
extern const float kComplexRotateMaxSpeed;
extern const float kComplexRotateMaxAngle;
extern const float kComplexRotateYawDeadZoneWidth;
extern const float kComplexRotatePitchDeadZoneWidth;
extern const float kComplexRotateRollDeadZoneWidth;
namespace NRadGame {
float CR14PlayerNavCS::RotateInput(const SR14PlayerNavCI& ci, ERotateDir inputtype) const
{
    const float kDegToRad = 0.0174532924f;

    if (!FeatureEnabled(ci.hself.Component(), eR14PCFAnalogRight))
        return 0.0f;

    if (kComplexRotateEnabled)
    {
        if (ci.ComplexRotateActive())
        {
            CQuaternion lefthand = CVR::LeftHandOrientation(1);
            CQuaternion delta = lefthand * ci.complexrotatehandstart.Inverse();
            float yaw;
            float pitch;
            float roll;
            delta.ToEulerAngles(yaw, pitch, roll);
            static float rescale = kComplexRotateMaxSpeed / (kComplexRotateMaxAngle * kDegToRad);
            if (inputtype == eRotCamYaw)
                return CMath::Abs(yaw) < kComplexRotateYawDeadZoneWidth * kDegToRad ? 0.0f : -yaw * rescale;
            else if (inputtype == eRotCamPitch)
                return CMath::Abs(pitch) < kComplexRotatePitchDeadZoneWidth * kDegToRad ? 0.0f : -pitch * rescale;
            else if (inputtype == eRotCamRoll)
                return CMath::Abs(roll) < kComplexRotateRollDeadZoneWidth * kDegToRad ? 0.0f : roll * rescale;
        }
    }
    else if (inputtype == eRotCamPitch)
    {
        return Analog(ci, ci.inputs.rotcampitchdown) + Analog(ci, ci.inputs.rotcampitchup);
    }
    else if (inputtype == eRotCamYaw)
    {
        return Analog(ci, ci.inputs.rotcamyawright) + Analog(ci, ci.inputs.rotcamyawleft);
    }
    else if (inputtype == eRotCamRoll)
    {
        float bleft = Analog(ci, ci.inputs.barrelrollleft);
        float bright = Analog(ci, ci.inputs.barrelrollright);
        float gpleft = Analog(ci, ci.inputs.barrelrollgamepadleft);
        float gpright = Analog(ci, ci.inputs.barrelrollgamepadright);
        if (gpleft > 0.0f)
            gpleft = -gpleft;
        float amt = 0.0f;
        if (bleft < 0.0f || gpleft < 0.0f)
            amt -= 1.0f;
        if (bright > 0.0f || gpright > 0.0f)
            amt += 1.0f;
        return amt;
    }
    return 0.0f;
}
}}

namespace NRadEngine {
extern const float kMomentumBonusPct;
extern const float kMomentumBonusMax;
extern const float kTouchVelocityDeadzone;
}
namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::TouchControlAdjustWallPushOff(SR14PlayerNavCI& ci, unsigned __int64 pusharm)
{
    ci.pushforce.state = SPlayerForce::eNone;

    float maxspeed = NRadGame::kPushMaxSpeedTouch;
    if (ci.extramomentum.SquaredMag() > 0.00000095367431640625f)
    {
        float mobonus = ci.extramomentum.Mag() * NRadEngine::kMomentumBonusPct;
        mobonus = CMath::Min(mobonus, NRadEngine::kMomentumBonusMax);
        maxspeed += mobonus;
    }

    C3Vector clampedvelocitydir = ci.velocity - ci.lastrefvel[pusharm];
    if (clampedvelocitydir.Mag() > maxspeed)
        clampedvelocitydir = clampedvelocitydir.Normalized() * maxspeed;

    if (clampedvelocitydir.SquaredMag() < NRadEngine::kTouchVelocityDeadzone * NRadEngine::kTouchVelocityDeadzone)
        clampedvelocitydir = C3Vector::zero;

    ci.velocity = clampedvelocitydir + ci.lastrefvel[pusharm];
}
}}
namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::UpdateFloatingControllerPositions(SR14PlayerNavCI &ci, float dt) {
    if (kDrawTouchHandPos && CGlobal<CR14Game>(nullptr)->UseTouchControls()) {
        if (kDrawTouchHandsAsControllers || kDrawTouchHandsAsHoloControllers) {
            SCompactPoolHandle hpool = ci.hself.Component();
            for (int j = 0; j < 2u; ++j) {
                const CTransfQS handtransf = j == eLeftArm ? FinalLeftHandTransform(hpool, 1) : FinalRightHandTransform(hpool, 1);
                ci.touchcontrollermodels[j]->model->ToLocal() = handtransf;
            }
        }
    }
}
}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerNavCS::SetupSoundListeners(SR14PlayerNavCI& ci, CNode3D*)
{
    ci.soundplayer = CGlobal<CEngine>(nullptr)->SoundSystem();
    if (ci.soundplayer)
    {
        ci.listenerhandle = ci.soundplayer->CreateListener();
        ci.listenerlocatorhandle = ci.soundplayer->CreateListenerLocator();
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PlayerNavCS::ShutdownSoundListeners(SR14PlayerNavCI& ci)
{
    if (ci.soundplayer)
    {
        ci.soundplayer->DestroyListener(ci.listenerhandle);
        ci.soundplayer->DestroyListenerLocator(ci.listenerlocatorhandle);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::EventCB(const SComponentEvent& evt)
{
    for (unsigned short compidx = 0; compidx < components.numenabled; ++compidx)
    {
        SR14PlayerNavCI& ci = components.entries[compidx];
        const SR14PlayerNavCD::SProperties& cd = (*datatable)[ci.dataidx];
        if (evt.actor != -1 && evt.actor != gamespace->ActorName(cd.lookup.actorid))
            continue;
        if (evt.name == RAD_SYM("event_global_allow_death"))
            ci.SetDying(0);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::UpdateVRTransform(SR14PlayerNavCI& ci)
{
    CQuaternion orientation = CVR::Orientation();
    C3Vector position = CVR::Position();
    if (kDisablePosTracking)
        position = ci.vrtransf.T();
    ci.vrtransf.SetT(position);
    ci.vrtransf.SetR(orientation);
}
}}
namespace NRadEngine {
extern const float kGhostHandsGrabDriftMaxEffectDist;
}
namespace NRadEngine { namespace NRadGame {
static CTransfQ DriftTowardGhost(const CTransfQ& hand, const CTransfQ& ghost)
{
    C3Vector toghost = ghost.T() - hand.T();
    float dist = toghost.Mag();
    float pct = CMath::Clamp(dist / kGhostHandsGrabDriftMaxEffectDist, 0.0f, 1.0f);
    if (pct > 1.1920929e-07f)
    {
        float newmag = 0.2f * (-CMath::Square(pct - 1.0f) + 1.0f);
        return CTransfQ(hand.T() + newmag * toghost.Normalized(), hand.R(), 1.0f);
    }
    return hand;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::UpdateGhostHandsBlend(SR14PlayerNavCI& ci, float leftblend, float rightblend)
{
    if (!ci.ghostanim.Valid())
        return;
    CAnimationCS* acs = ci.ghostanim.compsys;
    SCompactPoolHandle acomp = ci.ghostanim.Component();
    for (unsigned __int64 i = 0; i < 6; ++i)
    {
        float blend = i < 3 ? leftblend : rightblend;
        float emissivevalue = blend * 0.2f;
        float rimvalue = blend * 1.0f;
        float blendmaskscalevalue = blend * 0.1f;
        if (ci.ghostblenddata.emissiveanimators[i] != (unsigned __int64)-1)
            acs->UpdateRealAnimator(acomp, ci.ghostblenddata.emissiveanimators[i], emissivevalue, 1.0f);
        if (ci.ghostblenddata.rimanimators[i] != (unsigned __int64)-1)
            acs->UpdateRealAnimator(acomp, ci.ghostblenddata.rimanimators[i], rimvalue, 1.0f);
        if (ci.ghostblenddata.blendmaskscaleanimators[i] != (unsigned __int64)-1)
            acs->UpdateRealAnimator(acomp, ci.ghostblenddata.blendmaskscaleanimators[i], blendmaskscalevalue, 1.0f);
    }
}
}}

namespace NRadEngine {
extern const float kFixupFromDetachPosToTouchPosTime;
namespace NRadGame {
C3Vector FixupFromDetachPosToTouchPos(CR14HandController* handcontroller, EArm arm, float, const CTransfQ& realhandxform, const C3Vector& ghostoffset, const CTransfQ& head)
{
    float timesincedetach = handcontroller->TimeSinceDetach(arm);
    if (timesincedetach >= kFixupFromDetachPosToTouchPosTime)
        return realhandxform.T();

    C3Vector handpos = realhandxform.T() + ghostoffset;
    C3Vector headlocalshoulderoffset = -C3Vector::unity * 0.2f;
    C3Vector shoulderpos = head.T() + headlocalshoulderoffset * head.R();
    float t = CMath::Clamp(timesincedetach / kFixupFromDetachPosToTouchPosTime, 0.0f, 1.0f);
    float smoothedt = CMathUtil::accelstep_(t, 0.0f, 0.4f, 0.6f, 1.0f);

    float shoulderposweight = 0.2f * CMath::Clamp((handpos - realhandxform.T()).Mag() / 0.5f, 0.0f, 1.0f);
    float otherposweights = (1.0f - shoulderposweight) / 2.0f;
    C3Vector midpos = shoulderpos * shoulderposweight + handpos * otherposweights + realhandxform.T() * otherposweights;
    C3Vector bezierp2 = realhandxform.T();
    C3Vector bezierp0 = handpos;
    C3Vector bezierp1 = midpos * 2.0f - bezierp2 * 0.5f - bezierp0 * 0.5f;
    C3Vector result = bezierp2 * CMath::Square(smoothedt) + bezierp1 * 2.0f * smoothedt * (1.0f - smoothedt) + bezierp0 * CMath::Square(1.0f - smoothedt);
    return result;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableGhostHands;
extern const unsigned __int64 kEnableFixupFromDetachPosToTouchPos;
extern const unsigned __int64 kEnableGrabDriftTowardsGhost;
extern const float kGhostHandsZeroOpacityDist;
extern const float kGhostHandsFullOpacityDist;
extern const float kGhostHandsEaseInPct;
extern const float kGhostHandsEaseOutPct;
extern const unsigned __int64 kEnableGenericGrabAnims;
extern const float kSyncGrabLerpSmoothOut;
extern const float kSyncGrabLerpSmoothIn;
namespace NRadGame {

void CR14PlayerNavCS::UpdateModels(SR14PlayerNavCI& ci, float dt, __int64 idt)
{
    SCompactPoolHandle hpool = ci.hself.Component();
    CTransfQS finaltransform = FinalTransform(hpool);
    CTransfQ ltarget(C3Vector(0.0f), CQuaternion(), 1.0f);
    {
        CTransfQ wtarget(finaltransform.T(), finaltransform.R(), 1.0f);
        CTransformCS* xfcs = ci.htransform.ComponentSystem<CTransformCS>()->GetST();
        CTransfQ wtop = xfcs->ComputeWorldToParentTransfQ(ci.htransform.Component());
        ltarget = CTransfQ::Combine(wtarget, wtop);
        xfcs->SetLocalTransform(ci.htransform.Component(), ltarget);
    }

    CLocalComponentHandle<CR14BodyCS>& hbody = ci.hbody;
    RAD_ASSERT(hbody.Valid());
    CR14BodyCS* bodycs = hbody.ComponentSystem<CR14BodyCS>()->GetST();
    SCompactPoolHandle bodycomp = hbody.Component();
    CTransfQS finallefthand_ = FinalHandTransform(hpool, eLeftArm, 1);
    CTransfQS finalrighthand_ = FinalHandTransform(hpool, eRightArm, 1);
    CTransfQ finallefthand(finallefthand_.T(), finallefthand_.R(), 1.0f);
    CTransfQ finalrighthand(finalrighthand_.T(), finalrighthand_.R(), 1.0f);
    unsigned int doghosthands = kEnableGhostHands && ci.ghostxform.Valid() && ci.ghostbody.Valid();
    if (doghosthands)
    {
        finallefthand = AttachedHandTransform(ci.handcontroller, eLeftArm, finallefthand);
        finalrighthand = AttachedHandTransform(ci.handcontroller, eRightArm, finalrighthand);
        if (kEnableFixupFromDetachPosToTouchPos)
        {
            if (!AttachedToCollision(ci, eLeftArm))
                finallefthand.SetT(FixupFromDetachPosToTouchPos(ci.handcontroller, eLeftArm, dt, finallefthand, ci.ghosthandoffset[eLeftArm], CTransfQ(finaltransform)));
            else
                ci.ghosthandoffset[eLeftArm] = finallefthand.T() - finallefthand_.T();
            if (!AttachedToCollision(ci, eRightArm))
                finalrighthand.SetT(FixupFromDetachPosToTouchPos(ci.handcontroller, eRightArm, dt, finalrighthand, ci.ghosthandoffset[eRightArm], CTransfQ(finaltransform)));
            else
                ci.ghosthandoffset[eRightArm] = finalrighthand.T() - finalrighthand_.T();
        }
        if (kEnableGrabDriftTowardsGhost)
        {
            finallefthand = DriftTowardGhost(finallefthand, CTransfQ(finallefthand_.T(), finallefthand_.R(), 1.0f));
            finalrighthand = DriftTowardGhost(finalrighthand, CTransfQ(finalrighthand_.T(), finalrighthand_.R(), 1.0f));
        }

        ci.ghostxform.ComponentSystem<CTransformCS>()->GetST()->SetLocalTransform(ci.ghostxform.Component(), ltarget);
        float leftdist = ci.ghosthanddist[eLeftArm];
        float rightdist = ci.ghosthanddist[eRightArm];
        unsigned int visible = leftdist > kGhostHandsZeroOpacityDist || rightdist > kGhostHandsZeroOpacityDist;
        ci.ghostmodel.ComponentSystem<CModelCS>()->DeferredSetVisible(ci.ghostmodel.Component(), visible);
        float mindist = kGhostHandsZeroOpacityDist;
        float blendrange = kGhostHandsFullOpacityDist - kGhostHandsZeroOpacityDist;
        float leftblend = CMath::Clamp((leftdist - mindist) / blendrange, 0.0f, 1.0f);
        float rightblend = CMath::Clamp((rightdist - mindist) / blendrange, 0.0f, 1.0f);
        leftblend = CMathUtil::accelstep_(leftblend, 0.0f, kGhostHandsEaseInPct, 1.0f - kGhostHandsEaseOutPct, 1.0f);
        rightblend = CMathUtil::accelstep_(rightblend, 0.0f, kGhostHandsEaseInPct, 1.0f - kGhostHandsEaseOutPct, 1.0f);
        UpdateGhostHandsBlend(ci, leftblend, rightblend);
    }

    bodycs->UpdateBodyFacing(bodycomp, ci.transform.R(), finaltransform, finallefthand, finalrighthand, dt);
    CR14Game::MT* gamemt = static_cast<CR14Game::MT*>(static_cast<CncaGame*>(gamespace->GameMT()));
    CR14GameplayConstraintSolver::MT* solver = gamemt->GameplayConstraintSolverMT();
    unsigned int grabbing = solver && (solver->AnchorBodyPart() == SR14ConstraintUtils::eLeftArm || solver->AnchorBodyPart() == SR14ConstraintUtils::eRightArm);
    if (!CGlobal<CR14Game>(nullptr)->NoVR())
        bodycs->UpdateAnimation(bodycomp, grabbing, dt, idt);
    if (doghosthands)
    {
        CR14BodyCS* ghostbodycs = ci.ghostbody.ComponentSystem<CR14BodyCS>()->GetST();
        SCompactPoolHandle ghostbodycomp = ci.ghostbody.Component();
        ghostbodycs->UpdateBodyFacing(ghostbodycomp, ci.transform.R(), finaltransform, finallefthand_, finalrighthand_, dt);
        ghostbodycs->CopyAnimPoseFromBody(ghostbodycomp, hbody);
        ghostbodycs->UpdateIKBlenders(ghostbodycomp, dt);
        ghostbodycs->UpdateTouchArmIK(ghostbodycomp, finallefthand_, finalrighthand_, 0, ci.gripsurface[eLeftArm], 0, ci.gripsurface[eRightArm]);
    }

    if (CGlobal<CR14Game>(nullptr)->UseTouchControls())
    {
        unsigned int enablegenericgrab[2] = { 0, 0 };
        for (int j = 0; j < 2u; ++j)
        {
            unsigned int leftarm = j == eLeftArm;
            EArm arm = static_cast<EArm>(j);
            if (kEnableGenericGrabAnims && ci.handcontroller->IsHoldingObject(arm) && !bodycs->SyncGrabActive(bodycomp, j == eLeftArm))
            {
                CPhBody* heldbody = GetBodyHandIsHoldingOnto(hpool, arm);
                enablegenericgrab[j] = IsGenericGripAllowedOnBody(heldbody);
            }
            if (enablegenericgrab[j] && ci.handcontroller->AttachedThisFrame(arm))
            {
                RAD_ASSERT(ci.handcontroller->IsHoldingObject(arm));
                SR14GripSurfaceQuery surfacequery;
                surfacequery.leftarm = leftarm;
                ci.handcontroller->AttachSurfaceData(arm, surfacequery.colpt, surfacequery.colnml, surfacequery.bodytgt, surfacequery.samplept);
                surfacequery.colpt = ci.handcontroller->AttachedPosition(arm);
                surfacequery.gs = (::NRadEngine_CncaGameSpace_MT*)gamespace;
                surfacequery.handtrans = j == eLeftArm ? FinalLeftHandTransform(hpool, 1) : FinalRightHandTransform(hpool, 1);
                CR14GripSurfaceCS::EstimateSurface(surfacequery, ci.gripsurface[arm]);
                RAD_ASSERT(ci.gripsurface[arm].Valid());
            }
            if (enablegenericgrab[j])
            {
                CPhBody* gripbody = ci.gripsurface[arm].bodytarget.ResolveBody();
                if (gripbody)
                {
                    ci.gripsurface[arm].planepoint = gripbody->SamplePointToLoc(ci.gripsurface[arm].samplept);
                    ci.gripsurface[arm].planenormal = gripbody->SamplePointToNorm(ci.gripsurface[arm].samplept);
                    ci.gripsurface[arm].planenormal.Normalize();
                    if (ci.gripsurface[arm].samplept.type == 2 && gripbody->BodyType().False(2))
                    {
                        C3Vector palmdir = arm == eLeftArm ? FinalLeftHandTransform(hpool, 1).R().LeftMultUnitX() * -1.0f : FinalRightHandTransform(hpool, 1).R().LeftMultUnitX();
                        CR14GripSurfaceCS::CalcEdgePalmNormal(palmdir, gripbody, ci.gripsurface[arm].samplept.feature, ci.gripsurface[arm].planenormal);
                    }
                }
            }
            else if (bodycs->SyncGrabHandToObj(bodycomp, leftarm) && ci.handcontroller->IsHoldingObject(arm))
            {
                CTransfQ delta = ci.handcontroller->AttachObjectToHandTransform(arm);
                ci.syncgrabblendoutdata[arm].blendouttime = bodycs->SyncGrabBlendOutTime(hpool, leftarm);
                delta.Append(leftarm ? finallefthand : finalrighthand);
                CComponentHandle<CR14TouchInteractCS> tih = ci.handcontroller->HoldableObject(arm);
                CTransfQ worldtrans = tih.ComponentSystem<CR14TouchInteractCS>()->ComputeLocalToWorldTransfQ(tih.Component());
                delta = CTransfQ::CalcDelta(delta, worldtrans);
                if (leftarm)
                {
                    CTransfQ prevhand = finallefthand;
                    finallefthand.Append(delta);
                    ci.syncgrabblendoutdata[arm].delta = CTransfQ::CalcLocal(prevhand, finallefthand);
                }
                else
                {
                    CTransfQ prevhand = finalrighthand;
                    finalrighthand.Append(delta);
                    ci.syncgrabblendoutdata[arm].delta = CTransfQ::CalcLocal(prevhand, finalrighthand);
                }
            }
            else if (0.0f < ci.syncgrabblendoutdata[arm].blendouttime)
            {
                float timeleft = ci.syncgrabblendoutdata[arm].blendouttime;
                float totalouttime = bodycs->SyncGrabBlendOutTime(hpool, leftarm);
                timeleft = CMath::Max(timeleft - dt, 0.0f);
                float lerp = CMath::Clamp(timeleft / totalouttime, 0.0f, 1.0f);
                lerp = CMathUtil::accelstep_(lerp, 0.0f, kSyncGrabLerpSmoothIn, 1.0f - kSyncGrabLerpSmoothOut, 1.0f);
                CQuaternion quat = CQuaternion::Slerp(lerp, CQuaternion::identity, ci.syncgrabblendoutdata[arm].delta.R());
                C3Vector pos = C3Vector::Lerp(lerp, C3Vector::zero, ci.syncgrabblendoutdata[arm].delta.T());
                ci.syncgrabblendoutdata[arm].blendouttime = timeleft;
                ci.syncgrabblendoutdata[arm].delta = CTransfQ(pos, quat, 1.0f);
                if (leftarm)
                    finallefthand.Prepend(ci.syncgrabblendoutdata[arm].delta);
                else
                    finalrighthand.Prepend(ci.syncgrabblendoutdata[arm].delta);
            }
        }
        bodycs->UpdateTouchArmIK(bodycomp, finallefthand, finalrighthand, enablegenericgrab[eLeftArm], ci.gripsurface[eLeftArm], enablegenericgrab[eRightArm], ci.gripsurface[eRightArm]);
    }
    else
    {
        unsigned int leftattached = AttachedToCollision(ci, eLeftArm);
        unsigned int rightattached = AttachedToCollision(ci, eRightArm);
        C3Vector leftattachedpos = ci.handcontroller->AttachedPosition(eLeftArm);
        C3Vector rightattachedpos = ci.handcontroller->AttachedPosition(eRightArm);
        bodycs->UpdateGamepadArmIK(bodycomp, leftattached, rightattached, leftattachedpos, rightattachedpos);
    }
    UpdateFloatingControllerPositions(ci, dt);

    {
        CTransformCS* xfcs = ci.hcursortransform.ComponentSystem<CTransformCS>()->GetST();
        CTransfQ wtarget(ci.cursorposoffset, finaltransform.R(), 1.0f);
        CTransfQ wtop = xfcs->ComputeWorldToParentTransfQ(ci.hcursortransform.Component());
        xfcs->SetLocalTransform(ci.hcursortransform.Component(), CTransfQ::Combine(wtarget, wtop));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::ResetPlayer(SCompactPoolHandle hpool, CTransfQ startingtransf)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    ci.blinktimer = 3.402823466e+38f;
    FreeArms(ci);
    CR14Game::MT* game = static_cast<CR14Game::MT*>(static_cast<CncaGame*>(gamespace->GameMT()));
    if (!game->InMenuGameMode())
        gamespace->DeferredWorldTeleport(ci.playeractor, startingtransf);
}
}}
namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::RecalibrateVR(SCompactPoolHandle hpool, const CTransfQ& transform)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    CalibrateTransform(ci, transform);
    UpdateVRTransform(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::RecalibrateVR(SCompactPoolHandle cmpt) {
    NRadGame::SR14PlayerNavCI &ci = components.Get(cmpt);
    CalibrateTransform(ci);
    UpdateVRTransform(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::CalibrateTransform(SR14PlayerNavCI& ci, const CTransfQ& startingtransf)
{
    ci.transform.SetT(startingtransf.T());
    ci.transform.SetR(startingtransf.R());
    ci.transform.SetS(C3Vector::one);
    CVR::CalibrateOrigin();
    ci.vroffset.SetI();
    CLocalComponentHandle<CR14BodyCS> &body = ci.hbody;
    RAD_ASSERT(body.Valid());
    body.ComponentSystem<CR14BodyCS>()->DeferredResetBodySprings(body.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::CalibrateTransform(SR14PlayerNavCI& ci)
{
    CTransfQ vr(ci.vrtransf);
    CTransfQ player(ci.transform);
    CTransfQ offset(ci.vroffset);
    vr.SetT(C3Vector::zero);
    vr.Append(offset);
    vr.Append(player);
    vr.SetR(YawOnlyRotation(vr.R()));
    CalibrateTransform(ci, vr);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::RecenterTransform(SR14PlayerNavCI& ci)
{
    ci.SetRecentering(1);
    CalibrateTransform(ci);
    UpdateVRTransform(ci);
    gamespace->SendComponentEventGlobal(RAD_SYM("event_player_recentered"), SActor(), kEmptySymbol);
}
}}

namespace NRadEngine {
CTransfQS NRadGame::CR14PlayerNavCS::FinalTransform(SCompactPoolHandle h) const
{
    const auto& ci = components.Get(h);
    CTransfQS result(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    result.SetR(ci.vrtransf.R());
    result.SetT(ci.vrtransf.T());
    result.Append(ci.vroffset);
    result.Append(ci.transform);
    return result;
}
}

namespace NRadEngine {
CTransfQS NRadGame::CR14PlayerNavCS::FinalDebugTransform(SCompactPoolHandle hpool) const
{
    const auto& ci = components.Get(hpool);
    CTransfQS result(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
    result.SetR(ci.vrtransf.R());
    result.SetT(ci.vrtransf.T());
    result.Append(ci.vroffset);
    result.Append(ci.debugtransform);
    return result;
}
}

namespace NRadEngine { namespace NRadGame {

CTransfQS CR14PlayerNavCS::FinalLeftHandTransform(SCompactPoolHandle hpool, unsigned int usePrediction) const
{
    return FinalHandTransform(hpool, CTransfQS(CVR::LeftHandPos(usePrediction), CVR::LeftHandOrientation(usePrediction), C3Vector(1.0f)));
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalRightHandTransform(SCompactPoolHandle hpool, unsigned int usePrediction) const
{
    return FinalHandTransform(hpool, CTransfQS(CVR::RightHandPos(usePrediction), CVR::RightHandOrientation(usePrediction), C3Vector(1.0f)));
}
}}
namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalHandTransform(SCompactPoolHandle hpool, EArm arm, unsigned int useprediction) const
{
    return arm == eLeftArm ? FinalLeftHandTransform(hpool, useprediction) : FinalRightHandTransform(hpool, useprediction);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalLeftIndexFingerTransform(SCompactPoolHandle hpool) const
{
    const CLocalComponentHandle<CR14BodyCS>& hbody = components.Get(hpool).hbody;
    RAD_ASSERT(hbody.Valid());
    return hbody.compsys->GetLeftIndexFingerWorld(hbody.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalRightIndexFingerTransform(SCompactPoolHandle hpool) const
{
    const CLocalComponentHandle<CR14BodyCS>& hbody = components.Get(hpool).hbody;
    RAD_ASSERT(hbody.Valid());
    return hbody.compsys->GetRightIndexFingerWorld(hbody.Component());
}
}}

namespace NRadEngine {
extern const float kButtonFingerTipJointOffsetX;
extern const float kButtonFingerTipJointOffsetY;
extern const float kButtonFingerTipJointOffsetZ;
namespace NRadGame {

C3Vector CR14PlayerNavCS::FinalLeftIndexFingerTip(SCompactPoolHandle hpool) const
{
    CTransfQS leftindexfinger = FinalLeftIndexFingerTransform(hpool);
    return leftindexfinger.T()
        + leftindexfinger.R().LeftMultUnitX() * kButtonFingerTipJointOffsetX
        + leftindexfinger.R().LeftMultUnitY() * kButtonFingerTipJointOffsetY
        + leftindexfinger.R().LeftMultUnitZ() * kButtonFingerTipJointOffsetZ;
}
}}

namespace NRadEngine {
extern const float kButtonFingerTipJointOffsetX;
extern const float kButtonFingerTipJointOffsetY;
extern const float kButtonFingerTipJointOffsetZ;
namespace NRadGame {

C3Vector CR14PlayerNavCS::FinalRightIndexFingerTip(SCompactPoolHandle hpool) const
{
    CTransfQS rightindexfinger = FinalRightIndexFingerTransform(hpool);
    return rightindexfinger.T()
        + rightindexfinger.R().LeftMultUnitX() * -kButtonFingerTipJointOffsetX
        + rightindexfinger.R().LeftMultUnitY() * -kButtonFingerTipJointOffsetY
        + rightindexfinger.R().LeftMultUnitZ() * -kButtonFingerTipJointOffsetZ;
}
}}
namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalHandTransform(SCompactPoolHandle hpool, const CTransfQS& handxf) const
{
    const SR14PlayerNavCI& ci = components.Get(hpool);
    CTransfQS finalxf = handxf;
    finalxf.Append(ci.vroffset);
    finalxf.Append(ci.transform);
    return finalxf;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14PlayerNavCS::FinalTransformNoVR(SCompactPoolHandle hpool) const
{
    const SR14PlayerNavCI& ci = components.Get(hpool);
    CTransfQS finalxf = ci.vroffset;
    finalxf.Append(ci.transform);
    return finalxf;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14PlayerNavCS::GrabOffset(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->AttachObjectToHandTransform(arm); }
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14PlayerNavCS::LatestGrabbedObjectToHandTransform(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->LatestObjectToHandTransform(arm); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14PlayerNavCS::LatestGrabbedObjectAttachToHandWorld(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->LatestObjectAttachToHandWorld(arm); }
}}

namespace NRadEngine { namespace NRadGame {
CQuaternion CR14PlayerNavCS::LatestGrabbedObjectAttachToHandWorldRotation(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->LatestObjectAttachToHandWorldRotation(arm); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::AddGrabOffset(SCompactPoolHandle h, SR14GrabOffset &offset) {
    if (offset.arm < eArmCount)
        components.Get(h).handcontroller->AddObjectToHandTransform(offset);
    else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to add graboffset on invalid arm! Please let a gameplay programmer know with any steps to reproduce."); } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::RemoveGrabOffset(SCompactPoolHandle h, SR14GrabOffset &offset) {
    components.Get(h).handcontroller->RemoveObjectToHandTransform(offset);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::RemoveAllGrabOffsets(SCompactPoolHandle hpool, EArm arm)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    RAD_ASSERT(ci.handcontroller != nullptr);
    ci.handcontroller->RemoveAllObjectToHandTransforms(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14LinearPositionConstraintCS> CR14PlayerNavCS::SocketDynamicLinearPositionConstraint(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).socketdynamiclinearpositionconstraint[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14OrientationConstraintCS> CR14PlayerNavCS::SocketDynamicOrientationConstraint(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).socketdynamicorientationconstraint[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::ForceReleaseHeldObject(SCompactPoolHandle hpool, EArm arm, unsigned int simulatereleaseinput)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    const unsigned int holding = ci.handcontroller->heldobjects[arm].Valid();
    ci.handcontroller->ForceReleaseHeldObject(arm, simulatereleaseinput, 0);
    if (holding)
    {
        if (arm == eLeftArm)
            EmitForceReleaseLeft(hpool);
        else
            EmitForceReleaseRight(hpool);
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PlayerNavCS::ForceReleaseHeldObjects(SCompactPoolHandle h, unsigned int simulatereleaseinput)
{
    CR14HandController* hc = components.Get(h).handcontroller;
    hc->ForceReleaseHeldObject(eLeftArm, simulatereleaseinput, 0);
    hc->ForceReleaseHeldObject(eRightArm, simulatereleaseinput, 0);
}

}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::HoldingDynamicCollision(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(ci.handcontroller);
    return !ci.handcontroller->IsHoldingStaticObject(arm);
}
}}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::AttachToArmJoint(SCompactPoolHandle h, CNode3D* node, CSymbol64 joint, unsigned int)
{
    auto& body = components.Get(h).hbody;
    body.compsys->DeferredAttachToArmJoint(body.Component(), node, joint);
}
}

namespace NRadEngine { namespace NRadGame {
CPhTarget CR14PlayerNavCS::DriverBodyTarget(SCompactPoolHandle cmpt) const { return components.Get(cmpt).playerphysics->DriverBodyTarget(); }
}}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14PlayerNavCS::CanMoveBody(SCompactPoolHandle hcomp, const CPhBody &body) const { return components.Get(hcomp).playerphysics->CanMoveBody(body); }
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsHoldingObject(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(arm < eArmCount);
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->IsHoldingObject(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned CR14PlayerNavCS::IsHoldingObject(SCompactPoolHandle h, EArm arm) const {
    RAD_ASSERT(arm < eArmCount);
    SR14PlayerNavCI& ci = components.Get(h);
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->IsHoldingObject(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsHoldingBody(SCompactPoolHandle cmpt, EArm arm, CPhId body) const { RAD_ASSERT(arm < eArmCount); RAD_ASSERT(ci.handcontroller != nullptr); return components.Get(cmpt).handcontroller->IsHoldingBody(arm, body); }
}}

namespace NRadEngine { namespace NRadGame {
SGrabAttachInfo CR14PlayerNavCS::HeldGrabAttachInfo(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->HeldGrabAttachInfo(arm); }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsHoldingAnyObject(SCompactPoolHandle cmpt, EArm arm) const {
    SR14PlayerNavCI &ci = components.Get(cmpt);
    return ci.handcontroller->IsHoldingObject(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsHoldingActor(SCompactPoolHandle hpool, EArm arm, CSymbol64 actor, CncaGameSpace::MT* gs) const
{
    const SR14PlayerNavCI& ci = components.Get(hpool);
    CComponentHandle<CPhysicsCS> phcomp;
    phcomp.Find(gs, actor, kEmptySymbol);
    if (!phcomp.Valid())
        return 0;
    if (!phcomp.GamespaceMT())
        return 0;
    CPhysicsCS::MT* pcs = phcomp.ComponentSystem<CPhysicsCS>();
    const CTable<CPhTarget>* bodies = pcs->Bodies(phcomp.Component());
    if (!bodies)
        return 0;
    for (unsigned __int64 idx = 0; idx < bodies->Used(); ++idx)
    {
        if (ci.handcontroller->IsHoldingBody(arm, (*bodies)[idx].Id()))
            return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::ForceGrab(SCompactPoolHandle cmpt, NRadGame::EArm arm, CPhId bodyid, unsigned int force) {
    RAD_ASSERT(arm < eArmCount);
    NRadGame::SR14PlayerNavCI &ci = components.Get(cmpt);
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->ForceGrab(arm, bodyid, force);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::ForceGrab(SCompactPoolHandle hpool, EArm arm, EGrabTarget target, unsigned int audio) {
    RAD_ASSERT(arm < eArmCount);
    SR14PlayerNavCI &ci = components.Get(hpool);
    RAD_ASSERT(ci.handcontroller != nullptr);
    ci.holdingstate[arm].attachlocked = audio;
    return ci.handcontroller->ForceGrab(arm, target, audio);
}
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14TouchInteractCS> CR14PlayerNavCS::HoldableObject(SCompactPoolHandle cmpt, EArm arm) const { return components.Get(cmpt).handcontroller->heldobjects[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::Translate(const C3Vector& offset)
{
    for (unsigned short entryidx = 0; entryidx < components.numitems; ++entryidx)
    {
        SR14PlayerNavCI& ci = components.entries[entryidx];
        SCompactPoolHandle hcomp = components.HandleFromCompactIndex(entryidx);
        if (!ci.DebugCamOn())
        {
            ci.playerphysics->Translate(offset);
            CTransfQS combinedtransf = FinalTransform(hcomp);
            C3Vector collisionpos = ci.playerphysics->Position();
            C3Vector delta = collisionpos - combinedtransf.T();
            ci.transform.SetT(ci.transform.T() + delta);
            ci.prevhandtransf[eRightArm].SetT(ci.prevhandtransf[eRightArm].T() + offset);
            ci.prevhandtransf[eLeftArm].SetT(ci.prevhandtransf[eLeftArm].T() + offset);
        }
        else
        {
            ci.debugtransform.SetT(ci.debugtransform.T() + offset);
        }
        ci.deathrecord.hit.phhitresult.colpt += offset;
    }
}
}}

namespace NRadEngine {
extern const float kIronManBoostDuration;
extern const float kIronManRechargeDuration;
namespace NRadGame {

void CR14PlayerNavCS::Teleport(SCompactPoolHandle hpool, const CTransfQ& levelxf)
{
    SR14PlayerNavCI& ci = components.Get(hpool);
    CTransfQ leveltoworld;
    gamespace->ComputeLevelToWorld(leveltoworld);
    CTransfQ worldxf = CTransfQ::Combine(levelxf, leveltoworld);

    ci.extramomentum = C3Vector::zero;
    ci.lastrefvel[eLeftArm] = C3Vector::zero;
    ci.lastrefvel[eRightArm] = C3Vector::zero;
    CQuaternion q;
    q.FromAngleAxis(3.14159274f, C3Vector::unity);
    ci.transform.SetR(q);

    C3Vector left = q.LeftMultUnitX() * kXYMaxFreeCamVelocity;
    C3Vector up = q.LeftMultUnitY() * kXYMaxFreeCamVelocity;
    SetVelocity(hpool, 0.0f);
    ci.shooterpitchang = 0.0f;
    ci.shooterpitchaxis = q.LeftMultUnitX().Normalized();

    ci.pushforce.dir = q.LeftMultUnitZ().Normalized();
    ci.pushforce.maxvel = ci.pushmaxspeed;
    ci.pushforce.accel = kHorizAccel;
    ci.pushforce.state = SPlayerForce::eNone;
    ci.boostforce.dir = q.LeftMultUnitZ().Normalized();
    ci.boostforce.maxvel = kSpeedBoostMaxVel;
    ci.boostforce.accel = kSpeedBoostAccel;
    ci.boostforce.state = SPlayerForce::eNone;
    ci.thrustupforce.dir = up.Normalized();
    ci.thrustupforce.maxvel = kXYMaxFreeCamVelocity;
    ci.thrustupforce.accel = kHorizAccel;
    ci.thrustleftforce = ci.thrustupforce;
    ci.thrustleftforce.maxvel = kXYMaxFreeCamVelocity;
    ci.thrustleftforce.dir = -left.Normalized();
    ci.thrustleftforce.perpaxis = C3Vector::zero;
    ci.braketimer = 0.0f;
    ci.SetBrakeActive(0);
    ci.brakingforce.state = SPlayerForce::eNone;
    ci.externalforces.SetUsed(0, 0);

    ci.ironmantimer[eLeftArm] = kIronManBoostDuration + 4.76837158e-07f;
    ci.ironmantimer[eRightArm] = kIronManBoostDuration + 4.76837158e-07f;
    ci.ironmanrechargetimer[eLeftArm] = kIronManRechargeDuration + 4.76837158e-07f;
    ci.ironmanrechargetimer[eRightArm] = kIronManRechargeDuration + 4.76837158e-07f;
    ci.SetThrusterActive(0);
    ci.boostrechargetimer = kSpeedBoostRechargeTime + 4.76837158e-07f;
    ci.boosttimer = 0.0f;
    ci.rotspeedroll = 0.0f;
    ci.timetillrotate = -1.0f;
    ci.rotspeedyaw = 0.0f;
    ci.rotspeedpitch = 0.0f;
    ci.SetHeadRotateActive(0);
    ci.rotlast = C3Vector(std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity());
    ci.SetComplexRotateActive(0);
    ci.complexrotatetimer = 0.0f;
    ci.complexrotatehandstart = CVR::LeftHandOrientation(1);
    RecalibrateVR(hpool, worldxf);
    ci.playerstate = static_cast<SR14PlayerNavCI::EPlayerState>(1);

    CLocalComponentHandle<CR14BodyCS>& hbody = ci.hbody;
    RAD_ASSERT(hbody.Valid());
    CR14BodyCS::MT* body = hbody.ComponentSystem<CR14BodyCS>();
    body->DeferredPlayIdle(hbody.Component());

    RAD_ASSERT(ci.handcontroller);
    for (unsigned __int64 arm = 0; arm < eArmCount; ++arm)
    {
        if (ci.handcontroller->IsHoldingStaticObject(static_cast<EArm>(arm)))
        {
            ci.handcontroller->ForceReleaseHeldObject(static_cast<EArm>(arm), 0, 0);
            ci.holdingstate[arm].attachlocked = 0;
        }
    }
    RAD_ASSERT(ci.playerphysics);
    ci.playerphysics->Teleport(worldxf);
    EmitTeleported(hpool);
}
}}

namespace NRadEngine { namespace NRadGame {
CComponentHandle<CR14PlayerNavCS> CR14PlayerNavCS::ClosestIntersect(const CRay& ray, float& closestt) const
{
    CComponentHandle<CR14PlayerNavCS> closest;
    for (unsigned short playeridx = 0; playeridx < components.numenabled; ++playeridx)
    {
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(playeridx);
        const SR14PlayerNavCI& ci = components.entries[playeridx];
        CSphere playersphere(FinalTransform(hpool).T(), ci.playerphysics->BoundingSphere().r);
        float t;
        C3Vector intersectpt(0.0f);
        unsigned int intersects = IntersectsRaySphere(ray, playersphere, t, intersectpt);
        unsigned int infront = (playersphere.c - intersectpt).Dot(ray.dir) > 0.0f;
        if (intersects && infront && t < closestt)
        {
            closestt = t;
            closest.Set(static_cast<MT*>(const_cast<CR14PlayerNavCS*>(this)), hpool);
        }
    }
    return closest;
}
}}

namespace NRadEngine {
extern const unsigned __int64 kR14HusksEnabled;
namespace NRadGame {
void CR14PlayerNavCS::SpawnHusk(SCompactPoolHandle hpool)
{
    if (!kR14HusksEnabled)
        return;
    SR14DeathRecord& rec = components.Get(hpool).deathrecord;
    CR14HuskCS* huskcs = gamespace->FindComponentSystemMT<CR14HuskCS>();
    if (huskcs && huskcs->GetValidTransform(rec.reason, rec.limb, rec.headworldtf))
    {
        components.Get(hpool).deathrecord.husknodeid = huskcs->SpawnHusk();
        EmitHuskSpawned(hpool);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::EnableOutline(SCompactPoolHandle hcomponent, unsigned int enable) {
    components.Get(hcomponent).ciflags.SetTo(0x8000 , enable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::EnableCamera(SCompactPoolHandle h, unsigned int on) {
    components.Get(h).SetCameraDisabled(!on);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::CameraEnabled(SCompactPoolHandle cmpt) const { return !components.Get(cmpt).ciflags.True(0x400000); }
}}

namespace NRadEngine { namespace NRadGame {
SR14DangerUtils::ER14BioDanger CR14PlayerNavCS::Danger(const SR14PlayerNavCI& ci, EArm arm) const
{ RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->Danger(arm);
}
}}

namespace NRadEngine {
CPhBody* NRadGame::CR14PlayerNavCS::GetBodyHandIsHoldingOnto(SCompactPoolHandle h, EArm arm) const
{
    const SR14PlayerNavCI &ci = components.Get(h);
    RAD_ASSERT(arm < eArmCount);
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->HoldableObjectBody(arm);
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnablePalmBody;
namespace NRadGame {
unsigned int CR14PlayerNavCS::PalmCollides(EArm arm) const
{
    CR14Game* game = static_cast<CR14Game*>(GameSpaceMT()->UnsafeGetST()->Game());
    SR14ConstraintUtils::SPlayerData& playerdata = game->GameplayConstraintSolver().playerdata;
    if (!kEnablePalmBody)
        return 0;
    CPhBody* body = playerdata.palmbodies[arm].ResolveBody();
    return body ? body->Collides() : 0;
}
}}

namespace NRadEngine {
CPhTarget NRadGame::CR14PlayerNavCS::PalmBody(EArm arm) const {
    const CR14Game *game = gamespace->GameMT<CR14Game>();
    if (!kEnablePalmBody) return CPhTarget(kEmptySymbol, CPhId(0xffffffff), CPhId(0xffffffff), 0);
    return game->gameplayconstraintsolver.playerdata.palmbodies[arm];
}
}

namespace NRadEngine { namespace NRadGame {
void CR14PlayerNavCS::EnableFeature(SCompactPoolHandle handle, ER14PlayerFeature feature, ER14PlayerDisableCategory cat, unsigned int enable) {
    SR14PlayerNavCI &ci = components.Get(handle);
    if (feature == eR14PCFAll) {
        for (unsigned __int64 i = 0; i < eR14PCFCount; ++i)
            ci.featurestates[i].Enable(cat, enable);
    } else {
        ci.featurestates[feature].Enable(cat, enable);
    }
    if (feature == eR14PCFMovement || feature == eR14PCFAll)
        ci.playerphysics->DisableMovement(!enable);
}
}}

namespace NRadEngine { namespace NRadGame {

unsigned int CR14PlayerNavCS::BothHandsAttachedToStatic(const SR14PlayerNavCI& ci) const
{
    CR14HandController* handcontroller = ci.handcontroller;
    RAD_ASSERT(handcontroller != nullptr);
    return handcontroller->IsHoldingObject(eLeftArm) && AttachedToStaticCollision(ci, eLeftArm) && handcontroller->IsHoldingObject(eRightArm) && AttachedToStaticCollision(ci, eRightArm);
}
}}
namespace NRadEngine { namespace NRadGame {

unsigned int CR14PlayerNavCS::AttachedToCollision(const SR14PlayerNavCI& ci) const
{
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->IsHoldingObject();
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::AttachedToCollision(const SR14PlayerNavCI& ci, EArm arm) const
{
    RAD_ASSERT(ci.handcontroller != nullptr);
    RAD_ASSERT(arm < eArmCount);
    return ci.handcontroller->IsHoldingObject(arm);
}
}}

namespace NRadEngine { namespace NRadGame {
EArm CR14PlayerNavCS::NewestAttachedHand(const SR14PlayerNavCI& ci) const
{
    RAD_ASSERT(ci.handcontroller != nullptr);
    return ci.handcontroller->NewestAttachedHand();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsBoosting(const SR14PlayerNavCI& ci) const
{
    return Digital(ci, ci.inputs.thrusterspeedboost) > 0.5f && ci.boosttimer < 5.0f && !AttachedToCollision(ci);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsBraking(const SR14PlayerNavCI &ci) const { return Digital(ci, ci.inputs.thrusterspeedbrake) > 0.5f; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsLeftThrusting(const SR14PlayerNavCI &ci) const { return Digital(ci, ci.inputs.thrusterironmanleft) > 0.5f; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::IsRightThrusting(const SR14PlayerNavCI &ci) const { return Digital(ci, ci.inputs.thrusterironmanright) > 0.5f; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PlayerNavCS::ResetHeld(const SR14PlayerNavCI& ci) const
{
    CInputCS* inputcs = ci.hinput.compsys;
    unsigned int boostheld = inputcs->Held(ci.hinput.Component(), reinterpret_cast<unsigned __int64>(&ci), ci.inputs.thrusterspeedboost, 1000000, nullptr);
    unsigned int brakeheld = inputcs->Held(ci.hinput.Component(), reinterpret_cast<unsigned __int64>(&ci), ci.inputs.thrusterspeedbrake, 1000000, nullptr);
    return boostheld && brakeheld;
}
}}

namespace NRadEngine {
void NRadGame::CR14PlayerNavCS::DrainBattery(NRadGame::SR14PlayerNavCI &ci, float amount, unsigned int exactamountonly)
{
    RAD_ASSERT(ci.hbattery.Valid());
    if (ci.hbattery.Valid()) {
        ci.hbattery.ComponentSystem<NRadGame::CR14BatteryPackCS>()->DeferredDrainBattery(ci.hbattery.Component(), amount, exactamountonly);
    }
}
}
