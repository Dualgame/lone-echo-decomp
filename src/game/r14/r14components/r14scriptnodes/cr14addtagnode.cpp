#include "game/r14/r14components/r14scriptnodes/cr14addtagnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/logging/writelog.h"
#include "game/r14/r14components/cr14tagcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14AddTagNode::CR14AddTagNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14AddTagNode::Enter(const SR14AddTagNodeData &data) {
    CComponentHandle<CR14TagCS> htag;
    ComponentHandle(htag, data.actorname, data.componentname);
    if (htag.Valid()) {
        CR14TagCS::MT *tagcs = htag.ComponentSystem<CR14TagCS>();
        tagcs->DeferredAddTag(htag.Component(), data.tag);
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14AddTagNode couldn't find valid tag component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
    }
}
}}

void NRadEngine::NRadGame::CR14AddTagNode::Exit(const ::NRadEngine::NRadGame::SR14AddTagNodeData &) {}
__int64 NRadEngine::NRadGame::CR14AddTagNode::Update(const ::NRadEngine::NRadGame::SR14AddTagNodeData &) { return 0; }
