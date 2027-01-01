#include "engine/libs/components/scriptnodes/ccanvasuiexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ccanvasuics.h"
namespace NRadEngine {
void CCanvasUIExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CCanvasUICS> comphandle;
    SComponentNodeUtils::ComponentHandle(context, comphandle, actor, component);
    if (comphandle.Valid()) {
        CCanvasUICS::MT *cs = comphandle.ComponentSystem<CCanvasUICS>();
        const SCompactPoolHandle comp = comphandle.Component();
        output.scale = cs->Scale(comp);
        output.resolutionwidth = cs->ResolutionWidth(comp);
        output.resolutionheight = cs->ResolutionHeight(comp);
        output.canvasname = cs->CanvasName(comp);
        output.position = cs->Position(comp);
        output.pointerinrangeofcanvas = cs->PointerInRangeOfCanvas(comp) != 0;
        output.pointerinrangeofelement = cs->PointerInRangeOfElement(comp) != 0;
        output.onpressed = cs->OnPressed(comp) != 0;
        output.onreleased = cs->OnReleased(comp) != 0;
        output.onstarthovering = cs->OnStartHovering(comp) != 0;
        output.hovering = cs->Hovering(comp) != 0;
        output.onexithover = cs->OnExitHover(comp) != 0;
        output.pointerdistance = cs->PointerDistance(comp);
        output.pointerdelta = cs->PointerDelta(comp);
        output.pointerspeed = cs->PointerSpeed(comp);
        output.pointerposition = cs->PointerPosition(comp);
        output.pointerprojectedpositioncanvas = cs->PointerProjectedPositionCanvas(comp);
        output.pointerprojectedpositionworld = cs->PointerProjectedPositionWorld(comp);
        output.closestelementnamesymbol = cs->ClosestElementNameSymbol(comp);
        output.closestelementnamestring = cs->ClosestElementNameString(comp);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CCanvasUIExpression couldn't find valid component on actor %s",
                                actor.String());
        } while (0);
    }
}
}
