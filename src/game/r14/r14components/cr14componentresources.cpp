#include "game/r14/r14components/cr14componentresources.h"
#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14components/cr14componentresource.h"
#include "presence/cfactoryinstaller.h"
#include "game/r14net/r14netcomponents/cr14netcomponentresource.h"
#pragma warning(disable: 4100 4189 4244 4800 4661)
namespace NRadEngine {
}
#include "engine/libs/components/ccomponentresourceloadcallbacks.h"
#include "engine/libs/error/errormacros.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14/r14components/cr14bouncecs.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14components/cr14dartcs.h"
#include "game/r14/r14components/cr14debughelmetuics.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/cr14headlookcs.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "game/r14/r14components/cr14impulsetohandtouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "game/r14/r14components/cr14inductiontouchinteractcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "game/r14/r14components/cr14killconditioncs.h"
#include "game/r14/r14components/cr14killvolcs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14platformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14pointscancs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"
#include "game/r14/r14components/cr14powercs.h"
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
#include "game/r14/r14components/cr14socketplugcs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14components/cr14stickycs.h"
#include "game/r14/r14components/cr14stickysurfacecs.h"
#include "game/r14/r14components/cr14syncgrabcs.h"
#include "game/r14/r14components/cr14thrustcs.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14gripsurfacecs.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "game/r14/r14components/cr14translatetohandtouchtypecs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "game/r14/r14components/cr14testmirrorcs.h"
#include "game/r14/r14components/cr14approxphysicssimcs.h"
#include "game/r14/r14components/cr14pointscanoverridecs.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14gesturetargetcs.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
#include "game/r14/r14components/cr14inputpointercs.h"
#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "game/r14/r14components/cr14parentedconstraintcs.h"
#include "game/r14/r14components/cr14menucontrollermodelcs.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/r14/r14components/cr14creditsuics.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
#include "game/r14/r14components/cr14standardpoics.h"
#include "game/r14/r14components/cr14furymodulecs.h"
#include "game/r14/r14components/cr14ragdollcs.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14net/r14netcomponents/cr14netbotcs.h"
#include "game/r14net/r14netcomponents/cr14netleaderboarduics.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netvoipbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "game/r14net/r14netcomponents/cr14netteleportgroupcs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/resource/cresourceinstaller.h"
namespace NRadEngine { namespace NRadGame {
class CR14ComponentResourceInstallers {
public:
    CResourceInstaller<CR14AreaDialogueCR> CR14AreaDialogueCRresourceinst;
    CResourceInstaller<CR14AtmosphereChangeCR> CR14AtmosphereChangeCRresourceinst;
    CResourceInstaller<CR14BatteryPackCR> CR14BatteryPackCRresourceinst;
    CResourceInstaller<CR14BioSporeCR> CR14BioSporeCRresourceinst;
    CResourceInstaller<CR14BioSporeSpawnerCR> CR14BioSporeSpawnerCRresourceinst;
    CResourceInstaller<CR14BodyCR> CR14BodyCRresourceinst;
    CResourceInstaller<CR14BounceCR> CR14BounceCRresourceinst;
    CResourceInstaller<CR14ButtonInteractCR> CR14ButtonInteractCRresourceinst;
    CResourceInstaller<CR14CollisionCR> CR14CollisionCRresourceinst;
    CResourceInstaller<CR14ContactTrackerCR> CR14ContactTrackerCRresourceinst;
    CResourceInstaller<CR14CreepyBioCR> CR14CreepyBioCRresourceinst;
    CResourceInstaller<CR14CutterToolCR> CR14CutterToolCRresourceinst;
    CResourceInstaller<CR14DampenerCR> CR14DampenerCRresourceinst;
    CResourceInstaller<CR14DartCR> CR14DartCRresourceinst;
    CResourceInstaller<CR14DebugHelmetUICR> CR14DebugHelmetUICRresourceinst;
    CResourceInstaller<CR14DialoguePOICR> CR14DialoguePOICRresourceinst;
    CResourceInstaller<CR14FutureCuttableCR> CR14FutureCuttableCRresourceinst;
    CResourceInstaller<CR14HeadlookCR> CR14HeadlookCRresourceinst;
    CResourceInstaller<CR14HoloArcInteractCR> CR14HoloArcInteractCRresourceinst;
    CResourceInstaller<CR14HoloControlPanelInteractCR> CR14HoloControlPanelInteractCRresourceinst;
    CResourceInstaller<CR14HoloHoldInteractCR> CR14HoloHoldInteractCRresourceinst;
    CResourceInstaller<CR14HoloJunctionInteractCR> CR14HoloJunctionInteractCRresourceinst;
    CResourceInstaller<CR14HoloRingsInteractCR> CR14HoloRingsInteractCRresourceinst;
    CResourceInstaller<CR14ImpulseToHandTouchTypeCR> CR14ImpulseToHandTouchTypeCRresourceinst;
    CResourceInstaller<CR14ImpulseToHand2WayTouchTypeCR> CR14ImpulseToHand2WayTouchTypeCRresourceinst;
    CResourceInstaller<CR14ImpulseToHand2Way2HandTouchTypeCR> CR14ImpulseToHand2Way2HandTouchTypeCRresourceinst;
    CResourceInstaller<CR14InAtmosphereCR> CR14InAtmosphereCRresourceinst;
    CResourceInstaller<CR14InductionSliderInteractCR> CR14InductionSliderInteractCRresourceinst;
    CResourceInstaller<CR14InductionTouchInteractCR> CR14InductionTouchInteractCRresourceinst;
    CResourceInstaller<CR14InteractOutputCR> CR14InteractOutputCRresourceinst;
    CResourceInstaller<CR14JunctionTouchInteractCR> CR14JunctionTouchInteractCRresourceinst;
    CResourceInstaller<CR14KillConditionCR> CR14KillConditionCRresourceinst;
    CResourceInstaller<CR14KillVolCR> CR14KillVolCRresourceinst;
    CResourceInstaller<CR14LevelTouchInteractCR> CR14LevelTouchInteractCRresourceinst;
    CResourceInstaller<CR14LinearConstraintTouchInteractCR> CR14LinearConstraintTouchInteractCRresourceinst;
    CResourceInstaller<CR14LinearPositionConstraintCR> CR14LinearPositionConstraintCRresourceinst;
    CResourceInstaller<CR14FlagCR> CR14FlagCRresourceinst;
    CResourceInstaller<CR14FlagBaseCR> CR14FlagBaseCRresourceinst;
    CResourceInstaller<CR14ObjectiveTrackerCR> CR14ObjectiveTrackerCRresourceinst;
    CResourceInstaller<CR14OrientationConstraintCR> CR14OrientationConstraintCRresourceinst;
    CResourceInstaller<CR14OrientWithHandAroundAxisTouchTypeCR> CR14OrientWithHandAroundAxisTouchTypeCRresourceinst;
    CResourceInstaller<CR14PlatformCR> CR14PlatformCRresourceinst;
    CResourceInstaller<CR14PlayerNavCR> CR14PlayerNavCRresourceinst;
    CResourceInstaller<CR14PointScanCR> CR14PointScanCRresourceinst;
    CResourceInstaller<CR14PositionConstraintCR> CR14PositionConstraintCRresourceinst;
    CResourceInstaller<CR14PowerCR> CR14PowerCRresourceinst;
    CResourceInstaller<CR14PowerFieldSensorCR> CR14PowerFieldSensorCRresourceinst;
    CResourceInstaller<CR14PropInputCR> CR14PropInputCRresourceinst;
    CResourceInstaller<CR14RadiationCR> CR14RadiationCRresourceinst;
    CResourceInstaller<CR14RadiationShieldsCR> CR14RadiationShieldsCRresourceinst;
    CResourceInstaller<CR14RigidAttachConstraintCR> CR14RigidAttachConstraintCRresourceinst;
    CResourceInstaller<CR14RocketManCR> CR14RocketManCRresourceinst;
    CResourceInstaller<CR14RotationConstraintCR> CR14RotationConstraintCRresourceinst;
    CResourceInstaller<CR14RumbleCR> CR14RumbleCRresourceinst;
    CResourceInstaller<CR14SandyCR> CR14SandyCRresourceinst;
    CResourceInstaller<CR14AcknowledgementCR> CR14AcknowledgementCRresourceinst;
    CResourceInstaller<CR14ScanningToolCR> CR14ScanningToolCRresourceinst;
    CResourceInstaller<CR14SnapshotToolCR> CR14SnapshotToolCRresourceinst;
    CResourceInstaller<CR14SocketCR> CR14SocketCRresourceinst;
    CResourceInstaller<CR14SocketPlugCR> CR14SocketPlugCRresourceinst;
    CResourceInstaller<CR14SpaceballCR> CR14SpaceballCRresourceinst;
    CResourceInstaller<CR14SpawnPointCR> CR14SpawnPointCRresourceinst;
    CResourceInstaller<CR14StaticArtTouchInteractCR> CR14StaticArtTouchInteractCRresourceinst;
    CResourceInstaller<CR14StickyCR> CR14StickyCRresourceinst;
    CResourceInstaller<CR14StickySurfaceCR> CR14StickySurfaceCRresourceinst;
    CResourceInstaller<CR14SyncGrabCR> CR14SyncGrabCRresourceinst;
    CResourceInstaller<CR14ThrustCR> CR14ThrustCRresourceinst;
    CResourceInstaller<CR14ToolAbilityCR> CR14ToolAbilityCRresourceinst;
    CResourceInstaller<CR14ToolAbilityManagerCR> CR14ToolAbilityManagerCRresourceinst;
    CResourceInstaller<CR14TouchAnimBlendersCR> CR14TouchAnimBlendersCRresourceinst;
    CResourceInstaller<CR14TouchInteractCR> CR14TouchInteractCRresourceinst;
    CResourceInstaller<CR14GripSurfaceCR> CR14GripSurfaceCRresourceinst;
    CResourceInstaller<CR14HandAnimatorCR> CR14HandAnimatorCRresourceinst;
    CResourceInstaller<CR14TranslateToHandTouchTypeCR> CR14TranslateToHandTouchTypeCRresourceinst;
    CResourceInstaller<CR14NoLinearVelocityUntilTouchedCR> CR14NoLinearVelocityUntilTouchedCRresourceinst;
    CResourceInstaller<CR14TestMirrorCR> CR14TestMirrorCRresourceinst;
    CResourceInstaller<CR14ApproxPhysicsSimCR> CR14ApproxPhysicsSimCRresourceinst;
    CResourceInstaller<CR14PointScanOverrideCR> CR14PointScanOverrideCRresourceinst;
    CResourceInstaller<CR14HandGestureOverrideCR> CR14HandGestureOverrideCRresourceinst;
    CResourceInstaller<CR14GestureTargetCR> CR14GestureTargetCRresourceinst;
    CResourceInstaller<CR14SliderCR> CR14SliderCRresourceinst;
    CResourceInstaller<CR14HuskCR> CR14HuskCRresourceinst;
    CResourceInstaller<CR14VRMenuWidgetCR> CR14VRMenuWidgetCRresourceinst;
    CResourceInstaller<CR14InputPointerCR> CR14InputPointerCRresourceinst;
    CResourceInstaller<CR14RadiationReadoutCR> CR14RadiationReadoutCRresourceinst;
    CResourceInstaller<CR14ParentedConstraintCR> CR14ParentedConstraintCRresourceinst;
    CResourceInstaller<CR14MenuControllerModelCR> CR14MenuControllerModelCRresourceinst;
    CResourceInstaller<CR14MenuPlayerCR> CR14MenuPlayerCRresourceinst;
    CResourceInstaller<CR14CreditsUICR> CR14CreditsUICRresourceinst;
    CResourceInstaller<CR14SmoothAttacherCR> CR14SmoothAttacherCRresourceinst;
    CResourceInstaller<CR14StandardPOICR> CR14StandardPOICRresourceinst;
    CResourceInstaller<CR14FuryModuleCR> CR14FuryModuleCRresourceinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14RagdollCR> CR14RagdollCRfactoryinst;
    CResourceInstaller<CR14TagCR> CR14TagCRresourceinst;
    CResourceInstaller<CR14FrisbeeCR> CR14FrisbeeCRresourceinst;
    CResourceInstaller<CR14NetBotCR> CR14NetBotCRresourceinst;
    CResourceInstaller<CR14NetLeaderboardUICR> CR14NetLeaderboardUICRresourceinst;
    CResourceInstaller<CR14NetPhysicsCR> CR14NetPhysicsCRresourceinst;
    CResourceInstaller<CR14NetSpectatorCameraCR> CR14NetSpectatorCameraCRresourceinst;
    CResourceInstaller<CR14NetPunchCR> CR14NetPunchCRresourceinst;
    CResourceInstaller<CR14NetPunchableCR> CR14NetPunchableCRresourceinst;
    CResourceInstaller<CR14NetTouchInteractCR> CR14NetTouchInteractCRresourceinst;
    CResourceInstaller<CR14NetVoipBroadcasterCR> CR14NetVoipBroadcasterCRresourceinst;
    CResourceInstaller<CR14NetVoipReceiverCR> CR14NetVoipReceiverCRresourceinst;
    CResourceInstaller<CR14PlayerBroadcasterCR> CR14PlayerBroadcasterCRresourceinst;
    CResourceInstaller<CR14NetTeleportGroupCR> CR14NetTeleportGroupCRresourceinst;
    CResourceInstaller<CR14RemotePlayerCR> CR14RemotePlayerCRresourceinst;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ComponentResourceInstallers) == 1712, "sizeof NRadEngine::NRadGame::CR14ComponentResourceInstallers");
static CR14ComponentResourceInstallers *installers;
}}

