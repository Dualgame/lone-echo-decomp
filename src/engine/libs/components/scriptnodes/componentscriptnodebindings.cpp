#include "engine/libs/components/scriptnodes/scomponentaccessorexpression.h"
#include "engine/libs/script/bindings.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "engine/libs/components/scriptnodes/caddcollisionexclusionnode.h"
#include "engine/libs/components/scriptnodes/ccheckpointnode.h"
#include "engine/libs/components/scriptnodes/cenablecollisionnode.h"
#include "engine/libs/components/scriptnodes/cenablecomponentnode.h"
#include "engine/libs/components/scriptnodes/cenablemultiplecomponentsnode.h"
#include "engine/libs/components/scriptnodes/cenablecomponentsnode.h"
#include "engine/libs/components/scriptnodes/cenabledepthoffieldnode.h"
#include "engine/libs/components/scriptnodes/cenableintegrationnode.h"
#include "engine/libs/components/scriptnodes/cenablelevelscenesetnode.h"
#include "engine/libs/components/scriptnodes/cenablemodelscenesetnode.h"
#include "engine/libs/components/scriptnodes/cenablelevelnode.h"
#include "engine/libs/components/scriptnodes/cfadelevellightsnode.h"
#include "engine/libs/components/scriptnodes/cfademodellightsnode.h"
#include "engine/libs/components/scriptnodes/cgameshutdownnode.h"
#include "engine/libs/components/scriptnodes/cloadlevelnode.h"
#include "engine/libs/components/scriptnodes/cpauseanimlayernode.h"
#include "engine/libs/components/scriptnodes/cdialoguechoicenode.h"
#include "engine/libs/components/scriptnodes/cplayanimationnode.h"
#include "engine/libs/components/scriptnodes/cplaysoundnode.h"
#include "engine/libs/components/scriptnodes/cremovecollisionexclusionnode.h"
#include "engine/libs/components/scriptnodes/csendeventglobalnode.h"
#include "engine/libs/components/scriptnodes/csendeventnode.h"
#include "engine/libs/components/scriptnodes/cphysicssetlocalangularvelocitynode.h"
#include "engine/libs/components/scriptnodes/cphysicssetworldangularvelocitynode.h"
#include "engine/libs/components/scriptnodes/csetanimationrealchannelnode.h"
#include "engine/libs/components/scriptnodes/csetfullscreenexposurenode.h"
#include "engine/libs/components/scriptnodes/csetfullscreenfoliageanimationintensitynode.h"
#include "engine/libs/components/scriptnodes/csetfullscreengradingnode.h"
#include "engine/libs/components/scriptnodes/csetfullscreenbloomnode.h"
#include "engine/libs/components/scriptnodes/csetfullscreentintnode.h"
#include "engine/libs/components/scriptnodes/csetlevellightattenuationnode.h"
#include "engine/libs/components/scriptnodes/csetlevellightcolornode.h"
#include "engine/libs/components/scriptnodes/csetlevellightintensitynode.h"
#include "engine/libs/components/scriptnodes/csetlightattenuationnode.h"
#include "engine/libs/components/scriptnodes/csetlightcolornode.h"
#include "engine/libs/components/scriptnodes/csetlightintensitynode.h"
#include "engine/libs/components/scriptnodes/csetlightoffsetnode.h"
#include "engine/libs/components/scriptnodes/csetmaterialpropertynode.h"
#include "engine/libs/components/scriptnodes/csetmodellightattenuationnode.h"
#include "engine/libs/components/scriptnodes/csetmodellightcolornode.h"
#include "engine/libs/components/scriptnodes/csetmodellightintensitynode.h"
#include "engine/libs/components/scriptnodes/csetmodeloffsetpositionnode.h"
#include "engine/libs/components/scriptnodes/csetmodeloffsetrotationnode.h"
#include "engine/libs/components/scriptnodes/csetphysicsbodymodenode.h"
#include "engine/libs/components/scriptnodes/csetphysicsprioritynode.h"
#include "engine/libs/components/scriptnodes/csetsoundswitchnode.h"
#include "engine/libs/components/scriptnodes/csetsoundrtpcnode.h"
#include "engine/libs/components/scriptnodes/csettextnode2.h"
#include "engine/libs/components/scriptnodes/csetcanvaspositionnode.h"
#include "engine/libs/components/scriptnodes/cshowlevellightnode.h"
#include "engine/libs/components/scriptnodes/cshowlightnode.h"
#include "engine/libs/components/scriptnodes/cshowmodellightnode.h"
#include "engine/libs/components/scriptnodes/cshowmodelnode.h"
#include "engine/libs/components/scriptnodes/cspawnparticleeffectnode.h"
#include "engine/libs/components/scriptnodes/csyncnode.h"
#include "engine/libs/components/scriptnodes/csyncstartnode.h"
#include "engine/libs/components/scriptnodes/csyncendnode.h"
#include "engine/libs/components/scriptnodes/cteleportnode.h"
#include "engine/libs/components/scriptnodes/ctransformsetpositionnode.h"
#include "engine/libs/components/scriptnodes/ctransformsetrotationnode.h"
#include "engine/libs/components/scriptnodes/ctransformsetscalenode.h"
#include "engine/libs/components/scriptnodes/cunittestchecknode.h"
#include "engine/libs/components/scriptnodes/cunittestfinishnode.h"
#include "engine/libs/components/scriptnodes/cunitteststartnode.h"
#include "engine/libs/components/scriptnodes/cdialoguesceneforcecompletenode.h"
#include "engine/libs/components/scriptnodes/cdialoguesceneclearcompletenode.h"
#include "engine/libs/components/scriptnodes/capplylevelsettingsnode.h"
#include "engine/libs/components/scriptnodes/crunscriptnode.h"
#include "engine/libs/components/scriptnodes/cstopscriptnode.h"
#include "engine/libs/components/scriptnodes/cenableactornode.h"
#include "engine/libs/components/scriptnodes/cenablemultipleactorsnode.h"
#include "engine/libs/components/scriptnodes/ctransformsetparentnode.h"
#include "engine/libs/components/scriptnodes/csubscriptnode.h"
#include "engine/libs/components/scriptnodes/csetanimblendervaluenode.h"
#include "engine/libs/components/scriptnodes/cdetachfromjointnode.h"
#include "engine/libs/components/scriptnodes/ctranslateworldnode.h"
#include "engine/libs/components/scriptnodes/ccenterworldnode.h"
#include "engine/libs/components/scriptnodes/cclearlayernode.h"
#include "engine/libs/components/scriptnodes/ccontrollershakenode.h"
#include "engine/libs/components/scriptnodes/clockiknode.h"
#include "engine/libs/components/scriptnodes/csetcoloruinode.h"
#include "engine/libs/components/scriptnodes/csetspriteuinode.h"
#include "engine/libs/components/scriptnodes/cshowuinode.h"
#include "engine/libs/components/scriptnodes/cregistersoundrtpcquerynode.h"
#include "engine/libs/components/scriptnodes/cunregistersoundrtpcquerynode.h"
#include "engine/libs/components/scriptnodes/cadvancedlockiknode.h"
#include "engine/libs/components/scriptnodes/csetalphauinode.h"
#include "engine/libs/components/scriptnodes/cactorattachnode.h"
#include "engine/libs/components/scriptnodes/cdialogueselectchoicenode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawlinenode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawboxnode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawspherenode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawarrownode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawaxesnode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawcylindernode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawconenode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawtrianglenode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawgridnode.h"
#include "engine/libs/components/scriptnodes/cdebugdrawcirclenode.h"
#include "engine/libs/components/scriptnodes/csetcanvaselementattributesnode.h"
#include "engine/libs/components/scriptnodes/csetcanvasuinode.h"
#include "engine/libs/components/scriptnodes/cjointsetrotationnode.h"
#include "engine/libs/components/scriptnodes/cstopalldialoguenode.h"
#include "engine/libs/components/scriptnodes/cappendtextnode.h"
#include "engine/libs/components/scriptnodes/cstopalldialogueinchannelnode.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptint.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptreal.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptreal3.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptsymbol.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptflag.h"
#include "engine/libs/components/scriptnodes/csetexternalscriptstring.h"
#include "engine/libs/components/scriptnodes/cdialoguesceneabortnode.h"
#include "engine/libs/components/scriptnodes/cdialoguescenefinishnode.h"
#include "engine/libs/components/scriptnodes/cdialoguescenenode.h"
#include "engine/libs/components/scriptnodes/cplaydialoguenode.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/components/scriptnodes/ccomponentmethodscriptnode.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/components/cparticlecs.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/ccomponentexistsexpression.h"
#include "engine/libs/components/scriptnodes/ccomponentenabledexpression.h"
#include "engine/libs/components/scriptnodes/cexternalscriptintegerexpression.h"
#include "engine/libs/components/scriptnodes/cexternalscriptrealexpression.h"
#include "engine/libs/components/scriptnodes/cexternalscriptsymbolexpression.h"
#include "engine/libs/components/scriptnodes/cexternalscriptflagexpression.h"
#include "engine/libs/components/scriptnodes/cexternalscriptstringexpression.h"
#include "engine/libs/components/scriptnodes/cfirstenabledcomponentexpression.h"
#include "engine/libs/components/scriptnodes/ccurrentscriptnameexpression.h"
#include "engine/libs/components/scriptnodes/clevelenabledexpression.h"
#include "engine/libs/components/scriptnodes/clevelloadedexpression.h"
#include "engine/libs/components/scriptnodes/clevelloadingexpression.h"
#include "engine/libs/components/scriptnodes/cactorexpression.h"
#include "engine/libs/components/scriptnodes/cdialoguescenehasfinishedexpression.h"
#include "engine/libs/components/scriptnodes/cisactivecheckpointexpression.h"
#include "engine/libs/components/scriptnodes/cactivecheckpointexpression.h"
#include "engine/libs/components/scriptnodes/cscriptrunningexpression.h"
#include "engine/libs/components/scriptnodes/cinputexpression.h"
#include "engine/libs/components/scriptnodes/cjointscaleexpression.h"
#include "engine/libs/components/scriptnodes/ccurrentblendervalueexpression.h"
#include "engine/libs/components/scriptnodes/cactorineventexpression.h"
#include "engine/libs/components/scriptnodes/cactorinvolumeexpression.h"
#include "engine/libs/components/scriptnodes/ccanvaspositionexpression.h"
#include "engine/libs/components/scriptnodes/cisleftexpression.h"
#include "engine/libs/components/scriptnodes/cisrightexpression.h"
#include "engine/libs/components/scriptnodes/cisaboveexpression.h"
#include "engine/libs/components/scriptnodes/cisbelowexpression.h"
#include "engine/libs/components/scriptnodes/cisforwardexpression.h"
#include "engine/libs/components/scriptnodes/cisbehindexpression.h"
#include "engine/libs/components/scriptnodes/cdistanceexpression.h"
#include "engine/libs/components/scriptnodes/cdistancefromoriginexpression.h"
#include "engine/libs/components/scriptnodes/cmodelhasscenesetexpression.h"
#include "engine/libs/components/scriptnodes/clevelhasscenesetexpression.h"
#include "engine/libs/components/scriptnodes/ctimesincedialogueexpression.h"
#include "engine/libs/components/scriptnodes/csoundrtpcexpression.h"
#include "engine/libs/components/scriptnodes/ctransformexpression.h"
#include "engine/libs/components/scriptnodes/ccanvasuiexpression.h"
#include "engine/libs/components/scriptnodes/cphysicsexpression.h"
#include "engine/libs/components/scriptnodes/cdialoguechoicesexpression.h"
#include "engine/libs/components/scriptnodes/cjointexpression.h"
#include "engine/libs/components/scriptnodes/csymbolconcatexpression.h"
#include "engine/libs/components/scriptnodes/cdialoguesceneisplayingexpression.h"
#include "engine/libs/components/scriptnodes/cdialoguescenecurrenttypeexpression.h"
#include "engine/libs/components/scriptnodes/cactorlookingatshapeexpression.h"
#include "engine/libs/components/scriptnodes/ccanvaselementattributesexpression.h"
#include "engine/libs/components/scriptnodes/cmodellocalboundingboxexpression.h"
#include "engine/libs/components/scriptnodes/cphysicsboundingboxexpression.h"
#include "engine/libs/components/scriptnodes/crotatevectorexpression.h"
#include "engine/libs/components/scriptnodes/ceulerrotationfromvectorsexpression.h"
#include "engine/libs/components/scriptnodes/cactorenabledexpression.h"
#include "engine/libs/components/scriptnodes/cgetmostrecentlysetlevelfsfxexpression.h"
#include "engine/libs/components/scriptnodes/ccurrentfsfxsettingsexpression.h"
#include "engine/libs/components/scriptnodes/cprintflagexpression.h"
#include "engine/libs/components/scriptnodes/cpointinvolumeexpression.h"
#include "engine/libs/components/scriptnodes/creal3projectonplaneexpression.h"
#include "engine/libs/components/scriptnodes/creal3localtoworldexpression.h"
#include "engine/libs/components/scriptnodes/creal3worldtolocalexpression.h"
#include "engine/libs/components/scriptnodes/crotationtoeulerexpression.h"
#include "engine/libs/components/scriptnodes/csimpleanimationrealexpression.h"
#include "engine/libs/components/scriptnodes/canydialoguesceneactiveonchannelexpression.h"
#include "engine/libs/components/scriptnodes/cdialoguescenecanplayexpression.h"
#include "engine/libs/components/scriptnodes/cloadinglevelsexpression.h"
#include "engine/libs/components/scriptnodes/csavinggameexpression.h"
#include "engine/libs/components/scriptnodes/cloadinggameexpression.h"
#include "engine/libs/components/scriptnodes/crotationtoangleaxisexpression.h"
#include "engine/libs/components/scriptnodes/crotationfromangleaxisexpression.h"
#include "engine/libs/components/scriptnodes/ccdspringrealexpression.h"
#include "engine/libs/components/scriptnodes/ccdspringreal2expression.h"
#include "engine/libs/components/scriptnodes/ccdspringreal3expression.h"
#include "engine/libs/components/scriptnodes/ccdspringrotationexpression.h"
#include "engine/libs/components/scriptnodes/cbuildrotationexpression.h"
#include "engine/libs/components/scriptnodes/crealtostring.h"
#include "engine/libs/components/scriptnodes/ctranslatetextexpression.h"
#include "engine/libs/components/scriptnodes/creal2tostring.h"
#include "engine/libs/components/scriptnodes/creal3tostring.h"
#include "engine/libs/components/scriptnodes/cinttostring.h"
#include "engine/libs/components/scriptnodes/csecondstotime.h"
#include "engine/libs/components/scriptnodes/cinttosymbol.h"
#include "engine/libs/components/scriptnodes/cstringtosymbol.h"
#include "engine/libs/components/clightcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/scriptnodes/ccomponentmethodscriptnode.h"
namespace NRadEngine {
typedef void (*LookupFn)(__int64, const char *, int, int *, void (**)(void *, int, void *));
void InstallComponentScriptNodeBindings() {
    CScriptResource::BindFunction(RAD_SYM("AddCollisionExclusionNode"), BindNode<SAddCollisionExclusionNodeData, CAddCollisionExclusionNode>, (LookupFn)LookupDataBinding<SAddCollisionExclusionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("CheckpointNode"), BindNode<SCheckpointNodeData, CCheckpointNode>, (LookupFn)LookupDataBinding<SCheckpointNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableCollisionNode"), BindNode<SEnableCollisionNodeData, CEnableCollisionNode>, (LookupFn)LookupDataBinding<SEnableCollisionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableComponentNode"), BindNode<SEnableComponentNodeData, CEnableComponentNode>, (LookupFn)LookupDataBinding<SEnableComponentNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableMultipleComponentsNode"), BindNode<SEnableMultipleComponentsNodeData, CEnableMultipleComponentsNode>, (LookupFn)LookupDataBinding<SEnableMultipleComponentsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableComponentsNode"), BindNode<SEnableComponentsNodeData, CEnableComponentsNode>, (LookupFn)LookupDataBinding<SEnableComponentsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableDepthOfFieldNode"), BindNode<SEnableDepthOfFieldNodeData, CEnableDepthOfFieldNode>, (LookupFn)LookupDataBinding<SEnableDepthOfFieldNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableIntegrationNode"), BindNode<SEnableIntegrationNodeData, CEnableIntegrationNode>, (LookupFn)LookupDataBinding<SEnableIntegrationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableLevelSceneSetNode"), BindNode<SEnableLevelSceneSetNodeData, CEnableLevelSceneSetNode>, (LookupFn)LookupDataBinding<SEnableLevelSceneSetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableModelSceneSetNode"), BindNode<SEnableModelSceneSetNodeData, CEnableModelSceneSetNode>, (LookupFn)LookupDataBinding<SEnableModelSceneSetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableLevelNode"), BindNode<SEnableLevelNodeData, CEnableLevelNode>, (LookupFn)LookupDataBinding<SEnableLevelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("FadeLevelLightsNode"), BindNode<SFadeLevelLightsNodeData, CFadeLevelLightsNode>, (LookupFn)LookupDataBinding<SFadeLevelLightsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("FadeModelLightsNode"), BindNode<SFadeModelLightsNodeData, CFadeModelLightsNode>, (LookupFn)LookupDataBinding<SFadeModelLightsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("GameShutdownNode"), BindNode<SGameShutdownNodeData, CGameShutdownNode>, (LookupFn)LookupDataBinding<SGameShutdownNodeData>);
    CScriptResource::BindFunction(RAD_SYM("LoadLevelNode"), BindNode<SLoadLevelNodeData, CLoadLevelNode>, (LookupFn)LookupDataBinding<SLoadLevelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PauseAnimLayerNode"), BindNode<SPauseAnimLayerNodeData, CPauseAnimLayerNode>, (LookupFn)LookupDataBinding<SPauseAnimLayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PlayAnimationNode"), BindNode<SPlayAnimationNodeData, CPlayAnimationNode>, (LookupFn)LookupDataBinding<SPlayAnimationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PlaySoundNode"), BindNode<SPlaySoundNodeData, CPlaySoundNode>, (LookupFn)LookupDataBinding<SPlaySoundNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RemoveCollisionExclusionNode"), BindNode<SRemoveCollisionExclusionNodeData, CRemoveCollisionExclusionNode>, (LookupFn)LookupDataBinding<SRemoveCollisionExclusionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SendEventGlobalNode"), BindNode<SSendEventGlobalNodeData, CSendEventGlobalNode>, (LookupFn)LookupDataBinding<SSendEventGlobalNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SendEventNode"), BindNode<SSendEventNodeData, CSendEventNode>, (LookupFn)LookupDataBinding<SSendEventNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PhysicsSetLocalAngularVelocityNode"), BindNode<SPhysicsSetLocalAngularVelocityNodeData, CPhysicsSetLocalAngularVelocityNode>, (LookupFn)LookupDataBinding<SPhysicsSetLocalAngularVelocityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PhysicsSetWorldAngularVelocityNode"), BindNode<SPhysicsSetWorldAngularVelocityNodeData, CPhysicsSetWorldAngularVelocityNode>, (LookupFn)LookupDataBinding<SPhysicsSetWorldAngularVelocityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetAnimationRealChannelNode"), BindNode<SSetAnimationRealChannelNodeData, CSetAnimationRealChannelNode>, (LookupFn)LookupDataBinding<SSetAnimationRealChannelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetFullScreenExposureNode"), BindNode<SSetFullScreenExposureNodeData, CSetFullScreenExposureNode>, (LookupFn)LookupDataBinding<SSetFullScreenExposureNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetFullScreenFoliageAnimationIntensityNode"), BindNode<SSetFullScreenFoliageAnimationIntensityNodeData, CSetFullScreenFoliageAnimationIntensityNode>, (LookupFn)LookupDataBinding<SSetFullScreenFoliageAnimationIntensityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetFullScreenGradingNode"), BindNode<SSetFullScreenGradingNodeData, CSetFullScreenGradingNode>, (LookupFn)LookupDataBinding<SSetFullScreenGradingNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetFullScreenBloomNode"), BindNode<SSetFullScreenBloomNodeData, CSetFullScreenBloomNode>, (LookupFn)LookupDataBinding<SSetFullScreenBloomNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetFullScreenTintNode"), BindNode<SSetFullScreenTintNodeData, CSetFullScreenTintNode>, (LookupFn)LookupDataBinding<SSetFullScreenTintNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLevelLightAttenuationNode"), BindNode<SSetLevelLightAttenuationNodeData, CSetLevelLightAttenuationNode>, (LookupFn)LookupDataBinding<SSetLevelLightAttenuationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLevelLightColorNode"), BindNode<SSetLevelLightColorNodeData, CSetLevelLightColorNode>, (LookupFn)LookupDataBinding<SSetLevelLightColorNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLevelLightIntensityNode"), BindNode<SSetLevelLightIntensityNodeData, CSetLevelLightIntensityNode>, (LookupFn)LookupDataBinding<SSetLevelLightIntensityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLightAttenuationNode"), BindNode<SSetLightAttenuationNodeData, CSetLightAttenuationNode>, (LookupFn)LookupDataBinding<SSetLightAttenuationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLightColorNode"), BindNode<SSetLightColorNodeData, CSetLightColorNode>, (LookupFn)LookupDataBinding<SSetLightColorNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLightIntensityNode"), BindNode<SSetLightIntensityNodeData, CSetLightIntensityNode>, (LookupFn)LookupDataBinding<SSetLightIntensityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetLightOffsetNode"), BindNode<SSetLightOffsetNodeData, CSetLightOffsetNode>, (LookupFn)LookupDataBinding<SSetLightOffsetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetMaterialPropertyNode"), BindNode<SSetMaterialPropertyNodeData, CSetMaterialPropertyNode>, (LookupFn)LookupDataBinding<SSetMaterialPropertyNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetModelLightAttenuationNode"), BindNode<SSetModelLightAttenuationNodeData, CSetModelLightAttenuationNode>, (LookupFn)LookupDataBinding<SSetModelLightAttenuationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetModelLightColorNode"), BindNode<SSetModelLightColorNodeData, CSetModelLightColorNode>, (LookupFn)LookupDataBinding<SSetModelLightColorNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetModelLightIntensityNode"), BindNode<SSetModelLightIntensityNodeData, CSetModelLightIntensityNode>, (LookupFn)LookupDataBinding<SSetModelLightIntensityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetModelOffsetPositionNode"), BindNode<SSetModelOffsetPositionNodeData, CSetModelOffsetPositionNode>, (LookupFn)LookupDataBinding<SSetModelOffsetPositionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetModelOffsetRotationNode"), BindNode<SSetModelOffsetRotationNodeData, CSetModelOffsetRotationNode>, (LookupFn)LookupDataBinding<SSetModelOffsetRotationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetPhysicsBodyModeNode"), BindNode<SSetPhysicsBodyModeNodeData, CSetPhysicsBodyModeNode>, (LookupFn)LookupDataBinding<SSetPhysicsBodyModeNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetPhysicsPriorityNode"), BindNode<SSetPhysicsPriorityNodeData, CSetPhysicsPriorityNode>, (LookupFn)LookupDataBinding<SSetPhysicsPriorityNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetSoundSwitchNode"), BindNode<SSetSoundSwitchNodeData, CSetSoundSwitchNode>, (LookupFn)LookupDataBinding<SSetSoundSwitchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetSoundRtpcNode"), BindNode<SSetSoundRtpcNodeData, CSetSoundRtpcNode>, (LookupFn)LookupDataBinding<SSetSoundRtpcNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetText2Node"), BindNode<SSetText2NodeData, CSetText2Node>, (LookupFn)LookupDataBinding<SSetText2NodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetCanvasPositionNode"), BindNode<SSetCanvasPositionNodeData, CSetCanvasPositionNode>, (LookupFn)LookupDataBinding<SSetCanvasPositionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ShowLevelLightNode"), BindNode<SShowLevelLightNodeData, CShowLevelLightNode>, (LookupFn)LookupDataBinding<SShowLevelLightNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ShowLightNode"), BindNode<SShowLightNodeData, CShowLightNode>, (LookupFn)LookupDataBinding<SShowLightNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ShowModelLightNode"), BindNode<SShowModelLightNodeData, CShowModelLightNode>, (LookupFn)LookupDataBinding<SShowModelLightNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ShowModelNode"), BindNode<SShowModelNodeData, CShowModelNode>, (LookupFn)LookupDataBinding<SShowModelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SpawnParticleEffectNode"), BindNode<SSpawnParticleEffectNodeData, CSpawnParticleEffectNode>, (LookupFn)LookupDataBinding<SSpawnParticleEffectNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SyncNode"), BindNode<SSyncNodeData, CSyncNode>, (LookupFn)LookupDataBinding<SSyncNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SyncStartNode"), BindNode<SSyncStartNodeData, CSyncStartNode>, (LookupFn)LookupDataBinding<SSyncStartNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SyncEndNode"), BindNode<SSyncEndNodeData, CSyncEndNode>, (LookupFn)LookupDataBinding<SSyncEndNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TeleportNode"), BindNode<STeleportNodeData, CTeleportNode>, (LookupFn)LookupDataBinding<STeleportNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TransformSetPositionNode"), BindNode<STransformSetPositionNodeData, CTransformSetPositionNode>, (LookupFn)LookupDataBinding<STransformSetPositionNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TransformSetRotationNode"), BindNode<STransformSetRotationNodeData, CTransformSetRotationNode>, (LookupFn)LookupDataBinding<STransformSetRotationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TransformSetScaleNode"), BindNode<STransformSetScaleNodeData, CTransformSetScaleNode>, (LookupFn)LookupDataBinding<STransformSetScaleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("UnitTestCheckNode"), BindNode<SUnitTestCheckNodeData, CUnitTestCheckNode>, (LookupFn)LookupDataBinding<SUnitTestCheckNodeData>);
    CScriptResource::BindFunction(RAD_SYM("UnitTestFinishNode"), BindNode<SUnitTestFinishNodeData, CUnitTestFinishNode>, (LookupFn)LookupDataBinding<SUnitTestFinishNodeData>);
    CScriptResource::BindFunction(RAD_SYM("UnitTestStartNode"), BindNode<SUnitTestStartNodeData, CUnitTestStartNode>, (LookupFn)LookupDataBinding<SUnitTestStartNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSceneForceCompleteNode"), BindNode<SDialogueSceneForceCompleteNodeData, CDialogueSceneForceCompleteNode>, (LookupFn)LookupDataBinding<SDialogueSceneForceCompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSceneClearCompleteNode"), BindNode<SDialogueSceneClearCompleteNodeData, CDialogueSceneClearCompleteNode>, (LookupFn)LookupDataBinding<SDialogueSceneClearCompleteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ApplyLevelSettingsNode"), BindNode<SApplyLevelSettingsNodeData, CApplyLevelSettingsNode>, (LookupFn)LookupDataBinding<SApplyLevelSettingsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RunScriptNode"), BindNode<SRunScriptNodeData, CRunScriptNode>, (LookupFn)LookupDataBinding<SRunScriptNodeData>);
    CScriptResource::BindFunction(RAD_SYM("StopScriptNode"), BindNode<SStopScriptNodeData, CStopScriptNode>, (LookupFn)LookupDataBinding<SStopScriptNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableActorNode"), BindNode<SEnableActorNodeData, CEnableActorNode>, (LookupFn)LookupDataBinding<SEnableActorNodeData>);
    CScriptResource::BindFunction(RAD_SYM("EnableMultipleActorsNode"), BindNode<SEnableMultipleActorsNodeData, CEnableMultipleActorsNode>, (LookupFn)LookupDataBinding<SEnableMultipleActorsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TransformSetParentNode"), BindNode<STransformSetParentNodeData, CTransformSetParentNode>, (LookupFn)LookupDataBinding<STransformSetParentNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SubScriptNode"), BindNode<SSubScriptNodeData, CSubScriptNode>, (LookupFn)LookupDataBinding<SSubScriptNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetAnimBlenderValueNode"), BindNode<SSetAnimBlenderValueNodeData, CSetAnimBlenderValueNode>, (LookupFn)LookupDataBinding<SSetAnimBlenderValueNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DetachFromJointNode"), BindNode<SDetachFromJointNodeData, CDetachFromJointNode>, (LookupFn)LookupDataBinding<SDetachFromJointNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TranslateWorldNode"), BindNode<STranslateWorldNodeData, CTranslateWorldNode>, (LookupFn)LookupDataBinding<STranslateWorldNodeData>);
    CScriptResource::BindFunction(RAD_SYM("CenterWorldNode"), BindNode<SCenterWorldNodeData, CCenterWorldNode>, (LookupFn)LookupDataBinding<SCenterWorldNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ClearLayerNode"), BindNode<SClearLayerNodeData, CClearLayerNode>, (LookupFn)LookupDataBinding<SClearLayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ControllerShakeNode"), BindNode<SControllerShakeNodeData, CControllerShakeNode>, (LookupFn)LookupDataBinding<SControllerShakeNodeData>);
    CScriptResource::BindFunction(RAD_SYM("LockIKNode"), BindNode<SLockIKNodeData, CLockIKNode>, (LookupFn)LookupDataBinding<SLockIKNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetColorUINode"), BindNode<SSetColorUINodeData, CSetColorUINode>, (LookupFn)LookupDataBinding<SSetColorUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetSpriteUINode"), BindNode<SSetSpriteUINodeData, CSetSpriteUINode>, (LookupFn)LookupDataBinding<SSetSpriteUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("ShowUINode"), BindNode<SShowUINodeData, CShowUINode>, (LookupFn)LookupDataBinding<SShowUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("RegisterSoundRtpcQueryNode"), BindNode<SRegisterSoundRtpcQueryNodeData, CRegisterSoundRtpcQueryNode>, (LookupFn)LookupDataBinding<SRegisterSoundRtpcQueryNodeData>);
    CScriptResource::BindFunction(RAD_SYM("UnregisterSoundRtpcQueryNode"), BindNode<SUnregisterSoundRtpcQueryNodeData, CUnregisterSoundRtpcQueryNode>, (LookupFn)LookupDataBinding<SUnregisterSoundRtpcQueryNodeData>);
    CScriptResource::BindFunction(RAD_SYM("AdvancedLockIKNode"), BindBranchingNode<SAdvancedLockIKNodeData, CAdvancedLockIKNode>, (LookupFn)LookupDataBinding<SAdvancedLockIKNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetAlphaUINode"), BindBranchingNode<SSetAlphaUINodeData, CSetAlphaUINode>, (LookupFn)LookupDataBinding<SSetAlphaUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("ActorAttachNode"), BindBranchingNode<SActorAttachNodeData, CActorAttachNode>, (LookupFn)LookupDataBinding<SActorAttachNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSelectChoiceNode"), BindBranchingNode<SDialogueSelectChoiceNodeData, CDialogueSelectChoiceNode>, (LookupFn)LookupDataBinding<SDialogueSelectChoiceNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawLineNode"), BindBranchingNode<SDebugDrawLineNodeData, CDebugDrawLineNode>, (LookupFn)LookupDataBinding<SDebugDrawLineNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawBoxNode"), BindBranchingNode<SDebugDrawBoxNodeData, CDebugDrawBoxNode>, (LookupFn)LookupDataBinding<SDebugDrawBoxNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawSphereNode"), BindBranchingNode<SDebugDrawSphereNodeData, CDebugDrawSphereNode>, (LookupFn)LookupDataBinding<SDebugDrawSphereNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawArrowNode"), BindBranchingNode<SDebugDrawArrowNodeData, CDebugDrawArrowNode>, (LookupFn)LookupDataBinding<SDebugDrawArrowNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawAxesNode"), BindBranchingNode<SDebugDrawAxesNodeData, CDebugDrawAxesNode>, (LookupFn)LookupDataBinding<SDebugDrawAxesNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawCylinderNode"), BindBranchingNode<SDebugDrawCylinderNodeData, CDebugDrawCylinderNode>, (LookupFn)LookupDataBinding<SDebugDrawCylinderNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawConeNode"), BindBranchingNode<SDebugDrawConeNodeData, CDebugDrawConeNode>, (LookupFn)LookupDataBinding<SDebugDrawConeNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawTriangleNode"), BindBranchingNode<SDebugDrawTriangleNodeData, CDebugDrawTriangleNode>, (LookupFn)LookupDataBinding<SDebugDrawTriangleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawGridNode"), BindBranchingNode<SDebugDrawGridNodeData, CDebugDrawGridNode>, (LookupFn)LookupDataBinding<SDebugDrawGridNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugDrawCircleNode"), BindBranchingNode<SDebugDrawCircleNodeData, CDebugDrawCircleNode>, (LookupFn)LookupDataBinding<SDebugDrawCircleNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetCanvasElementAttributesNode"), BindBranchingNode<SSetCanvasElementAttributesNodeData, CSetCanvasElementAttributesNode>, (LookupFn)LookupDataBinding<SSetCanvasElementAttributesNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetCanvasUINode"), BindBranchingNode<SSetCanvasUINodeData, CSetCanvasUINode>, (LookupFn)LookupDataBinding<SSetCanvasUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("JointSetRotationNode"), BindBranchingNode<SJointSetRotationNodeData, CJointSetRotationNode>, (LookupFn)LookupDataBinding<SJointSetRotationNodeData>);
    CScriptResource::BindFunction(RAD_SYM("StopAllDialogueNode"), BindBranchingNode<SStopAllDialogueNodeData, CStopAllDialogueNode>, (LookupFn)LookupDataBinding<SStopAllDialogueNodeData>);
    CScriptResource::BindFunction(RAD_SYM("AppendTextNode"), BindBranchingNode<SAppendTextNodeData, CAppendTextNode>, (LookupFn)LookupDataBinding<SAppendTextNodeData>);
    CScriptResource::BindFunction(RAD_SYM("StopAllDialogueInChannelNode"), BindBranchingNode<SStopAllDialogueInChannelNodeData, CStopAllDialogueInChannelNode>, (LookupFn)LookupDataBinding<SStopAllDialogueInChannelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptInt"), BindNode<SSetExternalScriptIntData, CSetExternalScriptInt>, (LookupFn)LookupDataBinding<SSetExternalScriptIntData>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptReal"), BindNode<SSetExternalScriptRealData, CSetExternalScriptReal>, (LookupFn)LookupDataBinding<SSetExternalScriptRealData>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptReal3"), BindNode<SSetExternalScriptReal3Data, CSetExternalScriptReal3>, (LookupFn)LookupDataBinding<SSetExternalScriptReal3Data>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptSymbol"), BindNode<SSetExternalScriptSymbolData, CSetExternalScriptSymbol>, (LookupFn)LookupDataBinding<SSetExternalScriptSymbolData>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptFlag"), BindNode<SSetExternalScriptFlagData, CSetExternalScriptFlag>, (LookupFn)LookupDataBinding<SSetExternalScriptFlagData>);
    CScriptResource::BindFunction(RAD_SYM("SetExternalScriptString"), BindNode<SSetExternalScriptStringData, CSetExternalScriptString>, (LookupFn)LookupDataBinding<SSetExternalScriptStringData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueChoiceNode"), BindBranchingNode<SDialogueChoiceNodeData, CDialogueChoiceNode>, (LookupFn)LookupDataBinding<SDialogueChoiceNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSceneAbortNode"), BindBranchingNode<SDialogueSceneAbortNodeData, CDialogueSceneAbortNode>, (LookupFn)LookupDataBinding<SDialogueSceneAbortNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSceneFinishNode"), BindBranchingNode<SDialogueSceneFinishNodeData, CDialogueSceneFinishNode>, (LookupFn)LookupDataBinding<SDialogueSceneFinishNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DialogueSceneNode"), BindBranchingNode<SDialogueSceneNodeData, CDialogueSceneNode>, (LookupFn)LookupDataBinding<SDialogueSceneNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PlayDialogueNode"), BindBranchingNode<SPlayDialogueNodeData, CPlayDialogueNode>, (LookupFn)LookupDataBinding<SPlayDialogueNodeData>);
    CScriptResource::BindFunction(RAD_SYM("PhysicsSetLocalVelocityNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CPhysicsCS, C3Vector, &CPhysicsCS::DeferredSetLocalVelocity> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("PhysicsSetWorldVelocityNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CPhysicsCS, C3Vector, &CPhysicsCS::DeferredSetWorldVelocity> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ApplyRigidImpulseNode"), BindNode<SComponentMethodScriptNode2<C3Vector, C3Vector>, CComponentMethodScriptNode2<CPhysicsCS, C3Vector, C3Vector, &CPhysicsCS::DeferredApplyRigidImpulse> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode2<C3Vector, C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetColorScaleNode"), BindNode<SComponentMethodScriptNode1<C4Vector>, CComponentMethodScriptNode1<CParticleCS, C4Vector, &CParticleCS::DeferredSetColorScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C4Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetAlphaScaleNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleCS, float, &CParticleCS::DeferredSetAlphaScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetEmissionRateScaleNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleCS, float, &CParticleCS::DeferredSetEmissionRateScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetEmitterScaleNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CParticleCS, C3Vector, &CParticleCS::DeferredSetEmitterScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetParticleScaleNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CParticleCS, C3Vector, &CParticleCS::DeferredSetParticleScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetForceScaleNode"), BindNode<SComponentMethodScriptNode1<C3Vector>, CComponentMethodScriptNode1<CParticleCS, C3Vector, &CParticleCS::DeferredSetForceScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<C3Vector> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetLocalForceScaleNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleCS, float, &CParticleCS::DeferredSetLocalForceScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleSetLifeScaleNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleCS, float, &CParticleCS::DeferredSetParticleLifeScale> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleForceSetHeightNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleForceCS, float, &CParticleForceCS::DeferredSetHeight> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleForceSetRadiusNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleForceCS, float, &CParticleForceCS::DeferredSetRadius> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleForceSetKillRadiusNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleForceCS, float, &CParticleForceCS::DeferredSetKillRadius> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("ParticleForceSetMagnitudeNode"), BindNode<SComponentMethodScriptNode1<float>, CComponentMethodScriptNode1<CParticleForceCS, float, &CParticleForceCS::DeferredSetMagnitude> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<float> >);
    CScriptResource::BindFunction(RAD_SYM("TransformDetachFromParentNode"), BindNode<SComponentMethodScriptNode1<unsigned int>, CComponentMethodScriptNode1<CTransformCS, unsigned int, &CTransformCS::DeferredDetachFromParent> >, (LookupFn)LookupDataBinding<SComponentMethodScriptNode1<unsigned int> >);
    CScriptResource::BindExpression(RAD_SYM("ComponentExistsExpression"), BindExpression<CComponentExistsExpression>);
    CScriptResource::BindExpression(RAD_SYM("ComponentEnabledExpression"), BindExpression<CComponentEnabledExpression>);
    CScriptResource::BindExpression(RAD_SYM("ExternalScriptIntegerExpression"), BindExpression<CExternalScriptIntegerExpression>);
    CScriptResource::BindExpression(RAD_SYM("ExternalScriptRealExpression"), BindExpression<CExternalScriptRealExpression>);
    CScriptResource::BindExpression(RAD_SYM("ExternalScriptSymbolExpression"), BindExpression<CExternalScriptSymbolExpression>);
    CScriptResource::BindExpression(RAD_SYM("ExternalScriptFlagExpression"), BindExpression<CExternalScriptFlagExpression>);
    CScriptResource::BindExpression(RAD_SYM("ExternalScriptStringExpression"), BindExpression<CExternalScriptStringExpression>);
    CScriptResource::BindExpression(RAD_SYM("FirstEnabledComponentExpression"), BindExpression<CFirstEnabledComponentExpression>);
    CScriptResource::BindExpression(RAD_SYM("CurrentScriptNameExpression"), BindExpression<CCurrentScriptNameExpression>);
    CScriptResource::BindExpression(RAD_SYM("LevelEnabledExpression"), BindExpression<CLevelEnabledExpression>);
    CScriptResource::BindExpression(RAD_SYM("LevelLoadedExpression"), BindExpression<CLevelLoadedExpression>);
    CScriptResource::BindExpression(RAD_SYM("LevelLoadingExpression"), BindExpression<CLevelLoadingExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActorExpression"), BindExpression<CActorExpression>);
    CScriptResource::BindExpression(RAD_SYM("DialogueSceneHasFinishedExpression"), BindExpression<CDialogueSceneHasFinishedExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsActiveCheckpointExpression"), BindExpression<CIsActiveCheckpointExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActiveCheckpointExpression"), BindExpression<CActiveCheckpointExpression>);
    CScriptResource::BindExpression(RAD_SYM("ScriptRunningExpression"), BindExpression<CScriptRunningExpression>);
    CScriptResource::BindExpression(RAD_SYM("InputExpression"), BindExpression<CInputExpression>);
    CScriptResource::BindExpression(RAD_SYM("JointScaleExpression"), BindExpression<CJointScaleExpression>);
    CScriptResource::BindExpression(RAD_SYM("CurrentBlenderValueExpression"), BindExpression<CCurrentBlenderValueExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActorInEventExpression"), BindExpression<CActorInEventExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActorInVolumeExpression"), BindExpression<CActorInVolumeExpression>);
    CScriptResource::BindExpression(RAD_SYM("CanvasPositionExpression"), BindExpression<CCanvasPositionExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsLeftExpression"), BindExpression<CIsLeftExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsRightExpression"), BindExpression<CIsRightExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsAboveExpression"), BindExpression<CIsAboveExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsBelowExpression"), BindExpression<CIsBelowExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsForwardExpression"), BindExpression<CIsForwardExpression>);
    CScriptResource::BindExpression(RAD_SYM("IsBehindExpression"), BindExpression<CIsBehindExpression>);
    CScriptResource::BindExpression(RAD_SYM("DistanceExpression"), BindExpression<CDistanceExpression>);
    CScriptResource::BindExpression(RAD_SYM("DistanceFromOriginExpression"), BindExpression<CDistanceFromOriginExpression>);
    CScriptResource::BindExpression(RAD_SYM("ModelHasSceneSetExpression"), BindExpression<CModelHasSceneSetExpression>);
    CScriptResource::BindExpression(RAD_SYM("LevelHasSceneSetExpression"), BindExpression<CLevelHasSceneSetExpression>);
    CScriptResource::BindExpression(RAD_SYM("TimeSinceDialogueExpression"), BindExpression<CTimeSinceDialogueExpression>);
    CScriptResource::BindExpression(RAD_SYM("SoundRtpcExpression"), BindExpression<CSoundRtpcExpression>);
    CScriptResource::BindExpression(RAD_SYM("TransformExpression"), BindExpression<CTransformExpression>);
    CScriptResource::BindExpression(RAD_SYM("CanvasUIExpression"), BindExpression<CCanvasUIExpression>);
    CScriptResource::BindExpression(RAD_SYM("PhysicsExpression"), BindExpression<CPhysicsExpression>);
    CScriptResource::BindExpression(RAD_SYM("dialoguechoicesExpression"), BindExpression<CdialoguechoicesExpression>);
    CScriptResource::BindExpression(RAD_SYM("JointExpression"), BindExpression<CJointExpression>);
    CScriptResource::BindExpression(RAD_SYM("SymbolConcatExpression"), BindExpression<CSymbolConcatExpression>);
    CScriptResource::BindExpression(RAD_SYM("DialogueSceneIsPlayingExpression"), BindExpression<CDialogueSceneIsPlayingExpression>);
    CScriptResource::BindExpression(RAD_SYM("DialogueSceneCurrentTypeExpression"), BindExpression<CDialogueSceneCurrentTypeExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActorLookingAtShapeExpression"), BindExpression<CActorLookingAtShapeExpression>);
    CScriptResource::BindExpression(RAD_SYM("CanvasElementAttributesExpression"), BindExpression<CCanvasElementAttributesExpression>);
    CScriptResource::BindExpression(RAD_SYM("ModelLocalBoundingBoxExpression"), BindExpression<CModelLocalBoundingBoxExpression>);
    CScriptResource::BindExpression(RAD_SYM("PhysicsBoundingBoxExpression"), BindExpression<CPhysicsBoundingBoxExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotateVectorExpression"), BindExpression<CRotateVectorExpression>);
    CScriptResource::BindExpression(RAD_SYM("EulerRotationFromVectorsExpression"), BindExpression<CEulerRotationFromVectorsExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActorEnabledExpression"), BindExpression<CActorEnabledExpression>);
    CScriptResource::BindExpression(RAD_SYM("GetMostRecentlySetLevelFSFXExpression"), BindExpression<CGetMostRecentlySetLevelFSFXExpression>);
    CScriptResource::BindExpression(RAD_SYM("CurrentFSFXSettingsExpression"), BindExpression<CCurrentFSFXSettingsExpression>);
    CScriptResource::BindExpression(RAD_SYM("PrintFlagExpression"), BindExpression<CPrintFlagExpression>);
    CScriptResource::BindExpression(RAD_SYM("PointInVolumeExpression"), BindExpression<CPointInVolumeExpression>);
    CScriptResource::BindExpression(RAD_SYM("Real3ProjectOnPlaneExpression"), BindExpression<CReal3ProjectOnPlaneExpression>);
    CScriptResource::BindExpression(RAD_SYM("Real3LocalToWorldExpression"), BindExpression<CReal3LocalToWorldExpression>);
    CScriptResource::BindExpression(RAD_SYM("Real3WorldToLocalExpression"), BindExpression<CReal3WorldToLocalExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotationToEulerExpression"), BindExpression<CRotationToEulerExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotationToEulerExpression"), BindExpression<CRotationToEulerExpression>);
    CScriptResource::BindExpression(RAD_SYM("SimpleAnimationRealExpression"), BindExpression<CSimpleAnimationRealExpression>);
    CScriptResource::BindExpression(RAD_SYM("AnyDialogueSceneActiveOnChannelExpression"), BindExpression<CAnyDialogueSceneActiveOnChannelExpression>);
    CScriptResource::BindExpression(RAD_SYM("DialogueSceneCanPlayExpression"), BindExpression<CDialogueSceneCanPlayExpression>);
    CScriptResource::BindExpression(RAD_SYM("LoadingLevelsExpression"), BindExpression<CLoadingLevelsExpression>);
    CScriptResource::BindExpression(RAD_SYM("SavingGameExpression"), BindExpression<CSavingGameExpression>);
    CScriptResource::BindExpression(RAD_SYM("LoadingGameExpression"), BindExpression<CLoadingGameExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotationToAngleAxisExpression"), BindExpression<CRotationToAngleAxisExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotationFromAngleAxisExpression"), BindExpression<CRotationFromAngleAxisExpression>);
    CScriptResource::BindExpression(RAD_SYM("CDSpringRealExpression"), BindExpression<CCDSpringRealExpression>);
    CScriptResource::BindExpression(RAD_SYM("CDSpringReal2Expression"), BindExpression<CCDSpringReal2Expression>);
    CScriptResource::BindExpression(RAD_SYM("CDSpringReal3Expression"), BindExpression<CCDSpringReal3Expression>);
    CScriptResource::BindExpression(RAD_SYM("CDSpringRotationExpression"), BindExpression<CCDSpringRotationExpression>);
    CScriptResource::BindExpression(RAD_SYM("BuildRotationExpression"), BindExpression<CBuildRotationExpression>);
    CScriptResource::BindExpression(RAD_SYM("TranslateTextExpression"), BindExpression<CTranslateTextExpression>);
    CScriptResource::BindExpression(RAD_SYM("realtostring"), BindExpression<CRealToString>);
    CScriptResource::BindExpression(RAD_SYM("real2tostring"), BindExpression<CReal2ToString>);
    CScriptResource::BindExpression(RAD_SYM("real3tostring"), BindExpression<CReal3ToString>);
    CScriptResource::BindExpression(RAD_SYM("inttostring"), BindExpression<CIntToString>);
    CScriptResource::BindExpression(RAD_SYM("secondstotime"), BindExpression<CSecondsToTime>);
    CScriptResource::BindExpression(RAD_SYM("inttosymbol"), BindExpression<CIntToSymbol>);
    CScriptResource::BindExpression(RAD_SYM("stringtosymbol"), BindExpression<CStringToSymbol>);
    CScriptResource::BindExpression(RAD_SYM("CurrentLightIntensityExpression"), BindExpression<SComponentAccessorExpression<float, CLightCS, &CLightCS::Intensity> >);
    CScriptResource::BindExpression(RAD_SYM("ModelVisibleExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CModelCS, &CModelCS::Visible> >);
    CScriptResource::BindExpression(RAD_SYM("PhysicsIsDynamicExpression"), BindExpression<SComponentAccessorCastExpression<float, unsigned int, CPhysicsCS, &CPhysicsCS::Dynamic> >);
    CScriptResource::BindExpression(RAD_SYM("ParticleForceHeightExpression"), BindExpression<SComponentAccessorExpression<float, CParticleForceCS, &CParticleForceCS::Height> >);
    CScriptResource::BindExpression(RAD_SYM("ParticleForceRadiusExpression"), BindExpression<SComponentAccessorExpression<float, CParticleForceCS, &CParticleForceCS::Radius> >);
    CScriptResource::BindExpression(RAD_SYM("ParticleForceKillRadiusExpression"), BindExpression<SComponentAccessorExpression<float, CParticleForceCS, &CParticleForceCS::KillRadius> >);
    CScriptResource::BindExpression(RAD_SYM("ParticleForceMagnitudeExpression"), BindExpression<SComponentAccessorExpression<float, CParticleForceCS, &CParticleForceCS::Magnitude> >);
}
}
