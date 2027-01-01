#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserscantalkexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetUsersCanTalkExpression::CR14NetUsersCanTalkExpression() : sender(::NRadEngine::CSymbol64((__int64)-1)), receiver(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetUsersCanTalkExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *game = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    SR14NetUserId sender(this->sender);
    SR14NetUserId receiver(this->receiver);
    output.output = game->VoipCanTalk(sender, receiver) != 0;
}
}}
