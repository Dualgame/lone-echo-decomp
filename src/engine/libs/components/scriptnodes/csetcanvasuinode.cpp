#include "engine/libs/components/scriptnodes/csetcanvasuinode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetCanvasUINode::CSetCanvasUINode() {}

namespace NRadEngine {
void CSetCanvasUINode::Enter(const SSetCanvasUINodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    SComponentNodeUtils::ComponentHandle<CCanvasUICS>(*context, handle, data.actorname, data.componentname);
    if (!handle.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ Scriptnode 'SetCanvasUINode' can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                            context->script->name.String(), data.actorname.String(), data.componentname.String(), context->currentnode); } while (0);
        return;
    }
    CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
    if (data.setscale)
        cs->SetCanvasScale(handle.Component(), data.scalemin, data.scalemax);
    if (data.setpixels)
        cs->SetCanvasPixelSize(handle.Component(), data.pixels);
}
}

void NRadEngine::CSetCanvasUINode::Exit(const ::NRadEngine::SSetCanvasUINodeData &) {}
__int64 NRadEngine::CSetCanvasUINode::Update(const ::NRadEngine::SSetCanvasUINodeData &) { return 0; }
