#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14game/cr14game.h"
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
#include "presence/cfactoryinstaller.h"
#include "components/scomponentid.h"
#include "containers/ccompactpool.h"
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
#pragma warning(disable: 4100 4189 4244 4800 4661)
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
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
#include "game/r14/r14components/cr14ragdollcs.h"
#include "game/r14/r14components/factories_r14components.h"
namespace NRadEngine { namespace NRadGame { class CR14AreaDialogueCS; }}
namespace NRadEngine { namespace NRadGame { class CR14AtmosphereChangeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BatteryPackCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BioSporeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BioSporeSpawnerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BounceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ButtonInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CollisionCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ContactTrackerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CreepyBioCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CutterToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DampenerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DartCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DebugHelmetUICS; }}
namespace NRadEngine { namespace NRadGame { class CR14DialoguePOICS; }}
namespace NRadEngine { namespace NRadGame { class CR14FutureCuttableCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HeadlookCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloArcInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloControlPanelInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloHoldInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloJunctionInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloRingsInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2WayTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2Way2HandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InAtmosphereCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InductionSliderInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InductionTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { namespace NRadGame { class CR14JunctionTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14KillConditionCS; }}
namespace NRadEngine { namespace NRadGame { class CR14KillVolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LevelTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearConstraintTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearPositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagBaseCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ObjectiveTrackerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientationConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientWithHandAroundAxisTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlatformCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PointScanCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerFieldSensorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PropInputCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationShieldsCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RocketManCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RotationConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SandyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14AcknowledgementCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ScanningToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SnapshotToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SpaceballCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SpawnPointCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StaticArtTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StickyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StickySurfaceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SyncGrabCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ThrustCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityManagerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14GripSurfaceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HandAnimatorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TranslateToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NoLinearVelocityUntilTouchedCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TestMirrorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ApproxPhysicsSimCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PointScanOverrideCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HandGestureOverrideCS; }}
namespace NRadEngine { namespace NRadGame { class CR14GestureTargetCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SliderCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HuskCS; }}
namespace NRadEngine { namespace NRadGame { class CR14VRMenuWidgetCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InputPointerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationReadoutCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ParentedConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14MenuControllerModelCS; }}
namespace NRadEngine { namespace NRadGame { class CR14MenuPlayerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CreditsUICS; }}
namespace NRadEngine { namespace NRadGame { class CR14SmoothAttacherCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StandardPOICS; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryModuleCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TagCS; }}
namespace NRadEngine { namespace NRadGame {
class CR14ComponentSystemInstallers {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14AreaDialogueCS,::NRadEngine::CFactory> CR14AreaDialogueCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14AtmosphereChangeCS,::NRadEngine::CFactory> CR14AtmosphereChangeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14BatteryPackCS,::NRadEngine::CFactory> CR14BatteryPackCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14BioSporeCS,::NRadEngine::CFactory> CR14BioSporeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS,::NRadEngine::CFactory> CR14BioSporeSpawnerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14BodyCS,::NRadEngine::CFactory> CR14BodyCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14BounceCS,::NRadEngine::CFactory> CR14BounceCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ButtonInteractCS,::NRadEngine::CFactory> CR14ButtonInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14CollisionCS,::NRadEngine::CFactory> CR14CollisionCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ContactTrackerCS,::NRadEngine::CFactory> CR14ContactTrackerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14CreepyBioCS,::NRadEngine::CFactory> CR14CreepyBioCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14CutterToolCS,::NRadEngine::CFactory> CR14CutterToolCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14DampenerCS,::NRadEngine::CFactory> CR14DampenerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14DartCS,::NRadEngine::CFactory> CR14DartCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14DebugHelmetUICS,::NRadEngine::CFactory> CR14DebugHelmetUICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14DialoguePOICS,::NRadEngine::CFactory> CR14DialoguePOICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14FutureCuttableCS,::NRadEngine::CFactory> CR14FutureCuttableCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HeadlookCS,::NRadEngine::CFactory> CR14HeadlookCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HoloArcInteractCS,::NRadEngine::CFactory> CR14HoloArcInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HoloControlPanelInteractCS,::NRadEngine::CFactory> CR14HoloControlPanelInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HoloHoldInteractCS,::NRadEngine::CFactory> CR14HoloHoldInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HoloJunctionInteractCS,::NRadEngine::CFactory> CR14HoloJunctionInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HoloRingsInteractCS,::NRadEngine::CFactory> CR14HoloRingsInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS,::NRadEngine::CFactory> CR14ImpulseToHandTouchTypeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCS,::NRadEngine::CFactory> CR14ImpulseToHand2WayTouchTypeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS,::NRadEngine::CFactory> CR14ImpulseToHand2Way2HandTouchTypeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14InAtmosphereCS,::NRadEngine::CFactory> CR14InAtmosphereCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14InductionSliderInteractCS,::NRadEngine::CFactory> CR14InductionSliderInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14InductionTouchInteractCS,::NRadEngine::CFactory> CR14InductionTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14InteractOutputCS,::NRadEngine::CFactory> CR14InteractOutputCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14JunctionTouchInteractCS,::NRadEngine::CFactory> CR14JunctionTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14KillConditionCS,::NRadEngine::CFactory> CR14KillConditionCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14KillVolCS,::NRadEngine::CFactory> CR14KillVolCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14LevelTouchInteractCS,::NRadEngine::CFactory> CR14LevelTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14LinearConstraintTouchInteractCS,::NRadEngine::CFactory> CR14LinearConstraintTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS,::NRadEngine::CFactory> CR14LinearPositionConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14FlagCS,::NRadEngine::CFactory> CR14FlagCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14FlagBaseCS,::NRadEngine::CFactory> CR14FlagBaseCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ObjectiveTrackerCS,::NRadEngine::CFactory> CR14ObjectiveTrackerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14OrientationConstraintCS,::NRadEngine::CFactory> CR14OrientationConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCS,::NRadEngine::CFactory> CR14OrientWithHandAroundAxisTouchTypeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PlatformCS,::NRadEngine::CFactory> CR14PlatformCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PlayerNavCS,::NRadEngine::CFactory> CR14PlayerNavCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PointScanCS,::NRadEngine::CFactory> CR14PointScanCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PositionConstraintCS,::NRadEngine::CFactory> CR14PositionConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PowerCS,::NRadEngine::CFactory> CR14PowerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PowerFieldSensorCS,::NRadEngine::CFactory> CR14PowerFieldSensorCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PropInputCS,::NRadEngine::CFactory> CR14PropInputCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RadiationCS,::NRadEngine::CFactory> CR14RadiationCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RadiationShieldsCS,::NRadEngine::CFactory> CR14RadiationShieldsCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS,::NRadEngine::CFactory> CR14RigidAttachConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RocketManCS,::NRadEngine::CFactory> CR14RocketManCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RotationConstraintCS,::NRadEngine::CFactory> CR14RotationConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RumbleCS,::NRadEngine::CFactory> CR14RumbleCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SandyCS,::NRadEngine::CFactory> CR14SandyCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14AcknowledgementCS,::NRadEngine::CFactory> CR14AcknowledgementCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ScanningToolCS,::NRadEngine::CFactory> CR14ScanningToolCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SnapshotToolCS,::NRadEngine::CFactory> CR14SnapshotToolCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SocketCS,::NRadEngine::CFactory> CR14SocketCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SocketPlugCS,::NRadEngine::CFactory> CR14SocketPlugCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SpaceballCS,::NRadEngine::CFactory> CR14SpaceballCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SpawnPointCS,::NRadEngine::CFactory> CR14SpawnPointCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS,::NRadEngine::CFactory> CR14StaticArtTouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14StickyCS,::NRadEngine::CFactory> CR14StickyCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14StickySurfaceCS,::NRadEngine::CFactory> CR14StickySurfaceCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SyncGrabCS,::NRadEngine::CFactory> CR14SyncGrabCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ThrustCS,::NRadEngine::CFactory> CR14ThrustCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ToolAbilityCS,::NRadEngine::CFactory> CR14ToolAbilityCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ToolAbilityManagerCS,::NRadEngine::CFactory> CR14ToolAbilityManagerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14TouchAnimBlendersCS,::NRadEngine::CFactory> CR14TouchAnimBlendersCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14TouchInteractCS,::NRadEngine::CFactory> CR14TouchInteractCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14GripSurfaceCS,::NRadEngine::CFactory> CR14GripSurfaceCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HandAnimatorCS,::NRadEngine::CFactory> CR14HandAnimatorCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCS,::NRadEngine::CFactory> CR14TranslateToHandTouchTypeCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS,::NRadEngine::CFactory> CR14NoLinearVelocityUntilTouchedCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14TestMirrorCS,::NRadEngine::CFactory> CR14TestMirrorCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS,::NRadEngine::CFactory> CR14ApproxPhysicsSimCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14PointScanOverrideCS,::NRadEngine::CFactory> CR14PointScanOverrideCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HandGestureOverrideCS,::NRadEngine::CFactory> CR14HandGestureOverrideCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14GestureTargetCS,::NRadEngine::CFactory> CR14GestureTargetCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SliderCS,::NRadEngine::CFactory> CR14SliderCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14HuskCS,::NRadEngine::CFactory> CR14HuskCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14VRMenuWidgetCS,::NRadEngine::CFactory> CR14VRMenuWidgetCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14InputPointerCS,::NRadEngine::CFactory> CR14InputPointerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RadiationReadoutCS,::NRadEngine::CFactory> CR14RadiationReadoutCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14ParentedConstraintCS,::NRadEngine::CFactory> CR14ParentedConstraintCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14MenuControllerModelCS,::NRadEngine::CFactory> CR14MenuControllerModelCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14MenuPlayerCS,::NRadEngine::CFactory> CR14MenuPlayerCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14CreditsUICS,::NRadEngine::CFactory> CR14CreditsUICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14SmoothAttacherCS,::NRadEngine::CFactory> CR14SmoothAttacherCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14StandardPOICS,::NRadEngine::CFactory> CR14StandardPOICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14FuryModuleCS,::NRadEngine::CFactory> CR14FuryModuleCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14RagdollCS,::NRadEngine::CFactory> CR14RagdollCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CR14TagCS,::NRadEngine::CFactory> CR14TagCSfactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers) == 1504, "sizeof NRadEngine::NRadGame::CR14ComponentSystemInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14AreaDialogueCSfactoryinst) == 0, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14AreaDialogueCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14AtmosphereChangeCSfactoryinst) == 16, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14AtmosphereChangeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14BatteryPackCSfactoryinst) == 32, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14BatteryPackCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14BioSporeCSfactoryinst) == 48, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14BioSporeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14BioSporeSpawnerCSfactoryinst) == 64, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14BioSporeSpawnerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14BodyCSfactoryinst) == 80, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14BodyCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14BounceCSfactoryinst) == 96, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14BounceCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ButtonInteractCSfactoryinst) == 112, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ButtonInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14CollisionCSfactoryinst) == 128, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14CollisionCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ContactTrackerCSfactoryinst) == 144, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ContactTrackerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14CreepyBioCSfactoryinst) == 160, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14CreepyBioCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14CutterToolCSfactoryinst) == 176, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14CutterToolCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14DampenerCSfactoryinst) == 192, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14DampenerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14DartCSfactoryinst) == 208, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14DartCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14DebugHelmetUICSfactoryinst) == 224, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14DebugHelmetUICSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14DialoguePOICSfactoryinst) == 240, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14DialoguePOICSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14FutureCuttableCSfactoryinst) == 256, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14FutureCuttableCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HeadlookCSfactoryinst) == 272, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HeadlookCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HoloArcInteractCSfactoryinst) == 288, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HoloArcInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HoloControlPanelInteractCSfactoryinst) == 304, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HoloControlPanelInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HoloHoldInteractCSfactoryinst) == 320, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HoloHoldInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HoloJunctionInteractCSfactoryinst) == 336, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HoloJunctionInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HoloRingsInteractCSfactoryinst) == 352, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HoloRingsInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ImpulseToHandTouchTypeCSfactoryinst) == 368, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ImpulseToHandTouchTypeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ImpulseToHand2WayTouchTypeCSfactoryinst) == 384, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ImpulseToHand2WayTouchTypeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ImpulseToHand2Way2HandTouchTypeCSfactoryinst) == 400, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ImpulseToHand2Way2HandTouchTypeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14InAtmosphereCSfactoryinst) == 416, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14InAtmosphereCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14InductionSliderInteractCSfactoryinst) == 432, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14InductionSliderInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14InductionTouchInteractCSfactoryinst) == 448, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14InductionTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14InteractOutputCSfactoryinst) == 464, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14InteractOutputCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14JunctionTouchInteractCSfactoryinst) == 480, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14JunctionTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14KillConditionCSfactoryinst) == 496, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14KillConditionCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14KillVolCSfactoryinst) == 512, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14KillVolCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14LevelTouchInteractCSfactoryinst) == 528, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14LevelTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14LinearConstraintTouchInteractCSfactoryinst) == 544, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14LinearConstraintTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14LinearPositionConstraintCSfactoryinst) == 560, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14LinearPositionConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14FlagCSfactoryinst) == 576, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14FlagCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14FlagBaseCSfactoryinst) == 592, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14FlagBaseCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ObjectiveTrackerCSfactoryinst) == 608, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ObjectiveTrackerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14OrientationConstraintCSfactoryinst) == 624, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14OrientationConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14OrientWithHandAroundAxisTouchTypeCSfactoryinst) == 640, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14OrientWithHandAroundAxisTouchTypeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PlatformCSfactoryinst) == 656, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PlatformCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PlayerNavCSfactoryinst) == 672, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PlayerNavCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PointScanCSfactoryinst) == 688, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PointScanCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PositionConstraintCSfactoryinst) == 704, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PositionConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PowerCSfactoryinst) == 720, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PowerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PowerFieldSensorCSfactoryinst) == 736, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PowerFieldSensorCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PropInputCSfactoryinst) == 752, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PropInputCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RadiationCSfactoryinst) == 768, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RadiationCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RadiationShieldsCSfactoryinst) == 784, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RadiationShieldsCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RigidAttachConstraintCSfactoryinst) == 800, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RigidAttachConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RocketManCSfactoryinst) == 816, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RocketManCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RotationConstraintCSfactoryinst) == 832, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RotationConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RumbleCSfactoryinst) == 848, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RumbleCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SandyCSfactoryinst) == 864, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SandyCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14AcknowledgementCSfactoryinst) == 880, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14AcknowledgementCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ScanningToolCSfactoryinst) == 896, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ScanningToolCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SnapshotToolCSfactoryinst) == 912, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SnapshotToolCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SocketCSfactoryinst) == 928, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SocketCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SocketPlugCSfactoryinst) == 944, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SocketPlugCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SpaceballCSfactoryinst) == 960, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SpaceballCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SpawnPointCSfactoryinst) == 976, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SpawnPointCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14StaticArtTouchInteractCSfactoryinst) == 992, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14StaticArtTouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14StickyCSfactoryinst) == 1008, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14StickyCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14StickySurfaceCSfactoryinst) == 1024, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14StickySurfaceCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SyncGrabCSfactoryinst) == 1040, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SyncGrabCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ThrustCSfactoryinst) == 1056, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ThrustCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ToolAbilityCSfactoryinst) == 1072, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ToolAbilityCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ToolAbilityManagerCSfactoryinst) == 1088, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ToolAbilityManagerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14TouchAnimBlendersCSfactoryinst) == 1104, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14TouchAnimBlendersCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14TouchInteractCSfactoryinst) == 1120, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14TouchInteractCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14GripSurfaceCSfactoryinst) == 1136, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14GripSurfaceCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HandAnimatorCSfactoryinst) == 1152, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HandAnimatorCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14TranslateToHandTouchTypeCSfactoryinst) == 1168, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14TranslateToHandTouchTypeCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14NoLinearVelocityUntilTouchedCSfactoryinst) == 1184, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14NoLinearVelocityUntilTouchedCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14TestMirrorCSfactoryinst) == 1200, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14TestMirrorCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ApproxPhysicsSimCSfactoryinst) == 1216, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ApproxPhysicsSimCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14PointScanOverrideCSfactoryinst) == 1232, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14PointScanOverrideCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HandGestureOverrideCSfactoryinst) == 1248, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HandGestureOverrideCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14GestureTargetCSfactoryinst) == 1264, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14GestureTargetCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SliderCSfactoryinst) == 1280, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SliderCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14HuskCSfactoryinst) == 1296, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14HuskCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14VRMenuWidgetCSfactoryinst) == 1312, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14VRMenuWidgetCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14InputPointerCSfactoryinst) == 1328, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14InputPointerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RadiationReadoutCSfactoryinst) == 1344, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RadiationReadoutCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14ParentedConstraintCSfactoryinst) == 1360, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14ParentedConstraintCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14MenuControllerModelCSfactoryinst) == 1376, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14MenuControllerModelCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14MenuPlayerCSfactoryinst) == 1392, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14MenuPlayerCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14CreditsUICSfactoryinst) == 1408, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14CreditsUICSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14SmoothAttacherCSfactoryinst) == 1424, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14SmoothAttacherCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14StandardPOICSfactoryinst) == 1440, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14StandardPOICSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14FuryModuleCSfactoryinst) == 1456, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14FuryModuleCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14RagdollCSfactoryinst) == 1472, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14RagdollCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ComponentSystemInstallers, CR14TagCSfactoryinst) == 1488, "offsetof NRadEngine::NRadGame::CR14ComponentSystemInstallers::CR14TagCSfactoryinst");
namespace NRadEngine { namespace NRadGame { class CR14AcknowledgementCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ApproxPhysicsSimCS; }}
namespace NRadEngine { namespace NRadGame { class CR14AreaDialogueCS; }}
namespace NRadEngine { namespace NRadGame { class CR14AtmosphereChangeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BatteryPackCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BioSporeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BioSporeSpawnerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BounceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ButtonInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CollisionCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ContactTrackerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CreditsUICS; }}
namespace NRadEngine { namespace NRadGame { class CR14CreepyBioCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CutterToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DampenerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DartCS; }}
namespace NRadEngine { namespace NRadGame { class CR14DebugHelmetUICS; }}
namespace NRadEngine { namespace NRadGame { class CR14DialoguePOICS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagBaseCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FlagCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryModuleCS; }}
namespace NRadEngine { namespace NRadGame { class CR14FutureCuttableCS; }}
namespace NRadEngine { namespace NRadGame { class CR14GestureTargetCS; }}
namespace NRadEngine { namespace NRadGame { class CR14GripSurfaceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HandAnimatorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HandGestureOverrideCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HeadlookCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloArcInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloControlPanelInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloHoldInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloJunctionInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HoloRingsInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14HuskCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2Way2HandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2WayTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InAtmosphereCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InductionSliderInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InductionTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InputPointerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { namespace NRadGame { class CR14JunctionTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14KillConditionCS; }}
namespace NRadEngine { namespace NRadGame { class CR14KillVolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LevelTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearConstraintTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LinearPositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14MenuControllerModelCS; }}
namespace NRadEngine { namespace NRadGame { class CR14MenuPlayerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14NoLinearVelocityUntilTouchedCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ObjectiveTrackerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientWithHandAroundAxisTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientationConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ParentedConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlatformCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PointScanCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PointScanOverrideCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PositionConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PowerFieldSensorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PropInputCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationReadoutCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RadiationShieldsCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RocketManCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RotationConstraintCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SandyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ScanningToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SliderCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SmoothAttacherCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SnapshotToolCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SocketPlugCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SpaceballCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SpawnPointCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StandardPOICS; }}
namespace NRadEngine { namespace NRadGame { class CR14StaticArtTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StickyCS; }}
namespace NRadEngine { namespace NRadGame { class CR14StickySurfaceCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SyncGrabCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TagCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TestMirrorCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ThrustCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ToolAbilityManagerCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchAnimBlendersCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TranslateToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14VRMenuWidgetCS; }}
namespace NRadEngine {
}
namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14AtmosphereChangeCS::AnyComponent(SActor a) const {
    SComponentID id(a, kEmptySymbol);
    if (FirstActorComponentT<SR14AtmosphereChangeCI>(components, a, id)) return components.HandleFromOwner(SComponentID(id));
    return SCompactPoolHandle();
}
} }
namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14InductionTouchInteractCS::AnyComponent(SActor a) const {
    SComponentID id(a, kEmptySymbol);
    if (FirstActorComponentT<SR14InductionTouchInteractCI>(components, a, id)) return components.HandleFromOwner(SComponentID(id));
    return SCompactPoolHandle();
}
} }
namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14FutureCuttableCS::AnyComponent(SActor a) const {
    SComponentID id(a, kEmptySymbol);
    if (FirstActorComponentT<SR14FutureCuttableCI>(components, a, id)) return components.HandleFromOwner(SComponentID(id));
    return SCompactPoolHandle();
}
} }
namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14InductionSliderInteractCS::AnyComponent(SActor a) const {
    SComponentID id(a, kEmptySymbol);
    if (FirstActorComponentT<SR14InductionSliderInteractCI>(components, a, id)) return components.HandleFromOwner(SComponentID(id));
    return SCompactPoolHandle();
}
} }

#include "game/r14/r14components/factories_r14components.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CR14ComponentSystemInstallers *installers;

void CR14ComponentSystems::InstallFactories() {
    installers = RAD_NEW(CR14ComponentSystemInstallers)();
}
}}

#include "game/r14/r14components/factories_r14components.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
void CR14ComponentSystems::UninstallFactories() {
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}}
