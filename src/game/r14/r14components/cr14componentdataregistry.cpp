#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "engine/libs/components/ceventcs.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14bouncecs.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14dartcs.h"
#include "game/r14/r14components/cr14debughelmetuics.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/cr14headlookcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "game/r14/r14components/cr14impulsetohandtouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "game/r14/r14components/cr14inductiontouchinteractcs.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "game/r14/r14components/cr14killconditioncs.h"
#include "game/r14/r14components/cr14killvolcs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "game/r14/r14components/cr14parentedconstraintcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14translatetohandtouchtypecs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14platformcs.h"
#include "game/r14/r14components/cr14pointscancs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "game/r14/r14components/cr14propinputcs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14components/cr14rocketmancs.h"
#include "game/r14/r14components/cr14rotationconstraintcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14sandycs.h"
#include "game/r14/r14components/cr14acknowledgementcs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14components/cr14stickycs.h"
#include "game/r14/r14components/cr14stickysurfacecs.h"
#include "game/r14/r14components/cr14syncgrabcs.h"
#include "game/r14/r14components/cr14thrustcs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "game/r14/r14components/cr14testmirrorcs.h"
#include "game/r14/r14components/cr14approxphysicssimcs.h"
#include "game/r14/r14components/cr14pointscanoverridecs.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14gesturetargetcs.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "game/r14/r14components/cr14inputpointercs.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "game/r14/r14components/cr14menucontrollermodelcs.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/r14/r14components/cr14creditsuics.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
#include "game/r14/r14components/cr14standardpoics.h"
#include "game/r14/r14components/cr14furymodulecs.h"
#include "game/r14/r14components/cr14ragdollcs.h"
#include "game/r14/r14components/cr14componentdataregistry.h"
#include "engine/libs/components/ccomponentdatafactory.h"
#include "engine/libs/components/ccomponentdataregistry.h"
namespace NRadEngine {
namespace NRadGame {
#define R14_INSTALL_FACTORY(CS)                         \
    do {                                                \
        CComponentDataFactory factory;                  \
        factory.SetCreateFunction(CS::CreateDataS);     \
        factory.SetDestroyFunction(CS::DestroyDataS);   \
        factory.SetCloneFunction(CS::CloneDataS);       \
        factory.SetSaveLoadFunction(CS::SaveLoadDataS); \
        reg.RegisterFactory(CS::Identity_(), factory);  \
    } while (0)
void CR14ComponentDataRegistry::InstallFactories(CComponentDataRegistry &reg) {
    R14_INSTALL_FACTORY(CR14AreaDialogueCS);
    R14_INSTALL_FACTORY(CR14AtmosphereChangeCS);
    R14_INSTALL_FACTORY(CR14BatteryPackCS);
    R14_INSTALL_FACTORY(CR14BioSporeCS);
    R14_INSTALL_FACTORY(CR14BioSporeSpawnerCS);
    R14_INSTALL_FACTORY(CR14BodyCS);
    R14_INSTALL_FACTORY(CR14BounceCS);
    R14_INSTALL_FACTORY(CR14ButtonInteractCS);
    R14_INSTALL_FACTORY(CR14CollisionCS);
    R14_INSTALL_FACTORY(CR14ContactTrackerCS);
    R14_INSTALL_FACTORY(CR14CreepyBioCS);
    R14_INSTALL_FACTORY(CR14CutterToolCS);
    R14_INSTALL_FACTORY(CR14DampenerCS);
    R14_INSTALL_FACTORY(CR14DartCS);
    R14_INSTALL_FACTORY(CR14DebugHelmetUICS);
    R14_INSTALL_FACTORY(CR14DialoguePOICS);
    R14_INSTALL_FACTORY(CR14FutureCuttableCS);
    R14_INSTALL_FACTORY(CR14HeadlookCS);
    R14_INSTALL_FACTORY(CR14HoloArcInteractCS);
    R14_INSTALL_FACTORY(CR14HoloControlPanelInteractCS);
    R14_INSTALL_FACTORY(CR14HoloHoldInteractCS);
    R14_INSTALL_FACTORY(CR14HoloJunctionInteractCS);
    R14_INSTALL_FACTORY(CR14HoloRingsInteractCS);
    R14_INSTALL_FACTORY(CR14ImpulseToHandTouchTypeCS);
    R14_INSTALL_FACTORY(CR14ImpulseToHand2WayTouchTypeCS);
    R14_INSTALL_FACTORY(CR14ImpulseToHand2Way2HandTouchTypeCS);
    R14_INSTALL_FACTORY(CR14InAtmosphereCS);
    R14_INSTALL_FACTORY(CR14InductionSliderInteractCS);
    R14_INSTALL_FACTORY(CR14InductionTouchInteractCS);
    R14_INSTALL_FACTORY(CR14InteractOutputCS);
    R14_INSTALL_FACTORY(CR14JunctionTouchInteractCS);
    R14_INSTALL_FACTORY(CR14KillConditionCS);
    R14_INSTALL_FACTORY(CR14KillVolCS);
    R14_INSTALL_FACTORY(CR14LevelTouchInteractCS);
    R14_INSTALL_FACTORY(CR14LinearConstraintTouchInteractCS);
    R14_INSTALL_FACTORY(CR14LinearPositionConstraintCS);
    R14_INSTALL_FACTORY(CR14FlagCS);
    R14_INSTALL_FACTORY(CR14FlagBaseCS);
    R14_INSTALL_FACTORY(CR14ObjectiveTrackerCS);
    R14_INSTALL_FACTORY(CR14OrientationConstraintCS);
    R14_INSTALL_FACTORY(CR14OrientWithHandAroundAxisTouchTypeCS);
    R14_INSTALL_FACTORY(CR14PlatformCS);
    R14_INSTALL_FACTORY(CR14PlayerNavCS);
    R14_INSTALL_FACTORY(CR14PointScanCS);
    R14_INSTALL_FACTORY(CR14PositionConstraintCS);
    R14_INSTALL_FACTORY(CR14PowerCS);
    R14_INSTALL_FACTORY(CR14PowerFieldSensorCS);
    R14_INSTALL_FACTORY(CR14PropInputCS);
    R14_INSTALL_FACTORY(CR14RadiationCS);
    R14_INSTALL_FACTORY(CR14RadiationShieldsCS);
    R14_INSTALL_FACTORY(CR14RigidAttachConstraintCS);
    R14_INSTALL_FACTORY(CR14RocketManCS);
    R14_INSTALL_FACTORY(CR14RotationConstraintCS);
    R14_INSTALL_FACTORY(CR14RumbleCS);
    R14_INSTALL_FACTORY(CR14SandyCS);
    R14_INSTALL_FACTORY(CR14AcknowledgementCS);
    R14_INSTALL_FACTORY(CR14ScanningToolCS);
    R14_INSTALL_FACTORY(CR14SnapshotToolCS);
    R14_INSTALL_FACTORY(CR14SocketCS);
    R14_INSTALL_FACTORY(CR14SocketPlugCS);
    R14_INSTALL_FACTORY(CR14SpaceballCS);
    R14_INSTALL_FACTORY(CR14SpawnPointCS);
    R14_INSTALL_FACTORY(CR14StaticArtTouchInteractCS);
    R14_INSTALL_FACTORY(CR14StickyCS);
    R14_INSTALL_FACTORY(CR14StickySurfaceCS);
    R14_INSTALL_FACTORY(CR14SyncGrabCS);
    R14_INSTALL_FACTORY(CR14ThrustCS);
    R14_INSTALL_FACTORY(CR14ToolAbilityCS);
    R14_INSTALL_FACTORY(CR14ToolAbilityManagerCS);
    R14_INSTALL_FACTORY(CR14TouchAnimBlendersCS);
    R14_INSTALL_FACTORY(CR14TouchInteractCS);
    R14_INSTALL_FACTORY(CR14GripSurfaceCS);
    R14_INSTALL_FACTORY(CR14HandAnimatorCS);
    R14_INSTALL_FACTORY(CR14TranslateToHandTouchTypeCS);
    R14_INSTALL_FACTORY(CR14NoLinearVelocityUntilTouchedCS);
    R14_INSTALL_FACTORY(CR14TestMirrorCS);
    R14_INSTALL_FACTORY(CR14ApproxPhysicsSimCS);
    R14_INSTALL_FACTORY(CR14PointScanOverrideCS);
    R14_INSTALL_FACTORY(CR14HandGestureOverrideCS);
    R14_INSTALL_FACTORY(CR14GestureTargetCS);
    R14_INSTALL_FACTORY(CR14SliderCS);
    R14_INSTALL_FACTORY(CR14HuskCS);
    R14_INSTALL_FACTORY(CR14VRMenuWidgetCS);
    R14_INSTALL_FACTORY(CR14InputPointerCS);
    R14_INSTALL_FACTORY(CR14RadiationReadoutCS);
    R14_INSTALL_FACTORY(CR14ParentedConstraintCS);
    R14_INSTALL_FACTORY(CR14MenuControllerModelCS);
    R14_INSTALL_FACTORY(CR14MenuPlayerCS);
    R14_INSTALL_FACTORY(CR14CreditsUICS);
    R14_INSTALL_FACTORY(CR14SmoothAttacherCS);
    R14_INSTALL_FACTORY(CR14StandardPOICS);
    R14_INSTALL_FACTORY(CR14FuryModuleCS);
    R14_INSTALL_FACTORY(CR14RagdollCS);
    R14_INSTALL_FACTORY(CR14TagCS);
}
#undef R14_INSTALL_FACTORY
}
}
