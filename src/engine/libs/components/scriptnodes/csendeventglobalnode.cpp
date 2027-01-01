#include "engine/libs/components/scriptnodes/csendeventglobalnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSendEventGlobalNode::CSendEventGlobalNode() {}

namespace NRadEngine {
void CSendEventGlobalNode::Enter(const SSendEventGlobalNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(kEmptySymbol);
    const SComponentID scriptid = ScriptComponentID();
    SActor actor = scriptid.actor;
    SActor found;
    CncaGameSpace::MT *actorgs = 0;
    if (gs->ActorMT(data.actor, actorgs, found))
        actor = found;
    if (!actorgs)
        actorgs = gs;
    CSymbol64 component = data.component;
    if (component == kEmptySymbol)
        component = scriptid.componentname;
    actorgs->SendComponentEventGlobal(data.name, actor, component);
    if (kOutputEventsToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[EVENT SENT (Global)] %s \t(Actor: %s, Component: %s, Gamespace: %s)", data.name.String(), actorgs->ActorName(actor).String(),
                            scriptid.componentname.String(), gs->LevelName().String()); } while (0);
}
}

void NRadEngine::CSendEventGlobalNode::Exit(const ::NRadEngine::SSendEventGlobalNodeData &) {}
unsigned int NRadEngine::CSendEventGlobalNode::Update(const ::NRadEngine::SSendEventGlobalNodeData &) { return 0; }
