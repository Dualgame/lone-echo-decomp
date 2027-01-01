#include "game/r14/r14components/r14scriptnodes/cr14removetagnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14tagcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14RemoveTagNode::CR14RemoveTagNode() {}

namespace NRadEngine {
void NRadGame::CR14RemoveTagNode::Enter(const SR14RemoveTagNodeData &data) {
    CComponentHandle<CR14TagCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        CR14TagCS::MT *tagcs = hcomp.ComponentSystem<CR14TagCS>();
        tagcs->DeferredRemoveTag(hcomp.Component(), data.tag);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14RemoveTagNode couldn't find valid tag component %s on actor %s", data.componentname.String(), data.actorname.String());
        } while (0);
}
}

void NRadEngine::NRadGame::CR14RemoveTagNode::Exit(const ::NRadEngine::NRadGame::SR14RemoveTagNodeData &) {}
__int64 NRadEngine::NRadGame::CR14RemoveTagNode::Update(const ::NRadEngine::NRadGame::SR14RemoveTagNodeData &) { return 0; }
