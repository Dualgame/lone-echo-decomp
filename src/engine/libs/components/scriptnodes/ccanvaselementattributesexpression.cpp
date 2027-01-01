#include "engine/libs/components/scriptnodes/ccanvaselementattributesexpression.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
void CCanvasElementAttributesExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CCanvasUICS> hcanvas;
    SComponentNodeUtils::ComponentHandle(context, hcanvas, actor, component);
    if (hcanvas.Valid()) {
        CCanvasUICS::MT *canvascs = hcanvas.ComponentSystem<CCanvasUICS>();
        output.position = canvascs->ElementPosition(hcanvas.Component(), element, static_cast<EUICoordinateSpace>(0));
        output.size = canvascs->ElementSize(hcanvas.Component(), element, static_cast<EUICoordinateSpace>(0));
        output.prefsize = canvascs->ElementPreferredSize(hcanvas.Component(), element, static_cast<EUICoordinateSpace>(0));
        output.pivot = canvascs->ElementPivot(hcanvas.Component(), element, static_cast<EUICoordinateSpace>(0));
        output.anchor = canvascs->ElementAnchor(hcanvas.Component(), element, static_cast<EUICoordinateSpace>(0));
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CCanvasElementAttributesExpression couldn't find valid component on actor %s", actor.String());
        } while (0);
}
}
