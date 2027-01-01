#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/essentials/cmemory.h"
#include "game/r14net/r14netcommon/sr14netexpressionutils.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netplayerexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14game/cr14game.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetPlayerExpression::CR14NetPlayerExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetPlayerExpression::operator()(SOutput &output, SScriptThread &context) const {
CncaGameSpace::MT *gs;
SActor sactor;
if (!SComponentNodeUtils::Actor(context, actor, gs, sactor)) {
do {
CFixedStringT<256> actorname_(actor.String());
do {
NWriteLog::WriteLog(NWriteLog::eError, 0, "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                    context.script->name.String(), "R14NetPlayerExpression", context.currentnode,
                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
} while (0);
} while (0);
return;
}
CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
if (netgame) {
const SR14NetUserId userid = netgame->UserId(SActorGUID(gs->LevelName(), sactor));
const SR14NetPlayerInfo *info = netgame->NetPlayerInfo(userid);
if (info)
    CMemory::Copy(&output.netplayerinfo, info, sizeof(output.netplayerinfo));
}
}
}}
