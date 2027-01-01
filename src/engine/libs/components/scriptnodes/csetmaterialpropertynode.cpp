#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"
#include "engine/libs/components/scriptnodes/csetmaterialpropertynode.h"
void NRadEngine::CSetMaterialPropertyNode::Enter(const ::NRadEngine::SSetMaterialPropertyNodeData &) {}

void NRadEngine::CSetMaterialPropertyNode::Exit(const ::NRadEngine::SSetMaterialPropertyNodeData &) {}
namespace NRadEngine {
unsigned int CSetMaterialPropertyNode::Update(const SSetMaterialPropertyNodeData &data) {
    CComponentHandle<CModelCS> hmodel;
    ComponentHandle(hmodel, data.actor, data.model);
    if (hmodel.Valid()) {
        CModelCS::MT *models = hmodel.ComponentSystem<CModelCS>();
        if (data.type == 0) {
            models->DeferredSetMaterialProperty(hmodel.Component(), data.materialname, data.propertyname, data.val.x);
        } else if (data.type == 1) {
            C4Vector value = data.val;
            models->DeferredSetMaterialProperty(hmodel.Component(), data.materialname, data.propertyname, value);
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "SetMaterialPropertyNode unknown property type %d\tScript:           %s\n\tNode UUID:        %08llx\n", data.type, context->script->name.String(), context->currentnode);
            } while (0);
        }
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "SetMaterialPropertyNode couldn't find actor %s, model %s\tScript:           %s\n\tNode UUID:        %08llx\n", data.actor.String(), data.model.String(), context->script->name.String(), context->currentnode);
        } while (0);
    }
    return 0;
}
}
