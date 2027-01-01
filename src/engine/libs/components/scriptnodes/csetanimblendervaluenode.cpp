#include "engine/libs/components/scriptnodes/csetanimblendervaluenode.h"
#include "engine/libs/components/canimationcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSetAnimBlenderValueNode::CSetAnimBlenderValueNode() {}
void NRadEngine::CSetAnimBlenderValueNode::Enter(const ::NRadEngine::SSetAnimBlenderValueNodeData &) {}

void NRadEngine::CSetAnimBlenderValueNode::Exit(const ::NRadEngine::SSetAnimBlenderValueNodeData &) {}
namespace NRadEngine {
unsigned int CSetAnimBlenderValueNode::Update(const SSetAnimBlenderValueNodeData &data) {
    CComponentHandle<CAnimationCS> animcs;
    ComponentHandle(animcs, data.actorname, data.componentname);
    if (animcs.Valid()) {
        CAnimationCS::MT *acs = animcs.ComponentSystem<CAnimationCS>();
        SCompactPoolHandle hanimpool = animcs.Component();
        if (acs->BlenderExists(hanimpool, data.blendername)) {
            acs->DeferredSetBlenderValue(animcs.Component(), data.blendername, data.blendervalue);
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSetAnimBlenderValueNode can't find specified blender ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tBlender:          %s\n",
                                    context->script->name.String(), context->currentnode, data.blendername.String());
            } while (0);
        }
    } else {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "SetAnimBlenderValueNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
    }
    return 0;
}
}
