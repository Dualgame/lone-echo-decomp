#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netequipitemnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetEquipItemNode::Enter(const ::NRadEngine::NRadGame::SR14NetEquipItemNodeData &) {}

void NRadEngine::NRadGame::CR14NetEquipItemNode::Exit(const ::NRadEngine::NRadGame::SR14NetEquipItemNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetEquipItemNode::Update(const SR14NetEquipItemNodeData &data) {
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (equipped) {
if (netgame->EquippedItem(data.instanceid, data.itemslot) == data.itemname)
    return 0;
return 1;
}
if (data.instanceid == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetEquipItemNode has an invalid loadout ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 1;
}
if (data.itemslot == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetEquipItemNode has an invalid item slot ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 1;
}
if (data.itemname == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetEquipItemNode has an invalid item type ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 1;
}
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetEquipItemNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 1;
}
netgame->DeferredEquipItem(data.instanceid, data.itemslot, data.itemname);
equipped = 1;
return -1;
}
}}
