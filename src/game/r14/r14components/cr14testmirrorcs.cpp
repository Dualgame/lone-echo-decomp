#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14testmirrorcs.h"
#include "components/ccomponentsystem.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kLeftJoints[] = {
    RAD_SYM("EXP_L1_Arm1"),
    RAD_SYM("EXP_L1_Arm1Twist1"),
    RAD_SYM("EXP_L1_Arm1Twist2"),
    RAD_SYM("EXP_L1_Arm2"),
    RAD_SYM("EXP_L1_Arm2Stretch1"),
    RAD_SYM("EXP_L1_Arm2Twist1"),
    RAD_SYM("EXP_L1_Arm2Twist2"),
    RAD_SYM("EXP_L1_Arm3"),
    RAD_SYM("EXP_L1_ArmGameIk1"),
    RAD_SYM("EXP_L1_ArmGameIkOppHand1"),
    RAD_SYM("EXP_L1_ArmGameIkOppHandItem1"),
    RAD_SYM("EXP_L1_Clav1"),
    RAD_SYM("EXP_L1_CoatLeg1"),
    RAD_SYM("EXP_L1_CoatLeg2"),
    RAD_SYM("EXP_L1_ComputerDisplayAttach1"),
    RAD_SYM("EXP_L1_Foot1"),
    RAD_SYM("EXP_L1_FootTwist1"),
    RAD_SYM("EXP_L1_Hand1"),
    RAD_SYM("EXP_L1_Hand1Stretch1"),
    RAD_SYM("EXP_L1_HandBFG1"),
    RAD_SYM("EXP_L1_HandBlade1"),
    RAD_SYM("EXP_L1_HandGrenade1"),
    RAD_SYM("EXP_L1_HandPistol1"),
    RAD_SYM("EXP_L1_HandRifle1"),
    RAD_SYM("EXP_L1_HolsterCompress1"),
    RAD_SYM("EXP_L1_HolsterCompress2"),
    RAD_SYM("EXP_L1_HolsterPocket1"),
    RAD_SYM("EXP_L1_Index1"),
    RAD_SYM("EXP_L1_Index2"),
    RAD_SYM("EXP_L1_Index3"),
    RAD_SYM("EXP_L1_Leg1"),
    RAD_SYM("EXP_L1_Leg1Twist1"),
    RAD_SYM("EXP_L1_Leg1TwistPhysics1"),
    RAD_SYM("EXP_L1_Leg2"),
    RAD_SYM("EXP_L1_Leg2Dbl1"),
    RAD_SYM("EXP_L1_Leg2Dbl2"),
    RAD_SYM("EXP_L1_LegGameIk1"),
    RAD_SYM("EXP_L1_Middle1"),
    RAD_SYM("EXP_L1_Middle2"),
    RAD_SYM("EXP_L1_Middle3"),
    RAD_SYM("EXP_L1_PalmPad1"),
    RAD_SYM("EXP_L1_Pinky1"),
    RAD_SYM("EXP_L1_Pinky2"),
    RAD_SYM("EXP_L1_Pinky3"),
    RAD_SYM("EXP_L1_PinkyMetacarpals1"),
    RAD_SYM("EXP_L1_PinkyPad1"),
    RAD_SYM("EXP_L1_Ring1"),
    RAD_SYM("EXP_L1_Ring2"),
    RAD_SYM("EXP_L1_Ring3"),
    RAD_SYM("EXP_L1_RingMetacarpals1"),
    RAD_SYM("EXP_L1_Thumb1"),
    RAD_SYM("EXP_L1_Thumb2"),
    RAD_SYM("EXP_L1_Thumb3"),
    RAD_SYM("EXP_L1_ThumbPiston1"),
    RAD_SYM("EXP_L1_ThumbPiston2"),
    RAD_SYM("EXP_L1_Toe1"),
    RAD_SYM("EXP_L1_ToolAttach1"),
    RAD_SYM("EXP_L1_TouchController1"),
};
static const CSymbol64 kRightJoints[] = {
    RAD_SYM("EXP_R1_Arm1"),
    RAD_SYM("EXP_R1_Arm1Twist1"),
    RAD_SYM("EXP_R1_Arm1Twist2"),
    RAD_SYM("EXP_R1_Arm2"),
    RAD_SYM("EXP_R1_Arm2Stretch1"),
    RAD_SYM("EXP_R1_Arm2Twist1"),
    RAD_SYM("EXP_R1_Arm2Twist2"),
    RAD_SYM("EXP_R1_Arm3"),
    RAD_SYM("EXP_R1_ArmGameIk1"),
    RAD_SYM("EXP_R1_ArmGameIkOppHand1"),
    RAD_SYM("EXP_R1_ArmGameIkOppHandItem1"),
    RAD_SYM("EXP_R1_Clav1"),
    RAD_SYM("EXP_R1_CoatLeg1"),
    RAD_SYM("EXP_R1_CoatLeg2"),
    RAD_SYM("EXP_R1_ComputerDisplayAttach1"),
    RAD_SYM("EXP_R1_Foot1"),
    RAD_SYM("EXP_R1_FootTwist1"),
    RAD_SYM("EXP_R1_Hand1"),
    RAD_SYM("EXP_R1_Hand1Stretch1"),
    RAD_SYM("EXP_R1_HandBFG1"),
    RAD_SYM("EXP_R1_HandBlade1"),
    RAD_SYM("EXP_R1_HandGrenade1"),
    RAD_SYM("EXP_R1_HandPistol1"),
    RAD_SYM("EXP_R1_HandRifle1"),
    RAD_SYM("EXP_R1_HolsterCompress1"),
    RAD_SYM("EXP_R1_HolsterCompress2"),
    RAD_SYM("EXP_R1_HolsterPocket1"),
    RAD_SYM("EXP_R1_Index1"),
    RAD_SYM("EXP_R1_Index2"),
    RAD_SYM("EXP_R1_Index3"),
    RAD_SYM("EXP_R1_Leg1"),
    RAD_SYM("EXP_R1_Leg1Twist1"),
    RAD_SYM("EXP_R1_Leg1TwistPhysics1"),
    RAD_SYM("EXP_R1_Leg2"),
    RAD_SYM("EXP_R1_Leg2Dbl1"),
    RAD_SYM("EXP_R1_Leg2Dbl2"),
    RAD_SYM("EXP_R1_LegGameIk1"),
    RAD_SYM("EXP_R1_Middle1"),
    RAD_SYM("EXP_R1_Middle2"),
    RAD_SYM("EXP_R1_Middle3"),
    RAD_SYM("EXP_R1_PalmPad1"),
    RAD_SYM("EXP_R1_Pinky1"),
    RAD_SYM("EXP_R1_Pinky2"),
    RAD_SYM("EXP_R1_Pinky3"),
    RAD_SYM("EXP_R1_PinkyMetacarpals1"),
    RAD_SYM("EXP_R1_PinkyPad1"),
    RAD_SYM("EXP_R1_Ring1"),
    RAD_SYM("EXP_R1_Ring2"),
    RAD_SYM("EXP_R1_Ring3"),
    RAD_SYM("EXP_R1_RingMetacarpals1"),
    RAD_SYM("EXP_R1_Thumb1"),
    RAD_SYM("EXP_R1_Thumb2"),
    RAD_SYM("EXP_R1_Thumb3"),
    RAD_SYM("EXP_R1_ThumbPiston1"),
    RAD_SYM("EXP_R1_ThumbPiston2"),
    RAD_SYM("EXP_R1_Toe1"),
    RAD_SYM("EXP_R1_ToolAttach1"),
    RAD_SYM("EXP_R1_TouchController1"),
};
}}
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/animation/data/canimpose.h"

