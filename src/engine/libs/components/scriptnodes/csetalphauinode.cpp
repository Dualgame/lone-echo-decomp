#include "engine/libs/components/scriptnodes/csetalphauinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetAlphaUINode::CSetAlphaUINode() {}
void NRadEngine::CSetAlphaUINode::Enter(const ::NRadEngine::SSetAlphaUINodeData &) {}

void NRadEngine::CSetAlphaUINode::Exit(const ::NRadEngine::SSetAlphaUINodeData &) {}

namespace NRadEngine {
__int64 CSetAlphaUINode::Update(const SSetAlphaUINodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (SetAlphaUINode) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return 0;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->SetAlpha(handle.Component(), data.itemname, data.alpha);
    return 0;
}
}
