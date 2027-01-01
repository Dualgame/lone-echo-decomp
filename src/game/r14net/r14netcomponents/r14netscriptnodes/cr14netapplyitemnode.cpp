#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netapplyitemnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetApplyItemNode::Enter(const ::NRadEngine::NRadGame::SR14NetApplyItemNodeData &) {}

void NRadEngine::NRadGame::CR14NetApplyItemNode::Exit(const ::NRadEngine::NRadGame::SR14NetApplyItemNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetApplyItemNode::Update(const SR14NetApplyItemNodeData &data) {
if (data.item == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetApplyItemNode has an invalid item ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
if (data.itemslot == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetApplyItemNode has an invalid item slot ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
if (data.actor == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetApplyItemNode has an invalid item type ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
CncaGameSpace::MT *actorgs = 0;
SActor actor;
if (!gs->ActorMT(data.actor, actorgs, actor)) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetApplyItemNode could not find actor %s ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                    data.actor.String(), context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetApplyItemNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
netgame->DeferredApplyItem(data.item, data.itemslot, actor, 0);
return 0;
}
}}