namespace NRadEngine { namespace NRadGame {
void CR14ComponentResources::InstallFactories()
{
    RAD_ASSERT(installers == 0);
    installers = RAD_NEW(CR14ComponentResourceInstallers)();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14ComponentResources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = 0;
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ComponentResources::InstallLoadCallbacks(CComponentResourceLoadCallbacks &loadcbs) {
    RAD_CHECK_RETURN(loadcbs.Register(CR14AreaDialogueCS::Identity_(), LoadResource<CR14AreaDialogueCRI, CR14AreaDialogueCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14AtmosphereChangeCS::Identity_(), LoadResource<CR14AtmosphereChangeCRI, CR14AtmosphereChangeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14BatteryPackCS::Identity_(), LoadResource<CR14BatteryPackCRI, CR14BatteryPackCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14BioSporeCS::Identity_(), LoadResource<CR14BioSporeCRI, CR14BioSporeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14BioSporeSpawnerCS::Identity_(), LoadResource<CR14BioSporeSpawnerCRI, CR14BioSporeSpawnerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14BodyCS::Identity_(), LoadResource<CR14BodyCRI, CR14BodyCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14BounceCS::Identity_(), LoadResource<CR14BounceCRI, CR14BounceCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ButtonInteractCS::Identity_(), LoadResource<CR14ButtonInteractCRI, CR14ButtonInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14CollisionCS::Identity_(), LoadResource<CR14CollisionCRI, CR14CollisionCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ContactTrackerCS::Identity_(), LoadResource<CR14ContactTrackerCRI, CR14ContactTrackerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14CreepyBioCS::Identity_(), LoadResource<CR14CreepyBioCRI, CR14CreepyBioCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14CutterToolCS::Identity_(), LoadResource<CR14CutterToolCRI, CR14CutterToolCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14DampenerCS::Identity_(), LoadResource<CR14DampenerCRI, CR14DampenerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14DartCS::Identity_(), LoadResource<CR14DartCRI, CR14DartCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14DebugHelmetUICS::Identity_(), LoadResource<CR14DebugHelmetUICRI, CR14DebugHelmetUICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14DialoguePOICS::Identity_(), LoadResource<CR14DialoguePOICRI, CR14DialoguePOICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14FutureCuttableCS::Identity_(), LoadResource<CR14FutureCuttableCRI, CR14FutureCuttableCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HeadlookCS::Identity_(), LoadResource<CR14HeadlookCRI, CR14HeadlookCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HoloArcInteractCS::Identity_(), LoadResource<CR14HoloArcInteractCRI, CR14HoloArcInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HoloControlPanelInteractCS::Identity_(), LoadResource<CR14HoloControlPanelInteractCRI, CR14HoloControlPanelInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HoloHoldInteractCS::Identity_(), LoadResource<CR14HoloHoldInteractCRI, CR14HoloHoldInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HoloJunctionInteractCS::Identity_(), LoadResource<CR14HoloJunctionInteractCRI, CR14HoloJunctionInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HoloRingsInteractCS::Identity_(), LoadResource<CR14HoloRingsInteractCRI, CR14HoloRingsInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ImpulseToHandTouchTypeCS::Identity_(), LoadResource<CR14ImpulseToHandTouchTypeCRI, CR14ImpulseToHandTouchTypeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ImpulseToHand2WayTouchTypeCS::Identity_(), LoadResource<CR14ImpulseToHand2WayTouchTypeCRI, CR14ImpulseToHand2WayTouchTypeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ImpulseToHand2Way2HandTouchTypeCS::Identity_(), LoadResource<CR14ImpulseToHand2Way2HandTouchTypeCRI, CR14ImpulseToHand2Way2HandTouchTypeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14InAtmosphereCS::Identity_(), LoadResource<CR14InAtmosphereCRI, CR14InAtmosphereCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14InductionSliderInteractCS::Identity_(), LoadResource<CR14InductionSliderInteractCRI, CR14InductionSliderInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14InductionTouchInteractCS::Identity_(), LoadResource<CR14InductionTouchInteractCRI, CR14InductionTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14InteractOutputCS::Identity_(), LoadResource<CR14InteractOutputCRI, CR14InteractOutputCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14JunctionTouchInteractCS::Identity_(), LoadResource<CR14JunctionTouchInteractCRI, CR14JunctionTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14KillConditionCS::Identity_(), LoadResource<CR14KillConditionCRI, CR14KillConditionCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14KillVolCS::Identity_(), LoadResource<CR14KillVolCRI, CR14KillVolCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14LevelTouchInteractCS::Identity_(), LoadResource<CR14LevelTouchInteractCRI, CR14LevelTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14LinearConstraintTouchInteractCS::Identity_(), LoadResource<CR14LinearConstraintTouchInteractCRI, CR14LinearConstraintTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14LinearPositionConstraintCS::Identity_(), LoadResource<CR14LinearPositionConstraintCRI, CR14LinearPositionConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14FlagCS::Identity_(), LoadResource<CR14FlagCRI, CR14FlagCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14FlagBaseCS::Identity_(), LoadResource<CR14FlagBaseCRI, CR14FlagBaseCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ObjectiveTrackerCS::Identity_(), LoadResource<CR14ObjectiveTrackerCRI, CR14ObjectiveTrackerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14OrientationConstraintCS::Identity_(), LoadResource<CR14OrientationConstraintCRI, CR14OrientationConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14OrientWithHandAroundAxisTouchTypeCS::Identity_(), LoadResource<CR14OrientWithHandAroundAxisTouchTypeCRI, CR14OrientWithHandAroundAxisTouchTypeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PlatformCS::Identity_(), LoadResource<CR14PlatformCRI, CR14PlatformCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PlayerNavCS::Identity_(), LoadResource<CR14PlayerNavCRI, CR14PlayerNavCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PointScanCS::Identity_(), LoadResource<CR14PointScanCRI, CR14PointScanCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PositionConstraintCS::Identity_(), LoadResource<CR14PositionConstraintCRI, CR14PositionConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PowerCS::Identity_(), LoadResource<CR14PowerCRI, CR14PowerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PowerFieldSensorCS::Identity_(), LoadResource<CR14PowerFieldSensorCRI, CR14PowerFieldSensorCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PropInputCS::Identity_(), LoadResource<CR14PropInputCRI, CR14PropInputCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RadiationCS::Identity_(), LoadResource<CR14RadiationCRI, CR14RadiationCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RadiationShieldsCS::Identity_(), LoadResource<CR14RadiationShieldsCRI, CR14RadiationShieldsCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RigidAttachConstraintCS::Identity_(), LoadResource<CR14RigidAttachConstraintCRI, CR14RigidAttachConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RocketManCS::Identity_(), LoadResource<CR14RocketManCRI, CR14RocketManCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RotationConstraintCS::Identity_(), LoadResource<CR14RotationConstraintCRI, CR14RotationConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RumbleCS::Identity_(), LoadResource<CR14RumbleCRI, CR14RumbleCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SandyCS::Identity_(), LoadResource<CR14SandyCRI, CR14SandyCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14AcknowledgementCS::Identity_(), LoadResource<CR14AcknowledgementCRI, CR14AcknowledgementCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ScanningToolCS::Identity_(), LoadResource<CR14ScanningToolCRI, CR14ScanningToolCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SnapshotToolCS::Identity_(), LoadResource<CR14SnapshotToolCRI, CR14SnapshotToolCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SocketCS::Identity_(), LoadResource<CR14SocketCRI, CR14SocketCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SocketPlugCS::Identity_(), LoadResource<CR14SocketPlugCRI, CR14SocketPlugCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SpaceballCS::Identity_(), LoadResource<CR14SpaceballCRI, CR14SpaceballCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SpawnPointCS::Identity_(), LoadResource<CR14SpawnPointCRI, CR14SpawnPointCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14StaticArtTouchInteractCS::Identity_(), LoadResource<CR14StaticArtTouchInteractCRI, CR14StaticArtTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14StickyCS::Identity_(), LoadResource<CR14StickyCRI, CR14StickyCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14StickySurfaceCS::Identity_(), LoadResource<CR14StickySurfaceCRI, CR14StickySurfaceCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SyncGrabCS::Identity_(), LoadResource<CR14SyncGrabCRI, CR14SyncGrabCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ThrustCS::Identity_(), LoadResource<CR14ThrustCRI, CR14ThrustCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ToolAbilityCS::Identity_(), LoadResource<CR14ToolAbilityCRI, CR14ToolAbilityCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ToolAbilityManagerCS::Identity_(), LoadResource<CR14ToolAbilityManagerCRI, CR14ToolAbilityManagerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14TouchAnimBlendersCS::Identity_(), LoadResource<CR14TouchAnimBlendersCRI, CR14TouchAnimBlendersCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14TouchInteractCS::Identity_(), LoadResource<CR14TouchInteractCRI, CR14TouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14GripSurfaceCS::Identity_(), LoadResource<CR14GripSurfaceCRI, CR14GripSurfaceCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HandAnimatorCS::Identity_(), LoadResource<CR14HandAnimatorCRI, CR14HandAnimatorCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14TranslateToHandTouchTypeCS::Identity_(), LoadResource<CR14TranslateToHandTouchTypeCRI, CR14TranslateToHandTouchTypeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NoLinearVelocityUntilTouchedCS::Identity_(), LoadResource<CR14NoLinearVelocityUntilTouchedCRI, CR14NoLinearVelocityUntilTouchedCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14TestMirrorCS::Identity_(), LoadResource<CR14TestMirrorCRI, CR14TestMirrorCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ApproxPhysicsSimCS::Identity_(), LoadResource<CR14ApproxPhysicsSimCRI, CR14ApproxPhysicsSimCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PointScanOverrideCS::Identity_(), LoadResource<CR14PointScanOverrideCRI, CR14PointScanOverrideCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HandGestureOverrideCS::Identity_(), LoadResource<CR14HandGestureOverrideCRI, CR14HandGestureOverrideCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14GestureTargetCS::Identity_(), LoadResource<CR14GestureTargetCRI, CR14GestureTargetCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SliderCS::Identity_(), LoadResource<CR14SliderCRI, CR14SliderCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14HuskCS::Identity_(), LoadResource<CR14HuskCRI, CR14HuskCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14VRMenuWidgetCS::Identity_(), LoadResource<CR14VRMenuWidgetCRI, CR14VRMenuWidgetCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14InputPointerCS::Identity_(), LoadResource<CR14InputPointerCRI, CR14InputPointerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RadiationReadoutCS::Identity_(), LoadResource<CR14RadiationReadoutCRI, CR14RadiationReadoutCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14ParentedConstraintCS::Identity_(), LoadResource<CR14ParentedConstraintCRI, CR14ParentedConstraintCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14MenuControllerModelCS::Identity_(), LoadResource<CR14MenuControllerModelCRI, CR14MenuControllerModelCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14MenuPlayerCS::Identity_(), LoadResource<CR14MenuPlayerCRI, CR14MenuPlayerCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14CreditsUICS::Identity_(), LoadResource<CR14CreditsUICRI, CR14CreditsUICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14SmoothAttacherCS::Identity_(), LoadResource<CR14SmoothAttacherCRI, CR14SmoothAttacherCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14StandardPOICS::Identity_(), LoadResource<CR14StandardPOICRI, CR14StandardPOICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14FuryModuleCS::Identity_(), LoadResource<CR14FuryModuleCRI, CR14FuryModuleCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RagdollCS::Identity_(), LoadResource<CR14RagdollCRI, CR14RagdollCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14TagCS::Identity_(), LoadResource<CR14TagCRI, CR14TagCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14FrisbeeCS::Identity_(), LoadResource<CR14FrisbeeCRI, CR14FrisbeeCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetBotCS::Identity_(), LoadResource<CR14NetBotCRI, CR14NetBotCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetLeaderboardUICS::Identity_(), LoadResource<CR14NetLeaderboardUICRI, CR14NetLeaderboardUICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetPhysicsCS::Identity_(), LoadResource<CR14NetPhysicsCRI, CR14NetPhysicsCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetSpectatorCameraCS::Identity_(), LoadResource<CR14NetSpectatorCameraCRI, CR14NetSpectatorCameraCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetPunchCS::Identity_(), LoadResource<CR14NetPunchCRI, CR14NetPunchCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetPunchableCS::Identity_(), LoadResource<CR14NetPunchableCRI, CR14NetPunchableCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetTouchInteractCS::Identity_(), LoadResource<CR14NetTouchInteractCRI, CR14NetTouchInteractCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetVoipBroadcasterCS::Identity_(), LoadResource<CR14NetVoipBroadcasterCRI, CR14NetVoipBroadcasterCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetVoipReceiverCS::Identity_(), LoadResource<CR14NetVoipReceiverCRI, CR14NetVoipReceiverCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14PlayerBroadcasterCS::Identity_(), LoadResource<CR14PlayerBroadcasterCRI, CR14PlayerBroadcasterCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14NetTeleportGroupCS::Identity_(), LoadResource<CR14NetTeleportGroupCRI, CR14NetTeleportGroupCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CR14RemotePlayerCS::Identity_(), LoadResource<CR14RemotePlayerCRI, CR14RemotePlayerCS>));
    return 0;
}
}
}
