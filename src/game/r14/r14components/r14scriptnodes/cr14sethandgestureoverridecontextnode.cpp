#include "game/r14/r14components/r14scriptnodes/cr14sethandgestureoverridecontextnode.h"
#include "game/r14/r14components/cr14handgestureoverridecs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetHandGestureOverrideContextNode::CR14SetHandGestureOverrideContextNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14SetHandGestureOverrideContextNode::Enter(const SR14SetHandGestureOverrideContextNodeData &data) {
    CComponentHandle<CR14HandGestureOverrideCS> hgesture;
    ComponentHandle(hgesture, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hgesture.Valid()) {
        CR14HandGestureOverrideCS::MT *cs = hgesture.ComponentSystem<CR14HandGestureOverrideCS>();
        if (data.context == 0)
            cs->SetHandGestureOverrideContextToNormal();
        if (data.context == 1)
            cs->SetHandGestureOverrideContextToRoshambo();
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SetHandGestureOverrideContextNode couldn't find valid component  on actor %s", CR14Utils::kActorIDPlayer.String()); } while (0);
}
}}

void NRadEngine::NRadGame::CR14SetHandGestureOverrideContextNode::Exit(const ::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData &) {}
__int64 NRadEngine::NRadGame::CR14SetHandGestureOverrideContextNode::Update(const ::NRadEngine::NRadGame::SR14SetHandGestureOverrideContextNodeData &) { return 0; }
