#include "game/r14/r14components/r14scriptnodes/cr14ishandgestureoverridecontextsettoroshamboexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsHandGestureOverrideContextSetToRoshamboExpression::operator()(SOutput& output, SScriptThread& context) const {
    output.output = 0.0f;
    CComponentHandle<CR14HandGestureOverrideCS> hgesture;
    SComponentNodeUtils::ComponentHandle(context, hgesture, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hgesture.Valid()) {
        CR14HandGestureOverrideCS::MT* cs = hgesture.ComponentSystem<CR14HandGestureOverrideCS>();
        if (cs->HandGestureOverrideContext() == 0.0f)
            output.output = 1.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsHandGestureOverrideContextSetToNormalExpression couldn't find valid component on player actor."); } while (0);
    }
}
}}
