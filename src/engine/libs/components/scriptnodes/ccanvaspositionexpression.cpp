#include "engine/libs/components/scriptnodes/ccanvaspositionexpression.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
void CCanvasPositionExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CCanvasUICS> hcanvas;
    SComponentNodeUtils::ComponentHandle(context, hcanvas, actor, component);
    if (!hcanvas.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ Scriptnode 'CanvasPositionExpression' can't find canvas ui component ~\n\tScript:           %s\n\tActor:            %s\n\tComponent Name:   %s\n\tNode Type:        CCanvasUICS\n\tNode UUID:        %08llx\n",
                                context.script->name.String(), actor.String(), component.String(), context.currentnode);
        } while (0);
    } else {
        CCanvasUICS::MT *canvascs = hcanvas.ComponentSystem<CCanvasUICS>();
        output.output = canvascs->Position(hcanvas.Component());
    }
}
}
