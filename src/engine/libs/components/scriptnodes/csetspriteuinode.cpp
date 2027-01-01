#include "engine/libs/components/scriptnodes/csetspriteuinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"
void NRadEngine::CSetSpriteUINode::Enter(const ::NRadEngine::SSetSpriteUINodeData &) {}

void NRadEngine::CSetSpriteUINode::Exit(const ::NRadEngine::SSetSpriteUINodeData &) {}

namespace NRadEngine {
__int64 CSetSpriteUINode::Update(const SSetSpriteUINodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode (SetSpriteUINode) can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return 0;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    cs->SetSpriteUV(handle.Component(), data.itemname, data.spritename);
    return 0;
}
}
