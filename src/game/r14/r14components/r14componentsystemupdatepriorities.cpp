#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14components/cr14biosporespawnercs.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14components/cr14platformcs.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14standardpoics.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "engine/libs/components/cinputcs.h"
#include "game/r14/r14components/cr14touchanimblenderscs.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "engine/libs/components/cscriptcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "engine/libs/components/csynccs.h"
#include "game/r14/r14components/cr14dartcs.h"
#include "game/r14/r14components/cr14stickycs.h"
#include "game/r14/r14components/cr14thrustcs.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14components/cr14syncgrabcs.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "game/r14/r14components/cr14inductionsliderinteractcs.h"
#include "game/r14/r14components/cr14inductiontouchinteractcs.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "game/r14/r14components/cr14orientwithhandaroundaxistouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14components/cr14impulsetohand2way2handtouchtypecs.h"
#include "game/r14/r14components/cr14toolabilitymanagercs.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14snapshottoolcs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14rocketmancs.h"
#include "game/r14/r14components/cr14creditsuics.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14components/cr14holoringsinteractcs.h"
#include "game/r14/r14components/cr14propinputcs.h"
#include "engine/libs/components/cforcefieldcs.h"
#include "game/r14/r14components/cr14furymodulecs.h"
#include "game/r14/r14components/cr14ragdollcs.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "game/r14/r14components/cr14flagcs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/cr14parentedconstraintcs.h"
#include "game/r14/r14components/cr14handanimatorcs.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "game/r14/r14components/cr14areadialoguecs.h"
#include "game/r14/r14components/cr14sandycs.h"
#include "game/r14/r14components/cr14killvolcs.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/cr14menucontrollermodelcs.h"
#include "game/r14/r14components/cr14smoothattachercs.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/cplugincs.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14components/cr14dialoguepoics.h"
#include "game/r14/r14components/cr14headlookcs.h"
#include "game/r14/r14components/cr14killconditioncs.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14inputpointercs.h"
#include "engine/libs/components/ctransformautoscalecs.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccomponentlodcs.h"
#include "engine/libs/components/cactorlodcs.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14testmirrorcs.h"
namespace NRadEngine {
namespace NRadGame {
void R14RegisterComponentSystemUpdates(CncaGameSpace &gs) {
    gs.RegisterUpdate<CR14CreepyBioCS>(&CR14CreepyBioCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14SpaceballCS>(&CR14SpaceballCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14BioSporeSpawnerCS>(&CR14BioSporeSpawnerCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14BioSporeCS>(&CR14BioSporeCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14PlatformCS>(&CR14PlatformCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14VRMenuWidgetCS>(&CR14VRMenuWidgetCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14BatteryPackCS>(&CR14BatteryPackCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14RadiationShieldsCS>(&CR14RadiationShieldsCS::Update, 0x0, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14StandardPOICS>(&CR14StandardPOICS::Update, 0x0, 0x1ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14TouchInteractCS::Identity_(), CR14BodyCS::Identity_(), CAnimationCS::Identity_(), CCharacterAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14PlayerNavCS>(&CR14PlayerNavCS::UpdateBeginFrame, 0x0, 0x0, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14TouchInteractCS::Identity_(), CR14BodyCS::Identity_(), CAnimationCS::Identity_(), CCharacterAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14MenuPlayerCS>(&CR14MenuPlayerCS::UpdateBeginFrame, 0x0, 0x0, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CTransformCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CRxRespawnCS>(&CRxRespawnCS::Update, 0x0, 0xfff, 0, compsysaccess);
    }
    gs.RegisterUpdate<CRxRespawnTargetCS>(&CRxRespawnTargetCS::Update, 0x0, 0xfff, 0, 0);
    gs.RegisterUpdate<CInputCS>(&CInputCS::Update, 0x0, 0x0, 0, 0);
    gs.RegisterUpdate<CR14TouchAnimBlendersCS>(&CR14TouchAnimBlendersCS::UpdateBlenders, 0x0, 0x0, 0, 0);
    gs.RegisterUpdate<CR14RumbleCS>(&CR14RumbleCS::Update, 0x0, 0x0, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateEarly, 0x1, 0x1, 0, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateEarly, 0x1, 0x1, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateAnimDelta, 0x2, 0xfff, 0, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateAnimDelta, 0x2, 0xfff, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14StaticArtTouchInteractCS::Identity_(), CR14LevelTouchInteractCS::Identity_(), CR14BodyCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14PlayerNavCS>(&CR14PlayerNavCS::UpdateBeforeRaycasts, 0x1000, 0x1000, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14StaticArtTouchInteractCS::Identity_(), CR14LevelTouchInteractCS::Identity_(), CR14BodyCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14MenuPlayerCS>(&CR14MenuPlayerCS::UpdateBeforeRaycasts, 0x1000, 0x1000, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14StaticArtTouchInteractCS::Identity_(), CR14LevelTouchInteractCS::Identity_(), CR14BodyCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14PlayerNavCS>(&CR14PlayerNavCS::UpdateAfterRaycasts, 0x1001, 0x1001, 0, compsysaccess);
    }
    gs.RegisterUpdate<CScriptCS>(&CScriptCS::UpdateScripts, 0x1003, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14PlayerNavCS>(&CR14PlayerNavCS::UpdateCursorRaycasts, 0x1003, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14OrientationConstraintCS>(&CR14OrientationConstraintCS::UpdateBeforePhysics, 0x1014, 0x1014, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CModelCS::Identity_(), CR14PowerCS::Identity_(), CR14SocketCS::Identity_(), CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14RigidAttachConstraintCS::Identity_(), CR14LinearPositionConstraintCS::Identity_(), CR14OrientationConstraintCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14SocketPlugCS>(&CR14SocketPlugCS::Update, 0x1015, 0x1ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14HuskCS>(&CR14HuskCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CSyncCS>(&CSyncCS::UpdatePrePhysics, 0x1014, 0x1ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14BodyCS>(&CR14BodyCS::UpdateSetAnimPoseDirty, 0x1014, 0x1ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14DartCS>(&CR14DartCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14StickyCS>(&CR14StickyCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14ThrustCS>(&CR14ThrustCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14DampenerCS>(&CR14DampenerCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14SyncGrabCS>(&CR14SyncGrabCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14JunctionTouchInteractCS>(&CR14JunctionTouchInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14InductionSliderInteractCS>(&CR14InductionSliderInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14InductionTouchInteractCS>(&CR14InductionTouchInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14HoloArcInteractCS>(&CR14HoloArcInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14HoloControlPanelInteractCS>(&CR14HoloControlPanelInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14HoloHoldInteractCS>(&CR14HoloHoldInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14HoloJunctionInteractCS>(&CR14HoloJunctionInteractCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14OrientWithHandAroundAxisTouchTypeCS>(&CR14OrientWithHandAroundAxisTouchTypeCS::UpdateAfterPlayer, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14ImpulseToHand2WayTouchTypeCS>(&CR14ImpulseToHand2WayTouchTypeCS::Update, 0x1014, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14ImpulseToHand2Way2HandTouchTypeCS>(&CR14ImpulseToHand2Way2HandTouchTypeCS::Update, 0x1014, 0x1ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14ToolAbilityCS::Identity_(), CR14CutterToolCS::Identity_(), CR14ScanningToolCS::Identity_(), CR14SnapshotToolCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14ToolAbilityManagerCS>(&CR14ToolAbilityManagerCS::Update, 0x1014, 0x1ffe, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14NoLinearVelocityUntilTouchedCS>(&CR14NoLinearVelocityUntilTouchedCS::Update, 0x1014, 0x1ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14RocketManCS>(&CR14RocketManCS::FlyMeToTheMoon, 0x101e, 0x1ffe, 0, 0);
    gs.RegisterUpdate<CR14CreditsUICS>(&CR14CreditsUICS::Update, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CR14ContactTrackerCS>(&CR14ContactTrackerCS::Update, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CR14DampenerCS>(&CR14DampenerCS::UpdateGlobal, 0x2000, 0x3ffe, 1, 0);
    gs.RegisterUpdate<CR14HoloRingsInteractCS>(&CR14HoloRingsInteractCS::UpdateAfterPlayer, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CR14PropInputCS>(&CR14PropInputCS::Update, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CForceFieldCS>(&CForceFieldCS::Update, 0x2000, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CR14FuryModuleCS>(&CR14FuryModuleCS::UpdateGlobal, 0x2000, 0x3ffe, 1, 0);
    gs.RegisterUpdate<CR14PowerFieldSensorCS>(&CR14PowerFieldSensorCS::Update, 0x2000, 0x2000, 0, 0);
    gs.RegisterUpdate<CR14PowerCS>(&CR14PowerCS::Update, 0x2001, 0x3ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14FlagCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14FlagBaseCS>(&CR14FlagBaseCS::Update, 0x2000, 0x2000, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14FlagCS>(&CR14FlagCS::Update, 0x2001, 0x3ffe, 0, 0);
    gs.RegisterUpdate<CR14FutureCuttableCS>(&CR14FutureCuttableCS::Update, 0x2000, 0x2000, 0, 0);
    gs.RegisterUpdate<CR14FutureCuttableCS>(&CR14FutureCuttableCS::UpdateGlobal, 0x2001, 0x3ffe, 1, 0);
    {
        static const CSymbol64 compsysaccess[] = {CTransformCS::Identity_(), CPhysicsCS::Identity_(), CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RagdollCS>(&CR14RagdollCS::Update, 0x2000, 0x2001, 0, compsysaccess);
    }
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateAnimationsGlobal, 0x2002, 0x2003, 1, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateAnimationsGlobal, 0x2002, 0x2003, 1, 0);
    {
        static const CSymbol64 compsysaccess[] = {CPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14ParentedConstraintCS>(&CR14ParentedConstraintCS::UpdateBeforePhysics, 0x2002, 0x2003, 0, compsysaccess);
    }
    gs.RegisterUpdate<CPhysicsCS>(&CPhysicsCS::UpdatePhysics, 0x2005, 0x2006, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14HandAnimatorCS::Identity_(), CAnimationCS::Identity_(), CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14PlayerNavCS>(&CR14PlayerNavCS::UpdateAfterPlayerPhysics, 0x8000, 0x8001, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CR14BodyCS::Identity_(), CR14TouchInteractCS::Identity_(), CTransformCS::Identity_(), CR14HandAnimatorCS::Identity_(), CAnimationCS::Identity_(), CModelCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14MenuPlayerCS>(&CR14MenuPlayerCS::UpdateAfterPlayerPhysics, 0x8000, 0x8001, 0, compsysaccess);
    }
    gs.RegisterUpdate<CDialogueSceneCS>(&CDialogueSceneCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CInstanceModelCS>(&CInstanceModelCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CParticleForceCS>(&CParticleForceCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14AreaDialogueCS>(&CR14AreaDialogueCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14FutureCuttableCS>(&CR14FutureCuttableCS::UpdateAfterPhysics, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14SandyCS>(&CR14SandyCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14KillVolCS>(&CR14KillVolCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14CollisionCS>(&CR14CollisionCS::UpdateAfterPhysics, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14ObjectiveTrackerCS>(&CR14ObjectiveTrackerCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14MenuControllerModelCS>(&CR14MenuControllerModelCS::Update, 0x8001, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14SmoothAttacherCS>(&CR14SmoothAttacherCS::Update, 0x8001, 0x8004, 0, 0);
    gs.RegisterUpdate<CIKCS>(&CIKCS::Update, 0x8002, 0x8002, 0, 0);
    gs.RegisterUpdate<CAnimationCS>(&CAnimationCS::UpdateIKGlobal, 0x8003, 0x8004, 1, 0);
    gs.RegisterUpdate<CCharacterAnimationCS>(&CCharacterAnimationCS::UpdateIKGlobal, 0x8003, 0x8004, 1, 0);
    gs.RegisterUpdate<CR14HandAnimatorCS>(&CR14HandAnimatorCS::UpdateFingerContacts, 0x8005, 0x8005, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CPluginCS>(&CPluginCS::Update, 0x8005, 0x8005, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14ScanningToolCS>(&CR14ScanningToolCS::UpdateAfter, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14HandGestureOverrideCS>(&CR14HandGestureOverrideCS::Update, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14OrientationConstraintCS>(&CR14OrientationConstraintCS::UpdateAfterPhysics, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14ParentedConstraintCS>(&CR14ParentedConstraintCS::UpdateAfterPhysics, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14LinearPositionConstraintCS>(&CR14LinearPositionConstraintCS::UpdateAfterPlayer, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CSyncCS>(&CSyncCS::UpdatePostPhysics, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14DialoguePOICS>(&CR14DialoguePOICS::Update, 0x8004, 0x9ffe, 1, 0);
    gs.RegisterUpdate<CR14HeadlookCS>(&CR14HeadlookCS::Update, 0x8004, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14TouchInteractCS>(&CR14TouchInteractCS::UpdateEndOfFrame, 0x8004, 0x8004, 0, 0);
    gs.RegisterUpdate<CR14StaticArtTouchInteractCS>(&CR14StaticArtTouchInteractCS::UpdateEndOfFrame, 0x8004, 0x8004, 0, 0);
    gs.RegisterUpdate<CR14LevelTouchInteractCS>(&CR14LevelTouchInteractCS::UpdateEndOfFrameLevelInteracts, 0x8004, 0x8004, 0, 0);
    gs.RegisterUpdate<CR14KillConditionCS>(&CR14KillConditionCS::Update, 0x8005, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14SliderCS>(&CR14SliderCS::Update, 0x8005, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CR14InputPointerCS>(&CR14InputPointerCS::Update, 0x8005, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CTransformAutoScaleCS>(&CTransformAutoScaleCS::Update, 0x8005, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CCanvasUICS>(&CCanvasUICS::Update, 0x8005, 0x9ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CTransformCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CBillboardCS>(&CBillboardCS::Update, 0x8005, 0x9ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CActorLODCS>(&CActorLODCS::Update, 0x8005, 0x9ffe, 0, 0);
    gs.RegisterUpdate<CComponentLODCS>(&CComponentLODCS::Update, 0x8005, 0x9ffe, 0, 0);
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14ButtonInteractCS>(&CR14ButtonInteractCS::Update, 0x8006, 0x8006, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14HandAnimatorCS>(&CR14HandAnimatorCS::UpdateFingerAnimPoses, 0x8007, 0x8007, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14HandAnimatorCS>(&CR14HandAnimatorCS::UpdateThumbPistonAnimPoses, 0x8008, 0x8008, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14TestMirrorCS>(&CR14TestMirrorCS::Update, 0x800a, 0x800a, 0, compsysaccess);
    }
    {
        static const CSymbol64 compsysaccess[] = {CAnimationCS::Identity_(), CPhysicsCS::Identity_(), kEmptySymbol};
        gs.RegisterUpdate<CR14RagdollCS>(&CR14RagdollCS::UpdateAfterPhysics, 0x800b, 0x9ffe, 0, compsysaccess);
    }
    gs.RegisterUpdate<CR14FutureCuttableCS>(&CR14FutureCuttableCS::UpdateRenderingGlobal, 0xa000, 0xa000, 1, 0);
    gs.RegisterUpdate<CR14CreepyBioCS>(&CR14CreepyBioCS::UpdateRenderingGlobal, 0xa001, 0xbffe, 1, 0);
}
}
}
