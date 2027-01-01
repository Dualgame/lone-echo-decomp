#include "engine/libs/properties/cpropertylist.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14sandycs.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "essentials/csymbol64.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/ccapsule.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {

unsigned int CR14SandyCS::JointInExclusionTable(CSymbol64 joint) {
    for (unsigned __int64 i = 0; i < jointboundingsphereexclusions.Used(); ++i)
        if (joint == jointboundingsphereexclusions[i])
            return 1;
    return 0;
}
}}
namespace NRadEngine {
namespace NRadGame {
CR14SandyCS::CR14SandyCS(const CComponentSystemInit & init)
    : CComponentSystem(init),
      eventcbhandle(0xffffffffffffffffull),
      jointboundingsphereexclusions(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
      jointsboundingcapsuleadditions(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
      datatable(0) {}
}
}

namespace NRadEngine { namespace NRadGame {
CR14SandyCS::~CR14SandyCS() {}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SandyCS::CreateJointExclusionTable() {
    jointboundingsphereexclusions.Reserve(256);
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Index1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Index2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Index3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Thumb1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Thumb2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Thumb3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Middle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Middle2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Middle3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_RingMetacarpals1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Ring1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Ring2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Ring3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_PinkyMetacarpals1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Pinky1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Pinky2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Pinky3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Thumb1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Thumb2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Thumb3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Index1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Index2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Index3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Middle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Middle2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Middle3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_RingMetacarpals1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Ring1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Ring2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Ring3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_PinkyMetacarpals1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Pinky1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Pinky2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Pinky3"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Toe1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Toe1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_ArmGameIkOppHand1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_ArmGameIkOppHand1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_ArmGameIkOppHandItem1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_ArmGameIkOppHandItem1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_ArmGameIk1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_ArmGameIk1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_LegGameIk1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_LegGameIk1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_BottomCoatPhysics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_PantsPhysics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentRifle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentBlade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentPistol1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_HolsterBlade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_HolsterRifle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HandPistol1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_HandPistol1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_Rope1Physics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_Rope2Physics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_CapePhysics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HandBlade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HandBFG1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HandRifle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HandGrenade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Arm2Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Arm2Twist2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Arm1Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Arm1Twist2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Arm2Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Arm2Twist2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Arm1Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Arm1Twist2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_HandBlade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_HandBFG1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_HandRifle1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_HandGrenade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_HolsterCommunicator1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_RopeArm1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HolsterPocket1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HolsterCompress1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_HolsterCompress2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_HolsterPistol1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_CoatLeg1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_CoatLeg2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_CoatLeg1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_CoatLeg2"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_CoatPelvis1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Leg1Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_FootTwist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_FootTwist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_L1_Leg1TwistPhysics1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Leg1Twist1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_R1_Leg1TwistPhysics1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_HolsterGrenade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentGrenade1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_Sheath1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_CameraTarget1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_TopCoatPhysics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentBFG1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_Rope1Physics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_Rope2Physics"));
    jointboundingsphereexclusions.Grow(RAD_SYM("EXP_C1_NoParentPistol1"));
    jointboundingsphereexclusions.Grow(RAD_SYM("ZeroJoint"));
    jointboundingsphereexclusions.Grow(RAD_SYM("SyncJoint"));
}
void CR14SandyCS::CreateCapsuleInclusionTable() {
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Arm1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Arm2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Arm2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Hand1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Arm1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Arm2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Arm2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Hand1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Leg1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Leg2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Leg2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_L1_Foot1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Leg1"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Leg2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Leg2"));
    jointsboundingcapsuleadditions.Grow(RAD_SYM("EXP_R1_Foot1"));
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int cameraisclippingsandy;

void CR14SandyCS::FadeOnProximityToJoint() {
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    C3Vector headpos = playernavcs->FinalTransform(hplayernav.Component()).T();
    CCharacterAnimationCS::MT *charanimcs = hcharanim.ComponentSystem<CCharacterAnimationCS>();
    SCompactPoolHandle hanim = hcharanim.Component();
    CModelCS::MT *modelcs = hmodel.ComponentSystem<CModelCS>();
    SCompactPoolHandle hmodelcomp = hmodel.Component();
    const CSkeletonData &skeleton = charanimcs->Skeleton(hanim);
    unsigned int pelvisidx = skeleton.JointLookup(RAD_SYM("EXP_C1_Pelvis2"));
    const CAnimPose &pose = charanimcs->CurrentPose(hanim);
    CTransfQ pelvis = pose.TransformUsage(eJointTransform)[pelvisidx];
    pelvis.Append(modelcs->ComputeLocalToWorldTransfQ(hmodelcomp));
    C3Vector offset = headpos - pelvis.T();
    float dist = offset.Mag();
    float fade = 0.0f;
    unsigned int clipping = 0;
    float radius = 0.08f;
    if (dist < 1.0f) {
        for (unsigned int i = 0; i < skeleton.NumJoints(); ++i) {
            CSymbol64 name = charanimcs->JointName(hanim, i);
            if (JointInExclusionTable(name))
                continue;
            const CTransfQ &local = pose.TransformUsage(eJointTransform)[i];
            CTransfQ localtoworld = modelcs->ComputeLocalToWorldTransfQ(hmodelcomp);
            CTransfQ joint = local;
            joint.Append(localtoworld);
            if (name == RAD_SYM("EXP_C1_Head1") || name == RAD_SYM("EXP_C1_Spine1") || name == RAD_SYM("EXP_C1_Spine2") || name == RAD_SYM("EXP_C1_Spine3") || name == RAD_SYM("EXP_C1_Pelvis1") ||
                name == RAD_SYM("EXP_C1_Pelvis2"))
                radius = 0.19f;
            offset = headpos - joint.T();
            dist = offset.Mag();
            if (dist < radius) {
                float jointfade = (radius - dist) / radius;
                clipping = 1;
                if (jointfade > fade)
                    fade = jointfade;
            }
            radius = 0.08f;
        }
        for (unsigned __int64 i = 0; jointsboundingcapsuleadditions.Used() && i + 1 < jointsboundingcapsuleadditions.Used(); i += 2) {
            if (i >= 4)
                radius = 0.1f;
            CCapsule capsule = GenerateCapsuleBetweenJoints(jointsboundingcapsuleadditions[i], jointsboundingcapsuleadditions[i + 1], radius);
            if (capsule.Intersects(headpos)) {
                float along;
                float capsuledist = (headpos - CGeoMath::ClosestPointOnSegment(capsule.p0, capsule.p1, headpos, along)).Mag();
                float capsulefade = (radius - capsuledist) / radius;
                clipping = 1;
                if (capsulefade > fade)
                    fade = capsulefade;
            }
            radius = 0.08f;
        }
    }
    fade = CMath::Clamp(fade * 10.0f, 0.0f, 0.97f);
    const SR14SandyCD::SProperties &data = (*datatable)[0];
    if (clipping) {
        if (!cameraisclippingsandy) {
            SendEvent(data.eventenablecamerafade);
            cameraisclippingsandy = 1;
        }
    } else if (cameraisclippingsandy) {
        SendEvent(data.eventdisablecamerafade);
        cameraisclippingsandy = 0;
    }
}

void CR14SandyCS::SendEvent(CSymbol64 event) { gamespace->SendComponentEvent(event, SActor(), kEmptySymbol); }

CCapsule CR14SandyCS::GenerateCapsuleBetweenJoints(CSymbol64 from, CSymbol64 to, float radius) {
    CCharacterAnimationCS::MT *charanimcs = hcharanim.ComponentSystem<CCharacterAnimationCS>();
    SCompactPoolHandle hanim = hcharanim.Component();
    CModelCS::MT *modelcs = hmodel.ComponentSystem<CModelCS>();
    SCompactPoolHandle hmodelcomp = hmodel.Component();
    const CAnimPose &pose = charanimcs->CurrentPose(hanim);
    const CSkeletonData &skeleton = charanimcs->Skeleton(hanim);
    unsigned __int64 idx = skeleton.JointLookup(from);
    CTransfQ fromjoint = pose.TransformUsage(eJointTransform)[idx];
    fromjoint.Append(modelcs->ComputeLocalToWorldTransfQ(hmodelcomp));
    idx = skeleton.JointLookup(to);
    CTransfQ tojoint = pose.TransformUsage(eJointTransform)[idx];
    tojoint.Append(modelcs->ComputeLocalToWorldTransfQ(hmodelcomp));
    C3Vector frompos = fromjoint.T();
    C3Vector topos = tojoint.T();
    CCapsule capsule(frompos, topos, radius);
    return capsule;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SandyCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CR14SandyCS::InitSandyCI, 0));
    hmodel.Find(gamespace, CR14Utils::kActorIDSandy, kEmptySymbol);
    hheadmodel.Find(gamespace, CR14Utils::kActorIDSandy, RAD_SYM("head"));
    if (!hmodel.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14sandycs.cpp", 381, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Sandy because couldn't find the  model component");
    hphysics.Find(gamespace, CR14Utils::kActorIDSandy, kEmptySymbol);
    if (!hphysics.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14sandycs.cpp", 387, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Sandy because couldn't find the physics component");
    hcharanim.Find(gamespace, CR14Utils::kActorIDSandy, kEmptySymbol);
    if (!hcharanim.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14sandycs.cpp", 393, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Sandy because couldn't find the character animation component");
    hplayernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14sandycs.cpp", 398, RAD_SYM("RAD:DATA ERROR"), "Failed to initialize R14Sandy because couldn't find the player nav component");
    eventcbhandle = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14SandyCS, &CR14SandyCS::EventCB>(this, kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SandyCS::Shutdown() {
    if (eventcbhandle != (unsigned __int64)-1) {
        gamespace->GetST()->UnregisterEventListener<SComponentEvent>(eventcbhandle);
        eventcbhandle = (unsigned __int64)-1;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SandyCS::Update() {}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SandyCS::EventCB(const SComponentEvent& event) {
    const SR14SandyCD::SProperties& data = (*datatable)[0];
    if (event.name == data.eventdemolaunched) {
        CComponentHandle<CR14BatteryPackCS> hbattery;
        hbattery.Find(hplayernav, kEmptySymbol);
        if (hbattery.Valid())
            hbattery.ComponentSystem<CR14BatteryPackCS>()->DeferredReset(hbattery.Component());
    }
    return 0;
}
}}
