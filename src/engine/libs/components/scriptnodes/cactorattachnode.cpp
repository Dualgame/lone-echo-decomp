#include "engine/libs/components/scriptnodes/cactorattachnode.h"

#include "engine/libs/components/ccomponenthandle.h"
#include "components/ctransformcs.h"
#include "components/cmodelcs.h"
namespace NRadEngine {
CActorAttachNode::CActorAttachNode() {}
}

#include "engine/libs/components/scriptnodes/cactorattachnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CActorAttachNode::Enter(const SActorAttachNodeData &data) {
    ComponentHandle(targetxformhandle, data.targetactorname, data.targetcomponentname);
    if (!targetxformhandle.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.targetactorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CActorAttachNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.targetcomponentname.String());
            } while (0);
        } while (0);
        return;
    }
    if (data.attachtype == 0) {
        ComponentHandle(xformhandle, data.actorname, data.componentname);
        if (!xformhandle.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.actorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CActorAttachNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
                } while (0);
            } while (0);
            return;
        }
    } else {
        ComponentHandle(modelhandle, data.actorname, data.componentname);
        if (data.attachtype != 0 && !modelhandle.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.actorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CActorAttachNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
                } while (0);
            } while (0);
            return;
        }
    }
    CTransformCS::MT *xfcs = targetxformhandle.ComponentSystem<CTransformCS>();
    const CSymbol64 attachname = RAD_SYM("EXP_L1_HandBFG1");
    if (data.enable) {
        switch (data.attachtype) {
        case 0:
            xfcs->DeferredAttachToTransform(targetxformhandle.Component(), xformhandle, eAttachOffsetSnap, CTransfQ(data.offset), 1);
            break;
        case 1:
            xfcs->DeferredAttachToJoint(targetxformhandle.Component(), modelhandle, attachname, eAttachOffsetSnap, CTransfQ(data.offset), 1);
            break;
        case 2:
            xfcs->DeferredAttachToRefPoint(targetxformhandle.Component(), modelhandle, attachname, eAttachOffsetSnap, CTransfQ(data.offset), 1);
            break;
        default:
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "ActorAttachNode has a bad value for EAttachType.");
            } while (0);
            return;
        }
    } else {
        xfcs->DeferredDetachFromParent(targetxformhandle.Component(), 0);
    }
}
}

void NRadEngine::CActorAttachNode::Exit(const ::NRadEngine::SActorAttachNodeData &) {}
__int64 NRadEngine::CActorAttachNode::Update(const ::NRadEngine::SActorAttachNodeData &) { return 0; }
