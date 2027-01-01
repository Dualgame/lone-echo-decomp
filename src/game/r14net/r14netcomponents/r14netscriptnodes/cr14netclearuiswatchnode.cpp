#include "engine/libs/components/ccanvasuics.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netclearuiswatchnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
void NRadEngine::NRadGame::CR14NetClearUISwatchNode::Enter(const ::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData &) {}

void NRadEngine::NRadGame::CR14NetClearUISwatchNode::Exit(const ::NRadEngine::NRadGame::SR14NetClearUISwatchNodeData &) {}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetClearUISwatchNode::Update(const SR14NetClearUISwatchNodeData &data) {
if (data.element == kEmptySymbol) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetClearUISwatchNode has an invalid item type ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CComponentHandle<CCanvasUICS> hui;
ComponentHandle<CCanvasUICS>(hui, data.actor, data.compname);
if (!hui.Valid()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetClearUISwatchNode can't find actor or UI component ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tComponent:        %s\n",
                    context->script->name.String(), context->currentnode, data.actor.String(), data.compname.String()); } while (0);
}
CR14NetGameMT *netgame = GameSpaceMT(kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetClearUISwatchNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                        context->script->name.String(), context->currentnode); } while (0);
return 0;
}
netgame->DeferredClearUISwatch(hui, data.element);
return 0;
}
}}
