#include "game/r14/r14components/r14scriptnodes/cr14isobjectiveactiveexpression.h"
#include "game/r14/r14components/cr14objectivetrackercs.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14IsObjectiveActiveExpression::CR14IsObjectiveActiveExpression() : actorname(::NRadEngine::CSymbol64((__int64)-1)), componentname(::NRadEngine::CSymbol64((__int64)-1)), objectiveid(1) {}

namespace NRadEngine { namespace NRadGame {
void CR14IsObjectiveActiveExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ObjectiveTrackerCS> htracker;
    htracker.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol)->GameMT<CR14Game>()->GlobalGameSpaceMT(), actorname, componentname);
    if (!htracker.Valid())
        do {
            CFixedStringT<256> actorname_(actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context.script->name.String(), "R14IsObjectiveActiveExpression", context.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), componentname.String());
            } while (0);
        } while (0);
    else {
        CR14ObjectiveTrackerCS::MT *cs = htracker.ComponentSystem<CR14ObjectiveTrackerCS>();
        if (cs->ObjectiveActive(kEmptySymbol, objectiveid))
            output.output = 1.0f;
        else
            output.output = 0.0f;
    }
}
}}