namespace NRadEngine {
namespace NRadGame {
int CR14TestMirrorCS::InitTestMirrorCI(SR14TestMirrorCI &ci, const SR14TestMirrorCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    ci.nummodels = 0;
    CModelCS *mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    SComponentID mcompid;
    for (mcs->FirstActorComponent(compid.actor, mcompid); ci.nummodels < 4 && mcompid.actor.Valid(); mcs->NextActorComponent(mcompid))
    {
        ci.hselfmodel[ci.nummodels].Find(gamespace, compid.actor, mcompid.componentname);
        ci.hmirroredmodel[ci.nummodels].Find(gamespace, cd.mirroredactor, mcompid.componentname);
        if (ci.hselfmodel[ci.nummodels].Valid() && ci.hmirroredmodel[ci.nummodels].Valid())
            ++ci.nummodels;
        else
            ci.hselfmodel[ci.nummodels].Invalidate();
    }
    CSymbol64 helmetmodelname = RAD_SYM("head");
    CSymbol64 syncjointname = RAD_SYM("EXP_C1_SynchHelmet1");
    CLocalComponentHandle<CModelCS> primarymodel;
    primarymodel.Find(gamespace, compid.actor, kEmptySymbol);
    CLocalComponentHandle<CModelCS> helmetmodel;
    helmetmodel.Find(gamespace, compid.actor, helmetmodelname);
    if (primarymodel.Valid() && helmetmodel.Valid())
    {
        unsigned int jntidx = mcs->JointIndex(primarymodel.Component(), syncjointname);
        mcs->AttachModelToJoint(helmetmodel.Component(), primarymodel.Component(), jntidx);
    }
    ci.hselfanim.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hselftransf.Find(gamespace, compid.actor, kEmptySymbol);
    ci.hmirroredanim.Find(gamespace, cd.mirroredactor, kEmptySymbol);
    ci.hmirroredtransf.Find(gamespace, cd.mirroredactor, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
CR14TestMirrorCS::CR14TestMirrorCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components() {}
}
}

namespace NRadEngine { namespace NRadGame {
CR14TestMirrorCS::~CR14TestMirrorCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14TestMirrorCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14TestMirrorCS::InitTestMirrorCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14TestMirrorCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14TestMirrorCS::Update()
{
    for (unsigned __int64 i = 0; i < components.numenabled; ++i)
    {
        SR14TestMirrorCI ci = components.entries[i];
        if (ci.hselftransf.Valid() && ci.hmirroredtransf.Valid())
        {
            CTransformCS::MT *tcs = ci.hmirroredtransf.ComponentSystem<CTransformCS>();
            CTransfQ xf = tcs->ComputeLocalToWorldTransfQ(ci.hmirroredtransf.Component());
            xf.T().z = -xf.T().z;
            gamespace->DeferredWorldTeleport(components.owners[i].actor, xf);
            CModelCS::MT *selfmcs = ci.hselfmodel[0].ComponentSystem<CModelCS>();
            CModelCS::MT *othermcs = ci.hmirroredmodel[0].ComponentSystem<CModelCS>();
            for (unsigned __int64 m = 0; m < ci.nummodels; ++m)
            {
                SCompactPoolHandle selfcomp = ci.hselfmodel[m].Component();
                SCompactPoolHandle othercomp = ci.hmirroredmodel[m].Component();
                CQuaternion rot = othermcs->OffsetRotation(othercomp);
                selfmcs->DeferredSetOffsetRotation(selfcomp, rot);
            }
        }
        if (ci.hselfanim.Valid() && ci.hmirroredanim.Valid())
        {
            CAnimationCS *selfacs = ci.hselfanim.ComponentSystem<CAnimationCS>()->GetST();
            CAnimationCS *otheracs = ci.hmirroredanim.ComponentSystem<CAnimationCS>()->GetST();
            SCompactPoolHandle selfcomp = ci.hselfanim.Component();
            SCompactPoolHandle othercomp = ci.hmirroredanim.Component();
            const CAnimPose &otherpose = otheracs->CurrentPose(othercomp);
            CAnimPose &pose = selfacs->WritableCurrentPose(selfcomp);
            pose.Copy(otherpose);
        }
    }
}
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned int CR14TestMirrorCS::CopyComponentData(void *data, SActor actor, SComponentID compid) const {
    return GetComponentPropertiesDataT<SR14TestMirrorCD>(*static_cast<CTableXT<SR14TestMirrorCD::SProperties> *>(data), actor, *datatable, compid);
}
}
}
