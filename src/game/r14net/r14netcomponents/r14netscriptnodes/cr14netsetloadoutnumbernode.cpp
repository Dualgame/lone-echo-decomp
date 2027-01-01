#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netsetloadoutnumbernode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/os/csysstring.h"
void NRadEngine::NRadGame::CR14NetSetLoadoutNumberNode::Enter(const ::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData &) {}

void NRadEngine::NRadGame::CR14NetSetLoadoutNumberNode::Exit(const ::NRadEngine::NRadGame::SR14NetSetLoadoutNumberNodeData &) {}
namespace NRadEngine { namespace NRadGame {
inline void CR14NetGame::DeferredSetLoadoutNumber(unsigned short useridx, unsigned short number, SActor otheractor) { CDeferredMethodQueue::SFunctor3<void, CR14NetGame, unsigned short, unsigned short, SActor>::QueueMethod(__MethodQueue(), this, &CR14NetGame::SetLoadoutNumber, useridx, number, otheractor); }
__int64 CR14NetSetLoadoutNumberNode::Update(const SR14NetSetLoadoutNumberNodeData &data) {
CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
if (netgame->IsDedicated()) {
do { NWriteLog::WriteLog(NWriteLog::eError, 0, "~ R14NetSetLoadoutNumberNode attempted to execute on a server ~\n\tScript:           %s\n\tNode UUID:        %08llx\n",
                    context->script->name.String(), context->currentnode); } while (0);
return 0;
}
CncaGameSpace::MT *actorgs = 0;
SActor actor;
gs->ActorMT(data.actorname, actorgs, actor);
netgame->DeferredSetLoadoutNumber(0, uint16_(data.number.ToUInt64(10)), actor);
return 0;
}
}}
