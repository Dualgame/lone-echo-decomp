#include "engine/libs/components/scriptnodes/cshowuinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CShowUINode::CShowUINode() {}
void NRadEngine::CShowUINode::Enter(const ::NRadEngine::SShowUINodeData &) {}

void NRadEngine::CShowUINode::Exit(const ::NRadEngine::SShowUINodeData &) {}

namespace NRadEngine {
__int64 CShowUINode::Update(const SShowUINodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (ShowUINode) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return 0;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->ShowUIElement(handle.Component(), data.itemname, data.show);
    return 0;
}
}
