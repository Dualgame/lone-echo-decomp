#include "engine/libs/components/scriptnodes/csyncendnode.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/game/cncagame.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSyncEndNode::CSyncEndNode() {}

namespace NRadEngine {
void CSyncEndNode::Enter(const SSyncEndNodeData &data) {
    ComponentHandle(sync, data.self, kEmptySymbol);
    if (!sync.Valid())
        ComponentHandle(sync, data.target, kEmptySymbol);
    if (sync.Valid()) {
        CSyncCS *synccs = sync.ComponentSystem<CSyncCS>();
        synccs->DeferredExitSync(sync.Component());
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ CSyncStartNode can't find ncaSync on self or target actors ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSelf:             %s\n\tTarget:           %s\n",
                            context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.self.String(), data.target.String()); } while (0);
    }
}
}

void NRadEngine::CSyncEndNode::Exit(const ::NRadEngine::SSyncEndNodeData &) {}
unsigned int NRadEngine::CSyncEndNode::Update(const ::NRadEngine::SSyncEndNodeData &) { return 0; }
