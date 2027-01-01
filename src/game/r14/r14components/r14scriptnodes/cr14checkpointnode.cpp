#include "game/r14/r14components/r14scriptnodes/cr14checkpointnode.h"
#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cfixedstring.h"
#include "game/r14/r14components/cr14spawnpointcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14CheckpointNode::CR14CheckpointNode() {}
void NRadEngine::NRadGame::CR14CheckpointNode::Enter(const ::NRadEngine::NRadGame::SR14CheckpointNodeData &) {}

void NRadEngine::NRadGame::CR14CheckpointNode::Exit(const ::NRadEngine::NRadGame::SR14CheckpointNodeData &) {}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14CheckpointNode::Update(const SR14CheckpointNodeData& data) {
    CComponentHandle<CR14SpawnPointCS> hspawn;
    ComponentHandle(hspawn, data.actor, data.spawnpoint);
    if (hspawn.Valid()) {
        CR14SpawnPointCS::MT* cs = hspawn.ComponentSystem<CR14SpawnPointCS>();
        cs->SetCurrent(hspawn.Component());
    } else
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "R14CheckpointNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.spawnpoint.String());
            } while (0);
        } while (0);
    return 0;
}
}}
