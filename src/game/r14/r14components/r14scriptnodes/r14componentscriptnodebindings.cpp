#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/components/scriptnodes/scomponentaccessorexpression.h"
#include "engine/libs/script/bindings.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "game/r14/r14components/r14scriptnodes/cr14activatetoolnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14addobjectivetocomputernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14addremovepowertargetnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14applysettingnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14applyvelocitytowardplayernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14allowobjectiveinarmcomputernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14batterytransfernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveblockuntilplaynode.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveinterruptpointnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveinterruptpointtracknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectivereportplayfinishednode.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectivereportfinalizefinishednode.h"
#include "game/r14/r14components/r14scriptnodes/cr14checkpointnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablesporeregionnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablekillvolumenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14forcecyststatenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14clearcyststatelocknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14deathlimbswitchnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14deathreasonswitchnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enableheadlooknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enableinputnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablemovementnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablepoieventnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablesocketlinksnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14endofdemobeginnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14endofdemofinishnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14hackwaitforpowernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14interruptcinobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14killplayernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14linksocketnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14loadsettingsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14movelinearconstrainttouchinteractnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14objectivenagconditionnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14overridetouchblendernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14playcinobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14playergripnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14regenradiationshieldsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14registerobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14registercinobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14registercinobjectiveentrynode.h"
#include "game/r14/r14components/r14scriptnodes/cr14removeobjectivefromcomputernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14reportcinobjectivecompletenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetbiosporespawnernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetcinobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetgamenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetholoarcinteractnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetholocontrolpanelinteractnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetholojunctioninteractnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14resetholoringsinteractnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14savesettingsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setholoarcblendernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setholoholdblendernodenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveactivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivecompletenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivedescriptionnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivetitlenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveuncompletenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivemarkernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectiveuiviewednode.h"
#include "game/r14/r14components/r14scriptnodes/cr14retireobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setobjectivemarkervisibilitynode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setpowernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setacknowledgementflagnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setstarintensitynode.h"
#include "game/r14/r14components/r14scriptnodes/cr14settoolactivearmnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14snapshotcapturenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14switchpowertargetnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14synclevelloadsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14transferpowernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14updatecinobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14updateobjectivenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablesetcancutnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14rumblenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14rumblehandnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enablescoringnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14loadcheckpointnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14recalibrateplayernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14displayrecalibrationscreennode.h"
#include "game/r14/r14components/r14scriptnodes/cr14teleportvrnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14lockiknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14advancedlockiknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setdampenernode.h"
#include "game/r14/r14components/r14scriptnodes/cr14lockactivepoinode.h"
#include "game/r14/r14components/r14scriptnodes/cr14unlockactivepoinode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setironmannode.h"
#include "game/r14/r14components/r14scriptnodes/cr14forceholdreleasenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14sethandgestureoverridecontextnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setplayervelocitynode.h"
#include "game/r14/r14components/r14scriptnodes/cr14savegamenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14loadgamenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14refreshsaveslotsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14addtagnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14removetagnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14sendtaggedeventnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14poiremovereportsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14poiaddreportnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14poirenamereportnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14poiremovereportnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14renamepoinode.h"
#include "game/r14/r14components/r14scriptnodes/cr14spawnradiationreadoutnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14removeradiationreadoutnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14removeallradiationreadoutsnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setmultiplayertutorialcompletenode.h"
#include "game/r14/r14components/r14scriptnodes/cr14spawnhusknode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setscannertextuinode.h"
#include "game/r14/r14components/r14scriptnodes/cr14positionconstraintsetparentnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14enableobjectiveassociationnode.h"
#include "game/r14/r14components/r14scriptnodes/cr14setlevelvisiblenode.h"
#include "engine/libs/components/scriptnodes/ccomponentmethodscriptnode.h"
#include "game/r14/r14components/cr14huskcs.h"
#include "game/r14/r14components/cr14atmospherechangecs.h"
#include "engine/libs/numerics/c4vector.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14slidercs.h"
#include "game/r14/r14components/cr14powercs.h"
#include "game/r14/r14components/cr14holoholdinteractcs.h"
#include "game/r14/r14components/cr14junctiontouchinteractcs.h"
#include "game/r14/r14components/cr14linearconstrainttouchinteractcs.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/cr14radiationcs.h"
#include "game/r14/r14components/cr14orientationconstraintcs.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/cr14socketcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14rocketmancs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14stickycs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14scriptnodes/cr14vrexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14batteryexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14cameralookingatshapeexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14discretedrainpowerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14distancetoplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablebodiesareattachedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablebodyisattachedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14headsetconnectedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14headsetmountedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14heldobjectactornodeidexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14heldobjecthastagexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14hackheldobjectispoweredbatteryexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14hasautosaveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isaboveplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isatmosoundswitchonexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isbehindplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isbelowplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isinfrontofplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isleftofplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isobjectiveactiveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isobjectivecompleteexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isobjectivemarkervisibleexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14ispowertargetgroupactiveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isrightofplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14socketlinkedobjectmaskexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14toolactiveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14toolactivearmexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14ise32016demoexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isplayergrabbingactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isaimingcutteratactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isfiringcutteratactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isfiringscanneratactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isaimingscanneratactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14cameralookingatactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isplayerdyingexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14touchinteractattachpositioninvolumeexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14objectthrownatactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14objectcollidedwithactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14objectiveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14primaryobjectivebyindexexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14secondaryobjectivebyindexexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14playerdeathexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14saveslotcountexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14saveslotexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14saveslotentryexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14settingsexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14thrownobjectisleftexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14playerhandvelocityexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14playerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14cutterexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14futurecuttableexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14multiplayertutorialiscompleteexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14detectedthrownobjectactorgamespaceexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14objectthrownnearactorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14detectedthrownnearobjectactornameexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14detectedthrownobjectnearactorgamespaceexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14thrownobjectisfrontexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14thrownobjectisaboveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14creepfxexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14powersensorexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14usenewplayerexperienceexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14menuplayerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14isactortargetofgestureexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14levelvisibleexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14playercameraenabledexpression.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14components/r14scriptnodes/cr14mostrecentthrowncontactexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14cinobjectiveexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14actorpointofcollisionexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14actorcollisionnormalexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14detectedthrownobjectactornameexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14touchconnectedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14touchinteractheldexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackercountexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackerconnectedexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackerpositionexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackerorientationexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackertrackingexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackerleveledpositionexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14trackerleveledorientationexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14resumeoncalibrateexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14dialoguepoiexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14distancefromnearesthandtojointexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14gameexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14actorhastagexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14flagbaseexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14flagexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14scannerexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14sliderexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14buttoninteractexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14activepoiexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14ishandgestureoverridecontextsettonormalexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14ishandgestureoverridecontextsettoroshamboexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14getplayerhandgestureexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14carouselexpression.h"
#include "game/r14/r14components/r14scriptnodes/cr14playerinputenabledexpression.h"
#include "game/r14/r14components/r14scriptnodes/sr14currentradiationexpression.h"
#include "game/r14/r14components/cr14dampenercs.h"
#include "game/r14/r14components/cr14socketplugcs.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14/r14components/cr14collisioncs.h"
#include "game/r14/r14components/cr14inatmospherecs.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/r14/r14components/cr14holoarcinteractcs.h"
#include "game/r14/r14components/cr14holojunctioninteractcs.h"
#include "game/r14/r14components/cr14holocontrolpanelinteractcs.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/components/scriptnodes/ccomponentmethodscriptnode.h"
namespace NRadEngine {
typedef void (*LookupFn)(__int64, const char *, int, int *, void (**)(void *, int, void *));
namespace NRadGame {
void R14InstallComponentScriptNodeBindings() {
    CScriptResource::BindFunction(RAD_SYM("R14ActivateToolNode"), BindNode<SR14ActivateToolNodeData, CR14ActivateToolNode>, (LookupFn)LookupDataBinding<SR14ActivateToolNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14AddObjectiveToComputerNode"), BindNode<SR14AddObjectiveToComputerNodeData, CR14AddObjectiveToComputerNode>, (LookupFn)LookupDataBinding<SR14AddObjectiveToComputerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14AddRemovePowerTargetNode"), BindNode<SR14AddRemovePowerTargetNodeData, CR14AddRemovePowerTargetNode>, (LookupFn)LookupDataBinding<SR14AddRemovePowerTargetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ApplySettingNode"), BindNode<SR14ApplySettingNodeData, CR14ApplySettingNode>, (LookupFn)LookupDataBinding<SR14ApplySettingNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ApplyVelocityTowardPlayerNode"), BindNode<SR14ApplyVelocityTowardPlayerNodeData, CR14ApplyVelocityTowardPlayerNode>, (LookupFn)LookupDataBinding<SR14ApplyVelocityTowardPlayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14AllowObjectiveInArmComputerNode"), BindNode<SR14AllowObjectiveInArmComputerNodeData, CR14AllowObjectiveInArmComputerNode>, (LookupFn)LookupDataBinding<SR14AllowObjectiveInArmComputerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14BatteryTransferNode"), BindNode<SR14BatteryTransferNodeData, CR14BatteryTransferNode>, (LookupFn)LookupDataBinding<SR14BatteryTransferNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CinObjectiveBlockUntilPlayNode"), BindNode<SR14CinObjectiveBlockUntilPlayNodeData, CR14CinObjectiveBlockUntilPlayNode>, (LookupFn)LookupDataBinding<SR14CinObjectiveBlockUntilPlayNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CinObjectiveInterruptPointNode"), BindBranchingNode<SR14CinObjectiveInterruptPointNodeData, CR14CinObjectiveInterruptPointNode>, (LookupFn)LookupDataBinding<SR14CinObjectiveInterruptPointNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CinObjectiveInterruptPointTrackNode"), BindBranchingNode<SR14CinObjectiveInterruptPointTrackNodeData, CR14CinObjectiveInterruptPointTrackNode>, (LookupFn)LookupDataBinding<SR14CinObjectiveInterruptPointTrackNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CinObjectiveReportPlayFinishedNode"), BindNode<SR14CinObjectiveReportPlayFinishedNodeData, CR14CinObjectiveReportPlayFinishedNode>, (LookupFn)LookupDataBinding<SR14CinObjectiveReportPlayFinishedNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CinObjectiveReportFinalizeFinishedNode"), BindNode<SR14CinObjectiveReportFinalizeFinishedNodeData, CR14CinObjectiveReportFinalizeFinishedNode>, (LookupFn)LookupDataBinding<SR14CinObjectiveReportFinalizeFinishedNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14CheckpointNode"), BindNode<SR14CheckpointNodeData, CR14CheckpointNode>, (LookupFn)LookupDataBinding<SR14CheckpointNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableSporeRegionNode"), BindNode<SR14EnableSporeRegionNodeData, CR14EnableSporeRegionNode>, (LookupFn)LookupDataBinding<SR14EnableSporeRegionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableKillVolumeNode"), BindNode<SR14EnableKillVolumeNodeData, CR14EnableKillVolumeNode>, (LookupFn)LookupDataBinding<SR14EnableKillVolumeNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ForceCystStateNode"), BindNode<SR14ForceCystStateNodeData, CR14ForceCystStateNode>, (LookupFn)LookupDataBinding<SR14ForceCystStateNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ClearCystStateLockNode"), BindNode<SR14ClearCystStateLockNodeData, CR14ClearCystStateLockNode>, (LookupFn)LookupDataBinding<SR14ClearCystStateLockNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14DeathLimbSwitchNode"), BindBranchingNode<SR14DeathLimbSwitchNodeData, CR14DeathLimbSwitchNode>, (LookupFn)LookupDataBinding<SR14DeathLimbSwitchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14DeathReasonSwitchNode"), BindBranchingNode<SR14DeathReasonSwitchNodeData, CR14DeathReasonSwitchNode>, (LookupFn)LookupDataBinding<SR14DeathReasonSwitchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableHeadlookNode"), BindNode<SR14EnableHeadlookNodeData, CR14EnableHeadlookNode>, (LookupFn)LookupDataBinding<SR14EnableHeadlookNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableInputNode"), BindNode<SR14EnableInputNodeData, CR14EnableInputNode>, (LookupFn)LookupDataBinding<SR14EnableInputNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableMovementNode"), BindNode<SR14EnableMovementNodeData, CR14EnableMovementNode>, (LookupFn)LookupDataBinding<SR14EnableMovementNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnablePOIEventNode"), BindNode<SR14EnablePOIEventNodeData, CR14EnablePOIEventNode>, (LookupFn)LookupDataBinding<SR14EnablePOIEventNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableSocketLinksNode"), BindNode<SR14EnableSocketLinksNodeData, CR14EnableSocketLinksNode>, (LookupFn)LookupDataBinding<SR14EnableSocketLinksNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EndOfDemoBeginNode"), BindNode<SR14EndOfDemoBeginNodeData, CR14EndOfDemoBeginNode>, (LookupFn)LookupDataBinding<SR14EndOfDemoBeginNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EndOfDemoFinishNode"), BindNode<SR14EndOfDemoFinishNodeData, CR14EndOfDemoFinishNode>, (LookupFn)LookupDataBinding<SR14EndOfDemoFinishNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14HackWaitForPowerNode"), BindNode<SR14HackWaitForPowerNodeData, CR14HackWaitForPowerNode>, (LookupFn)LookupDataBinding<SR14HackWaitForPowerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14InterruptCinObjectiveNode"), BindNode<SR14InterruptCinObjectiveNodeData, CR14InterruptCinObjectiveNode>, (LookupFn)LookupDataBinding<SR14InterruptCinObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14KillPlayerNode"), BindNode<SR14KillPlayerNodeData, CR14KillPlayerNode>, (LookupFn)LookupDataBinding<SR14KillPlayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LinkSocketNode"), BindNode<SR14LinkSocketNodeData, CR14LinkSocketNode>, (LookupFn)LookupDataBinding<SR14LinkSocketNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LoadSettingsNode"), BindNode<SR14LoadSettingsNodeData, CR14LoadSettingsNode>, (LookupFn)LookupDataBinding<SR14LoadSettingsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14MoveLinearConstraintTouchInteractNode"), BindNode<SR14MoveLinearConstraintTouchInteractNodeData, CR14MoveLinearConstraintTouchInteractNode>, (LookupFn)LookupDataBinding<SR14MoveLinearConstraintTouchInteractNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ObjectiveNagConditionNode"), BindNode<SR14ObjectiveNagConditionNodeData, CR14ObjectiveNagConditionNode>, (LookupFn)LookupDataBinding<SR14ObjectiveNagConditionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14OverrideTouchBlenderNode"), BindNode<SR14OverrideTouchBlenderNodeData, CR14OverrideTouchBlenderNode>, (LookupFn)LookupDataBinding<SR14OverrideTouchBlenderNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14PlayCinObjectiveNode"), BindNode<SR14PlayCinObjectiveNodeData, CR14PlayCinObjectiveNode>, (LookupFn)LookupDataBinding<SR14PlayCinObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14PlayerGripNode"), BindNode<SR14PlayerGripNodeData, CR14PlayerGripNode>, (LookupFn)LookupDataBinding<SR14PlayerGripNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RegenRadiationShieldsNode"), BindNode<SR14RegenRadiationShieldsNodeData, CR14RegenRadiationShieldsNode>, (LookupFn)LookupDataBinding<SR14RegenRadiationShieldsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RegisterObjectiveNode"), BindNode<SR14RegisterObjectiveNodeData, CR14RegisterObjectiveNode>, (LookupFn)LookupDataBinding<SR14RegisterObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RegisterCinObjectiveNode"), BindNode<SR14RegisterCinObjectiveNodeData, CR14RegisterCinObjectiveNode>, (LookupFn)LookupDataBinding<SR14RegisterCinObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RegisterCinObjectiveEntryNode"), BindNode<SR14RegisterCinObjectiveEntryNodeData, CR14RegisterCinObjectiveEntryNode>, (LookupFn)LookupDataBinding<SR14RegisterCinObjectiveEntryNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RemoveObjectiveFromComputerNode"), BindNode<SR14RemoveObjectiveFromComputerNodeData, CR14RemoveObjectiveFromComputerNode>, (LookupFn)LookupDataBinding<SR14RemoveObjectiveFromComputerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ReportCinObjectiveCompleteNode"), BindNode<SR14ReportCinObjectiveCompleteNodeData, CR14ReportCinObjectiveCompleteNode>, (LookupFn)LookupDataBinding<SR14ReportCinObjectiveCompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetBioSporeSpawnerNode"), BindNode<SR14ResetBioSporeSpawnerNodeData, CR14ResetBioSporeSpawnerNode>, (LookupFn)LookupDataBinding<SR14ResetBioSporeSpawnerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetCinObjectiveNode"), BindNode<SR14ResetCinObjectiveNodeData, CR14ResetCinObjectiveNode>, (LookupFn)LookupDataBinding<SR14ResetCinObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetGameNode"), BindNode<SR14ResetGameNodeData, CR14ResetGameNode>, (LookupFn)LookupDataBinding<SR14ResetGameNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetHoloArcInteractNode"), BindNode<SR14ResetHoloArcInteractNodeData, CR14ResetHoloArcInteractNode>, (LookupFn)LookupDataBinding<SR14ResetHoloArcInteractNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetHoloControlPanelInteractNode"), BindNode<SR14ResetHoloControlPanelInteractNodeData, CR14ResetHoloControlPanelInteractNode>, (LookupFn)LookupDataBinding<SR14ResetHoloControlPanelInteractNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetHoloJunctionInteractNode"), BindNode<SR14ResetHoloJunctionInteractNodeData, CR14ResetHoloJunctionInteractNode>, (LookupFn)LookupDataBinding<SR14ResetHoloJunctionInteractNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ResetHoloRingsInteractNode"), BindNode<SR14ResetHoloRingsInteractNodeData, CR14ResetHoloRingsInteractNode>, (LookupFn)LookupDataBinding<SR14ResetHoloRingsInteractNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SaveSettingsNode"), BindNode<SR14SaveSettingsNodeData, CR14SaveSettingsNode>, (LookupFn)LookupDataBinding<SR14SaveSettingsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetHoloArcBlenderNode"), BindNode<SR14SetHoloArcBlenderNodeData, CR14SetHoloArcBlenderNode>, (LookupFn)LookupDataBinding<SR14SetHoloArcBlenderNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetHoloHoldBlenderNodeNode"), BindNode<SR14SetHoloHoldBlenderNodeNodeData, CR14SetHoloHoldBlenderNodeNode>, (LookupFn)LookupDataBinding<SR14SetHoloHoldBlenderNodeNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveActiveNode"), BindNode<SR14SetObjectiveActiveNodeData, CR14SetObjectiveActiveNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveActiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveCompleteNode"), BindNode<SR14SetObjectiveCompleteNodeData, CR14SetObjectiveCompleteNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveCompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveDescriptionNode"), BindNode<SR14SetObjectiveDescriptionNodeData, CR14SetObjectiveDescriptionNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveDescriptionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveTitleNode"), BindNode<SR14SetObjectiveTitleNodeData, CR14SetObjectiveTitleNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveTitleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveUncompleteNode"), BindNode<SR14SetObjectiveUncompleteNodeData, CR14SetObjectiveUncompleteNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveUncompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveMarkerNode"), BindNode<SR14SetObjectiveMarkerNodeData, CR14SetObjectiveMarkerNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveMarkerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveUIViewedNode"), BindNode<SR14SetObjectiveUIViewedNodeData, CR14SetObjectiveUIViewedNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveUIViewedNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RetireObjectiveNode"), BindNode<SR14RetireObjectiveNodeData, CR14RetireObjectiveNode>, (LookupFn)LookupDataBinding<SR14RetireObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetObjectiveMarkerVisibilityNode"), BindNode<SR14SetObjectiveMarkerVisibilityNodeData, CR14SetObjectiveMarkerVisibilityNode>, (LookupFn)LookupDataBinding<SR14SetObjectiveMarkerVisibilityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetPowerNode"), BindNode<SR14SetPowerNodeData, CR14SetPowerNode>, (LookupFn)LookupDataBinding<SR14SetPowerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetAcknowledgementFlagNode"), BindNode<SR14SetAcknowledgementFlagNodeData, CR14SetAcknowledgementFlagNode>, (LookupFn)LookupDataBinding<SR14SetAcknowledgementFlagNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetStarIntensityNode"), BindNode<SR14SetStarIntensityNodeData, CR14SetStarIntensityNode>, (LookupFn)LookupDataBinding<SR14SetStarIntensityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetToolActiveArmNode"), BindNode<SR14SetToolActiveArmNodeData, CR14SetToolActiveArmNode>, (LookupFn)LookupDataBinding<SR14SetToolActiveArmNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SnapshotCaptureNode"), BindNode<SR14SnapshotCaptureNodeData, CR14SnapshotCaptureNode>, (LookupFn)LookupDataBinding<SR14SnapshotCaptureNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SwitchPowerTargetNode"), BindNode<SR14SwitchPowerTargetNodeData, CR14SwitchPowerTargetNode>, (LookupFn)LookupDataBinding<SR14SwitchPowerTargetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SyncLevelLoadsNode"), BindNode<SR14SyncLevelLoadsNodeData, CR14SyncLevelLoadsNode>, (LookupFn)LookupDataBinding<SR14SyncLevelLoadsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14TransferPowerNode"), BindNode<SR14TransferPowerNodeData, CR14TransferPowerNode>, (LookupFn)LookupDataBinding<SR14TransferPowerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14UpdateCinObjectiveNode"), BindNode<SR14UpdateCinObjectiveNodeData, CR14UpdateCinObjectiveNode>, (LookupFn)LookupDataBinding<SR14UpdateCinObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14UpdateObjectiveNode"), BindNode<SR14UpdateObjectiveNodeData, CR14UpdateObjectiveNode>, (LookupFn)LookupDataBinding<SR14UpdateObjectiveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14FutureCuttableSetCanCutNode"), BindNode<SR14FutureCuttableSetCanCutNodeData, CR14FutureCuttableSetCanCutNode>, (LookupFn)LookupDataBinding<SR14FutureCuttableSetCanCutNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RumbleNode"), BindNode<SR14RumbleNodeData, CR14RumbleNode>, (LookupFn)LookupDataBinding<SR14RumbleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RumbleHandNode"), BindNode<SR14RumbleHandNodeData, CR14RumbleHandNode>, (LookupFn)LookupDataBinding<SR14RumbleHandNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableScoringNode"), BindNode<SR14EnableScoringNodeData, CR14EnableScoringNode>, (LookupFn)LookupDataBinding<SR14EnableScoringNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LoadCheckpointNode"), BindBranchingNode<SR14LoadCheckpointNodeData, CR14LoadCheckpointNode>, (LookupFn)LookupDataBinding<SR14LoadCheckpointNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RecalibratePlayerNode"), BindBranchingNode<SR14RecalibratePlayerNodeData, CR14RecalibratePlayerNode>, (LookupFn)LookupDataBinding<SR14RecalibratePlayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14DisplayRecalibrationScreenNode"), BindBranchingNode<SR14DisplayRecalibrationScreenNodeData, CR14DisplayRecalibrationScreenNode>, (LookupFn)LookupDataBinding<SR14DisplayRecalibrationScreenNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14TeleportVRNode"), BindBranchingNode<SR14TeleportVRNodeData, CR14TeleportVRNode>, (LookupFn)LookupDataBinding<SR14TeleportVRNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LockIKNode"), BindBranchingNode<SR14LockIKNodeData, CR14LockIKNode>, (LookupFn)LookupDataBinding<SR14LockIKNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14AdvancedLockIKNode"), BindBranchingNode<SR14AdvancedLockIKNodeData, CR14AdvancedLockIKNode>, (LookupFn)LookupDataBinding<SR14AdvancedLockIKNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetDampenerNode"), BindBranchingNode<SR14SetDampenerNodeData, CR14SetDampenerNode>, (LookupFn)LookupDataBinding<SR14SetDampenerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LockActivePOINode"), BindBranchingNode<SR14LockActivePOINodeData, CR14LockActivePOINode>, (LookupFn)LookupDataBinding<SR14LockActivePOINodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14UnlockActivePOINode"), BindBranchingNode<SR14UnlockActivePOINodeData, CR14UnlockActivePOINode>, (LookupFn)LookupDataBinding<SR14UnlockActivePOINodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetIronManNode"), BindBranchingNode<SR14SetIronManNodeData, CR14SetIronManNode>, (LookupFn)LookupDataBinding<SR14SetIronManNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ForceHoldReleaseNode"), BindBranchingNode<SR14ForceHoldReleaseNodeData, CR14ForceHoldReleaseNode>, (LookupFn)LookupDataBinding<SR14ForceHoldReleaseNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetHandGestureOverrideContextNode"), BindBranchingNode<SR14SetHandGestureOverrideContextNodeData, CR14SetHandGestureOverrideContextNode>, (LookupFn)LookupDataBinding<SR14SetHandGestureOverrideContextNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetPlayerVelocityNode"), BindBranchingNode<SR14SetPlayerVelocityNodeData, CR14SetPlayerVelocityNode>, (LookupFn)LookupDataBinding<SR14SetPlayerVelocityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SaveGameNode"), BindBranchingNode<SR14SaveGameNodeData, CR14SaveGameNode>, (LookupFn)LookupDataBinding<SR14SaveGameNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LoadGameNode"), BindBranchingNode<SR14LoadGameNodeData, CR14LoadGameNode>, (LookupFn)LookupDataBinding<SR14LoadGameNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RefreshSaveSlotsNode"), BindBranchingNode<SR14RefreshSaveSlotsNodeData, CR14RefreshSaveSlotsNode>, (LookupFn)LookupDataBinding<SR14RefreshSaveSlotsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14AddTagNode"), BindBranchingNode<SR14AddTagNodeData, CR14AddTagNode>, (LookupFn)LookupDataBinding<SR14AddTagNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RemoveTagNode"), BindBranchingNode<SR14RemoveTagNodeData, CR14RemoveTagNode>, (LookupFn)LookupDataBinding<SR14RemoveTagNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SendTaggedEventNode"), BindBranchingNode<SR14SendTaggedEventNodeData, CR14SendTaggedEventNode>, (LookupFn)LookupDataBinding<SR14SendTaggedEventNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14POIRemoveReportsNode"), BindBranchingNode<SR14POIRemoveReportsNodeData, CR14POIRemoveReportsNode>, (LookupFn)LookupDataBinding<SR14POIRemoveReportsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14POIAddReportNode"), BindBranchingNode<SR14POIAddReportNodeData, CR14POIAddReportNode>, (LookupFn)LookupDataBinding<SR14POIAddReportNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14POIRenameReportNode"), BindBranchingNode<SR14POIRenameReportNodeData, CR14POIRenameReportNode>, (LookupFn)LookupDataBinding<SR14POIRenameReportNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14POIRemoveReportNode"), BindBranchingNode<SR14POIRemoveReportNodeData, CR14POIRemoveReportNode>, (LookupFn)LookupDataBinding<SR14POIRemoveReportNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RenamePOINode"), BindBranchingNode<SR14RenamePOINodeData, CR14RenamePOINode>, (LookupFn)LookupDataBinding<SR14RenamePOINodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SpawnRadiationReadoutNode"), BindBranchingNode<SR14SpawnRadiationReadoutNodeData, CR14SpawnRadiationReadoutNode>, (LookupFn)LookupDataBinding<SR14SpawnRadiationReadoutNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RemoveRadiationReadoutNode"), BindBranchingNode<SR14RemoveRadiationReadoutNodeData, CR14RemoveRadiationReadoutNode>, (LookupFn)LookupDataBinding<SR14RemoveRadiationReadoutNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14RemoveAllRadiationReadoutsNode"), BindBranchingNode<SR14RemoveAllRadiationReadoutsNodeData, CR14RemoveAllRadiationReadoutsNode>, (LookupFn)LookupDataBinding<SR14RemoveAllRadiationReadoutsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetMultiplayerTutorialCompleteNode"), BindBranchingNode<SR14SetMultiplayerTutorialCompleteNodeData, CR14SetMultiplayerTutorialCompleteNode>, (LookupFn)LookupDataBinding<SR14SetMultiplayerTutorialCompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SpawnHuskNode"), BindBranchingNode<SR14SpawnHuskNodeData, CR14SpawnHuskNode>, (LookupFn)LookupDataBinding<SR14SpawnHuskNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetScannerTextUINode"), BindBranchingNode<SR14SetScannerTextUINodeData, CR14SetScannerTextUINode>, (LookupFn)LookupDataBinding<SR14SetScannerTextUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14PositionConstraintSetParentNode"), BindBranchingNode<SR14PositionConstraintSetParentNodeData, CR14PositionConstraintSetParentNode>, (LookupFn)LookupDataBinding<SR14PositionConstraintSetParentNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14EnableObjectiveAssociationNode"), BindBranchingNode<SR14EnableObjectiveAssociationNodeData, CR14EnableObjectiveAssociationNode>, (LookupFn)LookupDataBinding<SR14EnableObjectiveAssociationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetLevelVisibleNode"), BindBranchingNode<SR14SetLevelVisibleNodeData, CR14SetLevelVisibleNode>, (LookupFn)LookupDataBinding<SR14SetLevelVisibleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14ShowPlayerHuskNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14HuskCS, unsigned int, &CR14HuskCS::DeferredShowHusk> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetInAtmosphereNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14AtmosphereChangeCS, unsigned int, &CR14AtmosphereChangeCS::DeferredSetInAtmosphere> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14ButtonInteractSetDebugColorNode"), BindNode<SComponentMethodScriptNode1<C4Vector>, CComponentMethodScriptNode1<CR14ButtonInteractCS, C4Vector, &CR14ButtonInteractCS::DeferredSetDebugColor> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C4Vector> >);
    CScriptResource::BindFunction(RAD_SYM("R14ButtonInteractSetLockedDownNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14ButtonInteractCS, unsigned int, &CR14ButtonInteractCS::DeferredSetLockedDown> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetSliderPercentageNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14SliderCS, float, &CR14SliderCS::DeferredSetSliderPercentage> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14PowerEnableContinuousDrainNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14PowerCS, unsigned int, &CR14PowerCS::DeferredEnableContinuousDrain> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14HoloHoldInteractSetCanProgressNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14HoloHoldInteractCS, unsigned int, &CR14HoloHoldInteractCS::DeferredSetCanProgress> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14JunctionMoveToOutputNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14JunctionTouchInteractCS, float, &CR14JunctionTouchInteractCS::MoveToOutput> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14LinearConstraintInteractLockToPosNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14LinearConstraintTouchInteractCS, float, &CR14LinearConstraintTouchInteractCS::LockToPos> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14LinearPositionConstraintLockToPosNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14LinearPositionConstraintCS, float, &CR14LinearPositionConstraintCS::LockToPos> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14LinearConstraintInteractUnlockNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14LinearConstraintTouchInteractCS, &CR14LinearConstraintTouchInteractCS::Unlock> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14LinearPositionConstraintUnlockNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14LinearPositionConstraintCS, &CR14LinearPositionConstraintCS::Unlock> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14RadiationSetScalingFactorNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14RadiationCS, float, &CR14RadiationCS::SetScalingFactor> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14RotationConstraintSetLockedNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14OrientationConstraintCS, unsigned int, &CR14OrientationConstraintCS::DeferredSetLocked> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14RotationConstraintLockToOriNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14OrientationConstraintCS, float, &CR14OrientationConstraintCS::DeferredLockToOri> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14RotationConstraintMoveToOriNode"), BindNode<SComponentMethodScriptNode2<float, unsigned int>, CComponentMethodScriptNode2<CR14OrientationConstraintCS, float, unsigned int, &CR14OrientationConstraintCS::RotateToOutput> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode2<float, unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14OrientationConstraintSetAnglesNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CR14OrientationConstraintCS, C3Vector, &CR14OrientationConstraintCS::DeferredSetAngles> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("R14OrientationConstraintSetMaxLocalAngularVelocityNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14OrientationConstraintCS, float, &CR14OrientationConstraintCS::DeferredSetMaxLocalAngularVelocity> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14PositionConstraintSetParentToChildOffsetNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CR14PositionConstraintCS, C3Vector, &CR14PositionConstraintCS::SetParentToChildOffset> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetPlayerRespawnPointNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14SpawnPointCS, &CR14SpawnPointCS::SetCurrent> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14SocketSetPlugVisibleNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14SocketCS, unsigned int, &CR14SocketCS::SetSocketedPlugVisible> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetPlayerInvulnerableNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14RadiationShieldsCS, unsigned int, &CR14RadiationShieldsCS::SetInvulnerable> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetPlayerShieldsNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14RadiationShieldsCS, float, &CR14RadiationShieldsCS::SetRadiationShields> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14ResetPlayerShieldsNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14RadiationShieldsCS, &CR14RadiationShieldsCS::ResetRadiationShields> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14SetPlayerBatteryNode"), BindNode<SComponentMethodScriptNode2<float, unsigned int>, CComponentMethodScriptNode2<CR14BatteryPackCS, float, unsigned int, &CR14BatteryPackCS::SetPower> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode2<float, unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14RocketManTellMeHowFastYouWannaGoNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14RocketManCS, float, &CR14RocketManCS::DeferredTellMeHowFastYouWannaGo> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14SetInteractOutputNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CR14InteractOutputCS, float, &CR14InteractOutputCS::SetOutput> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("R14TouchInteractSetCantMovePlayerNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14TouchInteractCS, unsigned int, &CR14TouchInteractCS::SetCantMovePlayer> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14EnableDefaultUpdateNode"), BindNode<SComponentMethodScriptNode2<unsigned int, unsigned int>, CComponentMethodScriptNode2<CR14TouchInteractCS, unsigned int, unsigned int, &CR14TouchInteractCS::EnableDefaultUpdate> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode2<unsigned int, unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14DetachStickyNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14StickyCS, &CR14StickyCS::Detach> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14RecalibrateVRNode"), BindNode<SComponentMethodScriptNode0, CComponentMethodScriptNode0<CR14PlayerNavCS, &CR14PlayerNavCS::RecalibrateVR> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode0>);
    CScriptResource::BindFunction(RAD_SYM("R14EnablePlayerOutlineNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14PlayerNavCS, unsigned int, &CR14PlayerNavCS::EnableOutline> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindFunction(RAD_SYM("R14EnablePlayerCameraNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CR14PlayerNavCS, unsigned int, &CR14PlayerNavCS::EnableCamera> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindExpression(RAD_SYM("R14VRExpression"), BindExpression<CR14VRExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14BatteryExpression"), BindExpression<CR14BatteryExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CameraLookingAtShapeExpression"), BindExpression<CR14CameraLookingAtShapeExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DiscreteDrainPowerExpression"), BindExpression<CR14DiscreteDrainPowerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DistanceToPlayerExpression"), BindExpression<CR14DistanceToPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14FutureCuttableBodiesAreAttachedExpression"), BindExpression<CR14FutureCuttableBodiesAreAttachedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14FutureCuttableBodyIsAttachedExpression"), BindExpression<CR14FutureCuttableBodyIsAttachedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HeadsetConnectedExpression"), BindExpression<CR14HeadsetConnectedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HeadsetMountedExpression"), BindExpression<CR14HeadsetMountedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HeldObjectActorNodeIdExpression"), BindExpression<CR14HeldObjectActorNodeIdExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HeldObjectHasTagExpression"), BindExpression<CR14HeldObjectHasTagExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HackHeldObjectIsPoweredBatteryExpression"), BindExpression<CR14HackHeldObjectIsPoweredBatteryExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14HasAutoSaveExpression"), BindExpression<CR14HasAutoSaveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsAbovePlayerExpression"), BindExpression<CR14IsAbovePlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsAtmoSoundSwitchOnExpression"), BindExpression<CR14IsAtmoSoundSwitchOnExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsBehindPlayerExpression"), BindExpression<CR14IsBehindPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsBelowPlayerExpression"), BindExpression<CR14IsBelowPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsInFrontOfPlayerExpression"), BindExpression<CR14IsInFrontOfPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsLeftOfPlayerExpression"), BindExpression<CR14IsLeftOfPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsObjectiveActiveExpression"), BindExpression<CR14IsObjectiveActiveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsObjectiveCompleteExpression"), BindExpression<CR14IsObjectiveCompleteExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsObjectiveMarkerVisibleExpression"), BindExpression<CR14IsObjectiveMarkerVisibleExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsPowerTargetGroupActiveExpression"), BindExpression<CR14IsPowerTargetGroupActiveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsRightOfPlayerExpression"), BindExpression<CR14IsRightOfPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SocketLinkedObjectMaskExpression"), BindExpression<CR14SocketLinkedObjectMaskExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ToolActiveExpression"), BindExpression<CR14ToolActiveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ToolActiveArmExpression"), BindExpression<CR14ToolActiveArmExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsE32016DemoExpression"), BindExpression<CR14IsE32016DemoExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsPlayerGrabbingActorExpression"), BindExpression<CR14IsPlayerGrabbingActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsAimingCutterAtActorExpression"), BindExpression<CR14IsAimingCutterAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsFiringCutterAtActorExpression"), BindExpression<CR14IsFiringCutterAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsFiringScannerAtActorExpression"), BindExpression<CR14IsFiringScannerAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsAimingScannerAtActorExpression"), BindExpression<CR14IsAimingScannerAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CameraLookingAtActorExpression"), BindExpression<CR14CameraLookingAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsPlayerDyingExpression"), BindExpression<CR14IsPlayerDyingExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TouchInteractAttachPositionInVolumeExpression"), BindExpression<CR14TouchInteractAttachPositionInVolumeExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ObjectThrownAtActorExpression"), BindExpression<CR14ObjectThrownAtActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ObjectCollidedWithActorExpression"), BindExpression<CR14ObjectCollidedWithActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ObjectiveExpression"), BindExpression<CR14ObjectiveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PrimaryObjectiveByIndexExpression"), BindExpression<CR14PrimaryObjectiveByIndexExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SecondaryObjectiveByIndexExpression"), BindExpression<CR14SecondaryObjectiveByIndexExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerDeathExpression"), BindExpression<CR14PlayerDeathExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SaveSlotCountExpression"), BindExpression<CR14SaveSlotCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SaveSlotExpression"), BindExpression<CR14SaveSlotExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SaveSlotEntryExpression"), BindExpression<CR14SaveSlotEntryExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SettingsExpression"), BindExpression<CR14SettingsExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ThrownObjectIsLeftExpression"), BindExpression<CR14ThrownObjectIsLeftExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerHandVelocityExpression"), BindExpression<CR14PlayerHandVelocityExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerExpression"), BindExpression<CR14PlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CutterExpression"), BindExpression<CR14CutterExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14FutureCuttableExpression"), BindExpression<CR14FutureCuttableExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14multiplayertutorialiscompleteExpression"), BindExpression<CR14multiplayertutorialiscompleteExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DetectedThrownObjectActorGamespaceExpression"), BindExpression<CR14DetectedThrownObjectActorGamespaceExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ObjectThrownNearActorExpression"), BindExpression<CR14ObjectThrownNearActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DetectedThrownNearObjectActorNameExpression"), BindExpression<CR14DetectedThrownNearObjectActorNameExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DetectedThrownObjectNearActorGamespaceExpression"), BindExpression<CR14DetectedThrownObjectNearActorGamespaceExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ThrownObjectIsFrontExpression"), BindExpression<CR14ThrownObjectIsFrontExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ThrownObjectIsAboveExpression"), BindExpression<CR14ThrownObjectIsAboveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CreepFXExpression"), BindExpression<CR14CreepFXExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PowerSensorExpression"), BindExpression<CR14PowerSensorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14UseNewPlayerExperienceExpression"), BindExpression<CR14UseNewPlayerExperienceExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14MenuPlayerExpression"), BindExpression<CR14MenuPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsActorTargetOfGestureExpression"), BindExpression<CR14IsActorTargetOfGestureExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14LevelVisibleExpression"), BindExpression<CR14LevelVisibleExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerCameraEnabledExpression"), BindExpression<CR14PlayerCameraEnabledExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NumActivePrimaryObjectivesExpression"), BindExpression<SComponentAccessorExpression<unsigned __int64, CR14ObjectiveTrackerCS, &CR14ObjectiveTrackerCS::NumActivePrimaryObjectives> >);
    CScriptResource::BindExpression(RAD_SYM("R14MostRecentThrownContactExpression"), BindExpression<CR14MostRecentThrownContactExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CinObjectiveExpression"), BindExpression<CR14CinObjectiveExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ActorPointOfCollisionExpression"), BindExpression<CR14ActorPointOfCollisionExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ActorCollisionNormalExpression"), BindExpression<CR14ActorCollisionNormalExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DetectedThrownObjectActorNameExpression"), BindExpression<CR14DetectedThrownObjectActorNameExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TouchConnectedExpression"), BindExpression<CR14TouchConnectedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TouchInteractHeldExpression"), BindExpression<CR14TouchInteractHeldExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerCountExpression"), BindExpression<CR14TrackerCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerConnectedExpression"), BindExpression<CR14TrackerConnectedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerPositionExpression"), BindExpression<CR14TrackerPositionExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerOrientationExpression"), BindExpression<CR14TrackerOrientationExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerTrackingExpression"), BindExpression<CR14TrackerTrackingExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerLeveledPositionExpression"), BindExpression<CR14TrackerLeveledPositionExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14TrackerLeveledOrientationExpression"), BindExpression<CR14TrackerLeveledOrientationExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ResumeOnCalibrateExpression"), BindExpression<CR14ResumeOnCalibrateExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DialoguePOIExpression"), BindExpression<CR14DialoguePOIExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14DistanceFromNearestHandToJointExpression"), BindExpression<CR14DistanceFromNearestHandToJointExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14GameExpression"), BindExpression<CR14GameExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ActorHasTagExpression"), BindExpression<CR14ActorHasTagExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14FlagBaseExpression"), BindExpression<CR14FlagBaseExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14FlagExpression"), BindExpression<CR14FlagExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ScannerExpression"), BindExpression<CR14ScannerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14SliderExpression"), BindExpression<CR14SliderExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ButtonInteractExpression"), BindExpression<CR14ButtonInteractExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ActivePOIExpression"), BindExpression<CR14ActivePOIExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsHandGestureOverrideContextSetToNormalExpression"), BindExpression<CR14IsHandGestureOverrideContextSetToNormalExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14IsHandGestureOverrideContextSetToRoshamboExpression"), BindExpression<CR14IsHandGestureOverrideContextSetToRoshamboExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14GetPlayerHandGestureExpression"), BindExpression<CR14GetPlayerHandGestureExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CarouselExpression"), BindExpression<CR14CarouselExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerInputEnabledExpression"), BindExpression<CR14PlayerInputEnabledExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14CurrentRadiationExpression"), BindExpression<SR14CurrentRadiationExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14ActivePowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14PowerCS, &CR14PowerCS::ActivePower> >);
    CScriptResource::BindExpression(RAD_SYM("R14CurrentPowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14PowerCS, &CR14PowerCS::ScriptPower> >);
    CScriptResource::BindExpression(RAD_SYM("R14MaxPowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14PowerCS, &CR14PowerCS::ScriptMaxPower> >);
    CScriptResource::BindExpression(RAD_SYM("R14DiscreteDrainAmountExpression"), BindExpression<SComponentAccessorExpression<float, CR14PowerCS, &CR14PowerCS::DiscreteDrainAmount> >);
    CScriptResource::BindExpression(RAD_SYM("R14DampeningExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14DampenerCS, &CR14DampenerCS::Dampening> >);
    CScriptResource::BindExpression(RAD_SYM("R14PowerIsActiveExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14PowerCS, &CR14PowerCS::IsActive> >);
    CScriptResource::BindExpression(RAD_SYM("R14IsSocketLinkedExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14SocketCS, &CR14SocketCS::Linked> >);
    CScriptResource::BindExpression(RAD_SYM("R14IsSocketPlugLinkedExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14SocketPlugCS, &CR14SocketPlugCS::Linked> >);
    CScriptResource::BindExpression(RAD_SYM("R14SocketLinkedObjectNodeIDExpression"), BindExpression<SComponentAccessorExpression<CSymbol64, CR14SocketCS, &CR14SocketCS::LinkedObjectNodeID> >);
    CScriptResource::BindExpression(RAD_SYM("R14CurrentRadiationShieldsExpression"), BindExpression<SComponentAccessorExpression<float, CR14RadiationShieldsCS, &CR14RadiationShieldsCS::RadiationShields> >);
    CScriptResource::BindExpression(RAD_SYM("R14CollisionNormalExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14CollisionCS, &CR14CollisionCS::CollisionNormal> >);
    CScriptResource::BindExpression(RAD_SYM("R14CollisionPointExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14CollisionCS, &CR14CollisionCS::PointOfCollision> >);
    CScriptResource::BindExpression(RAD_SYM("R14InAtmosphereExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14InAtmosphereCS, &CR14InAtmosphereCS::InAtmosphere> >);
    CScriptResource::BindExpression(RAD_SYM("R14InteractOutputExpression"), BindExpression<SComponentAccessorExpression<float, CR14InteractOutputCS, &CR14InteractOutputCS::OutputValue> >);
    CScriptResource::BindExpression(RAD_SYM("R14RadiationEnabledExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14RadiationCS, &CR14RadiationCS::RegionEnabled> >);
    CScriptResource::BindExpression(RAD_SYM("R14JunctionClosedExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14JunctionTouchInteractCS, &CR14JunctionTouchInteractCS::JunctionClosed> >);
    CScriptResource::BindExpression(RAD_SYM("R14MenuRayLengthExpression"), BindExpression<SComponentSystemAccessorExpression<float, CR14MenuPlayerCS, &CR14MenuPlayerCS::MenuRayLength> >);
    CScriptResource::BindExpression(RAD_SYM("R14MenuRayUseRightHandExpression"), BindExpression<SComponentSystemAccessorExpression<bool, CR14MenuPlayerCS, &CR14MenuPlayerCS::UseRightHand> >);
    CScriptResource::BindExpression(RAD_SYM("R14MaxRadiationShieldsExpression"), BindExpression<SComponentSystemAccessorExpression<float, CR14RadiationShieldsCS, &CR14RadiationShieldsCS::MaxRadiationShields> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerCurrentPowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14BatteryPackCS, &CR14BatteryPackCS::Power> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerMaxPowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14BatteryPackCS, &CR14BatteryPackCS::MaxPower> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerCurrentOverchargeExpression"), BindExpression<SComponentAccessorExpression<float, CR14BatteryPackCS, &CR14BatteryPackCS::Overcharge> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerMaxOverchargeExpression"), BindExpression<SComponentAccessorExpression<float, CR14BatteryPackCS, &CR14BatteryPackCS::MaxOvercharge> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerCurrentTotalPowerExpression"), BindExpression<SComponentAccessorExpression<float, CR14BatteryPackCS, &CR14BatteryPackCS::TotalPower> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloArcInteractBlenderValueExpression"), BindExpression<SComponentAccessorExpression<float, CR14HoloArcInteractCS, &CR14HoloArcInteractCS::BlenderValue> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloHoldInteractBlenderValueExpression"), BindExpression<SComponentAccessorExpression<float, CR14HoloHoldInteractCS, &CR14HoloHoldInteractCS::BlenderValue> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloHoldInteractCanProgressExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14HoloHoldInteractCS, &CR14HoloHoldInteractCS::CanProgress> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloJunctionNumTargetsExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned __int64, CR14HoloJunctionInteractCS, &CR14HoloJunctionInteractCS::NumTargets> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloControlPanelTargetExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned __int64, CR14HoloControlPanelInteractCS, &CR14HoloControlPanelInteractCS::Target> >);
    CScriptResource::BindExpression(RAD_SYM("R14HoloControlPanelLastTouchedPointExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned __int64, CR14HoloControlPanelInteractCS, &CR14HoloControlPanelInteractCS::LastTouchedPoint> >);
    CScriptResource::BindExpression(RAD_SYM("R14IsAimingAtCuttableExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14CutterToolCS, &CR14CutterToolCS::AimingAtCuttable> >);
    CScriptResource::BindExpression(RAD_SYM("R14IsCutterOnExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14CutterToolCS, &CR14CutterToolCS::IsCutterOn> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerInvulnerableExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14RadiationShieldsCS, &CR14RadiationShieldsCS::Invulnerable> >);
    CScriptResource::BindExpression(RAD_SYM("R14CutterConvergenceExpression"), BindExpression<SComponentAccessorExpression<float, CR14CutterToolCS, &CR14CutterToolCS::Convergence> >);
    CScriptResource::BindExpression(RAD_SYM("R14CutterBeamRangeExpression"), BindExpression<SComponentAccessorExpression<float, CR14CutterToolCS, &CR14CutterToolCS::BeamRange> >);
    CScriptResource::BindExpression(RAD_SYM("R14StuckExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CR14StickyCS, &CR14StickyCS::Stuck> >);
    CScriptResource::BindExpression(RAD_SYM("R14PlayerCursorDistanceExpression"), BindExpression<SComponentAccessorExpression<float, CR14PlayerNavCS, &CR14PlayerNavCS::CursorPosDistance> >);
    CScriptResource::BindExpression(RAD_SYM("R14OrientationConstraintAnglesExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14OrientationConstraintCS, &CR14OrientationConstraintCS::Angles> >);
    CScriptResource::BindExpression(RAD_SYM("R14PositionConstraintParentToChildOffsetExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14PositionConstraintCS, &CR14PositionConstraintCS::ParentToChildOffset> >);
    CScriptResource::BindExpression(RAD_SYM("R14PositionConstraintCurrentParentToChildOffsetExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14PositionConstraintCS, &CR14PositionConstraintCS::CurrentParentToChildOffset> >);
}
}
}
