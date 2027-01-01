#include "engine/libs/components/scriptnodes/csetcanvaselementattributesnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "components/ccanvasuics.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetCanvasElementAttributesNode::CSetCanvasElementAttributesNode() {}

namespace NRadEngine {
void CSetCanvasElementAttributesNode::Enter(const SSetCanvasElementAttributesNodeData &data)
{
    CComponentHandle<CCanvasUICS> handle;
    ComponentHandle(handle, data.actorname, data.componentname);
    if (handle.Valid()) {
        CCanvasUICS::MT *cs = handle.ComponentSystem<CCanvasUICS>();
        if (data.useposition)
            cs->SetElementPosition(handle.Component(), data.elementname, data.newposition, EUICoordinateSpace());
        if (data.usesize)
            cs->SetElementSize(handle.Component(), data.elementname, data.newsize, EUICoordinateSpace());
        if (data.usepivot)
            cs->SetElementPivot(handle.Component(), data.elementname, data.newpivot, EUICoordinateSpace());
        if (data.useanchor)
            cs->SetElementAnchor(handle.Component(), data.elementname, data.newanchor, EUICoordinateSpace());
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CSetCanvasElementAttributesNode couldn't find canvas ui component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
}
}

void NRadEngine::CSetCanvasElementAttributesNode::Exit(const ::NRadEngine::SSetCanvasElementAttributesNodeData &) {}
__int64 NRadEngine::CSetCanvasElementAttributesNode::Update(const ::NRadEngine::SSetCanvasElementAttributesNodeData &) { return 0; }
