#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/components/scriptnodes/scomponentaccessorexpression.h"
#include "engine/libs/script/bindings.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpeer.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14frisbeeexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcontrollerstateexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netgameexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayerexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettouchinteractexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettutorialleaderexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netteamslottouseridexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netslottouseridexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuseridexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonflagexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonrealexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netserverjsonintexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netspectatorexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserinvolumeexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserscantalkexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlobbystatusexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netequippeditemexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netisemoteplayingexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netisitemhiddenexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netisitemnewlyunlockedexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netisitemunlockedexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserinpartyexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netitemfromuiswatchexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netitemunlocklevelexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netleveliconexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netloadoutnumberexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayermatchstatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayerpingexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayerprofilestatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayerprevprofilestatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocalplayertierrewardexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayermatchstatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayerprofilestatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrewardsexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netservicestatusexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netteamcountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettopawardscountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettopawardexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuiswatchcountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipallmutedexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netxptonextexpression.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/r14net/r14netcomponents/cr14netphysicscs.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netresetgamenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsendeventnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14nettransferownershipnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrequestconnectedobjectteleportnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14setmultiplayerloadoutnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipsetchannelnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netvoipmuteusernode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netapplyitemnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netapplyloadouttoactornode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netapplyuiswatchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcancelfindmatchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netclearuiswatchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netequipitemnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netcreatematchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netchangeteamnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsortuiswatchesnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netteammatchstatexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfindmatchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netghostplayernode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netjoinfoundmatchnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netlocklobbynode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netreturntolobbynode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprocesspostmatchstatsnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayemotenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrefreshlocalplayerprofilenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netremovenewlyunlockeditemnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsaveloadoutnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetloadoutnumbernode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetservicestatustextuinode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetvoipenablednode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netstopemotenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netresetplayerdatanode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14leavempgamenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netflag.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netint.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netreal.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsymbol.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetflag.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetint.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetreal.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetsymbol.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyleavenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartypassownershipnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartykicknode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymemberexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymemberflag.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymemberint.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymemberreal.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymemberstring.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartymembersymbol.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netrefreshfriendsnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfriendcountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfriendexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrefreshinvitableusersnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyinvitableusercountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyinvitableuserexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartysendinvitenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrefreshinvitesnode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyinvitecountexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyinviteexpression.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netpartyrespondtoinvitenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netfetchprofilenode.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofileflag.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofileint.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofilereal.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofilestring.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netprofilesymbol.h"
namespace NRadEngine {
typedef void (*LookupFn)(__int64, const char *, int, int *, void (**)(void *, int, void *));
namespace NRadGame {
void R14NetInstallComponentScriptNodeBindings() {
    CScriptResource::BindExpression(RAD_SYM("R14NetPeer"), BindExpression<CR14NetPeer>);
    CScriptResource::BindExpression(RAD_SYM("R14FrisbeeExpression"), BindExpression<CR14FrisbeeExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetControllerStateExpression"), BindExpression<CR14NetControllerStateExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetGameExpression"), BindExpression<CR14NetGameExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPlayerExpression"), BindExpression<CR14NetPlayerExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTouchInteractExpression"), BindExpression<CR14NetTouchInteractExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTutorialLeaderExpression"), BindExpression<CR14NetTutorialLeaderExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUserExpression"), BindExpression<CR14NetUserExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTeamSlotToUserIdExpression"), BindExpression<CR14NetTeamSlotToUserIdExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetSlotToUserIdExpression"), BindExpression<CR14NetSlotToUserIdExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUserIdExpression"), BindExpression<CR14NetUserIdExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetServerJsonFlagExpression"), BindExpression<CR14NetServerJsonFlagExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetServerJsonRealExpression"), BindExpression<CR14NetServerJsonRealExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetServerJsonIntExpression"), BindExpression<CR14NetServerJsonIntExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetSpectatorExpression"), BindExpression<CR14NetSpectatorExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUserInVolumeExpression"), BindExpression<CR14NetUserInVolumeExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUsersCanTalkExpression"), BindExpression<CR14NetUsersCanTalkExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLobbyStatusExpression"), BindExpression<CR14NetLobbyStatusExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetEquippedItemExpression"), BindExpression<CR14NetEquippedItemExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetIsEmotePlayingExpression"), BindExpression<CR14NetIsEmotePlayingExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetIsItemHiddenExpression"), BindExpression<CR14NetIsItemHiddenExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetIsItemNewlyUnlockedExpression"), BindExpression<CR14NetIsItemNewlyUnlockedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetIsItemUnlockedExpression"), BindExpression<CR14NetIsItemUnlockedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUserInPartyExpression"), BindExpression<CR14NetUserInPartyExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetItemFromUISwatchExpression"), BindExpression<CR14NetItemFromUISwatchExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetItemUnlockLevelExpression"), BindExpression<CR14NetItemUnlockLevelExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLevelIconExpression"), BindExpression<CR14NetLevelIconExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLoadoutNumberExpression"), BindExpression<CR14NetLoadoutNumberExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLocalPlayerMatchStatExpression"), BindExpression<CR14NetLocalPlayerMatchStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLocalPlayerPingExpression"), BindExpression<CR14NetLocalPlayerPingExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLocalPlayerProfileStatExpression"), BindExpression<CR14NetLocalPlayerProfileStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLocalPlayerPrevProfileStatExpression"), BindExpression<CR14NetLocalPlayerPrevProfileStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetLocalPlayerTierRewardExpression"), BindExpression<CR14NetLocalPlayerTierRewardExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPlayerMatchStatExpression"), BindExpression<CR14NetPlayerMatchStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTeamMatchStatExpression"), BindExpression<CR14NetTeamMatchStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPlayerProfileStatExpression"), BindExpression<CR14NetPlayerProfileStatExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetRewardsExpression"), BindExpression<CR14NetRewardsExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetServiceStatusExpression"), BindExpression<CR14NetServiceStatusExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTeamCountExpression"), BindExpression<CR14NetTeamCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTopAwardsCountExpression"), BindExpression<CR14NetTopAwardsCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetTopAwardExpression"), BindExpression<CR14NetTopAwardExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetUISwatchCountExpression"), BindExpression<CR14NetUISwatchCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetVoipAllMutedExpression"), BindExpression<CR14NetVoipAllMutedExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetXPToNextExpression"), BindExpression<CR14NetXPToNextExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPhysicsExpression"), BindExpression<SComponentAccessorExpression<C3Vector, CR14NetPhysicsCS, &CR14NetPhysicsCS::SmoothedWorldPosition> >);
    CScriptResource::BindFunction(RAD_SYM("R14NetResetGameNode"), BindNode<SR14NetResetGameNodeData, CR14NetResetGameNode>, (LookupFn)LookupDataBinding<SR14NetResetGameNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSendEventNode"), BindNode<SR14NetSendEventNodeData, CR14NetSendEventNode>, (LookupFn)LookupDataBinding<SR14NetSendEventNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetTransferOwnershipNode"), BindNode<SR14NetTransferOwnershipNodeData, CR14NetTransferOwnershipNode>, (LookupFn)LookupDataBinding<SR14NetTransferOwnershipNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetRequestConnectedObjectTeleportNode"), BindNode<SR14NetRequestConnectedObjectTeleportNodeData, CR14NetRequestConnectedObjectTeleportNode>, (LookupFn)LookupDataBinding<SR14NetRequestConnectedObjectTeleportNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14SetMultiplayerLoadoutNode"), BindNode<SR14SetMultiplayerLoadoutNodeData, CR14SetMultiplayerLoadoutNode>, (LookupFn)LookupDataBinding<SR14SetMultiplayerLoadoutNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetVoipSetChannelNode"), BindNode<SR14NetVoipSetChannelNodeData, CR14NetVoipSetChannelNode>, (LookupFn)LookupDataBinding<SR14NetVoipSetChannelNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetVoipMuteUserNode"), BindNode<SR14NetVoipMuteUserNodeData, CR14NetVoipMuteUserNode>, (LookupFn)LookupDataBinding<SR14NetVoipMuteUserNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetApplyItemNode"), BindNode<SR14NetApplyItemNodeData, CR14NetApplyItemNode>, (LookupFn)LookupDataBinding<SR14NetApplyItemNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetApplyLoadoutToActorNode"), BindNode<SR14NetApplyLoadoutToActorNodeData, CR14NetApplyLoadoutToActorNode>, (LookupFn)LookupDataBinding<SR14NetApplyLoadoutToActorNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSortUISwatchesNode"), BindNode<SR14NetSortUISwatchesNodeData, CR14NetSortUISwatchesNode>, (LookupFn)LookupDataBinding<SR14NetSortUISwatchesNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetApplyUISwatchNode"), BindNode<SR14NetApplyUISwatchNodeData, CR14NetApplyUISwatchNode>, (LookupFn)LookupDataBinding<SR14NetApplyUISwatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetCancelFindMatchNode"), BindNode<SR14NetCancelFindMatchNodeData, CR14NetCancelFindMatchNode>, (LookupFn)LookupDataBinding<SR14NetCancelFindMatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetClearUISwatchNode"), BindNode<SR14NetClearUISwatchNodeData, CR14NetClearUISwatchNode>, (LookupFn)LookupDataBinding<SR14NetClearUISwatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetEquipItemNode"), BindBranchingNode<SR14NetEquipItemNodeData, CR14NetEquipItemNode>, (LookupFn)LookupDataBinding<SR14NetEquipItemNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetCreateMatchNode"), BindNode<SR14NetCreateMatchNodeData, CR14NetCreateMatchNode>, (LookupFn)LookupDataBinding<SR14NetCreateMatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetChangeTeamNode"), BindNode<SR14NetChangeTeamNodeData, CR14NetChangeTeamNode>, (LookupFn)LookupDataBinding<SR14NetChangeTeamNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetFindMatchNode"), BindNode<SR14NetFindMatchNodeData, CR14NetFindMatchNode>, (LookupFn)LookupDataBinding<SR14NetFindMatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetGhostPlayerNode"), BindNode<SR14NetGhostPlayerNodeData, CR14NetGhostPlayerNode>, (LookupFn)LookupDataBinding<SR14NetGhostPlayerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetJoinFoundMatchNode"), BindNode<SR14NetJoinFoundMatchNodeData, CR14NetJoinFoundMatchNode>, (LookupFn)LookupDataBinding<SR14NetJoinFoundMatchNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetLockLobbyNode"), BindNode<SR14NetLockLobbyNodeData, CR14NetLockLobbyNode>, (LookupFn)LookupDataBinding<SR14NetLockLobbyNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetReturnToLobbyNode"), BindNode<SR14NetReturnToLobbyNodeData, CR14NetReturnToLobbyNode>, (LookupFn)LookupDataBinding<SR14NetReturnToLobbyNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetProcessPostMatchStatsNode"), BindNode<SR14NetProcessPostMatchStatsNodeData, CR14NetProcessPostMatchStatsNode>, (LookupFn)LookupDataBinding<SR14NetProcessPostMatchStatsNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPlayEmoteNode"), BindNode<SR14NetPlayEmoteNodeData, CR14NetPlayEmoteNode>, (LookupFn)LookupDataBinding<SR14NetPlayEmoteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetRefreshLocalPlayerProfileNode"), BindNode<SR14NetRefreshLocalPlayerProfileNodeData, CR14NetRefreshLocalPlayerProfileNode>, (LookupFn)LookupDataBinding<SR14NetRefreshLocalPlayerProfileNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetRemoveNewlyUnlockedItemNode"), BindNode<SR14NetRemoveNewlyUnlockedItemNodeData, CR14NetRemoveNewlyUnlockedItemNode>, (LookupFn)LookupDataBinding<SR14NetRemoveNewlyUnlockedItemNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSaveLoadoutNode"), BindNode<SR14NetSaveLoadoutNodeData, CR14NetSaveLoadoutNode>, (LookupFn)LookupDataBinding<SR14NetSaveLoadoutNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetLoadoutNumberNode"), BindNode<SR14NetSetLoadoutNumberNodeData, CR14NetSetLoadoutNumberNode>, (LookupFn)LookupDataBinding<SR14NetSetLoadoutNumberNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetServiceStatusTextUINode"), BindNode<SR14NetSetServiceStatusTextUINodeData, CR14NetSetServiceStatusTextUINode>, (LookupFn)LookupDataBinding<SR14NetSetServiceStatusTextUINodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetVoipEnabledNode"), BindNode<SR14NetSetVoipEnabledNodeData, CR14NetSetVoipEnabledNode>, (LookupFn)LookupDataBinding<SR14NetSetVoipEnabledNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetStopEmoteNode"), BindNode<SR14NetStopEmoteNodeData, CR14NetStopEmoteNode>, (LookupFn)LookupDataBinding<SR14NetStopEmoteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetResetPlayerDataNode"), BindNode<SR14NetResetPlayerDataNodeData, CR14NetResetPlayerDataNode>, (LookupFn)LookupDataBinding<SR14NetResetPlayerDataNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14LeaveMPGameNode"), BindBranchingNode<SR14LeaveMPGameNodeData, CR14LeaveMPGameNode>, (LookupFn)LookupDataBinding<SR14LeaveMPGameNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetFlag"), BindExpression<CR14NetFlag>);
    CScriptResource::BindExpression(RAD_SYM("R14NetInt"), BindExpression<CR14NetInt>);
    CScriptResource::BindExpression(RAD_SYM("R14NetReal"), BindExpression<CR14NetReal>);
    CScriptResource::BindExpression(RAD_SYM("R14NetSymbol"), BindExpression<CR14NetSymbol>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetFlag"), BindNode<SR14NetSetFlagData, CR14NetSetFlag>, (LookupFn)LookupDataBinding<SR14NetSetFlagData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetInt"), BindNode<SR14NetSetIntData, CR14NetSetInt>, (LookupFn)LookupDataBinding<SR14NetSetIntData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetReal"), BindNode<SR14NetSetRealData, CR14NetSetReal>, (LookupFn)LookupDataBinding<SR14NetSetRealData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetSetSymbol"), BindNode<SR14NetSetSymbolData, CR14NetSetSymbol>, (LookupFn)LookupDataBinding<SR14NetSetSymbolData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyExpression"), BindExpression<CR14NetPartyExpression>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyLeaveNode"), BindNode<SR14NetPartyLeaveNodeData, CR14NetPartyLeaveNode>, (LookupFn)LookupDataBinding<SR14NetPartyLeaveNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyPassOwnershipNode"), BindNode<SR14NetPartyPassOwnershipNodeData, CR14NetPartyPassOwnershipNode>, (LookupFn)LookupDataBinding<SR14NetPartyPassOwnershipNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyKickNode"), BindNode<SR14NetPartyKickNodeData, CR14NetPartyKickNode>, (LookupFn)LookupDataBinding<SR14NetPartyKickNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberExpression"), BindExpression<CR14NetPartyMemberExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberFlag"), BindExpression<CR14NetPartyMemberFlag>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberInt"), BindExpression<CR14NetPartyMemberInt>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberReal"), BindExpression<CR14NetPartyMemberReal>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberString"), BindExpression<CR14NetPartyMemberString>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyMemberSymbol"), BindExpression<CR14NetPartyMemberSymbol>);
    CScriptResource::BindFunction(RAD_SYM("R14NetRefreshFriendsNode"), BindNode<SR14NetRefreshFriendsNodeData, CR14NetRefreshFriendsNode>, (LookupFn)LookupDataBinding<SR14NetRefreshFriendsNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetFriendCountExpression"), BindExpression<CR14NetFriendCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetFriendExpression"), BindExpression<CR14NetFriendExpression>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyRefreshInvitableUsersNode"), BindNode<SR14NetPartyRefreshInvitableUsersNodeData, CR14NetPartyRefreshInvitableUsersNode>, (LookupFn)LookupDataBinding<SR14NetPartyRefreshInvitableUsersNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyInvitableUserCountExpression"), BindExpression<CR14NetPartyInvitableUserCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyInvitableUserExpression"), BindExpression<CR14NetPartyInvitableUserExpression>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartySendInviteNode"), BindNode<SR14NetPartySendInviteNodeData, CR14NetPartySendInviteNode>, (LookupFn)LookupDataBinding<SR14NetPartySendInviteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyRefreshInvitesNode"), BindNode<SR14NetPartyRefreshInvitesNodeData, CR14NetPartyRefreshInvitesNode>, (LookupFn)LookupDataBinding<SR14NetPartyRefreshInvitesNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyInviteCountExpression"), BindExpression<CR14NetPartyInviteCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("R14NetPartyInviteExpression"), BindExpression<CR14NetPartyInviteExpression>);
    CScriptResource::BindFunction(RAD_SYM("R14NetPartyRespondToInviteNode"), BindNode<SR14NetPartyRespondToInviteNodeData, CR14NetPartyRespondToInviteNode>, (LookupFn)LookupDataBinding<SR14NetPartyRespondToInviteNodeData>);
    CScriptResource::BindFunction(RAD_SYM("R14NetFetchProfileNode"), BindNode<SR14NetFetchProfileNodeData, CR14NetFetchProfileNode>, (LookupFn)LookupDataBinding<SR14NetFetchProfileNodeData>);
    CScriptResource::BindExpression(RAD_SYM("R14NetProfileFlag"), BindExpression<CR14NetProfileFlag>);
    CScriptResource::BindExpression(RAD_SYM("R14NetProfileInt"), BindExpression<CR14NetProfileInt>);
    CScriptResource::BindExpression(RAD_SYM("R14NetProfileReal"), BindExpression<CR14NetProfileReal>);
    CScriptResource::BindExpression(RAD_SYM("R14NetProfileString"), BindExpression<CR14NetProfileString>);
    CScriptResource::BindExpression(RAD_SYM("R14NetProfileSymbol"), BindExpression<CR14NetProfileSymbol>);
}
}
}
