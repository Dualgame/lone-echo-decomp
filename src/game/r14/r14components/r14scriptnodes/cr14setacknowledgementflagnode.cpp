#include "game/r14/r14components/r14scriptnodes/cr14setacknowledgementflagnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "game/r14/r14components/cr14acknowledgementcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14SetAcknowledgementFlagNode::CR14SetAcknowledgementFlagNode() {}

namespace NRadEngine {
void NRadGame::CR14SetAcknowledgementFlagNode::Enter(const SR14SetAcknowledgementFlagNodeData &data) {
    CComponentHandle<CR14AcknowledgementCS> hcomp;
    ComponentHandle(hcomp, data.actorname, data.componentname);
    if (hcomp.Valid()) {
        CR14AcknowledgementCS::MT *acs = hcomp.ComponentSystem<CR14AcknowledgementCS>();
        acs->DeferredSetAcknowledgementFlag(hcomp.Component(), data.flagname, data.flagvalue);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14SetAcknowledgementFlagNode acknowledgement component on actor %s", data.actorname.String());
        } while (0);
}
}

void NRadEngine::NRadGame::CR14SetAcknowledgementFlagNode::Exit(const ::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14SetAcknowledgementFlagNode::Update(const ::NRadEngine::NRadGame::SR14SetAcknowledgementFlagNodeData &) { return 0; }
