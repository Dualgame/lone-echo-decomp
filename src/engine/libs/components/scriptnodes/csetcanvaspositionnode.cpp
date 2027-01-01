#include "engine/libs/components/scriptnodes/csetcanvaspositionnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetCanvasPositionNode::CSetCanvasPositionNode() {}

namespace NRadEngine {
void CSetCanvasPositionNode::Enter(const SSetCanvasPositionNodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode 'SetCanvasPositionNode' can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->SetPosition(handle.Component(), data.position);
}
}

void NRadEngine::CSetCanvasPositionNode::Exit(const ::NRadEngine::SSetCanvasPositionNodeData &) {}
unsigned int NRadEngine::CSetCanvasPositionNode::Update(const ::NRadEngine::SSetCanvasPositionNodeData &) { return 0; }
