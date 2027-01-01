#include "engine/libs/components/scriptnodes/cmodellocalboundingboxexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/numerics/cbox.h"
namespace NRadEngine {
void CModelLocalBoundingBoxExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CModelCS> model;
    SComponentNodeUtils::ComponentHandle(context, model, actor, component);
    if (model.Valid()) {
        const CModelCS::MT *modelcs = model.ComponentSystem<CModelCS>();
        const CBox boundingbox = modelcs->LocalAABB(model.Component());
        if (boundingbox.NotInvalid()) {
            output.width = boundingbox.Width();
            output.height = boundingbox.Height();
            output.depth = boundingbox.Depth();
        }
    } else {
        CComponentHandle<CInstanceModelCS> instmodel;
        SComponentNodeUtils::ComponentHandle(context, instmodel, actor, component);
        if (instmodel.Valid()) {
            const CInstanceModelCS::MT *instmodelcs = instmodel.ComponentSystem<CInstanceModelCS>();
            const CBox boundingbox = instmodelcs->LocalAABB(instmodel.Component());
            if (boundingbox.NotInvalid()) {
                output.width = boundingbox.Width();
                output.height = boundingbox.Height();
                output.depth = boundingbox.Depth();
            }
        } else {
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "Model", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
                } while (0);
            } while (0);
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "InstanceModel", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
                } while (0);
            } while (0);
        }
    }
}
}
