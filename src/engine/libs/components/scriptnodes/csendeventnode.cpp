#include "engine/libs/components/scriptnodes/csendeventnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSendEventNode::CSendEventNode() {}

namespace NRadEngine {
void CSendEventNode::Enter(const SSendEventNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
    const SComponentID scriptid = ScriptComponentID();
    SActor actor = scriptid.actor;
    SActor found;
    CncaGameSpace::MT *actorgs = 0;
    if (gs->ActorMT(data.actor, actorgs, found))
        actor = found;
    CSymbol64 component = data.component;
    if (component == kEmptySymbol)
        component = scriptid.componentname;
    gs->SendComponentEvent(data.name, actor, component);
    if (kOutputEventsToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[EVENT SENT] %s \t(Actor: %s, Component: %s, Gamespace: %s)", data.name.String(), gs->ActorName(actor).String(),
                            scriptid.componentname.String(), gs->LevelName().String()); } while (0);
}
}

void NRadEngine::CSendEventNode::Exit(const ::NRadEngine::SSendEventNodeData &) {}
unsigned int NRadEngine::CSendEventNode::Update(const ::NRadEngine::SSendEventNodeData &) { return 0; }
