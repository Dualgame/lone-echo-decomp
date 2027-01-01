#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetUserExpression::CR14NetUserExpression() : userid(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetUserExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CR14NetGameMT *game = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->NetGameMT();
    const SR14NetUserInfo *info = game ? game->NetUserInfo(SR14NetUserId(userid)) : 0;
    output.userinfo.valid = info != 0;
    if (info)
        CMemory::Copy(&output.userinfo, info, sizeof(output.userinfo));
}
}}
