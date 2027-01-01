#include "animation/canimsetresource.h"
#include "animation/data/canimdata.h"
#include "animation/canimtree.h"
#include "animation/canimposestack.h"
#include "components/canimationcs.h"
#include "animation/cevaluator.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "components/cmodelcs.h"
#include "numerics/c3vector.h"
#include "animation/data/canimpose.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "containers/ccompactpool.h"
#include "animation/data/animtypes.h"
#include "animation/data/skeletontypes.h"
#include "components/ccomponentsystem.h"
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "game/cncagamespace.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "numerics/cmathutil.h"
#include "numerics/cray.h"
#include "components/cphysicscs.h"
#include "game/r14/r14data/sr14meshhit.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14prencasystems/cr14touchinteractquery.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "presence/cpresence.h"
#include "threading/cfiber.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kModelName = RAD_SYM("pty_jck_body_first_person");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kBodySceneSetName = RAD_SYM("DefaultScheme");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRedSceneSetName = RAD_SYM("red_a");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kBlueSceneSetName = RAD_SYM("blue_a");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kWhiteSceneSetName = RAD_SYM("DefaultScheme");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHeadSceneSetName = RAD_SYM("mesh_head");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHelmetModelName = RAD_SYM("head");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kSyncJointName = RAD_SYM("EXP_C1_SynchHelmet1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kZeroJointName = RAD_SYM("zeroJoint");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRootJointName = RAD_SYM("EXP_C1_Root1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kHeadJointName = RAD_SYM("EXP_C1_Head1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kSpine3JointName = RAD_SYM("EXP_C1_Spine3");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightControllerJointName = RAD_SYM("EXP_R1_TouchController1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftControllerJointName = RAD_SYM("EXP_L1_TouchController1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandJointName = RAD_SYM("EXP_R1_Hand1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandJointName = RAD_SYM("EXP_L1_Hand1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightIndexFingerJointName = RAD_SYM("EXP_R1_Index3");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftIndexFingerJointName = RAD_SYM("EXP_L1_Index3");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightArm2JointName = RAD_SYM("EXP_R1_Arm2");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftArm2JointName = RAD_SYM("EXP_L1_Arm2");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandIKJointName = RAD_SYM("EXP_R1_HandPistol1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandIKJointName = RAD_SYM("EXP_L1_HandGrenade1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightShoulderJointName = RAD_SYM("EXP_R1_Arm1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftShoulderJointName = RAD_SYM("EXP_L1_Arm1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kNeckJointName = RAD_SYM("EXP_C1_Neck1");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIdleAnimSetName = RAD_SYM("pty_jck_body_idle");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIdleAnimName = RAD_SYM("idle");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIKRootAnimSetName = RAD_SYM("pty_jck_body_root_ik");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIKRootAnimName = RAD_SYM("root_ik");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kIKGhostAnimName = RAD_SYM("ghost_ik");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookLeftRightBlenderName = RAD_SYM("look_left_right");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookUpDownBlenderName = RAD_SYM("look_up_down");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookWeightBlenderName = RAD_SYM("look_weight");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookPitchBlenderName = RAD_SYM("look_pitch");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookYawBlenderName = RAD_SYM("look_yaw");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLookRollBlenderName = RAD_SYM("look_roll");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kStretchOriBlenderName = RAD_SYM("StretchHandIKOriBlender");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kXYBoostWeightBlenderName = RAD_SYM("xyboost");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kYBoostWeightBlenderName = RAD_SYM("yboost");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftRightBoostWeightBlenderName = RAD_SYM("leftrightboost");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kUpDownBoostWeightBlenderName = RAD_SYM("updownboost");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kKickWeightBlenderName = RAD_SYM("kick_weight");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftClavicleWeightBlenderName = RAD_SYM("clavicle_left_weight");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftClavicleRotationBlenderName = RAD_SYM("clavicle_left_rotation");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightClavicleWeightBlenderName = RAD_SYM("clavicle_right_weight");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightClavicleRotationBlenderName = RAD_SYM("clavicle_right_rotation");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandGestureAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandGestureAnimName = RAD_SYM("hand_left_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandGestureAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandGestureAnimName = RAD_SYM("hand_right_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandGripPlaneAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftHandGripPlaneAnimName = RAD_SYM("hand_left_grip_plane");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandGripPlaneAnimSetName = RAD_SYM("pty_jck_body_hand_gestures");
}}
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kRightHandGripPlaneAnimName = RAD_SYM("hand_right_grip_plane");
}}
namespace NRadEngine {
namespace NRadGame {
CBodyAnimBlender::CBodyAnimBlender()
    : name(kEmptySymbol)
    , blender(&val)
    , val(0.0f)
    , ramp(0.0f, 0.0f, 0.0f)
    , manual(0)
    , disabledcnt(0)
    , smoothin(0.0f)
    , smoothout(0.0f)
    , animcomphandle()
{
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CBodyAnimBlender::Initialize(CSymbol64 name_, const CLocalComponentHandle<CAnimationCS> &animcomphandle_)
{
    animcomphandle = animcomphandle_;
    name = name_;
    if (name != kEmptySymbol && animcomphandle.Valid())
    {
        CAnimationCS::MT *animcs = animcomphandle.ComponentSystem<CAnimationCS>();
        if (animcs)
            animcs->RegisterBlender(animcomphandle.Component(), name, &blender);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CBodyAnimBlender::CleanUp()
{
    if (name != kEmptySymbol && animcomphandle.Valid())
    {
        CAnimationCS::MT *animcs = animcomphandle.ComponentSystem<CAnimationCS>();
        animcs->UnregisterBlender(animcomphandle.Component(), name);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CBodyAnimBlender::Update(float dt)
{
    if (!manual && !Disabled())
    {
        ramp.TimeStep(dt);
        val = CMathUtil::accelstep_(ramp.Current(), 0.0f, smoothin, 1.0f - smoothout, 1.0f);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
inline void CBodyAnimBlender::StartBlend(float target, float speed, float in, float out)
{
    SetManual(0);
    ramp.SetGoal(target);
    ramp.SetInverseSpeed(speed);
    smoothin = in;
    smoothout = out;
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CBodyAnimBlender::SetManual(unsigned int newmanual)
{
    if (newmanual != manual && !Disabled())
    {
        if (manual)
            ramp.Reset(val);
        else
            val = ramp.Current();
    }
    manual = newmanual;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CBodyIKBlender::Initialize(CSymbol64 posblendername, CSymbol64 oriblendername, CSymbol64 effectorname_, CSymbol64 effectorpolename_, const CLocalComponentHandle<CAnimationCS> &animcomphandle_)
{
    animcomphandle = animcomphandle_;
    effectorname = effectorname_;
    if (effectorname != kEmptySymbol && animcomphandle.Valid())
    {
        CAnimationCS::MT *animcs = animcomphandle.ComponentSystem<CAnimationCS>();
        if (animcs)
            animcs->RegisterBlender(animcomphandle.Component(), effectorname, &effector);
    }
    effectorpolename = effectorpolename_;
    if (effectorpolename != kEmptySymbol && animcomphandle.Valid())
    {
        CAnimationCS::MT *animcs = animcomphandle.ComponentSystem<CAnimationCS>();
        if (animcs)
            animcs->RegisterBlender(animcomphandle.Component(), effectorpolename, &effectorpole);
    }
    posblender.Initialize(posblendername, animcomphandle);
    oriblender.Initialize(oriblendername, animcomphandle);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CBodyIKBlender::CleanUp()
{
    if (effectorname != kEmptySymbol && animcomphandle.Valid())
        animcomphandle.ComponentSystem<CAnimationCS>()->UnregisterBlender(animcomphandle.Component(), effectorname);
    if (effectorpolename != kEmptySymbol && animcomphandle.Valid())
        animcomphandle.ComponentSystem<CAnimationCS>()->UnregisterBlender(animcomphandle.Component(), effectorpolename);
    posblender.CleanUp();
    oriblender.CleanUp();
}
}
}

namespace NRadEngine { namespace NRadGame {
inline void CBodyIKBlender::StartBlend(float target, float speed, float in, float out)
{
    posblender.StartBlend(target, speed, in, out);
    oriblender.StartBlend(target, speed, in, out);
}
}}

namespace NRadEngine {
namespace NRadGame {
void SR14BodyCI::Transfer(SR14BodyCI &from)
{
    dataidx = from.dataidx;
    rightctrltohand = from.rightctrltohand;
    leftctrltohand = from.leftctrltohand;
    localhelmetrot = from.localhelmetrot;
    helmetoffset = from.helmetoffset;
    curvelidx = from.curvelidx;
    jointsmoothfactor = from.jointsmoothfactor;
    restweight = from.restweight;
    restweightvel = from.restweightvel;
    minrestyweight = from.minrestyweight;
    CMemory::Copy(bufferedvel, from.bufferedvel, sizeof(bufferedvel));
    basepose.Transfer(from.basepose);
    cachedpose.Transfer(from.cachedpose);
    neutralpose.Transfer(from.neutralpose);
    prevpose.Transfer(from.prevpose);
    restneutralpose.Transfer(from.restneutralpose);
    restfd45pose.Transfer(from.restfd45pose);
    restfd90pose.Transfer(from.restfd90pose);
    restbk45pose.Transfer(from.restbk45pose);
    restbk90pose.Transfer(from.restbk90pose);
    restlt45pose.Transfer(from.restlt45pose);
    restlt90pose.Transfer(from.restlt90pose);
    restrt45pose.Transfer(from.restrt45pose);
    restrt90pose.Transfer(from.restrt90pose);
    CMemory::Copy(joints, from.joints, sizeof(joints));
    jntidx = from.jntidx;
    zerojntidx = from.zerojntidx;
    rootjntidx = from.rootjntidx;
    headjntidx = from.headjntidx;
    spine3jntidx = from.spine3jntidx;
    rightctrljntidx = from.rightctrljntidx;
    leftctrljntidx = from.leftctrljntidx;
    righthandjntidx = from.righthandjntidx;
    lefthandjntidx = from.lefthandjntidx;
    rightindexfingerjntidx = from.rightindexfingerjntidx;
    leftindexfingerjntidx = from.leftindexfingerjntidx;
    rightarm2jntidx = from.rightarm2jntidx;
    leftarm2jntidx = from.leftarm2jntidx;
    righthandikjntidx = from.righthandikjntidx;
    lefthandikjntidx = from.lefthandikjntidx;
    rightarm1jntidx = from.rightarm1jntidx;
    leftarm1jntidx = from.leftarm1jntidx;
    neckjntidx = from.neckjntidx;
    redsetidx = from.redsetidx;
    bluesetidx = from.bluesetidx;
    whitesetidx = from.whitesetidx;
    redhelmetsetidx = from.redhelmetsetidx;
    bluehelmetsetidx = from.bluehelmetsetidx;
    whitehelmetsetidx = from.whitehelmetsetidx;
    headsetidx = from.headsetidx;
    flags = from.flags;
    idlespec = from.idlespec;
    ikspec = from.ikspec;
    ikcontrols.Transfer(from.ikcontrols);
    modeltransform = from.modeltransform;
    bodyspring = from.bodyspring;
    helmetyawspring = from.helmetyawspring;
    helmetpitchspring = from.helmetpitchspring;
    enableorispring = from.enableorispring;
    onlydospringyaw = from.onlydospringyaw;
    orismoothtime = from.orismoothtime;
    CMemory::Copy(prevattached, from.prevattached, sizeof(prevattached));
    CMemory::Copy(startingcontactik, from.startingcontactik, sizeof(startingcontactik));
    CMemory::Copy(lastcontactdelta, from.lastcontactdelta, sizeof(lastcontactdelta));
    CMemory::Copy(startingcontactheight, from.startingcontactheight, sizeof(startingcontactheight));
    CMemory::Copy(startingcontactdist, from.startingcontactdist, sizeof(startingcontactdist));
    CMemory::Copy(syncgrabblendouttime, from.syncgrabblendouttime, sizeof(syncgrabblendouttime));
    lookweightblender = from.lookweightblender;
    lookpitchblender = from.lookpitchblender;
    lookyawblender = from.lookyawblender;
    lookrollblender = from.lookrollblender;
    stretchoriblender = from.stretchoriblender;
    xyboostblender = from.xyboostblender;
    yboostblender = from.yboostblender;
    leftrightboostblender = from.leftrightboostblender;
    updownboostblender = from.updownboostblender;
    kickweightblender = from.kickweightblender;
    clavicleweightblender[0] = from.clavicleweightblender[0];
    claviclerotationblender[0] = from.claviclerotationblender[0];
    clavicleweightblender[1] = from.clavicleweightblender[1];
    claviclerotationblender[1] = from.claviclerotationblender[1];
    anim = from.anim;
    model = from.model;
    helmetmodel = from.helmetmodel;
    phys = from.phys;
    handanimator = from.handanimator;
    lefthandtgt = from.lefthandtgt;
    righthandtgt = from.righthandtgt;
}
}
}

namespace NRadEngine { namespace NRadGame {
template <class T>
void SamplePose(const CSkeletonData &skel, CAnimPoseStack &posestack, SAnimSampleContext &samplectxt, CAnimPose &temppose, const CAnimData *anim, T &pose)
{
    posestack.Sample(samplectxt, *anim, 0, 1);
    posestack.AttachToPose(temppose, 1);
    pose.Initialize(skel);
    pose.Copy(temppose);
}
}}

namespace NRadEngine {
namespace NRadGame {

template <typename T>
void JointObjectSpace(CAnimPose &pose, unsigned int idx, T &jointout)
{
    const CSkeletonData &skel = *pose.skeleton;
    jointout.SetI();
    for (unsigned int curidx = idx; curidx != (unsigned int)-1; curidx = skel.jointhierarchy[curidx].parent)
    {
        T curjoint;
        pose.Joint(curidx, curjoint);
        jointout.Append(curjoint);
    }
}

}}

namespace NRadEngine {
namespace NRadGame {
int CR14BodyCS::LoadPoseAnim(CResourceInstanceT<CAnimSetResource> &animset, const CAnimData *&anim, const SAnimIdData &animid, const SComponentID &compid)
{
    RAD_CHECK(animset.LoadAndInit(animid.animset, 0));
    anim = animset->FindAnimData(animid.name);
    if (anim == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 523, RAD_SYM("RAD:DATA ERROR"), "Animation %s not found in animation set %s. This was specified as a constraint animation for actor %s in gamespace %s.",
                                          animid.name.String(), animid.animset.String(), gamespace->ActorDisplayName(compid.actor), gamespace->LevelNameStr());
    return 0;
}
}
}

namespace NRadEngine {
extern const float kHelmetYawSmoothTimeMin;
extern const float kHelmetPitchSmoothTimeMin;
namespace NRadGame {
int CR14BodyCS::InitBodyCI(SR14BodyCI &ci, const SR14BodyCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.flags = 0;
    CMemory::Fill(ci.syncgrabblendouttime, 0, sizeof(ci.syncgrabblendouttime));

    ci.anim.Find(gamespace, compid.actor, cd.animcomponentname);
    if (!ci.anim.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 541, RAD_SYM("RAD:DATA ERROR"), "Failed to find the animation component");
    ci.handanimator.Find(gamespace, compid.actor, kEmptySymbol);
    if (ci.handanimator.Valid())
    {
        CLocalComponentHandle<CR14BodyCS> hself;
        hself.Set(GetMT(), comphandle);
        CR14HandAnimatorCS *handcs = ci.handanimator.ComponentSystem<CR14HandAnimatorCS>()->GetST();
        handcs->SetBodyComponent(ci.handanimator.Component(), hself);
    }
    ci.model.Find(gamespace, compid.actor, cd.animcomponentname);
    if (!ci.model.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 557, RAD_SYM("RAD:DATA ERROR"), "Failed to find the model component");
    ci.phys.Find(gamespace, compid.actor, kEmptySymbol);
    if (!ci.phys.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 561, RAD_SYM("RAD:DATA ERROR"), "Failed to find the physics component");

    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    SCompactPoolHandle animcomp = ci.anim.Component();
    const CSkeletonData &skel = animcs->Skeleton(animcomp);
    CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();

    ci.jntidx = skel.JointLookup(kSyncJointName);
    if (ci.jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 572, RAD_SYM("RAD:DATA ERROR"), "Couldn't find sync joint");
    ci.zerojntidx = skel.JointLookup(kZeroJointName);
    if (ci.zerojntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 576, RAD_SYM("RAD:DATA ERROR"), "Couldn't find zero joint");
    ci.rootjntidx = skel.JointLookup(kRootJointName);
    if (ci.rootjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 580, RAD_SYM("RAD:DATA ERROR"), "Couldn't find root joint");
    ci.headjntidx = skel.JointLookup(kHeadJointName);
    if (ci.headjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 584, RAD_SYM("RAD:DATA ERROR"), "Couldn't find head joint");
    ci.spine3jntidx = skel.JointLookup(kSpine3JointName);
    if (ci.spine3jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 588, RAD_SYM("RAD:DATA ERROR"), "Couldn't find spine 3 joint");
    ci.rightctrljntidx = skel.JointLookup(kRightControllerJointName);
    if (ci.rightctrljntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 592, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right controller joint");
    ci.leftctrljntidx = skel.JointLookup(kLeftControllerJointName);
    if (ci.leftctrljntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 596, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left contrller joint");
    ci.righthandjntidx = skel.JointLookup(kRightHandJointName);
    if (ci.righthandjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 600, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right hand joint");
    ci.lefthandjntidx = skel.JointLookup(kLeftHandJointName);
    if (ci.lefthandjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 604, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left hand joint");
    ci.rightindexfingerjntidx = skel.JointLookup(kRightIndexFingerJointName);
    if (ci.rightindexfingerjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 608, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right index finger joint");
    ci.leftindexfingerjntidx = skel.JointLookup(kLeftIndexFingerJointName);
    if (ci.leftindexfingerjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 612, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left index finger joint");
    ci.rightarm2jntidx = skel.JointLookup(kRightArm2JointName);
    if (ci.rightarm2jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 616, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right arm 2 joint");
    ci.leftarm2jntidx = skel.JointLookup(kLeftArm2JointName);
    if (ci.leftarm2jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 620, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left arm 2 joint");
    ci.righthandikjntidx = skel.JointLookup(kRightHandIKJointName);
    if (ci.righthandikjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 624, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right hand ik joint");
    ci.lefthandikjntidx = skel.JointLookup(kLeftHandIKJointName);
    if (ci.lefthandikjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 628, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left hand ik joint");
    ci.rightarm1jntidx = skel.JointLookup(kRightShoulderJointName);
    if (ci.rightarm1jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 632, RAD_SYM("RAD:DATA ERROR"), "Couldn't find right shoulder joint");
    ci.leftarm1jntidx = skel.JointLookup(kLeftShoulderJointName);
    if (ci.leftarm1jntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 636, RAD_SYM("RAD:DATA ERROR"), "Couldn't find left shoulder joint");
    ci.neckjntidx = skel.JointLookup(kNeckJointName);
    if (ci.neckjntidx == (unsigned int)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14bodycs.cpp", 640, RAD_SYM("RAD:DATA ERROR"), "Couldn't find neck joint");

    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("LHandToWorldIKPosBlender"), RAD_SYM("LHandToWorldIKOriBlender"), RAD_SYM("LHandToWorldIKEffector"), RAD_SYM("LHandToWorldIKPole"), ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("RHandToWorldIKPosBlender"), RAD_SYM("RHandToWorldIKOriBlender"), RAD_SYM("RHandToWorldIKEffector"), RAD_SYM("RHandToWorldIKPole"), ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("LHandToControllerIKPosBlender"), RAD_SYM("LHandToControllerIKOriBlender"), RAD_SYM("LHandToControllerIKEffector"), RAD_SYM("LHandToControllerIKPole"), ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("RHandToControllerIKPosBlender"), RAD_SYM("RHandToControllerIKOriBlender"), RAD_SYM("RHandToControllerIKEffector"), RAD_SYM("RHandToControllerIKPole"), ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("LStretchHandToWorldIKPosBlender"), RAD_SYM("LStretchHandToWorldIKOriBlender"), RAD_SYM("LStretchHandToWorldIKEffector"), kEmptySymbol, ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("RStretchHandToWorldIKPosBlender"), RAD_SYM("RStretchHandToWorldIKOriBlender"), RAD_SYM("RStretchHandToWorldIKEffector"), kEmptySymbol, ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("LStretchArmToWorldIKPosBlender"), RAD_SYM("LStretchArmToWorldIKOriBlender"), RAD_SYM("LStretchArmToWorldIKEffector"), kEmptySymbol, ci.anim);
    ci.ikcontrols.Grow(RAD_NEW(CBodyIKBlender));
    ci.ikcontrols.GetLast()->Initialize(RAD_SYM("RStretchArmToWorldIKPosBlender"), RAD_SYM("RStretchArmToWorldIKOriBlender"), RAD_SYM("RStretchArmToWorldIKEffector"), kEmptySymbol, ci.anim);

    ci.stretchoriblender = RAD_NEW(CBodyAnimBlender);
    ci.stretchoriblender->Initialize(kStretchOriBlenderName, ci.anim);

    ci.ikspec.animset = kIKRootAnimSetName;
    ci.ikspec.name = cd.Primary() ? kIKRootAnimName : kIKGhostAnimName;
    ci.ikspec.treemode = ePlayLooping;
    ci.ikspec.parentnode = kEmptySymbol;
    animcs->GetST()->SetIKChain(animcomp, ci.ikspec, 0);

    ci.idlespec.animset = kIdleAnimSetName;
    ci.idlespec.name = kIdleAnimName;
    ci.idlespec.treemode = ePlayDefault;
    ci.idlespec.parentnode = RAD_SYM("fullbody");
    if (cd.Primary())
        animcs->GetST()->PlayAnimation(animcomp, ci.idlespec, gamespace->LevelName(), 0);

    PlayDefaultGripAnim(comphandle, 1, 1u);
    PlayDefaultGripAnim(comphandle, 0, 1u);

    ci.lookweightblender = RAD_NEW(CBodyAnimBlender);
    ci.lookpitchblender = RAD_NEW(CBodyAnimBlender);
    ci.lookyawblender = RAD_NEW(CBodyAnimBlender);
    ci.lookrollblender = RAD_NEW(CBodyAnimBlender);
    ci.xyboostblender = RAD_NEW(CBodyAnimBlender);
    ci.yboostblender = RAD_NEW(CBodyAnimBlender);
    ci.leftrightboostblender = RAD_NEW(CBodyAnimBlender);
    ci.updownboostblender = RAD_NEW(CBodyAnimBlender);
    ci.kickweightblender = RAD_NEW(CBodyAnimBlender);
    ci.clavicleweightblender[0] = RAD_NEW(CBodyAnimBlender);
    ci.claviclerotationblender[0] = RAD_NEW(CBodyAnimBlender);
    ci.clavicleweightblender[1] = RAD_NEW(CBodyAnimBlender);
    ci.claviclerotationblender[1] = RAD_NEW(CBodyAnimBlender);
    ci.lookweightblender->Initialize(kLookWeightBlenderName, ci.anim);
    ci.lookpitchblender->Initialize(kLookPitchBlenderName, ci.anim);
    ci.lookyawblender->Initialize(kLookYawBlenderName, ci.anim);
    ci.lookrollblender->Initialize(kLookRollBlenderName, ci.anim);
    ci.xyboostblender->Initialize(kXYBoostWeightBlenderName, ci.anim);
    ci.yboostblender->Initialize(kYBoostWeightBlenderName, ci.anim);
    ci.leftrightboostblender->Initialize(kLeftRightBoostWeightBlenderName, ci.anim);
    ci.updownboostblender->Initialize(kUpDownBoostWeightBlenderName, ci.anim);
    ci.kickweightblender->Initialize(kKickWeightBlenderName, ci.anim);
    ci.clavicleweightblender[0]->Initialize(kLeftClavicleWeightBlenderName, ci.anim);
    ci.claviclerotationblender[0]->Initialize(kLeftClavicleRotationBlenderName, ci.anim);
    ci.clavicleweightblender[1]->Initialize(kRightClavicleWeightBlenderName, ci.anim);
    ci.claviclerotationblender[1]->Initialize(kRightClavicleRotationBlenderName, ci.anim);

    modelcs->GetST()->SetUseVisibility(ci.model.Component(), 0);
    ci.helmetmodel.Find(gamespace, compid.actor, kHelmetModelName);
    if (ci.helmetmodel.Valid() && cd.Primary())
        modelcs->DeferredAttachModelToJoint(ci.helmetmodel.Component(), ci.model.Component(), ci.jntidx);

    ci.redsetidx = modelcs->LookupSceneSetSet(ci.model.Component(), kRedSceneSetName);
    ci.bluesetidx = modelcs->LookupSceneSetSet(ci.model.Component(), kBlueSceneSetName);
    ci.whitesetidx = modelcs->LookupSceneSetSet(ci.model.Component(), kWhiteSceneSetName);
    if (ci.helmetmodel.Valid())
    {
        ci.redhelmetsetidx = modelcs->LookupSceneSetSet(ci.helmetmodel.Component(), kRedSceneSetName);
        ci.bluehelmetsetidx = modelcs->LookupSceneSetSet(ci.helmetmodel.Component(), kBlueSceneSetName);
        ci.whitehelmetsetidx = modelcs->LookupSceneSetSet(ci.helmetmodel.Component(), kWhiteSceneSetName);
        ci.headsetidx = modelcs->LookupSceneSetSet(ci.helmetmodel.Component(), kHeadSceneSetName);
    }

    ci.orismoothtime = 0.0f;
    ci.bodyspring.SetSmoothTime(ci.orismoothtime);
    ci.bodyspring.Reset(CQuaternion());
    ci.helmetyawspring.SetSmoothTime(kHelmetYawSmoothTimeMin);
    ci.helmetyawspring.Reset(CQuaternion());
    ci.helmetpitchspring.SetSmoothTime(kHelmetPitchSmoothTimeMin);
    ci.helmetpitchspring.Reset(CQuaternion());
    ci.enableorispring = 1;
    ci.onlydospringyaw = 1;

    for (unsigned __int64 i = 0; i < 2; ++i)
    {
        ci.prevattached[i] = 0;
        ci.startingcontactik[i] = CTransfQS();
        ci.lastcontactdelta[i] = CTransfQS();
        ci.startingcontactheight[i] = FLT_MAX;
        ci.startingcontactdist[i] = FLT_MAX;
    }

    CResourceInstanceT<CAnimSetResource> neutralanimset;
    CResourceInstanceT<CAnimSetResource> restneutralanimset;
    CResourceInstanceT<CAnimSetResource> restfd45animset;
    CResourceInstanceT<CAnimSetResource> restfd90animset;
    CResourceInstanceT<CAnimSetResource> restbk45animset;
    CResourceInstanceT<CAnimSetResource> restbk90animset;
    CResourceInstanceT<CAnimSetResource> restlt45animset;
    CResourceInstanceT<CAnimSetResource> restlt90animset;
    CResourceInstanceT<CAnimSetResource> restrt45animset;
    CResourceInstanceT<CAnimSetResource> restrt90animset;
    CResourceInstanceT<CAnimSetResource> minpitchanimset;
    CResourceInstanceT<CAnimSetResource> maxpitchanimset;
    CResourceInstanceT<CAnimSetResource> minyawanimset;
    CResourceInstanceT<CAnimSetResource> maxyawanimset;
    CResourceInstanceT<CAnimSetResource> minrollanimset;
    CResourceInstanceT<CAnimSetResource> maxrollanimset;
    const CAnimData *neutralanim;
    const CAnimData *restneutralanim;
    const CAnimData *restfd45anim;
    const CAnimData *restfd90anim;
    const CAnimData *restbk45anim;
    const CAnimData *restbk90anim;
    const CAnimData *restlt45anim;
    const CAnimData *restlt90anim;
    const CAnimData *restrt45anim;
    const CAnimData *restrt90anim;
    const CAnimData *minpitchanim;
    const CAnimData *maxpitchanim;
    const CAnimData *minyawanim;
    const CAnimData *maxyawanim;
    const CAnimData *minrollanim;
    const CAnimData *maxrollanim;
    RAD_CHECK(LoadPoseAnim(neutralanimset, neutralanim, cd.neutralanim, compid));
    RAD_CHECK(LoadPoseAnim(restneutralanimset, restneutralanim, cd.restneutralanim, compid));
    RAD_CHECK(LoadPoseAnim(restfd45animset, restfd45anim, cd.restfd45anim, compid));
    RAD_CHECK(LoadPoseAnim(restfd90animset, restfd90anim, cd.restfd90anim, compid));
    RAD_CHECK(LoadPoseAnim(restbk45animset, restbk45anim, cd.restbk45anim, compid));
    RAD_CHECK(LoadPoseAnim(restbk90animset, restbk90anim, cd.restbk90anim, compid));
    RAD_CHECK(LoadPoseAnim(restlt45animset, restlt45anim, cd.restlt45anim, compid));
    RAD_CHECK(LoadPoseAnim(restlt90animset, restlt90anim, cd.restlt90anim, compid));
    RAD_CHECK(LoadPoseAnim(restrt45animset, restrt45anim, cd.restrt45anim, compid));
    RAD_CHECK(LoadPoseAnim(restrt90animset, restrt90anim, cd.restrt90anim, compid));
    RAD_CHECK(LoadPoseAnim(minpitchanimset, minpitchanim, cd.minpitchanim, compid));
    RAD_CHECK(LoadPoseAnim(maxpitchanimset, maxpitchanim, cd.maxpitchanim, compid));
    RAD_CHECK(LoadPoseAnim(minyawanimset, minyawanim, cd.minyawanim, compid));
    RAD_CHECK(LoadPoseAnim(maxyawanimset, maxyawanim, cd.maxyawanim, compid));
    RAD_CHECK(LoadPoseAnim(minrollanimset, minrollanim, cd.minrollanim, compid));
    RAD_CHECK(LoadPoseAnim(maxrollanimset, maxrollanim, cd.maxrollanim, compid));

    unsigned __int64 rig = (unsigned __int64)-1;
    for (__int64 i = skel.Rigs().Last(); i >= 0 && rig == (unsigned __int64)-1; --i)
        rig = minpitchanim->rigs.FindKey(skel.Rigs()[i].name);
    const CAnimData::SRig &animrig = minpitchanim->rigs.GetValue(rig);
    unsigned int usagediffs[14];
    for (unsigned __int64 u = 0; u < 14; ++u)
    {
        if (skel.CountUsage(u) > animrig.usagecounts[u])
            usagediffs[u] = uint32_(skel.CountUsage(u)) - animrig.usagecounts[u];
        else
            usagediffs[u] = 0;
    }

    SAnimSampleContext samplectxt;
    samplectxt.interp = eAnimInterpNone;
    samplectxt.utime = 0;
    samplectxt.skeleton = &skel;
    samplectxt.rigidx = rig;
    samplectxt.usagediffs = usagediffs;
    samplectxt.framehints = 0;
    samplectxt.looping = 0;
    minpitchanim->ComputeSamplingInfo(samplectxt);

    SR14BodyConstraintPoses constraintposes;
    constraintposes.bindpose.InitializeAsBindPose(skel);
    CAnimPose temppose;
    CAnimPoseStack posestack;
    posestack.Initialize(skel);
    posestack.Push(1);
    SamplePose(skel, posestack, samplectxt, temppose, neutralanim, ci.neutralpose);
    SamplePose(skel, posestack, samplectxt, temppose, restneutralanim, ci.restneutralpose);
    SamplePose(skel, posestack, samplectxt, temppose, restfd45anim, ci.restfd45pose);
    SamplePose(skel, posestack, samplectxt, temppose, restfd90anim, ci.restfd90pose);
    SamplePose(skel, posestack, samplectxt, temppose, restbk45anim, ci.restbk45pose);
    SamplePose(skel, posestack, samplectxt, temppose, restbk90anim, ci.restbk90pose);
    SamplePose(skel, posestack, samplectxt, temppose, restlt45anim, ci.restlt45pose);
    SamplePose(skel, posestack, samplectxt, temppose, restlt90anim, ci.restlt90pose);
    SamplePose(skel, posestack, samplectxt, temppose, restrt45anim, ci.restrt45pose);
    SamplePose(skel, posestack, samplectxt, temppose, restrt90anim, ci.restrt90pose);
    SamplePose(skel, posestack, samplectxt, temppose, minpitchanim, constraintposes.minpitchpose);
    SamplePose(skel, posestack, samplectxt, temppose, maxpitchanim, constraintposes.maxpitchpose);
    SamplePose(skel, posestack, samplectxt, temppose, minyawanim, constraintposes.minyawpose);
    SamplePose(skel, posestack, samplectxt, temppose, maxyawanim, constraintposes.maxyawpose);
    SamplePose(skel, posestack, samplectxt, temppose, minrollanim, constraintposes.minrollpose);
    SamplePose(skel, posestack, samplectxt, temppose, maxrollanim, constraintposes.maxrollpose);
    posestack.Pop(1);

    ci.flags.Clear(eHasPoseHistory);
    ci.prevpose.Initialize(skel);
    ci.basepose.Initialize(skel);
    ci.basepose.Copy(skel.BindPoseData());
    ci.cachedpose.Initialize(skel);
    ci.cachedpose.Copy(skel.BindPoseData());
    ci.curvelidx = 0;
    ci.jointsmoothfactor = 4.0f;
    ci.restweight = 0.0f;
    ci.restweightvel = 0.0f;
    CMemory::Fill(ci.bufferedvel, 0, sizeof(ci.bufferedvel));

    constraintposes.bindpose.Joint(ci.rightctrljntidx, ci.rightctrltohand);
    constraintposes.bindpose.Joint(ci.leftctrljntidx, ci.leftctrltohand);
    ci.rightctrltohand.Invert();
    ci.leftctrltohand.Invert();

    CTransfQS helmetxf;
    CTransfQS headxf;
    JointObjectSpace(ci.neutralpose, ci.jntidx, helmetxf);
    JointObjectSpace(ci.neutralpose, ci.headjntidx, headxf);
    CTransfQS helmetxfinv = helmetxf;
    helmetxfinv.Invert();
    ci.helmetoffset = headxf;
    ci.helmetoffset.Append(helmetxfinv);

    InitJoint(ci.joints[eNeck2], constraintposes, 0, 1.6f, 0.012f, 0, 1, 1, RAD_SYM("EXP_C1_Neck1"), RAD_SYM("EXP_C1_Neck2"), RAD_SYM("EXP_C1_Head1"), kEmptySymbol);
    InitJoint(ci.joints[eNeck1], constraintposes, 0, 1.5f, 0.012f, 0, 1, 0, RAD_SYM("EXP_C1_Spine3"), RAD_SYM("EXP_C1_Neck1"), RAD_SYM("EXP_C1_Neck2"), kEmptySymbol);
    InitJoint(ci.joints[eSpine3], constraintposes, 2, 1.35f, 0.011f, 0, 1, 0, RAD_SYM("EXP_C1_Spine2"), RAD_SYM("EXP_C1_Spine3"), RAD_SYM("EXP_C1_Neck1"), kEmptySymbol);
    InitJoint(ci.joints[eSpine2], constraintposes, 4, 1.2f, 0.01f, 0, 1, 0, RAD_SYM("EXP_C1_Spine1"), RAD_SYM("EXP_C1_Spine2"), RAD_SYM("EXP_C1_Spine3"), kEmptySymbol);
    InitJoint(ci.joints[eSpine1], constraintposes, 6, 1.1f, 0.009f, 0, 1, 0, RAD_SYM("EXP_C1_Root1"), RAD_SYM("EXP_C1_Spine1"), RAD_SYM("EXP_C1_Spine2"), kEmptySymbol);
    InitJoint(ci.joints[ePelvis1], constraintposes, 8, 1.1f, 0.008f, 1, 0, 0, RAD_SYM("EXP_C1_Root1"), RAD_SYM("EXP_C1_Pelvis1"), RAD_SYM("EXP_C1_Pelvis2"), kEmptySymbol);
    InitJoint(ci.joints[ePelvis2], constraintposes, 12, 1.0f, 0.007f, 1, 0, 0, RAD_SYM("EXP_C1_Pelvis1"), RAD_SYM("EXP_C1_Pelvis2"), RAD_SYM("EXP_L1_Leg1"), RAD_SYM("EXP_R1_Leg1"));
    InitJoint(ci.joints[eLeftLeg1], constraintposes, 14, 0.9f, 0.007f, 1, 0, 0, RAD_SYM("EXP_C1_Pelvis2"), RAD_SYM("EXP_L1_Leg1"), RAD_SYM("EXP_L1_Leg2"), kEmptySymbol);
    InitJoint(ci.joints[eLeftLeg2], constraintposes, 16, 0.55f, 0.006f, 1, 0, 0, RAD_SYM("EXP_L1_Leg1"), RAD_SYM("EXP_L1_Leg2"), RAD_SYM("EXP_L1_Foot1"), kEmptySymbol);
    InitJoint(ci.joints[eLeftFoot1], constraintposes, 18, 0.15f, 0.006f, 1, 0, 0, RAD_SYM("EXP_L1_Leg2"), RAD_SYM("EXP_L1_Foot1"), RAD_SYM("EXP_L1_Toe1"), kEmptySymbol);
    InitJoint(ci.joints[eRightLeg1], constraintposes, 14, 0.9f, 0.007f, 1, 0, 0, RAD_SYM("EXP_C1_Pelvis2"), RAD_SYM("EXP_R1_Leg1"), RAD_SYM("EXP_R1_Leg2"), kEmptySymbol);
    InitJoint(ci.joints[eRightLeg2], constraintposes, 16, 0.55f, 0.006f, 1, 0, 0, RAD_SYM("EXP_R1_Leg1"), RAD_SYM("EXP_R1_Leg2"), RAD_SYM("EXP_R1_Foot1"), kEmptySymbol);
    InitJoint(ci.joints[eRightFoot1], constraintposes, 18, 0.15f, 0.006f, 1, 0, 0, RAD_SYM("EXP_R1_Leg2"), RAD_SYM("EXP_R1_Foot1"), RAD_SYM("EXP_R1_Toe1"), kEmptySymbol);
    SetJointFixup(ci.joints[eLeftLeg1], C3Vector::unity);
    SetJointFixup(ci.joints[eRightLeg1], C3Vector::unity);
    SetJointFixup(ci.joints[eLeftFoot1], C3Vector::unitx);
    SetJointFixup(ci.joints[eRightFoot1], C3Vector::unitx);

    RAD_CHECK(neutralanimset.UnloadAndShutdown());
    RAD_CHECK(restneutralanimset.UnloadAndShutdown());
    RAD_CHECK(restfd45animset.UnloadAndShutdown());
    RAD_CHECK(restfd90animset.UnloadAndShutdown());
    RAD_CHECK(restbk45animset.UnloadAndShutdown());
    RAD_CHECK(restbk90animset.UnloadAndShutdown());
    RAD_CHECK(restlt45animset.UnloadAndShutdown());
    RAD_CHECK(restlt90animset.UnloadAndShutdown());
    RAD_CHECK(restrt45animset.UnloadAndShutdown());
    RAD_CHECK(restrt90animset.UnloadAndShutdown());
    RAD_CHECK(minpitchanimset.UnloadAndShutdown());
    RAD_CHECK(maxpitchanimset.UnloadAndShutdown());
    RAD_CHECK(minyawanimset.UnloadAndShutdown());
    RAD_CHECK(maxyawanimset.UnloadAndShutdown());
    RAD_CHECK(minrollanimset.UnloadAndShutdown());
    RAD_CHECK(maxrollanimset.UnloadAndShutdown());
    CFiber::Suspend(0);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetJointTransform(SCompactPoolHandle hcomp, unsigned int idx) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    const CAnimPose &animpose = animcs->CurrentPose(ci.anim.Component());
    const SAnimPoseData &posedata = animpose.Data();
    return posedata.transforms[idx];
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::RemoveAnimatedRotation(CAnimPose &pose, const SR14BodyCI &ci) const
{
    CTransfQS helmetsyncxf;
    pose.Joint(ci.jntidx, helmetsyncxf);
    helmetsyncxf.R().Identity();
    pose.SetJoint(ci.jntidx, helmetsyncxf);

    CTransfQS zeroxf;
    pose.Joint(ci.zerojntidx, zeroxf);
    zeroxf.R().Identity();
    pose.SetJoint(ci.zerojntidx, zeroxf);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::TranslateToHead(CAnimPose &pose, const SR14BodyCI &ci) const
{
    CTransfQS helmetsyncxf;
    JointObjectSpace(pose, ci.jntidx, helmetsyncxf);
    CTransfQS headxf;
    JointObjectSpace(pose, ci.headjntidx, headxf);

    C3Vector headpos = headxf.T();
    C3Vector tgtheadpos = ci.helmetoffset.T() * helmetsyncxf.R();
    C3Vector offset = tgtheadpos - headpos;

    CTransfQS rootxf;
    pose.Joint(ci.rootjntidx, rootxf);
    rootxf.T() += offset;
    pose.SetJoint(ci.rootjntidx, rootxf);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::ReposeToHead(CAnimPose &pose, const SR14BodyCI &ci) const
{
    CTransfQS headxf;
    JointObjectSpace(pose, ci.headjntidx, headxf);
    CTransfQS headxfinv = headxf;
    headxfinv.Invert();

    CTransfQS rootxf;
    pose.Joint(ci.rootjntidx, rootxf);
    CTransfQS newrootxf = rootxf;
    newrootxf.Append(headxfinv);
    newrootxf.Append(ci.helmetoffset);
    newrootxf.R().Normalize();
    pose.SetJoint(ci.rootjntidx, newrootxf);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::InitJoint(SR14BodyJoint &joint, const SR14BodyConstraintPoses &poses, unsigned int framedelay, float height, float smoothtime, unsigned int flipvel, unsigned int reposetohead, unsigned int restposeonly, CSymbol64 parentname, CSymbol64 name, CSymbol64 childname, CSymbol64 childbname)
{
    const CSkeletonData &skel = poses.minpitchpose.Skeleton();
    joint.spring.Reset(CQuaternion());
    joint.prevworldrot.Identity();
    joint.parentidx = skel.JointLookup(parentname);
    joint.idx = skel.JointLookup(name);
    joint.childidx = skel.JointLookup(childname);
    joint.childbidx = childbname != kEmptySymbol ? skel.JointLookup(childbname) : -1;
    joint.framedelay = framedelay;
    joint.height = height;
    joint.smoothtime = smoothtime;
    joint.flags = CFlagsT<unsigned int, 1>(0);
    joint.flags.SetTo(eFlipVel, flipvel);
    joint.flags.SetTo(eReposeToHead, reposetohead);
    joint.flags.SetTo(eRestPoseOnly, restposeonly);

    CTransfQ xfbind;
    poses.bindpose.Joint(joint.idx, xfbind);
    joint.bindrot = xfbind.R();
    CQuaternion bindrotinv = joint.bindrot.Conjugate();

    CTransfQ minpitch;
    CTransfQ maxpitch;
    CTransfQ minyaw;
    CTransfQ maxyaw;
    CTransfQ minroll;
    CTransfQ maxroll;
    poses.minpitchpose.Joint(joint.idx, minpitch);
    poses.maxpitchpose.Joint(joint.idx, maxpitch);
    poses.minyawpose.Joint(joint.idx, minyaw);
    poses.maxyawpose.Joint(joint.idx, maxyaw);
    poses.minrollpose.Joint(joint.idx, minroll);
    poses.maxrollpose.Joint(joint.idx, maxroll);

    minpitch.R() = bindrotinv * minpitch.R();
    maxpitch.R() = bindrotinv * maxpitch.R();
    minyaw.R() = bindrotinv * minyaw.R();
    maxyaw.R() = bindrotinv * maxyaw.R();
    minroll.R() = bindrotinv * minroll.R();
    maxroll.R() = bindrotinv * maxroll.R();

    CQuaternion maxdeltapitch = minpitch.R().Conjugate() * maxpitch.R();
    if (maxdeltapitch.w < 0.0f)
        maxdeltapitch = CQuaternion(-maxdeltapitch);
    CQuaternion maxdeltayaw = minyaw.R().Conjugate() * maxyaw.R();
    if (maxdeltayaw.w < 0.0f)
        maxdeltayaw = CQuaternion(-maxdeltayaw);
    CQuaternion maxdeltaroll = minroll.R().Conjugate() * maxroll.R();
    if (maxdeltaroll.w < 0.0f)
        maxdeltaroll = CQuaternion(-maxdeltaroll);

    float maxpitchangle, maxyawangle, maxrollangle;
    C3Vector maxpitchaxis(0.0f);
    maxdeltapitch.ToAngleAxis(maxpitchangle, maxpitchaxis);
    C3Vector maxyawaxis(0.0f);
    maxdeltayaw.ToAngleAxis(maxyawangle, maxyawaxis);
    C3Vector maxrollaxis(0.0f);
    maxdeltaroll.ToAngleAxis(maxrollangle, maxrollaxis);

    if (maxpitchangle < 1.1920929e-07f)
    {
        if (CMath::FuzzyCmpEQ(CMath::Abs(C3Vector::Dot(maxyawaxis, maxrollaxis)), 1.0f, 4.76837158e-07f))
        {
            if (CMath::FuzzyCmpEQ(CMath::Abs(maxyawaxis.x), 1.0f, 4.76837158e-07f))
                maxrollaxis = C3Vector::unity;
            else
                maxrollaxis = C3Vector::Cross(maxyawaxis, C3Vector::unitx).Normalized();
        }
        maxpitchaxis = C3Vector::Cross(maxyawaxis, maxrollaxis).Normalized();
    }
    if (maxyawangle < 1.1920929e-07f)
    {
        if (CMath::FuzzyCmpEQ(CMath::Abs(C3Vector::Dot(maxpitchaxis, maxrollaxis)), 1.0f, 4.76837158e-07f))
        {
            if (CMath::FuzzyCmpEQ(CMath::Abs(maxpitchaxis.x), 1.0f, 4.76837158e-07f))
                maxrollaxis = C3Vector::unity;
            else
                maxrollaxis = C3Vector::Cross(maxpitchaxis, C3Vector::unitx).Normalized();
        }
        maxyawaxis = C3Vector::Cross(maxpitchaxis, maxrollaxis).Normalized();
    }
    if (maxrollangle < 1.1920929e-07f)
    {
        if (CMath::FuzzyCmpEQ(CMath::Abs(C3Vector::Dot(maxpitchaxis, maxyawaxis)), 1.0f, 4.76837158e-07f))
        {
            if (CMath::FuzzyCmpEQ(CMath::Abs(maxpitchaxis.x), 1.0f, 4.76837158e-07f))
                maxyawaxis = C3Vector::unity;
            else
                maxyawaxis = C3Vector::Cross(maxpitchaxis, C3Vector::unitx).Normalized();
        }
        maxrollaxis = C3Vector::Cross(maxpitchaxis, maxyawaxis).Normalized();
    }

    if (CMath::FuzzyCmpGE(maxdeltayaw.w, 1.0f, 4.76837158e-07f) && CMath::FuzzyCmpGE(maxdeltaroll.w, 1.0f, 4.76837158e-07f))
    {
        joint.flags.Set(eSingleAxisConstraint);
    }
    else if (CMath::FuzzyCmpGE(maxdeltapitch.w, 1.0f, 4.76837158e-07f) && CMath::FuzzyCmpGE(maxdeltaroll.w, 1.0f, 4.76837158e-07f))
    {
        joint.flags.Set(eSingleAxisConstraint);
        swap(minpitch, minyaw);
        swap(maxdeltapitch, maxdeltayaw);
        swap(maxpitchaxis, maxyawaxis);
    }
    else if (CMath::FuzzyCmpGE(maxdeltapitch.w, 1.0f, 4.76837158e-07f) && CMath::FuzzyCmpGE(maxdeltayaw.w, 1.0f, 4.76837158e-07f))
    {
        joint.flags.Set(eSingleAxisConstraint);
        swap(minpitch, minroll);
        swap(maxdeltapitch, maxdeltaroll);
        swap(maxpitchaxis, maxrollaxis);
    }

    joint.minpitch = minpitch.R();
    joint.maxdeltapitch = maxdeltapitch;
    joint.pitchaxis = maxpitchaxis;
    joint.minyaw = minyaw.R();
    joint.maxdeltayaw = maxdeltayaw;
    joint.yawaxis = maxyawaxis;
    joint.minroll = minroll.R();
    joint.maxdeltaroll = maxdeltaroll;
    joint.rollaxis = maxrollaxis;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetJointFixup(SR14BodyJoint &joint, const C3Vector &axis)
{
    joint.flags.Set(eUseFixup);
    joint.fixupaxis = axis;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::ResetJoint(SR14BodyJoint &joint, const CAnimPose &pose)
{
    CTransfQ xfjoint(C3Vector(0.0f), CQuaternion(), 1.0f);
    pose.Joint(joint.idx, xfjoint);
    joint.spring.Reset(xfjoint.R());
    joint.prevworldrot.Identity();
}
}}

namespace NRadEngine {
namespace NRadGame {
void ConstrainRotationSingleAxis(CQuaternion &rot, const CQuaternion &minrot, const CQuaternion &maxdeltarot, const C3Vector &maxdeltarotaxis)
{
    CQuaternion deltarot = minrot.Conjugate() * rot;
    deltarot = deltarot.Twist(maxdeltarotaxis);
    if (deltarot.w < 0.0f)
        deltarot = CQuaternion(-deltarot);
    if (C3Vector::Dot(C3Vector(deltarot.x, deltarot.y, deltarot.z), maxdeltarotaxis) < 0.0f)
        deltarot.Identity();
    else if (deltarot.w < maxdeltarot.w)
        deltarot = maxdeltarot;
    rot = deltarot * minrot;
    rot.Normalize();
}
}
}

namespace NRadEngine { namespace NRadGame {
void ConstrainRotation(CQuaternion &rot, const CQuaternion &minrot, const CQuaternion &maxdeltarot, const C3Vector &maxdeltarotaxis)
{
    CQuaternion deltarot = minrot.Conjugate() * rot;
    deltarot = deltarot.Twist(maxdeltarotaxis);
    if (deltarot.w < 0.0f)
        deltarot = CQuaternion(-deltarot.w, -deltarot.x, -deltarot.y, -deltarot.z);
    rot = (deltarot * minrot).Conjugate() * rot;
    if (C3Vector::Dot(C3Vector(deltarot.x, deltarot.y, deltarot.z), maxdeltarotaxis) < 0.0f)
        deltarot.Identity();
    else if (deltarot.w < maxdeltarot.w)
        deltarot = maxdeltarot;
    rot = (deltarot * minrot) * rot;
    rot.Normalize();
}
}}

namespace NRadEngine { namespace NRadGame {
void ConstrainRotation(CQuaternion &, const CQuaternion &, const CQuaternion &, const C3Vector &);
void ConstrainRotationSingleAxis(CQuaternion &, const CQuaternion &, const CQuaternion &, const C3Vector &);
void CR14BodyCS::ConstrainJoint(SR14BodyJoint &joint, CQuaternion &rot)
{
    rot = (joint.bindrot.Conjugate() * rot).Normalized();
    if (joint.flags.True(8))
        ConstrainRotationSingleAxis(rot, joint.minpitch, joint.maxdeltapitch, joint.pitchaxis);
    else
    {
        ConstrainRotation(rot, joint.minpitch, joint.maxdeltapitch, joint.pitchaxis);
        ConstrainRotation(rot, joint.minyaw, joint.maxdeltayaw, joint.yawaxis);
        ConstrainRotation(rot, joint.minroll, joint.maxdeltaroll, joint.rollaxis);
    }
    rot = (joint.bindrot * rot).Normalized();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdateJoint(SR14BodyJoint &joint, CAnimPose &pose, const CQuaternion &toobjectrot, SR14BodyCI &ci, float dt)
{
    const float kMinVel = 0.01f;
    unsigned __int64 velidx = (ci.curvelidx + joint.framedelay) % 20;
    C3Vector vel = ci.bufferedvel[velidx] * toobjectrot;
    float velmag = vel.Mag();
    C3Vector veldir = C3Vector::zero;
    if (velmag > FLT_EPSILON)
        veldir = vel / velmag;

    CTransfQ prevxfjoint;
    CTransfQ xfparentobject;
    CTransfQ xfjoint;
    CTransfQ xfchildjoint;
    ci.prevpose.Joint(joint.idx, prevxfjoint);
    JointObjectSpace(pose, joint.parentidx, xfparentobject);
    pose.Joint(joint.idx, xfjoint);
    pose.Joint(joint.childidx, xfchildjoint);

    if (ci.flags.True(eHasPoseHistory))
    {
        CQuaternion parentspacerot = xfparentobject.R().Conjugate() * (toobjectrot * joint.prevworldrot).Normalized();
        CQuaternion counterrot;
        if (joint.flags.True(eReposeToHead))
        {
            counterrot = xfjoint.R() * parentspacerot.Conjugate();
            counterrot.Normalize();
        }
        else
        {
            float kCounterRotPercent = 0.5f;
            counterrot = (parentspacerot * xfjoint.R().Conjugate()).Normalized();
            counterrot = CQuaternion::Slerp(kCounterRotPercent, counterrot, CQuaternion::identity);
            counterrot.Normalize();
        }

        CQuaternion counteredrot = counterrot * joint.spring.Current();
        ConstrainJoint(joint, counteredrot);
        counteredrot.Normalize();
        joint.spring.SetGoal(counteredrot);
        joint.spring.ResetCurrent();

        counteredrot = counterrot * prevxfjoint.R();
        ConstrainJoint(joint, counteredrot);
        counteredrot.Normalize();
        prevxfjoint.R() = counteredrot;
    }

    CTransfQ xfobject;
    JointObjectSpace(pose, joint.idx, xfobject);
    joint.prevworldrot = toobjectrot.Conjugate() * xfobject.R();

    if (velmag < kMinVel)
    {
        CTransfQS restxf;
        ci.restneutralpose.Joint(joint.idx, restxf);
        if (ci.minrestyweight > FLT_EPSILON)
        {
            CTransfQS fdrestxf;
            ci.restfd90pose.Joint(joint.idx, fdrestxf);
            restxf.R() = CQuaternion::Slerp(ci.minrestyweight, restxf.R(), fdrestxf.R());
        }
        CQuaternion newrot = prevxfjoint.R();
        newrot = CQuaternion::Slerp(ci.restweight, newrot, restxf.R());
        newrot.Normalize();
        xfjoint.R() = newrot;
        pose.SetJoint(joint.idx, xfjoint);
        if (joint.flags.True(eReposeToHead))
        {
            ReposeToHead(pose, ci);
            JointObjectSpace(pose, joint.idx, xfobject);
            joint.prevworldrot = toobjectrot.Conjugate() * xfobject.R();
        }
        return;
    }

    C3Vector bonedir = xfchildjoint.T().Normalized();
    if (joint.childbidx != -1)
    {
        CTransfQ xfchildjointb;
        pose.Joint(joint.childbidx, xfchildjointb);
        bonedir = ((bonedir + xfchildjointb.T().Normalized()) * 0.5f).Normalized();
    }
    C3Vector bonevel = veldir * xfparentobject.R().Conjugate();
    bonevel.Normalize();
    CQuaternion newrot;
    if (joint.flags.False(eFlipVel))
        newrot = CQuaternion(bonevel, bonedir);
    else
        newrot = CQuaternion(bonedir, -bonevel);
    if (joint.flags.True(eUseFixup))
    {
        C3Vector poseref = C3Vector::Cross(joint.fixupaxis * xfjoint.R(), bonevel).Normalized();
        C3Vector newref = C3Vector::Cross(joint.fixupaxis * newrot, bonevel).Normalized();
        CQuaternion fixuprot(newref, poseref);
        fixuprot.Normalize();
        newrot = (fixuprot * newrot).Normalized();
    }
    ConstrainJoint(joint, newrot);

    float dist = 0.0f;
    if (ci.flags.True(eHasPoseHistory))
    {
        C3Vector parentworldpos = xfparentobject.T() * ci.modeltransform;
        C3Vector parentdelta = parentworldpos - joint.prevparentworldpos;
        dist = parentdelta.Mag();

        CTransfQ prevxfobject;
        CTransfQ prevxfchildobject;
        JointObjectSpace(ci.prevpose, joint.idx, prevxfobject);
        JointObjectSpace(ci.prevpose, joint.childidx, prevxfchildobject);
        C3Vector tochilddir = prevxfchildobject.T() - prevxfobject.T();
        float tochilddirmag = tochilddir.Mag();
        if (tochilddirmag > FLT_EPSILON)
        {
            tochilddir /= tochilddirmag;
            if (joint.flags.True(eFlipVel))
                tochilddir = -tochilddir;
            float cosvel = CMath::Clamp(C3Vector::Dot(tochilddir, veldir), -1.0f, 1.0f);
            float sinvel = CMath::Sqrt(1.0f - CMath::Square(cosvel));
            dist *= sinvel;
        }
        joint.prevparentworldpos = parentworldpos;
    }

    float hangle = CMath::ArcTan2(dist, joint.height) * 0.5f;
    float sinhangle;
    float coshangle;
    CMath::SinCos(hangle, sinhangle, coshangle);
    CQuaternion deltarot = newrot * prevxfjoint.R().Conjugate();
    if (deltarot.w < 0.0f)
        deltarot = CQuaternion(-deltarot);
    if (deltarot.w < coshangle)
    {
        C3Vector deltaaxis = deltarot.VectorPart();
        deltaaxis = deltaaxis * sinhangle / deltaaxis.Mag();
        deltarot.SetRealPart(coshangle);
        deltarot.SetVectorPart(deltaaxis);
        deltarot.Normalize();
    }
    newrot = (deltarot * prevxfjoint.R()).Normalized();

    joint.spring.SetGoal(newrot);
    joint.spring.SetSmoothTime(joint.smoothtime * ci.jointsmoothfactor);
    joint.spring.TimeStep(dt);
    newrot = joint.spring.Current();
    if (joint.flags.True(eRestPoseOnly))
        newrot = prevxfjoint.R();

    CTransfQS restneutralxf;
    ci.restneutralpose.Joint(joint.idx, restneutralxf);
    CQuaternion restrot = restneutralxf.R();
    float yweight = 1.0f;
    if (veldir.y >= 0.0f)
        yweight = 1.0f - veldir.y;
    if (velmag < 1.0f)
        yweight *= velmag;
    if (yweight < ci.minrestyweight)
        yweight = ci.minrestyweight;
    float veldirxz = CMath::Abs(veldir.x) + CMath::Abs(veldir.z);
    if (veldirxz > FLT_EPSILON && yweight > FLT_EPSILON)
    {
        float zweight = CMath::Abs(veldir.z) / veldirxz;
        CTransfQS restzxfa;
        CTransfQS restzxfb;
        CTransfQS restxxfa;
        CTransfQS restxxfb;
        if (yweight > 0.5f)
        {
            yweight = (yweight - 0.5f) * 2.0f;
            if (veldir.z > 0.0f)
            {
                ci.restfd45pose.Joint(joint.idx, restzxfa);
                ci.restfd90pose.Joint(joint.idx, restzxfb);
            }
            else
            {
                ci.restneutralpose.Joint(joint.idx, restzxfa);
                ci.restbk45pose.Joint(joint.idx, restzxfb);
            }
            if (veldir.x > 0.0f)
            {
                ci.restlt45pose.Joint(joint.idx, restxxfa);
                ci.restlt90pose.Joint(joint.idx, restxxfb);
            }
            else
            {
                ci.restrt45pose.Joint(joint.idx, restxxfa);
                ci.restrt90pose.Joint(joint.idx, restxxfb);
            }
        }
        else
        {
            yweight *= 2.0f;
            if (veldir.z > 0.0f)
            {
                ci.restneutralpose.Joint(joint.idx, restzxfa);
                ci.restfd45pose.Joint(joint.idx, restzxfb);
            }
            else
            {
                ci.restneutralpose.Joint(joint.idx, restzxfa);
                ci.restneutralpose.Joint(joint.idx, restzxfb);
            }
            if (veldir.x > 0.0f)
            {
                ci.restneutralpose.Joint(joint.idx, restxxfa);
                ci.restlt45pose.Joint(joint.idx, restxxfb);
            }
            else
            {
                ci.restneutralpose.Joint(joint.idx, restxxfa);
                ci.restrt45pose.Joint(joint.idx, restxxfb);
            }
        }
        CQuaternion xrestrot = CQuaternion::Slerp(yweight, restxxfa.R(), restxxfb.R());
        CQuaternion zrestrot = CQuaternion::Slerp(yweight, restzxfa.R(), restzxfb.R());
        restrot = CQuaternion::Slerp(zweight, xrestrot, zrestrot);
        if (ci.minrestyweight > FLT_EPSILON && velmag < 1.0f)
        {
            CTransfQS fdrestxf;
            ci.restfd90pose.Joint(joint.idx, fdrestxf);
            restrot = CQuaternion::Slerp(ci.minrestyweight * (1.0f - velmag), restrot, fdrestxf.R());
        }
        restrot.Normalize();
    }

    newrot = CQuaternion::Slerp(ci.restweight, newrot, restrot);
    newrot.Normalize();
    xfjoint.R() = newrot;
    pose.SetJoint(joint.idx, xfjoint);
    if (joint.flags.True(eReposeToHead))
    {
        ReposeToHead(pose, ci);
        JointObjectSpace(pose, joint.idx, xfobject);
        joint.prevworldrot = toobjectrot.Conjugate() * xfobject.R();
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::ApplyProceduralJoint(SR14BodyJoint &joint, CAnimPose &pose, const CAnimPose &proceduralpose, SR14BodyCI &ci)
{
    CTransfQS xf;
    CTransfQS proceduralxf;
    CTransfQS neutralxf;
    pose.Joint(joint.idx, xf);
    proceduralpose.Joint(joint.idx, proceduralxf);
    ci.neutralpose.Joint(joint.idx, neutralxf);

    CQuaternion animrotdelta = xf.R() * neutralxf.R().Conjugate();
    CQuaternion newrot = animrotdelta * proceduralxf.R();
    ConstrainJoint(joint, newrot);
    xf.R() = newrot;
    pose.SetJoint(joint.idx, xf);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::OnComponentRecycled(SCompactPoolHandle cmpt) {
    NRadGame::SR14BodyCI &ci = components.Get(cmpt);
    ci.anim.comp.generation++;
    ci.model.comp.generation++;
    ci.helmetmodel.comp.generation++;
    ci.phys.comp.generation++;
    ci.flags = CFlagsT<unsigned int, 1>(0);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdateHelmetSpring(CSpringQ &spring, const CQuaternion &goal, float maxdelta, float minsmoothtime, float maxsmoothtime, unsigned int maxisdeadzone, float dt)
{
    CQuaternion current = spring.Current();
    CQuaternion goaldelta = current.Inverse() * goal;
    float deltaangle;
    C3Vector deltaaxis(0.0f);
    goaldelta.ToAngleAxis(deltaangle, deltaaxis);
    if (CMath::Abs(deltaangle) > maxdelta)
    {
        float offset = CMath::Abs(deltaangle) - maxdelta;
        offset *= CMath::Sign(deltaangle);
        CQuaternion offsetrot;
        offsetrot.FromAngleAxis(offset, deltaaxis);
        current = current * offsetrot;
        spring.SetGoal(current);
        spring.ResetCurrent();
        spring.SetGoal(goal);
        spring.SetSmoothTime(maxsmoothtime);
    }
    else
    {
        float pct = CMath::Abs(deltaangle) / maxdelta;
        spring.SetSmoothTime(CMath::Lerp(pct, minsmoothtime, maxsmoothtime));
    }
    if (!maxisdeadzone)
        spring.SetGoal(goal);
    spring.TimeStep(dt);
}
}
}

namespace NRadEngine {
extern const float kHelmetYawFollowBodyPercent;
extern const float kHelmetPitchFollowBodyPercent;
extern const float kHelmetYawMaxOffset;
extern const float kHelmetYawSmoothTimeMin;
extern const float kHelmetYawSmoothTimeMax;
extern const unsigned __int64 kHelmetYaxMaxIsDeadzone;
extern const float kHelmetPitchMaxOffset;
extern const float kHelmetPitchSmoothTimeMin;
extern const float kHelmetPitchSmoothTimeMax;
namespace NRadGame {
CQuaternion CR14BodyCS::UpdateHelmetFacing(SCompactPoolHandle hcomp, const CQuaternion &headrotlocal, float dt)
{
    SR14BodyCI &ci = components.Get(hcomp);
    C3Vector headdir = headrotlocal.LeftMultUnitX() * -1.0f;
    headdir = C3Vector::unity.Cross(headdir);
    headdir.y = 0.0f;
    headdir.Normalize();
    float ang = C3Vector::AngleBetween(headdir, C3Vector::unitz);
    if (headdir.Cross(C3Vector::unitz).y < 0.0f)
        ang *= -1.0f;

    CQuaternion helmetyawgoal;
    helmetyawgoal.FromAngleAxis(ang, C3Vector::unity);
    helmetyawgoal = helmetyawgoal.Inverse();
    CQuaternion helmetpitchgoal = helmetyawgoal.Inverse() * headrotlocal;

    if (kHelmetYawFollowBodyPercent > 1.1920929e-07f)
        helmetyawgoal = CQuaternion::Slerp(kHelmetYawFollowBodyPercent, helmetyawgoal, ci.bodyspring.Goal().Inverse());
    if (kHelmetPitchFollowBodyPercent > 1.1920929e-07f)
    {
        CQuaternion identity;
        identity.Identity();
        helmetpitchgoal = CQuaternion::Slerp(kHelmetPitchFollowBodyPercent, helmetpitchgoal, identity);
    }

    UpdateHelmetSpring(ci.helmetyawspring, helmetyawgoal, kHelmetYawMaxOffset * 0.0174532924f, kHelmetYawSmoothTimeMin, kHelmetYawSmoothTimeMax, kHelmetYaxMaxIsDeadzone == 1, dt);
    UpdateHelmetSpring(ci.helmetpitchspring, helmetpitchgoal, kHelmetPitchMaxOffset * 0.0174532924f, kHelmetPitchSmoothTimeMin, kHelmetPitchSmoothTimeMax, 0, dt);
    return ci.helmetyawspring.Current() * ci.helmetpitchspring.Current();
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kGripPropSyncExtraFrames;
extern const unsigned __int64 kGripAnimStartBlendFrames;
extern const float kGripAnimStartSmoothIn;
extern const float kGripAnimStartSmoothOut;
extern const unsigned __int64 kGripAnimStopBlendFrames;
extern const float kGripAnimStopSmoothIn;
extern const float kGripAnimStopSmoothOut;
extern const unsigned __int64 kGripIKStartBlendFrames;
extern const float kGripIKStartSmoothIn;
extern const float kGripIKStartSmoothOut;
extern const unsigned __int64 kGripIKStopBlendFrames;
extern const float kGripIKStopSmoothIn;
extern const float kGripIKStopSmoothOut;
extern const unsigned __int64 kFingerIKStartBlendFrames;
extern const float kFingerIKStartSmoothIn;
extern const float kFingerIKStartSmoothOut;
extern const unsigned __int64 kFingerIKStopBlendFrames;
extern const float kFingerIKStopSmoothIn;
extern const float kFingerIKStopSmoothOut;
extern const unsigned __int64 kLockGripRotation;
extern const unsigned __int64 kLockPalmGripHeight;
extern const unsigned __int64 kLockPalmGripDist;
extern const float kPlanePalmOriSyncPercent;
extern const float kPlanePalmOriMaxPalmAngle;
extern const float kPlanePalmHeightSyncPercent;
extern const float kEdgeSyncMinBendAngle;
extern const float kEdgeSyncMaxBendAngle;
extern const float kMaxPlanePalmHeight;
extern const float kMaxEdgePalmHeight;
extern const float kMinPlanePalmHeight;
extern const float kMinEdgePalmHeight;
extern const float kMaxPlanePalmDistance;
namespace NRadGame {
void CR14BodyCS::UpdateHandGrabIK(SCompactPoolHandle hcomp, EArm arm, const CTransfQS &finalhand, const CTransfQS &effectortrans, unsigned int handattached, const SR14GripSurfaceEstimate &surface)
{
    SR14BodyCI &ci = components.Get(hcomp);
    CTransfQS contact;
    if (handattached)
    {
        contact.SetT(surface.planepoint);
        if (surface.planenormal.Dot(C3Vector::unity) < -0.999999523f)
            contact.R() = CQuaternion::QFromAngleAxis(3.14159274f, C3Vector::unitx);
        else
            contact.R() = CQuaternion(C3Vector::unity, surface.planenormal);
    }
    CTransfQS modeltrans = ToLocal(hcomp);
    modeltrans.Invert();
    CQuaternion orienttosurface;
    EIKBlends ikblend = arm == eLeftArm ? eLHandToWorldIK : eRHandToWorldIK;
    unsigned int firstrun = 0;

    unsigned __int64 extrablend = 0;
    CPhBody *grippedbody = surface.bodytarget.ResolveBody();
    if (grippedbody && grippedbody->BodyType().True(2))
        extrablend = kGripPropSyncExtraFrames;

    if (handattached != ci.prevattached[arm])
    {
        if (handattached)
        {
            CSymbol64 attachedanim = arm == eLeftArm ? kLeftHandGripPlaneAnimName : kRightHandGripPlaneAnimName;
            CSymbol64 attachedanimset = arm == eLeftArm ? kLeftHandGripPlaneAnimSetName : kRightHandGripPlaneAnimSetName;
            STransitionParms trans((kGripAnimStartBlendFrames + extrablend) * 11111);
            trans.smoothin = kGripAnimStartSmoothIn;
            trans.smoothout = kGripAnimStartSmoothOut;
            PlayGripAnim(hcomp, attachedanimset, attachedanim, gamespace->LevelName(), arm == eLeftArm, trans);
            firstrun = 1;
        }
        else
        {
            STransitionParms trans(kGripAnimStopBlendFrames * 11111);
            trans.smoothin = kGripAnimStopSmoothIn;
            trans.smoothout = kGripAnimStopSmoothOut;
            PlayDefaultGripAnim(hcomp, arm == eLeftArm, trans);
        }
    }

    if (handattached)
    {
        CTransfQ ikJoint(effectortrans);
        contact.Append(modeltrans);

        C3Vector surfacey = contact.R().LeftMultUnitY() * -1.0f;
        if (arm == eLeftArm)
            surfacey *= -1.0f;
        surfacey.Normalize();
        CQuaternion orienttosurface1(ikJoint.R().LeftMultUnitY().Normalized(), surfacey.Normalized());
        CQuaternion orienttosurface2(ikJoint.R().LeftMultUnitY().Normalized(), surfacey.Normalized() * -1.0f);
        CQuaternion extraSpin2 = CQuaternion::QFromAngleAxis(3.14159274f, ikJoint.R().LeftMultUnitX().Normalized());
        float flipPct = ikJoint.R().LeftMultUnitY().Dot(surfacey);
        if (flipPct > 0.0f)
            flipPct = 0.0f;
        else
            flipPct *= -1.0f;
        orienttosurface = CQuaternion::Slerp(flipPct, orienttosurface1, orienttosurface2 * extraSpin2).Normalized();
        if (firstrun || !kLockGripRotation)
        {
            ikJoint.R() = orienttosurface * ikJoint.R();
            ikJoint.T() = contact.T();
            ci.startingcontactik[arm] = CTransfQS(ikJoint);
        }
        else
        {
            ikJoint.SetT(contact.T());
            ikJoint.SetR(ci.startingcontactik[arm].R());
        }

        C3Vector palmoffset(-0.0250000004f, -0.0299999993f, -0.0199999996f);
        if (arm == eLeftArm)
            palmoffset.x *= -1.0f;
        CTransfQ palm;
        palm.SetT(palmoffset);
        palm.SetR(CQuaternion());
        palm.Append(CTransfQ(finalhand));
        palm.Append(CTransfQ(modeltrans));
        CQuaternion startingRot = ikJoint.R();
        C3Vector syncIKPos = ikJoint.T();

        CTransfQ handFromController(effectortrans);
        CTransfQ sourceIKJoint = arm == eRightArm ? GetRightHandIKJoint(hcomp) : GetLeftHandIKJoint(hcomp);
        CTransfQ handJoint = arm == eRightArm ? GetRightHandJoint(hcomp) : GetLeftHandJoint(hcomp);
        CTransfQ controllerHandInverse = handFromController.Inverse();
        CTransfQ handToPalm = palm;
        handToPalm.Append(controllerHandInverse);
        CTransfQ handJointInverse = handJoint.Inverse();
        CTransfQ handToIKJoint = sourceIKJoint;
        handToIKJoint.Append(handJointInverse);
        CTransfQ ikJointInverse = sourceIKJoint.Inverse();
        CTransfQ ikJointToHand = handJoint;
        ikJointToHand.Append(ikJointInverse);
        CTransfQ targetIKJoint = handToIKJoint;
        targetIKJoint.Append(handFromController);

        targetIKJoint.R() = CQuaternion::Slerp(kPlanePalmOriSyncPercent, startingRot, targetIKJoint.R());
        float maxpalmangle = kPlanePalmOriMaxPalmAngle * 0.0174532924f;
        CQuaternion deltaRotation = targetIKJoint.R() * startingRot.Inverse();
        float deltaAngle;
        C3Vector deltaAxis(0.0f);
        deltaRotation.ToAngleAxis(deltaAngle, deltaAxis);
        if (CMath::Abs(deltaAngle) > maxpalmangle)
        {
            deltaRotation.FromAngleAxis(maxpalmangle * CMath::Sign(deltaAngle), deltaAxis);
            targetIKJoint.R() = deltaRotation * startingRot;
        }
        CTransfQ finalHand = ikJointToHand;
        finalHand.Append(targetIKJoint);
        CTransfQ finalPalm = handToPalm;
        finalPalm.Append(finalHand);
        ikJoint = targetIKJoint;
        C3Vector adjustedIKPos = ikJoint.T() + (palm.T() - finalPalm.T());

        C3Vector planenormal = contact.R().LeftMultUnitY();
        float adjustedIKHeight = (adjustedIKPos - contact.T()).Dot(planenormal);
        float syncIKPosHeight = (syncIKPos - contact.T()).Dot(planenormal);
        float finalheight = CMath::Lerp(kPlanePalmHeightSyncPercent, syncIKPosHeight, adjustedIKHeight);
        CPhBody *samplebody = surface.bodytarget.ResolveBody();
        unsigned int validsample = samplebody && surface.samplept.type != CPhSamplePoint::eInvalid;
        unsigned int onedge = validsample && surface.samplept.type == CPhSamplePoint::eEdge;
        float edgepct = 0.0f;
        if (onedge)
        {
            const CPhEdge &curredge = samplebody->Geo().Full().edges[surface.samplept.feature];
            float bend = CMath::Min(3.14159274f - curredge.bend, curredge.bend);
            if (bend > kEdgeSyncMinBendAngle * 0.0174532924f)
            {
                float maxblendlen = (kEdgeSyncMaxBendAngle - kEdgeSyncMinBendAngle) * 0.0174532924f;
                float bendpct = 1.0f;
                if (maxblendlen > 9.53674316e-07f)
                    bendpct = (bend - kEdgeSyncMinBendAngle * 0.0174532924f) / maxblendlen;
                bendpct = CMath::Clamp(bendpct, 0.0f, 1.0f);
                edgepct = bendpct;
            }
        }
        float maxheight = CMath::Lerp(edgepct, kMaxPlanePalmHeight, kMaxEdgePalmHeight);
        if (!firstrun && kLockPalmGripHeight)
            maxheight = CMath::Min(maxheight, ci.startingcontactheight[arm]);
        float minheight = CMath::Lerp(edgepct, kMinPlanePalmHeight, kMinEdgePalmHeight);
        finalheight = CMath::Max(finalheight, minheight);
        finalheight = CMath::Min(finalheight, maxheight + syncIKPosHeight);
        if (firstrun)
            ci.startingcontactheight[arm] = finalheight - syncIKPosHeight;
        finalheight += contact.T().Dot(planenormal);
        C3Vector finalHeightPos = finalheight * planenormal;

        C3Vector adjustedIKPosOnPlane = adjustedIKPos - adjustedIKPos.Dot(planenormal) * planenormal;
        C3Vector syncIKPosOnPlane = syncIKPos - syncIKPos.Dot(planenormal) * planenormal;
        float distonplane = (adjustedIKPosOnPlane - syncIKPosOnPlane).Mag();
        if (distonplane > 9.53674316e-07f)
        {
            float maxpalmdist = kMaxPlanePalmDistance;
            if (!firstrun && kLockPalmGripDist)
                maxpalmdist = CMath::Min(maxpalmdist, ci.startingcontactdist[arm]);
            distonplane = CMath::Min(distonplane, maxpalmdist);
            adjustedIKPosOnPlane = syncIKPosOnPlane + distonplane * (adjustedIKPosOnPlane - syncIKPosOnPlane).Normalized();
        }
        if (firstrun)
            ci.startingcontactdist[arm] = distonplane;
        ikJoint.T() = adjustedIKPosOnPlane + finalHeightPos;

        SetIKEffector(hcomp, ikblend, CTransfQ(ikJoint));
        float gripikblendtime = (float)(kGripIKStartBlendFrames + extrablend) * 0.0111111114f;
        SetIKBlend(hcomp, ikblend, 1.0f, gripikblendtime, kGripIKStartSmoothIn, kGripIKStartSmoothOut);
        SetIKOriBlend(hcomp, ikblend, 1.0f, gripikblendtime, kGripIKStartSmoothIn, kGripIKStartSmoothOut);

        CTransfQS inversehand = finalhand;
        inversehand.Append(modeltrans);
        inversehand.Invert();
        ci.lastcontactdelta[arm] = CTransfQS(ikJoint);
        ci.lastcontactdelta[arm].Append(inversehand);

        if (ci.handanimator.Valid())
        {
            float fingercontactblendtime = (float)(kFingerIKStartBlendFrames + extrablend) * 0.0111111114f;
            CR14HandAnimatorCS::MT *handanimatorcs = ci.handanimator.ComponentSystem<CR14HandAnimatorCS>();
            handanimatorcs->GetST()->SetFingerContactBlend(ci.handanimator.Component(), arm, 1.0f, fingercontactblendtime, kFingerIKStartSmoothIn, kFingerIKStartSmoothOut);
            CTransfQ handTarget = ikJointToHand;
            handTarget.Append(ikJoint);
            handanimatorcs->GetST()->SetTargetHandTransform(ci.handanimator.Component(), arm, handTarget);
            handanimatorcs->GetST()->SetTargetSurface(ci.handanimator.Component(), arm, surface);
        }
    }
    else
    {
        float gripikblendouttime = (float)kGripIKStopBlendFrames * 0.0111111114f;
        SetIKBlend(hcomp, ikblend, 0.0f, gripikblendouttime, kGripIKStopSmoothIn, kGripIKStopSmoothOut);
        SetIKOriBlend(hcomp, ikblend, 0.0f, gripikblendouttime, kGripIKStopSmoothIn, kGripIKStopSmoothOut);
        CTransfQS modelhand = finalhand;
        modelhand.Append(modeltrans);
        CTransfQS currentik = ci.lastcontactdelta[arm];
        currentik.Append(modelhand);
        SetIKEffector(hcomp, ikblend, CTransfQ(currentik));
        if (ci.handanimator.Valid())
        {
            float fingercontactblendtime = (float)kFingerIKStopBlendFrames * 0.0111111114f;
            CR14HandAnimatorCS::MT *handanimatorcs = ci.handanimator.ComponentSystem<CR14HandAnimatorCS>();
            handanimatorcs->GetST()->SetFingerContactBlend(ci.handanimator.Component(), arm, 0.0f, fingercontactblendtime, kFingerIKStopSmoothIn, kFingerIKStopSmoothOut);
        }
    }
    ci.prevattached[arm] = handattached;
}
}
}

namespace NRadEngine { namespace NRadGame {
CR14BodyCS::CR14BodyCS(const ::NRadEngine::CComponentSystemInit & init)
    : ::NRadEngine::CComponentSystem(init)
    , datatable(0)
    , components()
    , elbowaznn()
    , elbowelnn()
    , handaznn()
    , handelnn()
{
}
}}

namespace NRadEngine {
namespace NRadGame {
CR14BodyCS::~CR14BodyCS() {}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BodyCS::Initialize()
{
    RAD_CHECK(CComponentSystem::Initialize());
    RAD_CHECK(InitializeComponentsFromData(datatable, components, &CR14BodyCS::InitBodyCI, 0));

    unsigned __int64 elbowaznnhiddennodes[] = {12, 12, 12, 12};
    float elbowaznnparams[] = {
        -0.0521271f, -0.375887f, -0.0870422f, 0.344989f, 0.178137f, 0.0858385f, -0.268119f, -0.12464f, -0.0221255f, -0.0189559f,
        -0.233683f, 0.446875f, 0.726144f, 0.161843f, 0.186305f, 0.529111f, -0.772867f, -0.249374f, -0.596017f, 0.64113f,
        -0.308347f, -1.17074f, -0.48731f, -0.0332868f, 0.0625793f, 0.000584079f, 0.360987f, 0.00581477f, -0.177925f, -0.167276f,
        -0.185725f, 0.0290245f, -0.218403f, 0.161017f, 0.0409889f, 0.133044f, -0.129f, 0.164559f, -0.0717262f, -0.0813154f,
        -0.117581f, -0.244576f, 0.0380054f, 0.066025f, -0.0104213f, 0.0110653f, 0.0430193f, 0.262187f, 0.204289f, 0.162466f,
        0.0541772f, 0.0402886f, 0.274652f, -0.0383605f, -0.216252f, 0.256692f, 0.0310132f, 0.207166f, 0.0484937f, 0.164709f,
        -0.0943138f, -0.190063f, -0.139378f, 0.145123f, 0.239712f, -0.23995f, 0.238602f, -0.818026f, -0.0596589f, -0.10988f,
        -0.116616f, 0.15444f, -0.414071f, 0.141852f, -0.0173395f, -0.186907f, -0.369602f, -0.0632326f, 0.220454f, -0.0101375f,
        -0.0403284f, 0.181422f, -0.1039f, -0.16864f, -0.098728f, -0.292369f, 0.279073f, -0.135465f, 0.0486514f, -0.311901f,
        -0.589843f, -0.0403572f, 0.046503f, 0.10993f, 0.144041f, 0.0816413f, 0.291762f, 0.0145655f, -0.255168f, -0.140507f,
        0.239193f, 0.0814139f, -0.107754f, -0.101021f, -0.475471f, 0.00355622f, 0.00893081f, 0.304899f, 0.0284321f, 0.0406003f,
        -0.11234f, -0.408895f, 0.059889f, -0.135724f, 0.156981f, 0.0588206f, -0.0358637f, 0.238253f, -0.0820669f, 0.40696f,
        0.0862723f, -0.11779f, -0.0059016f, -0.392234f, -0.171368f, 0.113774f, -0.0884269f, 0.161621f, 0.551656f, -0.0867284f,
        0.054548f, 0.138082f, 0.0237438f, 0.119033f, 1.02902f, 0.559071f, 0.610722f, 0.669392f, 0.189402f, 0.0215069f,
        -0.337794f, 0.346373f, 0.881088f, 0.819617f, 0.431616f, 0.390072f, -0.207514f, -0.150376f, 0.142946f, -0.067665f,
        0.0811245f, 0.0915745f, -0.139139f, -0.487646f, -0.0228929f, -0.0627127f, 0.170885f, -0.172606f, 0.291612f, -0.0402574f,
        0.429613f, 0.0691773f, -0.488757f, -0.380049f, 0.235398f, -0.52981f, -0.371592f, 0.495591f, 0.328376f, 0.309023f,
        0.0590065f, 0.205671f, -0.305622f, 0.0326606f, -0.0894575f, -0.384246f, 0.29552f, 0.222695f, -0.425433f, -0.529872f,
        0.594078f, 0.360261f, -0.0659271f, 0.175084f, 0.405264f, -0.117338f, -0.0130523f, 0.668705f, 0.0268197f, 0.448912f,
        0.0788508f, 0.0273545f, -0.408825f, 0.10703f, -0.212099f, -0.0980288f, 0.281812f, -0.0688864f, -0.0872509f, 0.541341f,
        0.330153f, 0.18076f, -0.0373861f, 0.428129f, 0.342657f, -0.244412f, -0.0580195f, 0.257189f, -0.238322f, 0.209843f,
        -0.277519f, 0.2537f, -0.47378f, 0.303259f, -0.323588f, -0.480052f, 0.380873f, 0.446784f, -0.187062f, -0.168488f,
        -0.531576f, -0.617277f, -0.559196f, 0.308333f, 0.327574f, 0.0226937f, -0.313247f, 0.10597f, 0.0614247f, -0.0319473f,
        0.0370319f, 0.0417771f, 0.705806f, -0.0882133f, -0.0275821f, 0.311965f, 0.0728689f, 0.235825f, -0.0763656f, 0.463272f,
        0.0655291f, -0.504669f, 0.143882f, 0.0296331f, -0.0871441f, 0.360951f, 0.326676f, 0.213311f, 0.0748181f, -0.0349445f,
        -0.0733285f, 0.140078f, -0.295062f, 0.0674895f, 0.218655f, -0.191948f, -0.264948f, -0.503736f, -0.0635108f, -0.209353f,
        0.0803658f, -0.0220904f, -0.303928f, -0.0481713f, 0.460628f, 0.434293f, -0.000254995f, -0.733598f, -0.128699f, 0.372023f,
        0.713482f, -0.25703f, 0.550466f, 0.444431f, -0.438286f, 0.0144373f, -0.673347f, -0.0361552f, 0.131479f, 0.302585f,
        0.289915f, -0.132385f, 0.474806f, -0.320537f, 0.134455f, 0.00614158f, -0.148109f, 0.698768f, -0.115942f, 0.352544f,
        -0.287448f, -0.0633695f, 0.170255f, -0.416737f, -0.452686f, 0.658821f, 0.427278f, 0.141691f, 0.588306f, 0.0198828f,
        -0.227244f, -0.424151f, -0.0526562f, -0.0662685f, 0.0578041f, 0.494911f, -0.0412088f, 0.00788073f, -0.19561f, -0.025911f,
        0.109092f, 0.0456947f, -0.474776f, 0.469009f, -0.000955857f, 0.343795f, 0.194931f, -0.622301f, -0.214697f, -0.411689f,
        -0.264471f, 0.0315215f, 0.413552f, 0.321953f, -0.169418f, -0.487059f, -0.420064f, 0.405553f, 0.445136f, -0.0927422f,
        -0.199888f, -0.587241f, 0.235853f, 0.368732f, -0.60645f, 0.0110847f, -0.341739f, -0.0903948f, 0.3332f, 0.194951f,
        -0.380227f, -0.323499f, -0.366586f, 0.195682f, -0.0916611f, -0.325584f, 0.282034f, 0.516537f, -0.118746f, -0.560654f,
        -0.136476f, -0.0688033f, -0.26928f, -0.236833f, 0.211925f, 0.456312f, 0.187275f, -0.301587f, 0.318584f, 0.234364f,
        0.710436f, 0.0761519f, 0.320364f, -0.254287f, -0.350441f, -0.289396f, -0.336043f, 0.569217f, -0.131141f, -0.0597954f,
        0.0971678f, 0.437168f, -0.16573f, 0.545693f, -0.560514f, 0.100613f, -0.316006f, 0.625794f, -0.201377f, -0.170428f,
        0.011307f, 0.0390569f, -0.267044f, -0.382526f, 0.307132f, 0.603924f, -0.411532f, 0.270705f, 0.382528f, 0.109206f,
        -0.353784f, -0.342999f, -0.494625f, -0.00241417f, -0.435233f, -0.346998f, 0.459874f, 0.195931f, 0.333241f, 0.476514f,
        0.578934f, 0.571569f, -0.335799f, -0.167724f, 0.418616f, -0.569403f, -0.318794f, -0.212962f, 0.343151f, -0.625185f,
        -0.633065f, 0.180615f, -0.289495f, -0.169551f, 0.0772453f, -0.00173739f, 0.00952221f, 0.441159f, -0.347177f, 0.188974f,
        -0.444565f, 0.171171f, 0.109322f, -0.0453006f, -0.073339f, -0.203023f, 0.466043f, -0.417739f, 0.403691f, -0.31658f,
        0.513157f, -0.605648f, -0.0369703f, -0.17932f, 0.509026f, 0.199732f, -0.108904f, 0.425663f, 0.121146f, 0.282747f,
        0.0121896f, 0.32124f, -0.133187f, -0.0436557f, 0.29409f, -0.466571f, 0.465613f, -0.524638f, 0.141574f, -0.358955f,
        -0.0648519f, 0.163883f, 0.00114218f, -0.01569f, -0.19011f, -0.228819f, -0.086103f, 0.205263f, 0.497017f, -0.10217f,
        -0.0955054f, 0.0990577f, -0.00734111f, -0.0725989f, -0.108614f, 0.085364f, -0.0753232f, 0.0866276f, -0.234915f, 0.0549833f,
        0.086279f, -0.185835f, -0.114652f, -0.191802f, -0.25556f, 0.374106f, 0.0938985f, -0.519587f, 0.454512f, 0.334403f,
        -0.0818298f, 0.720601f, 0.255932f, -0.211722f, -0.373206f, -0.117128f, 0.460469f, -0.0462664f, 0.206038f, -0.161759f,
        0.328353f, -0.323503f, -0.223459f, 0.256022f, 0.0212888f, 0.486703f, -0.391467f, 0.141459f, -0.141403f, -0.0970274f,
        0.104825f, -1.06165f, 0.0902647f, 0.0821983f, -0.175725f, 0.0336589f, 0.0718582f, -0.301085f, -0.0986059f, -0.135084f,
        -0.239888f, 0.183972f, -0.0782399f, 0.504953f, 0.0428083f, -0.659182f, 0.162408f, 0.470894f, 0.0501421f, -0.439758f,
        -0.40569f, 0.166788f, 0.290095f, -0.17718f, -0.367257f, 0.220529f, -0.0806446f, 0.105561f, -0.341079f, 0.645103f,
        -0.148362f, -0.332076f, -0.463382f, -0.106165f, -0.43235f, 0.0968088f, 0.00907393f, -0.163186f, 0.655118f, 0.159498f,
        -0.365667f, 0.126797f, 0.36215f, -0.232695f, -0.0647844f, -0.302039f, 0.225506f, -0.255055f, 0.0121256f, 0.513259f,
        0.547873f, 0.267121f, 0.0387531f, -0.709983f, 0.0857932f, 0.293092f, 0.509709f, 0.212542f, -0.182362f, -0.404078f,
        0.401738f, -0.0170761f, -0.207124f, -0.130426f, -0.491494f, 0.574893f, 0.0418096f, 0.281689f, 0.29514f, -0.480744f,
        -0.449359f, 0.199263f, 0.0765657f, 0.377697f, 0.0324051f, -0.550141f, -0.28598f, 0.0771832f, -0.342894f, 0.0419388f,
        0.0223548f, -0.477487f, 0.00878061f, 0.265029f, -0.229898f, 0.0375591f, 0.217825f, -0.488593f, 0.0384876f, -0.340583f,
        -0.120036f, 0.715125f, 0.360524f, 0.153513f, 0.483846f, -0.209103f, 0.531592f, -0.447726f, -0.00726968f, 0.52084f,
        0.456305f, -0.000662642f, 0.335888f, 0.465664f, -0.0764888f, 0.0781865f, -0.390628f, -0.468785f, 0.42853f, 0.320581f,
        -0.444122f, 0.357134f, -0.0682544f, -0.162261f, -0.0258822f, 0.385269f, 0.146112f, 0.0482847f, 0.0328577f, -0.217203f,
        -0.174463f, -0.515423f, -0.0481494f, 0.0186717f, 0.22108f, 0.55757f, 0.072747f, -0.974086f, -0.233317f, -0.154055f,
        0.620282f, 0.4031f, -0.741055f, -1.29417f, 0.588049f, -0.491126f, -0.0192118f,
    };
    elbowaznn.Initialize(12, 4, elbowaznnhiddennodes, elbowaznnparams);

    unsigned __int64 elbowelnnhiddennodes[] = {12, 12, 12, 12};
    float elbowelnnparams[] = {
        0.214301f, 0.00577452f, -0.0285825f, -0.276554f, 0.433036f, 0.662245f, -0.0742772f, -0.433466f, 0.130377f, -0.184776f,
        -0.00458226f, -0.0773725f, 0.535326f, 0.318178f, 0.362054f, -0.599721f, 0.61095f, -0.426366f, 0.3721f, -0.344097f,
        0.511497f, -0.233326f, 0.197805f, -0.255094f, -0.177481f, 0.121571f, -0.0804713f, -0.0559426f, -0.281521f, -0.312722f,
        0.545284f, 0.00164373f, -0.0561743f, 0.281243f, 0.121414f, -0.00261125f, 0.0053058f, 0.108091f, 0.108559f, -0.352108f,
        0.730861f, -0.342488f, -0.249646f, 0.225427f, -0.0304514f, -0.411371f, -0.189633f, -0.0157318f, -0.16592f, -0.0213724f,
        -0.106625f, 0.244529f, -0.368511f, -0.301447f, -0.250828f, 0.168685f, 0.167421f, 0.159312f, 0.223099f, 0.066114f,
        0.102262f, 0.217379f, 0.304476f, -0.230144f, 0.244883f, 0.339355f, 0.405498f, -0.0904833f, 0.203393f, 0.271216f,
        -0.206758f, 0.0305167f, -0.36006f, -0.189836f, -0.500589f, -0.208482f, 0.0894768f, -0.305221f, -0.00998385f, 0.0508614f,
        0.241169f, -0.52041f, -0.107057f, -0.186105f, -0.438067f, 0.419417f, -0.0795799f, 0.0822497f, 0.118748f, 0.0145853f,
        -0.0525924f, 0.128959f, -0.0867649f, 0.0376172f, 0.0976838f, -0.0619215f, 0.0645113f, -0.0509129f, 0.288785f, 0.436858f,
        -0.411507f, 0.449172f, 0.107362f, 0.203941f, -0.0135605f, 0.0433756f, -0.0374817f, 0.144597f, -0.191193f, 0.447432f,
        -0.0109326f, 0.472366f, -0.201468f, 0.225614f, -0.0561259f, 0.175243f, -0.103369f, -0.216532f, 0.231548f, -0.0474008f,
        0.0704065f, -0.0629771f, 0.233066f, 0.102781f, -0.0153414f, 0.108298f, -0.140597f, -0.514363f, 0.0830668f, 0.516047f,
        -0.230577f, 0.13219f, -0.216331f, 0.521884f, 0.307298f, -0.160412f, -0.161767f, -0.165909f, 0.712597f, -0.482829f,
        0.00250453f, -0.329053f, 0.626317f, 1.1337f, 0.277572f, -0.0683652f, 0.350366f, 0.00561295f, 0.0631682f, 0.183994f,
        -0.195421f, -0.356509f, -0.103503f, 0.34353f, -0.122839f, -0.406468f, 0.41073f, 0.123862f, 0.245633f, -0.404199f,
        -0.154635f, 0.309948f, -0.0695836f, -0.0788944f, -0.646999f, -0.223357f, 0.0817654f, -0.633204f, -0.281022f, 0.288047f,
        -0.536424f, 0.363106f, 0.282297f, 0.43936f, -0.337566f, 0.360458f, -0.0795822f, -0.201996f, -0.041056f, -0.00745734f,
        0.284419f, -0.102615f, -0.0495518f, 0.173624f, 0.310524f, -0.573196f, -0.238782f, 0.182315f, 0.0201664f, -0.0409879f,
        -0.0593441f, -0.0186641f, 0.496598f, 0.30821f, -0.16114f, -0.0910393f, 0.0619469f, -0.280192f, 0.206053f, -0.0562138f,
        -0.130499f, 0.154328f, -0.518789f, -0.0861952f, 0.228883f, -0.0190906f, -0.277471f, 0.107082f, -0.351159f, -0.228132f,
        0.222711f, 0.242863f, 0.363962f, 0.307941f, 0.523478f, -0.425723f, 0.231589f, 0.450379f, -0.326566f, 0.0311261f,
        0.349327f, 0.50892f, 0.4344f, 0.306946f, 0.31336f, -0.0589316f, -0.00737938f, 0.262181f, 0.509245f, 0.306075f,
        0.356647f, -0.0848558f, 0.356547f, -0.251958f, 0.446178f, -0.0169541f, -0.107605f, 0.252055f, -0.0334515f, -0.109776f,
        -0.0314287f, 0.16961f, 0.275206f, 0.0377601f, 0.138709f, -0.311847f, 0.477142f, -0.0747419f, -0.0566638f, 0.0212813f,
        0.30101f, 0.244514f, 0.371128f, 0.0550245f, -0.325752f, -0.3779f, -0.0716242f, -0.121412f, -0.00550932f, 0.375558f,
        0.473231f, -0.345576f, -0.152864f, -0.227842f, 0.496165f, 0.0990471f, 0.0165865f, 0.157073f, -0.765238f, -0.542468f,
        0.156553f, 0.198572f, 0.248473f, -0.238959f, 0.353158f, 0.3294f, 0.623969f, -0.139129f, 0.491801f, -0.24037f,
        0.228356f, 0.163378f, 0.318385f, 0.454872f, 0.0327615f, -0.187276f, 0.266374f, -0.197467f, -0.614255f, -0.837487f,
        -0.299946f, -0.606112f, -0.302595f, 0.205836f, 0.852769f, 0.0333683f, -0.0312045f, -0.675178f, -0.203876f, -0.281061f,
        0.0507952f, -0.0907045f, 0.267326f, -0.0431814f, 0.0263914f, 0.100071f, -0.265103f, -0.53237f, 0.284522f, 0.0993418f,
        -0.142017f, -0.0184666f, 0.547046f, 0.341517f, 0.0870728f, -0.200421f, -0.432894f, 0.52134f, 0.411562f, 0.321611f,
        -0.202954f, -0.372664f, -0.358304f, 0.143121f, 0.419872f, 0.231268f, 0.759502f, -0.069677f, 0.0155138f, 0.499773f,
        -0.030922f, -0.226698f, -0.279226f, 0.344797f, -0.0560006f, -0.442189f, -0.254217f, -0.0799646f, 0.335757f, 0.650668f,
        0.037438f, -0.63572f, 0.180949f, -0.504575f, 0.494549f, -0.330825f, -0.313169f, -0.492404f, 0.0888677f, -0.0454381f,
        0.150314f, -0.160445f, -0.457784f, 0.23143f, -0.0588235f, -0.232567f, 0.392297f, -0.0706178f, -0.25574f, -0.358222f,
        0.394335f, -0.263315f, 0.228486f, -0.281817f, -0.354831f, -0.0685171f, -0.212089f, 0.110339f, 0.566675f, 0.299762f,
        -0.0309565f, 0.254978f, 0.485799f, -0.0341334f, -0.472995f, 0.0787936f, -0.0914059f, -0.103748f, -0.486754f, 0.252913f,
        -0.434811f, -0.0422465f, 0.107848f, -0.315369f, -0.156362f, -0.10028f, -0.481519f, 0.384622f, -0.035089f, -0.071558f,
        -0.0185916f, -0.278781f, 0.0915489f, 0.75892f, -0.471598f, -0.16577f, -0.368705f, -0.140139f, -0.123802f, 0.291883f,
        0.0265219f, 0.637694f, 0.00588683f, 0.226443f, 0.205038f, 0.53185f, 0.0400388f, -0.248714f, 0.362133f, -0.201669f,
        -0.27982f, -0.4594f, -0.483525f, -0.0704748f, -0.694535f, -0.314923f, 0.0794581f, -0.124847f, 0.472903f, 0.0415508f,
        0.0878832f, 0.132666f, 0.314978f, -0.32902f, -0.41945f, 0.156618f, 0.425833f, -0.0544263f, -0.39267f, 0.304258f,
        0.300228f, -0.120668f, -0.58882f, 0.288224f, -0.00602269f, -0.0846656f, 0.312111f, -0.0807043f, -0.00467837f, 0.518818f,
        0.0503714f, 0.480032f, 0.15178f, 0.275975f, 0.4486f, -0.28606f, 0.520956f, 0.265688f, -0.163768f, -0.345748f,
        -0.441289f, -0.0495063f, 0.454389f, -0.0265692f, -0.254898f, 0.423884f, 0.0569573f, -0.162976f, -0.0133202f, 0.0153557f,
        0.0f, -0.0694853f, -0.0162425f, 0.141883f, 0.191986f, -0.121778f, 0.225877f, 0.330284f, -0.451604f, -0.548183f,
        -0.0926217f, 0.0200476f, 0.0886552f, -0.474781f, 0.0293805f, 0.381903f, -0.400258f, 0.0334689f, 0.038671f, 0.0971522f,
        0.423718f, -0.129255f, -0.13269f, -0.406497f, -0.0135487f, 0.309432f, -0.344684f, -0.0674464f, 0.00765224f, -0.037156f,
        -0.545018f, 0.358822f, 0.442902f, -0.125676f, -0.278507f, 0.305453f, -0.4686f, 0.40325f, -0.400949f, -0.0945796f,
        0.109435f, 0.940337f, -0.297091f, -0.0582899f, 0.436187f, 0.49758f, 0.34101f, 0.16511f, 0.233929f, 0.20966f,
        -0.127536f, 0.623443f, 0.139116f, 0.0353775f, 0.0319287f, -0.0542537f, -0.151425f, 0.455088f, -0.280202f, 0.10483f,
        -0.142247f, 0.381885f, -0.0952104f, -0.303447f, 0.128344f, 0.141466f, 0.0765212f, -0.306951f, 0.0741075f, 0.239036f,
        -0.262777f, -0.348392f, 0.0820462f, 0.100497f, -0.350142f, 0.577122f, -0.0161707f, -0.104386f, -0.200054f, -0.123906f,
        0.376254f, 0.145428f, -0.531753f, -0.215865f, -0.267015f, -0.297645f, -0.23091f, -0.604739f, 0.426959f, 0.0378027f,
        0.15858f, -0.25786f, -0.288426f, 0.220473f, -0.0145591f, -0.367506f, -0.292964f, 0.0708687f, 0.119898f, 0.5317f,
        0.460878f, -0.376699f, -0.192899f, -0.534059f, -0.366315f, 0.271768f, 0.193213f, -0.27446f, 0.485054f, 0.359588f,
        -0.123559f, 0.846696f, -0.122749f, -0.353463f, -0.430938f, -0.438953f, 0.0931753f, -0.0299188f, -0.533301f, 0.600756f,
        -0.747483f, 0.607983f, 0.418791f, -0.187126f, -0.363331f, 0.443184f, 0.612464f, 0.30049f, 0.48173f, -0.138004f,
        0.133446f, 0.0485767f, 0.466854f, 0.158298f, 0.504001f, -0.524681f, 0.219896f, -0.225747f, 0.611167f, -0.365684f,
        -0.149044f, 0.446187f, 0.48819f, 0.335542f, -0.214035f, -0.179677f, 0.325589f, 0.341782f, -0.0881377f, 0.250654f,
        0.437135f, -0.138861f, -0.0925395f, -0.0740793f, 0.101275f, -0.0528949f, 0.081241f, -0.0152241f, 0.331231f, 0.0386535f,
        0.0673835f, 0.0234125f, 0.338333f, -0.140945f, 0.250153f, -0.314659f, -0.382654f, -0.20291f, 0.851737f, -0.62808f,
        -0.556529f, 0.821255f, 0.261012f, -0.745376f, -0.73804f, 0.309602f, -0.105315f,
    };
    elbowelnn.Initialize(12, 4, elbowelnnhiddennodes, elbowelnnparams);

    unsigned __int64 handaznnhiddennodes[] = {12, 12, 12, 12};
    float handaznnparams[] = {
        -0.608152f, -0.738664f, -0.665509f, 0.138396f, -1.04291f, 0.222655f, 0.258135f, -0.0516291f, 0.122538f, 0.289799f,
        0.286175f, -0.646286f, 0.491461f, 0.377733f, 0.246739f, -0.446731f, -0.353831f, 0.130392f, -0.204251f, -0.0906861f,
        -0.399853f, 0.213148f, 0.20126f, 0.0637729f, 0.121082f, 0.0322347f, 0.161176f, -0.355241f, 0.487065f, -0.409487f,
        -0.377721f, 0.222283f, -0.195441f, 0.508783f, -0.174363f, 0.490059f, 0.0580167f, 0.03165f, 0.518928f, -0.151191f,
        0.506803f, 0.0974155f, 0.144563f, -0.0766484f, -0.0996882f, 0.494449f, -0.213767f, 0.413121f, -0.220237f, 0.356008f,
        -0.222174f, -0.298055f, -0.103072f, -0.107683f, -0.214993f, 0.132813f, 0.15529f, -0.100797f, 0.167898f, -0.211856f,
        -0.663457f, -0.0797985f, 0.12572f, -0.481908f, 0.0308483f, 0.605775f, 0.0339797f, -0.429281f, 0.0878425f, 0.605816f,
        -0.0945924f, -0.142715f, 0.0979589f, 0.0047916f, 0.64125f, 0.108303f, 0.860629f, 0.0327962f, 0.0509907f, -0.11942f,
        -0.0421968f, -0.0197345f, -0.422449f, 0.680207f, 0.128541f, -0.204219f, 0.319946f, -0.121714f, 0.0778206f, 0.0768531f,
        -0.0712534f, -0.0875289f, 0.118649f, 0.0984509f, -0.0930012f, 0.417956f, -0.467367f, 0.0543032f, -0.0676035f, 0.0645806f,
        -0.203797f, -0.0644348f, -0.244317f, 0.0520259f, 0.134761f, 0.294406f, 0.201349f, -0.0023832f, -0.494202f, 0.432845f,
        0.042661f, 0.0212054f, -0.449099f, -0.0275742f, -0.0362851f, -0.0209569f, 0.169955f, 0.0595167f, -0.240212f, 0.1704f,
        0.046355f, -0.5984f, 0.177247f, 0.317938f, 0.657693f, -0.13539f, -0.128207f, 0.0726354f, -0.0701101f, -0.221781f,
        0.119108f, 0.201887f, -0.110161f, -1.35756f, 1.21056f, -0.0909316f, -0.0228224f, 0.833581f, -0.523673f, 0.842169f,
        -0.783352f, -1.12595f, -0.545596f, -0.30817f, -0.134418f, 0.970006f, -0.527391f, 0.118857f, -0.582026f, 0.00985955f,
        0.333054f, 0.0204888f, 0.288185f, 0.0797366f, 0.432222f, 0.370714f, 0.0330325f, 0.204873f, -0.471355f, 0.0183341f,
        0.521668f, -0.360019f, -0.148702f, 0.536434f, -0.0575017f, -0.0587469f, -0.338791f, 0.0426114f, 0.0541982f, 0.131322f,
        0.531262f, -0.360731f, -0.35592f, 0.784307f, -0.345583f, -0.317008f, -0.173406f, -0.523754f, -0.208299f, 1.45408f,
        0.46821f, 0.605357f, -0.670536f, 0.0940117f, 0.395295f, -0.822042f, 0.0508484f, -0.132613f, -0.113691f, -0.723805f,
        0.137167f, -1.82586f, -0.0825178f, -0.239643f, 0.654429f, 0.302382f, -0.165922f, -0.0770199f, 0.318125f, -0.583145f,
        0.452617f, 0.181563f, -0.406152f, -0.247481f, 0.302009f, 0.0432643f, 0.161038f, -0.0598943f, -0.401186f, -0.423553f,
        0.645153f, -0.0381699f, 0.236416f, -0.501353f, -0.120587f, -1.49776f, 0.11988f, -0.335946f, 0.149729f, -0.416132f,
        0.109975f, -0.399981f, -0.00755029f, -0.0287402f, 0.563027f, -0.611528f, 0.387847f, -0.654782f, 0.0949108f, -0.157361f,
        0.158537f, -0.594474f, -0.824105f, 0.0490648f, 0.0672779f, 0.582653f, -0.325921f, -0.304562f, 0.357551f, -0.039008f,
        -0.0772714f, 0.422165f, -0.075666f, -0.349766f, -0.348418f, -0.160607f, -0.213031f, 0.243988f, 0.503589f, -0.804993f,
        0.630587f, 0.0465702f, -0.120556f, 0.509169f, -0.390564f, 0.719578f, 0.798132f, 0.220657f, -0.326556f, -0.734713f,
        -0.00943017f, 0.418667f, -0.568021f, 0.404389f, 1.03006f, 0.0475388f, -0.248757f, -0.582253f, 0.452788f, -0.339024f,
        -0.345685f, -0.210537f, 0.232698f, -0.473845f, -0.856937f, 0.62546f, 0.173536f, -0.150203f, 0.120952f, -0.455764f,
        -0.46146f, -0.534369f, 0.0387214f, -0.198118f, -0.366167f, -0.0324973f, 0.288807f, 0.403527f, -0.157959f, 0.666058f,
        0.611273f, -0.117816f, -0.269676f, 0.48329f, 0.488603f, -0.0420362f, -0.307009f, 0.489544f, 0.0345793f, 0.0598221f,
        -0.380451f, -0.123507f, 0.277822f, 0.547689f, 0.218323f, 0.159358f, 0.218203f, 0.0999233f, -0.0526174f, 0.833508f,
        0.0760315f, 0.037645f, -0.295171f, 0.296609f, 0.157468f, -0.479982f, -0.225266f, 0.658111f, 0.496004f, 0.0802898f,
        -0.325203f, -0.144775f, -0.574341f, -0.727809f, -0.0609251f, 0.176017f, -0.16485f, -0.0111984f, 0.0286691f, 0.506483f,
        0.548335f, 0.273446f, -0.323577f, 0.322306f, -0.201223f, 0.224195f, 0.405199f, -0.159915f, 0.0912577f, 0.260922f,
        0.362585f, -0.465377f, -1.03757f, -0.260353f, -0.441625f, 0.117446f, 0.130065f, -0.725479f, 0.0114256f, 0.632033f,
        0.296965f, -0.793497f, 0.0452478f, 0.892484f, 0.231601f, 0.489972f, 0.126722f, 0.0321218f, 0.280118f, -0.620417f,
        1.13833f, 0.270754f, -0.0977f, 0.350083f, -0.394107f, 0.254299f, -0.0313182f, 0.135516f, 0.393105f, -0.126107f,
        -0.728459f, 0.170478f, 1.14099f, -0.264342f, 0.614432f, 0.384477f, -0.184656f, -0.25715f, -0.424724f, -0.227249f,
        0.234903f, -0.0702053f, -0.136494f, 0.183855f, 0.470296f, -0.249078f, 0.00937547f, 0.477586f, -0.414356f, -0.627312f,
        -0.391276f, -0.402609f, 0.2499f, -0.299199f, 0.00729885f, 0.154202f, 0.12816f, 0.198832f, -0.588986f, 0.420695f,
        -0.0240712f, -0.139671f, -0.854808f, 0.105951f, -0.469514f, -0.190299f, -0.284322f, -0.387172f, -0.325077f, -0.24974f,
        0.0671377f, -0.66996f, 0.568345f, 0.354497f, 0.197605f, 0.698605f, -0.438819f, 0.586728f, 0.560245f, 0.513853f,
        0.460442f, -0.670097f, 0.00166458f, 0.394211f, -0.470781f, -0.465315f, -0.78001f, -1.1531f, -0.0511271f, -0.656044f,
        -0.76196f, -0.310462f, -0.322129f, 0.475495f, 0.30175f, 0.44734f, -0.0759043f, 0.426696f, 0.306742f, -0.216778f,
        -0.0887048f, -0.415889f, 0.347324f, 0.254524f, 0.261259f, -0.168694f, 0.24263f, 0.696864f, 0.413913f, -0.899067f,
        -1.93386f, -1.93296f, -0.458769f, -0.161634f, -0.131587f, -0.561747f, 0.383175f, 0.263606f, 0.299396f, 0.410107f,
        -0.0709098f, -0.181682f, 0.161926f, -0.152239f, -0.0151655f, 0.00185877f, -0.0138791f, 0.0341651f, 0.73686f, -0.485285f,
        -0.288411f, 0.345959f, 0.730291f, 0.603255f, 0.456076f, -0.556118f, 0.0726765f, -0.285934f, -0.606788f, -0.458674f,
        -0.141882f, -0.323226f, 0.47758f, -0.405599f, -0.0353679f, 0.00482207f, 0.567611f, -0.00318725f, 0.230231f, 0.608946f,
        -0.418077f, 0.118439f, -0.45479f, -0.176105f, -0.0273787f, 0.479603f, 0.544704f, 0.0507064f, 0.256757f, -0.606184f,
        0.0425074f, -0.0675546f, 0.120065f, 0.22381f, -0.139559f, -0.36327f, -0.451918f, -0.0236074f, -0.0333919f, 0.398011f,
        -0.352361f, -0.900768f, 0.545478f, -0.571278f, -0.706376f, 0.202613f, -0.227292f, 0.247226f, 0.606824f, -0.485364f,
        -0.542747f, 0.252964f, 0.0310471f, -0.574838f, 0.319551f, -0.273802f, 0.374148f, 0.552985f, -0.0878099f, 0.275621f,
        0.534786f, -1.06313f, 0.0517559f, -0.363852f, -0.109533f, 0.961499f, -0.574238f, 0.514954f, 0.122862f, 0.302904f,
        -0.51745f, -0.0465692f, 0.805532f, -0.140213f, -0.676625f, -0.13862f, -1.42322f, 0.441591f, -0.438927f, 0.695091f,
        0.470923f, 0.881231f, -0.128785f, 0.16932f, 0.946164f, -0.227446f, -0.629073f, -0.736788f, -1.1741f, 0.533634f,
        -0.303229f, -0.367839f, 0.298859f, 0.882759f, 0.118628f, -0.379957f, 0.0186442f, -0.357936f, 0.0945722f, -0.18283f,
        0.146348f, -0.13985f, -0.462332f, 0.156552f, 0.423946f, 0.0106053f, -0.64258f, -0.162016f, 0.322903f, -0.456563f,
        -0.553625f, -0.394955f, 0.5346f, -0.0728252f, -0.467735f, -0.673061f, -0.0649142f, -0.059213f, -0.182572f, 0.130545f,
        0.113269f, -0.442537f, -0.436245f, -0.501016f, -0.452947f, 0.111267f, 0.166311f, 0.553427f, 0.465344f, 0.317093f,
        0.160075f, -0.167374f, -0.900614f, 0.53826f, -0.142567f, 0.201435f, -0.558494f, 0.193162f, 0.511588f, -0.344507f,
        0.507326f, -0.357737f, -0.0589604f, -0.0776816f, -0.0132054f, 0.0528695f, 0.315938f, 0.215056f, 0.34411f, -0.248145f,
        -0.118394f, -0.268105f, -0.204636f, 0.157592f, -1.124f, 0.588366f, -1.38335f, -1.32442f, 0.920176f, 0.461738f,
        1.31757f, 1.63509f, -0.262839f, 1.3441f, 1.32559f, -0.925753f, -0.0661894f,
    };
    handaznn.Initialize(12, 4, handaznnhiddennodes, handaznnparams);

    unsigned __int64 handelnnhiddennodes[] = {12, 12, 12, 12};
    float handelnnparams[] = {
        0.0288857f, 0.252371f, 0.00888136f, 0.652755f, -0.128732f, 0.398706f, -0.136034f, 0.188293f, 0.328884f, -0.0265922f,
        0.0266357f, 0.38207f, -0.899279f, -0.145113f, 0.0708268f, -0.0400122f, -0.292281f, 0.140722f, -0.407909f, -0.611546f,
        0.121731f, 0.0904786f, 0.388636f, 0.556941f, 0.35044f, 0.0973296f, -0.0151189f, 0.198286f, -0.0641437f, 0.0822742f,
        0.0111542f, -0.188932f, -0.0962958f, -0.417407f, 0.0545796f, 0.176916f, -0.0761906f, -0.291485f, 0.503321f, -0.208184f,
        -0.25183f, 0.0336397f, 0.0646032f, -0.187474f, -0.0560215f, -0.175418f, 0.0862266f, -0.232904f, 0.200018f, -0.247163f,
        0.116136f, -0.406687f, 0.037566f, 0.405504f, -0.146273f, -0.3641f, 0.103163f, -0.233462f, 0.0189703f, -0.130686f,
        0.510734f, 0.30122f, -0.229978f, 0.364871f, -0.064241f, 0.2419f, 0.0605009f, -0.314386f, 0.566978f, 0.104841f,
        -0.18873f, 0.411943f, 0.0364809f, 0.0336517f, 0.0995683f, 0.0775988f, -0.497254f, 0.0429524f, -0.00143056f, -0.228239f,
        0.231371f, 0.471204f, -0.182226f, -0.273079f, 0.0254386f, -0.279318f, 0.163242f, 0.00705906f, -0.0152438f, -0.0206131f,
        -0.0804803f, 0.00833113f, -0.134715f, -0.58717f, 0.184233f, -0.183688f, -0.283579f, -0.249677f, 0.181583f, 0.270953f,
        -0.0866178f, -0.555695f, 0.00354861f, 0.434629f, -0.216798f, -0.0104985f, -0.00847182f, -0.132602f, 0.575815f, 0.197488f,
        -0.315095f, 0.053126f, 0.0175524f, 0.434554f, -0.312134f, -0.0431817f, -0.147524f, -0.190667f, 0.0108164f, 0.150583f,
        0.270696f, -0.0244859f, -0.017833f, -0.299767f, 0.119402f, -0.301331f, -0.059417f, 0.107709f, 0.142393f, -0.18916f,
        0.100004f, -0.000435395f, -0.254998f, 1.00234f, 0.941629f, -0.0964207f, 0.222621f, -0.6565f, -0.624957f, 0.150006f,
        -0.523514f, 0.642428f, -0.781593f, -0.577065f, -0.00512056f, -0.192472f, -0.0969905f, -0.190498f, 0.579649f, 0.0544969f,
        0.41011f, 0.300403f, 0.0328842f, 0.099655f, 0.658582f, -0.0765803f, -0.414006f, -0.133213f, 0.457159f, 0.22852f,
        -0.337064f, 0.316463f, -0.427393f, 0.534854f, 0.0651753f, -0.5113f, 0.205193f, -0.219894f, 0.0325719f, 0.254595f,
        -0.257289f, 0.0600969f, 0.182945f, 0.126763f, 0.250185f, -0.430636f, -0.332455f, 0.299858f, 0.295546f, 0.78098f,
        -0.491495f, -0.0180742f, 0.157752f, 0.522704f, -0.238489f, 0.231189f, -0.463643f, -0.148697f, -0.288271f, 0.449825f,
        0.114067f, 0.0317843f, -0.670184f, -0.0793259f, 0.384768f, 0.237296f, -0.206217f, -0.00735025f, -0.174078f, 0.281812f,
        0.304349f, -0.0141016f, -0.122514f, 0.11079f, -0.115906f, 0.149032f, 0.000649172f, 0.307038f, -0.494763f, 0.28507f,
        -0.580829f, -0.612967f, 0.256146f, -0.153211f, -0.275624f, 0.224633f, 0.33826f, -0.0119422f, 0.460406f, 0.391987f,
        0.643988f, -0.0974498f, 0.0528936f, 0.288734f, 0.436479f, 0.116488f, 0.237276f, 0.0793069f, -0.532623f, -0.312182f,
        -0.254725f, -0.465673f, -0.0792176f, -0.170731f, -0.141158f, 0.353023f, 0.199096f, 0.00941323f, -0.133271f, -0.560418f,
        0.0595183f, 0.139446f, -0.073026f, -0.178948f, -0.335445f, 0.291171f, -0.114604f, 0.6113f, 0.295391f, -0.0180757f,
        -0.0649253f, 0.238579f, 0.00718258f, 0.438583f, 0.0890198f, -0.445351f, -0.215078f, 0.62797f, 0.250084f, 0.188573f,
        -0.390801f, -0.199802f, -0.0819907f, -0.614997f, 0.42107f, -0.193952f, -0.707909f, 0.398614f, -0.248849f, 0.0795869f,
        -0.136341f, 0.0700436f, -0.0671768f, -0.493994f, -0.358312f, -0.093366f, 0.283184f, 0.284644f, -0.587074f, 0.616632f,
        0.168516f, -0.120821f, 0.53345f, 0.145466f, -0.589604f, -0.719444f, -0.532672f, 0.195784f, 0.33344f, 0.450534f,
        -0.404428f, -0.327077f, -0.139681f, -0.581985f, -0.372843f, 0.136147f, 0.354521f, -0.0175696f, 0.250319f, -0.204238f,
        0.16628f, -0.515948f, 0.238021f, -0.0441031f, 0.143604f, 0.0346061f, 0.14094f, 0.217552f, 0.45941f, 0.0494944f,
        0.0416013f, 0.0885892f, 0.326802f, 0.319071f, -0.63094f, -0.236859f, 0.0202126f, 0.429281f, -0.0812337f, 0.211137f,
        -0.0516042f, 0.276068f, -0.0511832f, 0.165927f, 0.312539f, 0.281568f, 0.417282f, 0.322801f, 0.0439342f, -0.558361f,
        -0.223075f, -0.642628f, 0.178067f, 0.348271f, -0.302604f, 0.357112f, 0.47139f, 0.115205f, 0.304796f, 0.596807f,
        -0.322253f, -0.516205f, 0.0515014f, 0.159046f, 0.115555f, 0.543434f, 0.125593f, -0.173582f, 0.0151658f, 0.0128221f,
        -0.0753289f, 0.510706f, -0.492024f, 0.14662f, 0.18048f, -0.594966f, 0.127129f, 0.282478f, -0.0166484f, -0.424123f,
        -0.390554f, 0.38733f, 0.340735f, -0.486174f, 0.150687f, 0.158584f, 0.426086f, -0.404692f, -0.0967555f, 0.109915f,
        -0.379334f, -0.374245f, -0.440844f, -0.617427f, -0.181617f, 0.505554f, 0.340665f, -0.233849f, 0.398721f, 0.438914f,
        0.124051f, -0.2954f, -0.402326f, -0.21463f, -0.569456f, -0.191769f, 0.0213037f, -0.221177f, 0.485527f, -0.521076f,
        -0.385269f, 0.361205f, 0.102262f, -0.218971f, -0.148982f, 0.145629f, 0.430278f, -0.0269202f, -0.353379f, -0.109167f,
        0.184244f, -0.0159066f, -0.0488335f, 0.428785f, 0.444597f, 0.375454f, -0.458998f, 0.248635f, -0.0724741f, -0.603781f,
        0.108073f, 0.288176f, 0.386032f, 0.543964f, -0.425938f, -0.151526f, -0.090528f, 0.549546f, 0.473103f, 0.186273f,
        0.237785f, 0.696495f, -0.105208f, -0.0662461f, -0.555917f, -0.0953731f, 0.0635341f, -0.0203186f, 0.0726933f, 0.639824f,
        -0.0927448f, -0.410053f, -0.591607f, -0.0354388f, 0.065198f, -0.226114f, 0.117519f, -0.45934f, 0.289651f, 0.0714978f,
        0.24677f, -0.575728f, 0.180875f, 0.22105f, -0.298523f, 0.454596f, -0.0184688f, -0.361305f, 0.216051f, -0.494144f,
        0.495157f, -0.253507f, -0.161405f, -0.299914f, -0.0284773f, -0.388435f, 0.285209f, 0.467529f, 0.19344f, -0.230465f,
        0.219273f, 0.310732f, -0.14245f, 0.415517f, 0.0367862f, -0.107027f, 0.358552f, -0.0687647f, -0.340894f, 0.708665f,
        0.423973f, -0.520879f, -0.547612f, -0.126527f, -0.0804825f, 0.0586846f, 0.285864f, -0.601525f, 0.259975f, 0.283749f,
        -0.347195f, 0.586021f, -0.33248f, 0.309794f, 0.458108f, 0.501633f, 0.446845f, -0.0666582f, 0.668164f, 0.122987f,
        -0.654212f, -0.431206f, -0.237544f, -0.615365f, -0.137747f, 0.33028f, 0.241415f, 0.316354f, -0.364761f, 0.0769878f,
        -0.217541f, 0.0851726f, 0.195943f, -0.381856f, 0.582548f, 0.38673f, 0.0211142f, -0.615845f, 0.142779f, -0.109779f,
        0.122032f, -0.309582f, -0.52137f, 0.449842f, 0.235327f, -0.45896f, 0.55407f, 0.068594f, 0.507472f, 0.336257f,
        0.617689f, 0.284909f, 0.302219f, 0.0530472f, -0.0682712f, -0.158468f, -0.131078f, 0.0245969f, 0.420199f, 0.428311f,
        -0.332563f, -0.777145f, -0.396897f, -0.488135f, 0.277724f, -0.289272f, 0.453244f, -0.117802f, 0.177331f, 0.367931f,
        -0.105831f, 0.332774f, -0.0469714f, 0.0699126f, -0.3914f, -0.45605f, 0.373293f, -0.489858f, -0.0863169f, 0.142363f,
        0.0778855f, -0.0334856f, 0.0197935f, 0.260942f, -0.556653f, 0.270535f, 0.217854f, 0.336156f, 0.172426f, -0.224044f,
        0.427228f, 0.480029f, 0.760372f, -0.362399f, 0.358219f, 0.478117f, 0.351343f, 0.336037f, 0.0536617f, -0.118055f,
        0.473576f, 0.466129f, -0.249609f, 0.439647f, 0.0719895f, -0.0890363f, 0.584948f, -0.272838f, 0.471925f, -0.41622f,
        -0.451614f, -0.538219f, -0.265735f, -0.396055f, 0.242546f, 0.533316f, 0.649463f, -0.190866f, 0.0391068f, -0.104846f,
        -0.612374f, -0.0442572f, -0.0413517f, 0.527041f, -0.110389f, 0.364437f, 0.275192f, 0.526206f, 0.787966f, 0.116934f,
        -0.44406f, 0.199483f, -0.101398f, -0.387004f, 0.330695f, 0.246297f, 0.089246f, 0.0214329f, -0.376278f, 0.253271f,
        0.295195f, 0.285128f, -0.0211078f, 0.0339421f, -0.238289f, 0.231578f, 0.14685f, 0.213464f, -0.021959f, -0.0167952f,
        0.311935f, -0.0618345f, -0.0604509f, -0.106965f, -0.403471f, 0.468522f, 1.01106f, -1.01049f, -0.42014f, -0.92576f,
        0.168724f, 0.304869f, 0.890666f, -0.53661f, -0.630253f, -0.664434f, 0.137114f,
    };
    handelnn.Initialize(12, 4, handelnnhiddennodes, handelnnparams);

    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14BodyCS::Shutdown()
{
    for (unsigned __int64 i = 0; i < components.numitems; ++i)
    {
        SR14BodyCI &ci = components.entries[i];
        ci.lookweightblender->CleanUp();
        ci.lookpitchblender->CleanUp();
        ci.lookyawblender->CleanUp();
        ci.lookrollblender->CleanUp();
        ci.stretchoriblender->CleanUp();
        ci.xyboostblender->CleanUp();
        ci.yboostblender->CleanUp();
        ci.leftrightboostblender->CleanUp();
        ci.updownboostblender->CleanUp();
        ci.kickweightblender->CleanUp();
        ci.clavicleweightblender[0]->CleanUp();
        ci.claviclerotationblender[0]->CleanUp();
        ci.clavicleweightblender[1]->CleanUp();
        ci.claviclerotationblender[1]->CleanUp();

        RAD_DELETE(ci.lookweightblender);
        RAD_DELETE(ci.lookpitchblender);
        RAD_DELETE(ci.lookyawblender);
        RAD_DELETE(ci.lookrollblender);
        RAD_DELETE(ci.stretchoriblender);
        RAD_DELETE(ci.xyboostblender);
        RAD_DELETE(ci.yboostblender);
        RAD_DELETE(ci.leftrightboostblender);
        RAD_DELETE(ci.updownboostblender);
        RAD_DELETE(ci.kickweightblender);
        RAD_DELETE(ci.clavicleweightblender[0]);
        RAD_DELETE(ci.claviclerotationblender[0]);
        RAD_DELETE(ci.clavicleweightblender[1]);
        RAD_DELETE(ci.claviclerotationblender[1]);

        for (unsigned __int64 ii = 0; ii < ci.ikcontrols.Used(); ++ii)
        {
            ci.ikcontrols[ii]->CleanUp();
            RAD_DELETE(ci.ikcontrols[ii]);
            ci.ikcontrols[ii] = 0;
        }
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::Teleport(SCompactPoolHandle component, const CTransfQ &) {
    NRadGame::SR14BodyCI &ci = components.Get(component);
    ci.flags.Clear(0x10);
    ResetBodySprings(component);
}
}}

namespace NRadEngine {
CTransfQ NRadGame::CR14BodyCS::HelmetTransform(SCompactPoolHandle hcomp) const
{
    NRadGame::SR14BodyCI &ci = components.Get(hcomp);
    CTransfQ transf;
    transf = ci.helmetmodel.compsys->ComputeLocalToWorldTransfQ(ci.helmetmodel.Component());
    return transf;
}
}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetRightHandJoint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.righthandjntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetLeftHandJoint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.lefthandjntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetRightHandIKJoint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.righthandikjntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetLeftHandIKJoint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.lefthandikjntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetRightArm1Joint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.rightarm1jntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetLeftArm1Joint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.leftarm1jntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetRightArm2Joint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.rightarm2jntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14BodyCS::GetLeftArm2Joint(SCompactPoolHandle hcomp) const
{
    SR14BodyCI &ci = components.Get(hcomp);
    return GetJointTransform(hcomp, ci.leftarm2jntidx);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14BodyCS::GetRightIndexFingerWorld(SCompactPoolHandle hcomp) const {
    SR14BodyCI &ci = components.Get(hcomp);
    CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();
    return CTransfQS(modelcs->ComputeJointToWorldTransfQ(ci.model.Component(), ci.rightindexfingerjntidx));
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQS CR14BodyCS::GetLeftIndexFingerWorld(SCompactPoolHandle hcomp) const {
    SR14BodyCI &ci = components.Get(hcomp);
    CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();
    return CTransfQS(modelcs->ComputeJointToWorldTransfQ(ci.model.Component(), ci.leftindexfingerjntidx));
}
}}

namespace NRadEngine { namespace NRadGame {
CQuaternion CR14BodyCS::LocalHelmetRotation(SCompactPoolHandle cmpt) const { return components.Get(cmpt).localhelmetrot; }
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::PlayIdle(SCompactPoolHandle hcomp)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;
    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    animcs->DeferredPlayAnimation(ci.anim.Component(), ci.idlespec, gamespace->LevelName(), 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::PlayBoost(SCompactPoolHandle hcomp)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;
    SPlayAnimSpec s;
    s.animset = RAD_SYM("pty_jck_body_move");
    s.name = RAD_SYM("boost");
    s.treemode = ePlayToEnd;
    s.parentnode = RAD_SYM("fullbodyadd");
    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    animcs->DeferredPlayAnimation(ci.anim.Component(), s, gamespace->LevelName(), 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::PlayKick(SCompactPoolHandle hcomp)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;
    SPlayAnimSpec s;
    s.animset = RAD_SYM("pty_jck_body_move");
    s.name = RAD_SYM("kick");
    s.treemode = ePlayToEnd;
    s.parentnode = RAD_SYM("fullbodyadd");
    s.transitionparms.udurationin = 500000;
    s.transitionparms.udurationout = 500000;
    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    animcs->DeferredPlayAnimation(ci.anim.Component(), s, gamespace->LevelName(), 0);
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::ShoulderPlanarCoords(SCompactPoolHandle hcomp, const CTransfQS &finalhand, EArm arm, float &handdistout, float &azimuthout)
{
    CTransfQS tomodel = ToLocal(hcomp);
    tomodel.Invert();

    C3Vector shoulderx = C3Vector::unitx;
    shoulderx.Normalize();
    if (arm == eLeftArm)
        shoulderx = -shoulderx;
    C3Vector shoulderz = C3Vector::unity;
    C3Vector shoulderright = shoulderz.Cross(shoulderx);
    shoulderright.Normalize();
    if (arm == eRightArm)
        shoulderright = -shoulderright;

    CTransfQS handinmodelspace;
    handinmodelspace.SetT(finalhand.T());
    handinmodelspace.SetR(finalhand.R());
    handinmodelspace.Append(tomodel);

    CTransfQ shouldertrans = GetJointTransform(hcomp, components.Get(hcomp).neckjntidx);
    shouldertrans.T().y -= 0.04f;
    C3Vector offset = handinmodelspace.T() - shouldertrans.T();
    C3Vector shouldercoordplane(offset.Dot(shoulderright), offset.Dot(shoulderz), 0.0f);
    azimuthout = CMath::ArcTan2(shouldercoordplane.y, shouldercoordplane.x);
    if (shouldercoordplane.y < 1.1920929e-07f)
        shouldercoordplane.y = 0.0f;
    handdistout = shouldercoordplane.Mag();
}
}
}

namespace NRadEngine {
extern const float kBodySpringStartAngle;
extern const float kBodySpringStopAngle;
extern const float kBodySpringAnglePercent;
extern const float kBodySpringMaxAllowedDelta;
extern const float kClavicleDistanceStart;
extern const float kClavicleDistanceEnd;
extern const float kClavicleSmoothIn;
extern const float kClavicleSmoothOut;
extern const unsigned __int64 kEnableHelmetSway;
namespace NRadGame {
void CR14BodyCS::UpdateBodyFacing(SCompactPoolHandle hcomp, const CQuaternion &baseforward, const CTransfQS &finalplayer, const CTransfQS &finallefthand, const CTransfQS &finalrighthand, float dt)
{
    SR14BodyCI &ci = components.Get(hcomp);
    CQuaternion headrotlocal = baseforward.Inverse() * finalplayer.R();
    headrotlocal.Normalize();
    CQuaternion springgoal = headrotlocal;
    CQuaternion tolocal = baseforward.Inverse();

    if (ci.onlydospringyaw)
    {
        C3Vector headdir = headrotlocal.LeftMultUnitX() * -1.0f;
        headdir = C3Vector::unity.Cross(headdir);
        headdir.y = 0.0f;
        headdir.Normalize();

        C3Vector lefthanddir(0.0f);
        C3Vector righthanddir(0.0f);
        float lefthanddist;
        float righthanddist;
        if (CGlobal<CR14Game>(0)->UseTouchControls())
        {
            lefthanddir = (finallefthand.T() - finalplayer.T()) * tolocal;
            lefthanddir.y = 0.0f;
            if (lefthanddir.Dot(headdir) < 0.0f)
                lefthanddir = lefthanddir - lefthanddir.Dot(headdir);
            lefthanddist = lefthanddir.Mag();
            lefthanddir.Normalize();

            righthanddir = (finalrighthand.T() - finalplayer.T()) * tolocal;
            righthanddir.y = 0.0f;
            if (righthanddir.Dot(headdir) < 0.0f)
                righthanddir = righthanddir - righthanddir.Dot(headdir);
            righthanddist = righthanddir.Mag();
            righthanddir.Normalize();
        }
        else
        {
            lefthanddir = headdir;
            righthanddir = headdir;
            lefthanddist = 1.0f;
            righthanddist = 1.0f;
        }

        const float kMinHandDist = 0.2f;
        const float kMaxHandDist = 0.7f;
        const float kHandDistRange = kMaxHandDist - kMinHandDist;
        const float kMinHandWeight = 0.2f;
        const float kMaxHandWeight = 0.85f;
        float lefthandweight = CMath::Clamp((lefthanddist - kMinHandDist) / kHandDistRange, kMinHandWeight, kMaxHandWeight);
        float righthandweight = CMath::Clamp((righthanddist - kMinHandDist) / kHandDistRange, kMinHandWeight, kMaxHandWeight);
        const float kHeadWeight = 1.0f;
        C3Vector goaldir = lefthanddir * lefthandweight + righthanddir * righthandweight + headdir * kHeadWeight;
        goaldir.y = 0.0f;
        goaldir.Normalize();

        float ang = C3Vector::AngleBetween(goaldir, C3Vector::unitz);
        if (goaldir.Cross(C3Vector::unitz).y < 0.0f)
            ang *= -1.0f;
        float goalang = ang;
        float startang = kBodySpringStartAngle * 0.0174532924f;
        float stopang = kBodySpringStopAngle * 0.0174532924f;
        if (CMath::Abs(ang) < startang)
        {
            ang = 0.0f;
        }
        else if (CMath::Abs(ang) > stopang)
        {
            ang = (stopang - startang) * CMath::Sign(ang) * kBodySpringAnglePercent;
        }
        else
        {
            ang = (CMath::Abs(ang) - startang) * CMath::Sign(ang) * kBodySpringAnglePercent;
        }
        float maxdelta = kBodySpringMaxAllowedDelta * 0.0174532924f;
        if (CMath::Abs(goalang - ang) > maxdelta)
            ang = (CMath::Abs(goalang) - maxdelta) * CMath::Sign(goalang);
        springgoal.FromAngleAxis(ang, C3Vector::unity);
    }
    else
    {
        springgoal = springgoal.Inverse();
    }

    ci.bodyspring.SetGoal(springgoal);
    ci.bodyspring.SetSmoothTime(0.2f);
    ci.bodyspring.TimeStep(dt);
    CQuaternion springrot = ci.bodyspring.Current();

    CTransfQS headoffset;
    headoffset.SetR(headrotlocal);
    headoffset.SetT(C3Vector::zero);
    if (ci.enableorispring)
    {
        CTransfQS springtrans;
        springtrans.SetR(springrot);
        headoffset.Append(springtrans);
    }

    CQuaternion helmetoffset = headoffset.R();
    if (kEnableHelmetSway)
        helmetoffset = UpdateHelmetFacing(hcomp, helmetoffset, dt);
    ci.localhelmetrot = helmetoffset;
    CModelCS::MT *helmetmodelcs = ci.helmetmodel.ComponentSystem<CModelCS>();
    if (helmetmodelcs)
    {
        helmetmodelcs->GetST()->SetOffsetRotation(ci.helmetmodel.Component(), helmetoffset);
        headoffset.Invert();
    }
    CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();
    modelcs->GetST()->SetOffsetRotation(ci.model.Component(), headoffset.R());

    CTransfQS worldxf = ToLocal(hcomp);
    CQuaternion lookrot = worldxf.R().Conjugate() * finalplayer.R();
    lookrot.Normalize();
    CQuaternion lookpitchq = lookrot.Twist(-C3Vector::unitx);
    CQuaternion lookyawq = lookrot.Twist(-C3Vector::unity);
    CQuaternion lookrollq = lookrot.Twist(-C3Vector::unitz);
    if (lookpitchq.VectorPart().Dot(-C3Vector::unitx) < 0.0f)
        lookpitchq = CQuaternion(-lookpitchq);
    if (lookyawq.VectorPart().Dot(-C3Vector::unity) < 0.0f)
        lookyawq = CQuaternion(-lookyawq);
    if (lookrollq.VectorPart().Dot(-C3Vector::unitz) < 0.0f)
        lookrollq = CQuaternion(-lookrollq);
    float lookpitch = CMath::NormalizeAngle(CMath::ArcCos(lookpitchq.w) * 2.0f, -3.14159274f) * 0.318309873f;
    float lookyaw = CMath::NormalizeAngle(CMath::ArcCos(lookyawq.w) * 2.0f, -3.14159274f) * 0.318309873f;
    float lookroll = CMath::NormalizeAngle(CMath::ArcCos(lookrollq.w) * 2.0f, -3.14159274f) * 0.318309873f;
    lookpitch = CMath::Clamp((lookpitch + 1.0f) * 0.5f, 0.0f, 1.0f);
    lookyaw = CMath::Clamp((lookyaw + 1.0f) * 0.5f, 0.0f, 1.0f);
    lookroll = CMath::Clamp((lookroll + 1.0f) * 0.5f, 0.0f, 1.0f);

    const float kLookBlendTime = 0.1f;
    ci.lookweightblender->StartBlend(1.0f, 0.0f, 0.0f, 0.0f);
    ci.lookpitchblender->StartBlend(lookpitch, kLookBlendTime, 0.0f, 0.0f);
    ci.lookyawblender->StartBlend(lookyaw, kLookBlendTime, 0.0f, 0.0f);
    ci.lookrollblender->StartBlend(lookroll, kLookBlendTime, 0.0f, 0.0f);

    C3Vector lookdir = lookrot.LeftMultUnitZ();
    C3Vector lookdirsq = lookdir * lookdir;
    float lookdirsqxy = lookdirsq.x + lookdirsq.y;
    float lookdirsqxyz = lookdirsqxy + lookdirsq.z;
    float xyboost = lookdirsqxy / lookdirsqxyz;
    float yboost = lookdirsq.y / lookdirsqxy;
    float leftrightboost = CMath::Clamp((lookdir.x + 1.0f) * 0.5f, 0.0f, 1.0f);
    float updownboost = CMath::Clamp((lookdir.y + 1.0f) * 0.5f, 0.0f, 1.0f);
    ci.xyboostblender->StartBlend(xyboost, kLookBlendTime, 0.0f, 0.0f);
    ci.yboostblender->StartBlend(yboost, kLookBlendTime, 0.0f, 0.0f);
    ci.leftrightboostblender->StartBlend(leftrightboost, kLookBlendTime, 0.0f, 0.0f);
    ci.updownboostblender->StartBlend(updownboost, kLookBlendTime, 0.0f, 0.0f);

    for (unsigned __int64 i = 0; i < 2; ++i)
    {
        float handfromshoulderdist;
        float handanglefromshoulderforward;
        ShoulderPlanarCoords(hcomp, i == 0 ? finallefthand : finalrighthand, (EArm)i, handfromshoulderdist, handanglefromshoulderforward);
        float clavicleintensity = 0.0f;
        float claviclerotation = 0.0f;
        float distpct = 0.0f;
        if (handfromshoulderdist > kClavicleDistanceStart)
            distpct = CMath::Clamp((handfromshoulderdist - kClavicleDistanceStart) / (kClavicleDistanceEnd - kClavicleDistanceStart), 0.0f, 1.0f);
        if (handanglefromshoulderforward > 0.0f)
            claviclerotation = handanglefromshoulderforward / 3.14159274f;
        else if (handanglefromshoulderforward > -1.57079637f)
            claviclerotation = 0.0f;
        else
            claviclerotation = 1.0f;
        clavicleintensity = CMathUtil::accelstep_(distpct, 0.0f, kClavicleSmoothIn, 1.0f - kClavicleSmoothOut, 1.0f);
        ci.clavicleweightblender[i]->StartBlend(clavicleintensity, 0.2f, 0.0f, 0.0f);
        ci.claviclerotationblender[i]->StartBlend(claviclerotation, 0.2f, 0.0f, 0.0f);
    }
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnableGenericGrabAnims;
extern const float kArmStretchStart;
extern const float kArmStretchDecay;
extern const unsigned __int64 kElbowNeuralNetwork;
extern const unsigned __int64 kElbowLinearRegression;
namespace NRadGame {
void CR14BodyCS::UpdateTouchArmIK(SCompactPoolHandle hcomp, const CTransfQS &finallefthand, const CTransfQS &finalrighthand, unsigned int leftgenericgrab, const SR14GripSurfaceEstimate &leftsurface, unsigned int rightgenericgrab, const SR14GripSurfaceEstimate &rightsurface)
{
    CTransfQS modeltrans = ToLocal(hcomp);
    modeltrans.Invert();
    float target = 1.0f;
    float speed = 0.0f;

    SR14BodyCI &ci = components.Get(hcomp);
    const CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    const SAnimPoseData &bindpose = animcs->Skeleton(ci.anim.Component()).BindPoseData();
    CTransfQ spinetrans = bindpose.transforms[ci.spine3jntidx];
    CQuaternion shoulderrot = spinetrans.R();

    for (unsigned __int64 j = 0; j < 2; ++j)
    {
        CTransfQ j1parenttrans = j == 0 ? GetLeftArm1Joint(hcomp) : GetRightArm1Joint(hcomp);
        CTransfQ j1trans = j == 0 ? GetLeftArm2Joint(hcomp) : GetRightArm2Joint(hcomp);
        CTransfQ j2trans = j == 0 ? GetLeftHandJoint(hcomp) : GetRightHandJoint(hcomp);
        CTransfQS controllerTrans = j == 0 ? finallefthand : finalrighthand;

        C3Vector controllerpos = controllerTrans.T();
        CQuaternion controllerrot = controllerTrans.R();
        CQuaternion orioffset;
        C3Vector posoffset(0.0f);
        ControllerToHandJointOffset(hcomp, (EArm)j, posoffset, orioffset);
        controllerpos += posoffset * controllerTrans.R();
        controllerrot *= orioffset;

        CTransfQS effectortrans;
        effectortrans.SetT(controllerpos);
        effectortrans.SetR(controllerrot);
        effectortrans.Append(modeltrans);

        C3Vector j1parent = j1parenttrans.T();
        C3Vector j1 = j1trans.T();
        C3Vector j2 = j2trans.T();
        C3Vector effectorpos = effectortrans.T();

        if (kEnableGenericGrabAnims)
        {
            const CTransfQS &controller = j == 0 ? finallefthand : finalrighthand;
            unsigned int attached = j == 0 ? leftgenericgrab : rightgenericgrab;
            const SR14GripSurfaceEstimate &surface = j == 0 ? leftsurface : rightsurface;
            UpdateHandGrabIK(hcomp, (EArm)j, controller, effectortrans, attached, surface);
            if (attached && ci.handanimator.Valid())
            {
                const CR14HandAnimatorCS *cs = ci.handanimator.ComponentSystem<CR14HandAnimatorCS>()->GetST();
                CTransfQ handtgt = cs->TargetHandTransform(ci.handanimator.Component(), (EArm)j);
                effectorpos = handtgt.T();
            }
        }

        float extradist = 0.0f;
        float dist = (j1parent - effectorpos).Mag();
        float maxarmdist = (j1 - j2).Mag() + (j1parent - j1).Mag();
        float reachratio = dist / maxarmdist;
        if (reachratio > kArmStretchStart)
        {
            float stretch = CMath::Exp(-kArmStretchDecay * (reachratio - kArmStretchStart));
            float newratio = stretch * (1.0f + reachratio - kArmStretchStart) + (1.0f - stretch) * reachratio;
            newratio = CMath::Max(newratio, 1.0f);
            extradist = maxarmdist * (newratio - 1.0f);
        }

        float sj1extradist = extradist * 0.5f;
        float sj2extradist = extradist * 0.5f;
        C3Vector j1extra = (j1 - j1parent).Normalized() * sj1extradist;
        C3Vector j2extra = (j2 - j1).Normalized() * sj2extradist;
        C3Vector j1stretch = j1 + j1extra;
        C3Vector j2stretch = j2 + j2extra;

        EIKBlends armik = j == 0 ? eLStretchArmToWorldIK : eRStretchArmToWorldIK;
        CTransfQS j1stretchtrans = j1trans;
        j1stretchtrans.SetT(j1stretch);
        SetIKEffector(hcomp, armik, CTransfQ(j1stretchtrans));
        SetIKBlend(hcomp, armik, target, speed, 0.0f, 0.0f);

        EIKBlends handik = j == 0 ? eLStretchHandToWorldIK : eRStretchHandToWorldIK;
        CTransfQS j2stretchtrans = j2trans;
        j2stretchtrans.SetT(j2stretch);
        SetIKEffector(hcomp, handik, CTransfQ(j2stretchtrans));
        SetIKBlend(hcomp, handik, target, speed, 0.0f, 0.0f);

        C3Vector toparent = j1parent - j1;
        C3Vector tohand = j2 - j1;
        C3Vector animpole = -1.0f * (toparent + tohand);

        C3Vector offset = effectortrans.T() - j2;
        CQuaternion localrot = effectortrans.R() * j2trans.R().Inverse();
        C3Vector rotatedarm = (j1 - j2) * localrot;
        C3Vector modifiedj1 = j2 + rotatedarm;
        modifiedj1 += offset;
        C3Vector rotatedj2 = j2 + offset;
        C3Vector handpole = ((rotatedj2 - modifiedj1) + (j1parent - modifiedj1)) * -1.0f;

        float animweight = 1.0f;
        float handweight = 0.3f;
        C3Vector polevector = handpole * handweight;
        polevector += animpole * animweight;

        CTransfQ fromshoulder;
        fromshoulder.T() = j1parent;
        fromshoulder.R() = shoulderrot;
        CTransfQ toshoulder = fromshoulder;
        toshoulder.Invert();
        C3Vector handpos = effectortrans.T() * toshoulder;
        C3Vector handdir = handpos.Normalized();
        if (j == 0)
        {
            handpos.x = -handpos.x;
            handdir.x = -handdir.x;
        }

        CQuaternion handrot = toshoulder.R() * effectortrans.R();
        if (j == 0)
        {
            CQuaternion xaxis180;
            xaxis180.FromAngleAxis(3.14159274f, C3Vector::unitx);
            handrot.x = -handrot.x;
            handrot.w = -handrot.w;
            handrot = handrot * xaxis180;
        }
        handrot.Normalize();
        C3Vector handup = handrot.LeftMultUnitY().Normalized();
        C3Vector handlt = handrot.LeftMultUnitX().Normalized();
        C3Vector handfd = handrot.LeftMultUnitZ().Normalized();

        float armlen = (j1 - j2).Mag() + (j1parent - j1).Mag() + sj1extradist + sj2extradist;
        float r = handpos.Mag() / armlen;

        CQuaternion elrot(handdir.ProjectXZ().Normalized(), handdir);
        if (elrot.z < 0.0f)
            elrot = -elrot;
        CQuaternion azrot(-C3Vector::unitx, handdir.ProjectXZ().Normalized());
        if (azrot.y < 0.0f)
            azrot = -azrot;

        float azimuth, elevation;
        C3Vector twistaxis(0.0f);
        azrot.ToAngleAxis(azimuth, twistaxis);
        elrot.ToAngleAxis(elevation, twistaxis);
        azimuth = CMath::NormalizeAngle(azimuth, -3.14159274f);
        elevation = CMath::NormalizeAngle(elevation, -3.14159274f);
        if (!CMath::SameSign((-C3Vector::unitx * CQuaternion::QFromAngleAxis(elevation, C3Vector::unitz)).y, handdir.y))
            elevation = -elevation;

        float elbowazimuth = 0.0f;
        float elbowelevation = 0.0f;
        float handazimuth = 0.0f;
        float handelevation = 0.0f;
        if (kElbowNeuralNetwork)
        {
            float inputs[12] = {azimuth, elevation, handfd.x, handfd.y, handfd.z, handlt.x, handlt.y, handlt.z, handup.x, handup.y, handup.z, r};
            elbowazimuth = elbowaznn.Evaluate(inputs);
            elbowelevation = elbowelnn.Evaluate(inputs);
            handazimuth = handaznn.Evaluate(inputs);
            handelevation = handelnn.Evaluate(inputs);
        }
        elbowazimuth = CMath::NormalizeAngle(elbowazimuth, -3.14159274f);
        elbowelevation = CMath::NormalizeAngle(elbowelevation, -3.14159274f);
        handazimuth = CMath::NormalizeAngle(handazimuth, -3.14159274f);
        handelevation = CMath::NormalizeAngle(handelevation, -3.14159274f);

        C3Vector predelbowdir = -C3Vector::unitx;
        predelbowdir = predelbowdir * CQuaternion::QFromAngleAxis(elbowelevation, C3Vector::unitz);
        predelbowdir = predelbowdir * CQuaternion::QFromAngleAxis(elbowazimuth, C3Vector::unity);
        if (j == 0)
            predelbowdir.x = -predelbowdir.x;
        predelbowdir = predelbowdir * shoulderrot;
        float upperarmlen = (j1parent - j1).Mag() + sj1extradist;
        C3Vector predelbowpos = j1parent + upperarmlen * predelbowdir;

        C3Vector predhanddir = C3Vector::unitz;
        predhanddir = predhanddir * CQuaternion::QFromAngleAxis(handelevation, C3Vector::unitx);
        predhanddir = predhanddir * CQuaternion::QFromAngleAxis(handazimuth, C3Vector::unity);
        predhanddir = predhanddir * CQuaternion::QFromAngleAxis(elbowelevation, C3Vector::unitz);
        predhanddir = predhanddir * CQuaternion::QFromAngleAxis(elbowazimuth, C3Vector::unity);
        if (j == 0)
            predhanddir.x = -predhanddir.x;
        predhanddir = predhanddir * shoulderrot;
        float lowerarmlen = (j2 - j1).Mag() + sj2extradist;
        C3Vector predhandpos = predelbowpos + lowerarmlen * predhanddir;

        C3Vector fixupup = spinetrans.R().LeftMultUnitY();
        C3Vector predtohanddir = (predhandpos - j1parent).Normalized();
        C3Vector actualtohanddir = (effectortrans.T() - j1parent).Normalized();
        CQuaternion fixuprot(predtohanddir, actualtohanddir);
        CQuaternion fixupyaw = fixuprot.Twist(fixupup).Normalized();
        C3Vector fixupelbowdir = predelbowdir;
        fixupelbowdir = fixupelbowdir * fixupyaw;
        C3Vector fixupleft(0.0f);
        if (CMath::FuzzyCmpLT(CMath::Abs(C3Vector::Dot(fixupup, fixupelbowdir)), 1.0f, 4.76837158e-07f))
            fixupleft = C3Vector::Cross(fixupup, fixupelbowdir).Normalized();
        else
            fixupleft = spinetrans.R().LeftMultUnitX();
        C3Vector fixuptohanddir = (predtohanddir * fixupyaw).Normalized();
        fixuprot = CQuaternion(fixuptohanddir, actualtohanddir);
        CQuaternion fixuppitch = fixuprot.Twist(fixupleft);
        fixupelbowdir = fixupelbowdir * fixuppitch;
        C3Vector fixupelbowpos = j1parent + upperarmlen * fixupelbowdir;
        if (kElbowLinearRegression || kElbowNeuralNetwork)
            polevector = fixupelbowpos - j1parent;

        CTransfQ poleeffector;
        poleeffector.SetT(polevector);
        EIKBlends ik = j == 0 ? eLHandToControllerIK : eRHandToControllerIK;
        SetIKEffector(hcomp, ik, CTransfQ(effectortrans));
        SetIKEffectorPole(hcomp, ik, poleeffector);
        SetIKBlend(hcomp, ik, target, speed, 0.0f, 0.0f);
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdateGamepadArmIK(SCompactPoolHandle hcomp, unsigned int leftattached, unsigned int rightattached, const C3Vector &attachposleft, const C3Vector &attachposright)
{
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx)
    {
        EArm arm = (EArm)armidx;
        EIKBlends ik = arm == eLeftArm ? eLHandToControllerIK : eRHandToControllerIK;
        unsigned int attached = arm == eLeftArm ? leftattached : rightattached;
        float ikblendtarget = 0.0f;
        float ikblendtime = 0.0f;
        CTransfQS effector;
        if (attached)
        {
            C3Vector effectorpos = arm == eLeftArm ? attachposleft : attachposright;
            ikblendtime = 0.2f;
            ikblendtarget = 1.0f;
            CTransfQS modeltrans = ToLocal(hcomp);
            modeltrans.Invert();
            effector.SetT(effectorpos);
            effector.Append(modeltrans);
        }
        else
        {
            ikblendtime = 0.3f;
            ikblendtarget = 0.0f;
            effector = CTransfQS(IKControl(hcomp, ik).Effector());
        }
        SetIKEffector(hcomp, ik, CTransfQ(effector));
        SetIKBlend(hcomp, ik, ikblendtarget, ikblendtime, 0.0f, 0.0f);
        SetIKOriBlend(hcomp, ik, 0.0f, 0.0f, 0.0f, 0.0f);

        CTransfQ j1parenttrans = armidx == 0 ? GetLeftArm1Joint(hcomp) : GetRightArm1Joint(hcomp);
        CTransfQ j1trans = armidx == 0 ? GetLeftArm2Joint(hcomp) : GetRightArm2Joint(hcomp);
        CTransfQ j2trans = armidx == 0 ? GetLeftHandJoint(hcomp) : GetRightHandJoint(hcomp);
        C3Vector parentdir = j1parenttrans.T() - j1trans.T();
        C3Vector childdir = j2trans.T() - j1trans.T();
        C3Vector animpolevector = (parentdir + childdir) * -1.0f;
        SetIKEffectorPole(hcomp, ik, CTransfQ(animpolevector, CQuaternion(), 1.0f));
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdateAnimation(SCompactPoolHandle hcomp, unsigned int grabbing, float dt, __int64)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;

    CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
    SCompactPoolHandle hanim = ci.anim.Component();
    CAnimPose &pose = animcs->WritableCurrentPose(hanim);
    const CSkeletonData &skel = pose.Skeleton();

    float restfactor = 0.0f;
    const float kMaxRestDistance = 1.775f;
    const float kMinRestDistance = 1.25f;
    CTransfQS worldxf = ToLocal(hcomp);
    C3Vector down = -worldxf.R().LeftMultUnitY();
    CRay ray;
    SMeshHit hit;
    ray.From(worldxf.T(), worldxf.T() + down * kMaxRestDistance);
    float rayt;
    if (CR14TouchInteractQuery::RayQueryStatic(gamespace, ray, hit, rayt))
    {
        restfactor = (rayt * kMaxRestDistance - kMinRestDistance) / (kMaxRestDistance - kMinRestDistance);
        restfactor = 1.0f - restfactor;
        restfactor = CMath::Clamp(restfactor, 0.0f, 1.0f);
    }
    ci.minrestyweight = restfactor;

    pose.ToSpace(eJointPoseJointSpace);
    CTempAnimPose proceduralpose;
    proceduralpose.Initialize(skel);
    proceduralpose.Copy(ci.neutralpose);
    if (ci.flags.False(eHasPoseHistory))
    {
        ci.prevpose.Copy(proceduralpose);
        for (unsigned __int64 i = 0; i < eNumJoints; ++i)
            ResetJoint(ci.joints[i], ci.prevpose);
    }

    CPhysicsCS::MT *physcs = ci.phys.ComponentSystem<CPhysicsCS>();
    SCompactPoolHandle hphys = ci.phys.Component();
    C3Vector prevvel = ci.bufferedvel[ci.curvelidx];
    C3Vector vel = physcs->LocalVelocity(hphys);
    ci.curvelidx = ci.curvelidx ? ci.curvelidx - 1 : 19;
    ci.bufferedvel[ci.curvelidx] = vel;
    CQuaternion toobjectrot = ToLocal(hcomp).R().Conjugate();

    if (ci.flags.True(eHasPoseHistory))
    {
        float deltasmoothfactor = 2.5f * dt;
        float accel = (vel - prevvel).Mag() / dt;
        if (accel > 10.0f)
            ci.jointsmoothfactor = 1.0f;
        else if (accel > 4.0f)
            ci.jointsmoothfactor -= deltasmoothfactor;
        else if (accel < 2.0f)
            ci.jointsmoothfactor += deltasmoothfactor;
        ci.jointsmoothfactor = CMath::Clamp(ci.jointsmoothfactor, 1.0f, 4.0f);

        float tgtrestweight;
        if (grabbing)
        {
            tgtrestweight = 0.08f;
            if (tgtrestweight < ci.restweight)
                ci.restweight = 0.08f;
        }
        else if (accel > 10.0f)
        {
            tgtrestweight = 0.0f;
            ci.restweightvel = tgtrestweight;
            ci.restweight = tgtrestweight;
        }
        else if (accel > 5.0f)
            tgtrestweight = 0.0f;
        else if (accel > 1.0f)
            tgtrestweight = 0.2f * (1.0f - (accel - 1.0f) * 0.25f);
        else
            tgtrestweight = 0.2f;

        float restweightaccel = (0.002f + 0.048f * (1.0f - CMath::Clamp(vel.SquaredMag(), 0.0f, 1.0f))) * 90.0f;
        ci.restweightvel = CMath::Lerp(restweightaccel * dt, ci.restweightvel, 0.9f);
        ci.restweight = CMath::Lerp(ci.restweightvel * dt, ci.restweight, tgtrestweight);

        const float kKickBlendTime = 0.1f;
        const float kMinKickAccel = 10.0f;
        const float kMaxKickAccel = 160.0f;
        if (ci.flags.True(ePrevUpdateGrabbing) && !grabbing && accel > kMinKickAccel && vel.SquaredMag() > 3.81469727e-06f && CMath::FuzzyCmpGT(vel.SquaredMag(), 0.0f, 4.76837158e-07f))
        {
            C3Vector veldir = (vel * toobjectrot).Normalized();
            if (CMath::FuzzyCmpLT(veldir.z, -0.707106769f, 4.76837158e-07f))
            {
                float kickweight = (accel - kMinKickAccel) / (kMaxKickAccel - kMinKickAccel);
                kickweight = CMath::Clamp(kickweight, 0.0f, 1.0f);
                ci.kickweightblender->StartBlend(kickweight, kKickBlendTime, 0.0f, 0.0f);
                PlayKick(hcomp);
            }
        }
        ci.flags.SetTo(ePrevUpdateGrabbing, grabbing);
    }

    for (unsigned __int64 i = 0; i < eNumJoints; ++i)
        UpdateJoint(ci.joints[i], proceduralpose, toobjectrot, ci, dt);
    ci.prevpose.Copy(proceduralpose);
    for (unsigned __int64 i = 0; i < eNumJoints; ++i)
        ApplyProceduralJoint(ci.joints[i], pose, proceduralpose, ci);

    CTransfQS rootxf;
    proceduralpose.Joint(ci.rootjntidx, rootxf);
    pose.SetJoint(ci.rootjntidx, rootxf);
    TranslateToHead(pose, ci);
    pose.ToSpace(eJointPoseObjectSpace);
    RemoveAnimatedRotation(pose, ci);
    UpdateAnimBlenders(hcomp, dt);
    ci.flags.Set(eHasPoseHistory);
}
}
}

namespace NRadEngine {
void NRadGame::CR14BodyCS::UpdateAnimBlenders(SCompactPoolHandle hcomp, float dt)
{
    NRadGame::SR14BodyCI &ci = components.Get(hcomp);
    ci.lookweightblender->Update(dt);
    ci.lookpitchblender->Update(dt);
    ci.lookyawblender->Update(dt);
    ci.lookrollblender->Update(dt);
    ci.xyboostblender->Update(dt);
    ci.yboostblender->Update(dt);
    ci.leftrightboostblender->Update(dt);
    ci.updownboostblender->Update(dt);
    ci.kickweightblender->Update(dt);
    ci.clavicleweightblender[0]->Update(dt);
    ci.claviclerotationblender[0]->Update(dt);
    ci.clavicleweightblender[1]->Update(dt);
    ci.claviclerotationblender[1]->Update(dt);
    UpdateIKBlenders(hcomp, dt);
}
}

namespace NRadEngine {
void NRadGame::CR14BodyCS::UpdateIKBlenders(SCompactPoolHandle hcomp, float dt)
{
    NRadGame::SR14BodyCI &ci = components.Get(hcomp);
    NRadGame::CBodyIKBlender *ctrl = ci.ikcontrols[eLHandToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eRHandToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eLHandToControllerIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eRHandToControllerIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eLStretchHandToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eRStretchHandToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eLStretchArmToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
    ctrl = ci.ikcontrols[eRStretchArmToWorldIK];
    ctrl->posblender.Update(dt);
    ctrl->oriblender.Update(dt);
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdatePosePrePhysics(SCompactPoolHandle hcomp)
{
    SR14BodyCI &ci = components.Get(hcomp);
    CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
    CAnimPose &pose = animcs->WritableCurrentPose(ci.anim.Component());
    EJointPoseSpace space = pose.Space();
    ci.basepose.Copy(pose);
    pose.Copy(ci.cachedpose);
    pose.ToSpace(space);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::UpdatePosePostPhysics(SCompactPoolHandle cmpt) {
    SR14BodyCI &ci = components.Get(cmpt);
    CAnimPose &pose = ci.anim.ComponentSystem<CAnimationCS>()->WritableCurrentPose(ci.anim.Component());
    pose.Copy(ci.basepose);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::CachePosePostAnim(SCompactPoolHandle cmpt) {
    SR14BodyCI &ci = components.Get(cmpt);
    const CAnimPose &curpose = ci.anim.ComponentSystem<CAnimationCS>()->GetST()->CurrentPose(ci.anim.Component());
    ci.cachedpose.Copy(curpose);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::CopyAnimPoseFromBody(SCompactPoolHandle hcomp, CLocalComponentHandle<CR14BodyCS> &otherbody)
{
    CR14BodyCS *othercs = otherbody.ComponentSystem<CR14BodyCS>()->GetST();
    const CLocalComponentHandle<CAnimationCS> &otheranim = othercs->Anim(otherbody.Component());
    const CAnimPose &otherpose = otheranim.ComponentSystem<CAnimationCS>()->CurrentPose(otheranim.Component());
    SR14BodyCI &ci = components.Get(hcomp);
    CAnimPose &mypose = ci.anim.ComponentSystem<CAnimationCS>()->GetST()->WritableCurrentPose(ci.anim.Component());
    mypose.Transforms().Copy(otherpose.Transforms());
    mypose.TransformsNU().Copy(otherpose.TransformsNU());
}
}
}

namespace NRadEngine {
namespace NRadGame {
const CTransfQS &CR14BodyCS::ToLocal(SCompactPoolHandle hcomp)
{
    SR14BodyCI &ci = components.Get(hcomp);
    RAD_ASSERT(ci.model.Valid());
    CModelCS::MT *modelcs = ci.model.ComponentSystem<CModelCS>();
    CTransfQ transf = modelcs->ComputeLocalToWorldTransfQ(ci.model.Component());
    ci.modeltransform.SetR(transf.R());
    ci.modeltransform.SetT(transf.T());
    return ci.modeltransform;
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::ResetBodySprings(SCompactPoolHandle hcomp) {
    NRadGame::SR14BodyCI &ci = components.Get(hcomp);
    CQuaternion q;
    q.Identity();
    ci.bodyspring.Reset(q);
    ci.helmetyawspring.Reset(q);
    ci.helmetpitchspring.Reset(q);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::SetBodyVisible(SCompactPoolHandle hcomp, unsigned int visible)
{
    SR14BodyCI &ci = components.Get(hcomp);
    ci.model.ComponentSystem<CModelCS>()->DeferredSetVisible(ci.model.Component(), visible);
}
}
}

namespace NRadEngine { namespace NRadGame {
const CBodyIKBlender &CR14BodyCS::IKControl(SCompactPoolHandle hcomp, EIKBlends idx) const
{
    return *components.Get(hcomp).ikcontrols[idx];
}
}}

namespace NRadEngine {
void NRadGame::CR14BodyCS::SetIKBlend(SCompactPoolHandle h, EIKBlends idx, float target, float speed, float in, float out)
{
    SR14BodyCI &ci = components.Get(h);
    RAD_ASSERT((unsigned __int64)idx < ci.ikcontrols.Used());
    ci.ikcontrols[idx]->StartBlend(target, speed, in, out);
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetIKOriBlend(SCompactPoolHandle hcomp, EIKBlends idx, float target, float speed, float smoothin, float smoothout)
{
    SR14BodyCI &ci = components.Get(hcomp);
    RAD_ASSERT((unsigned __int64)idx < ci.ikcontrols.Used());
    ci.ikcontrols[idx]->OriBlender().StartBlend(target, speed, smoothin, smoothout);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetIKEffector(SCompactPoolHandle hcomp, EIKBlends idx, const CTransfQ &trans)
{
    SR14BodyCI &ci = components.Get(hcomp);
    RAD_ASSERT((unsigned __int64)idx < ci.ikcontrols.Used());
    ci.ikcontrols[idx]->Effector() = trans;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetIKEffectorPole(SCompactPoolHandle hcomp, EIKBlends idx, const CTransfQ &trans)
{
    SR14BodyCI &ci = components.Get(hcomp);
    RAD_ASSERT((unsigned __int64)idx < ci.ikcontrols.Used());
    ci.ikcontrols[idx]->EffectorPole() = trans;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::PlayGripAnim(SCompactPoolHandle component, CSymbol64 anim, CSymbol64 animset, CSymbol64 node, unsigned int hand, unsigned __int64 duration) {
    PlayGripAnim(component, anim, animset, node, hand, STransitionParms(duration));
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::PlayGripAnim(SCompactPoolHandle hcomp, CSymbol64 animset, CSymbol64 anim, CSymbol64 assetctxt, unsigned int lefthand, const STransitionParms &trans)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;
    SPlayAnimSpec spec;
    spec.animset = animset;
    spec.name = anim;
    spec.treemode = ePlayLooping;
    spec.parentnode = lefthand ? RAD_SYM("lefthand") : RAD_SYM("righthand");
    spec.transitionparms = trans;
    CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
    animcs->PlayAnimation(ci.anim.Component(), spec, assetctxt, 0);
    if (lefthand)
    {
        if (ci.lefthandtgt.Valid())
            ci.lefthandtgt->Root()->FreezeBlenders(1);
    }
    else
    {
        if (ci.righthandtgt.Valid())
            ci.righthandtgt->Root()->FreezeBlenders(1);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::PlayDefaultGripAnim(SCompactPoolHandle hcomp, unsigned int lefthand, unsigned int instant)
{
    STransitionParms trans(instant ? 0 : 0x51612);
    PlayDefaultGripAnim(hcomp, lefthand, trans);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::PlayDefaultGripAnim(SCompactPoolHandle hcomp, unsigned int lefthand, const STransitionParms &trans)
{
    SR14BodyCI &ci = components.Get(hcomp);
    if (!(*datatable)[ci.dataidx].Primary())
        return;
    SPlayAnimSpec spec;
    spec.animset = lefthand ? kLeftHandGestureAnimSetName : kRightHandGestureAnimSetName;
    spec.name = lefthand ? kLeftHandGestureAnimName : kRightHandGestureAnimName;
    spec.treemode = ePlayLooping;
    spec.parentnode = lefthand ? RAD_SYM("lefthand") : RAD_SYM("righthand");
    spec.transitionparms = trans;
    CAnimationCS::MT *animcs = ci.anim.ComponentSystem<CAnimationCS>();
    animcs->DeferredPlayAnimation(ci.anim.Component(), spec, gamespace->LevelName(), lefthand ? &ci.lefthandtgt : &ci.righthandtgt);
}
}
}

namespace NRadEngine {
void NRadGame::CR14BodyCS::AttachToArmJoint(SCompactPoolHandle h, CNode3D* node, CSymbol64 joint)
{
    auto& model = components.Get(h).model;
    CModelCS* system = model.compsys;
    unsigned int idx = system->JointIndex(model.Component(), joint);
    if (idx != ~0u)
        system->AttachToJoint(node, model.Component(), idx);
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14BodyCS::UpdateSetAnimPoseDirty()
{
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14BodyCI &ci = components.entries[i];
        CAnimationCS *animcs = ci.anim.ComponentSystem<CAnimationCS>()->GetST();
        unsigned int primary = (*datatable)[ci.dataidx].Primary();
        if (primary)
            animcs->SetAnimPoseDirty(ci.anim.Component());
        else
            animcs->SetIKPoseDirty(ci.anim.Component());
    }
}
void CR14BodyCS::ControllerToHandJointOffset(SCompactPoolHandle hcomp, EArm arm, C3Vector &posoffset, CQuaternion &orioffset) const
{
    if (components.IsValidHandle(hcomp))
    {
        SR14BodyCI &ci = components.Get(hcomp);
        if (arm == eRightArm)
        {
            posoffset = ci.rightctrltohand.T();
            orioffset = ci.rightctrltohand.R();
        }
        else
        {
            posoffset = ci.leftctrltohand.T();
            orioffset = ci.leftctrltohand.R();
        }
    }
    else
    {
        posoffset = C3Vector::zero;
        orioffset = CQuaternion::identity;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetSyncGrabActive(SCompactPoolHandle cmpt, unsigned int active, unsigned int left) {
    unsigned int mask = left ? 1 : 2;
    components.Get(cmpt).flags.SetTo(mask, active);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14BodyCS::SyncGrabActive(SCompactPoolHandle cmpt, unsigned int left) { return components.Get(cmpt).flags.True(left ? 1 : 2); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetSyncGrabHandToObj(SCompactPoolHandle cmpt, unsigned int enable, unsigned int left) {
    unsigned int flag = left ? 4 : 8;
    components.Get(cmpt).flags.SetTo(flag, enable);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14BodyCS::SyncGrabHandToObj(SCompactPoolHandle cmpt, unsigned int left) { return components.Get(cmpt).flags.True(left ? 4 : 8); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14BodyCS::SetSyncGrabBlendOutTime(SCompactPoolHandle component, unsigned int lefthand, float time) {
    unsigned int index = lefthand ? 0 : 1;
    components.Get(component).syncgrabblendouttime[index] = time;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14BodyCS::SyncGrabBlendOutTime(SCompactPoolHandle cmpt, unsigned int left) { return components.Get(cmpt).syncgrabblendouttime[left ? 0 : 1]; }
}}

namespace NRadEngine { namespace NRadGame {
const float SR14BodyCI::kMinJointSmoothFactor = 1.0f;
const float SR14BodyCI::kMaxJointSmoothFactor = 4.0f;
}}
