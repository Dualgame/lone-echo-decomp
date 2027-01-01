#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuseridexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include "engine/libs/components/sactor.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetUserIdExpression::CR14NetUserIdExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetUserIdExpression::operator()(SOutput &output, SScriptThread &context) const {
    SR14NetUserId userid = SR14NetUserId::kInvalid;
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!SComponentNodeUtils::Actor(context, this->actor, gs, actor)) {
        do {
            CFixedStringT<256> actorname_(this->actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context.script->name.String(), "R14NetUserID", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
    } else {
        const CR14NetGameMT *netgame = gs->GameMT<CR14Game>()->NetGameMT();
        userid = netgame->UserId(SActorGUID(gs->LevelName(), actor));
    }
    output.userid = userid.ToSymbol();
}
}}
