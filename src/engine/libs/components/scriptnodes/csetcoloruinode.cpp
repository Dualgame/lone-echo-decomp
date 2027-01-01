#include "engine/libs/components/scriptnodes/csetcoloruinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetColorUINode::CSetColorUINode() {}
void NRadEngine::CSetColorUINode::Enter(const ::NRadEngine::SSetColorUINodeData &) {}

void NRadEngine::CSetColorUINode::Exit(const ::NRadEngine::SSetColorUINodeData &) {}

namespace NRadEngine {
__int64 CSetColorUINode::Update(const SSetColorUINodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (SetColorUINode) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return 0;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->SetColor(handle.Component(), data.itemname, data.color);
    return 0;
}
}
