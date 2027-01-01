#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/components/scriptnodes/ctransformsetparentnode.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CTransformSetParentNode::CTransformSetParentNode() {}
namespace NRadEngine {
void CTransformSetParentNode::Enter(const STransformSetParentNodeData &data) {
    CComponentHandle<CTransformCS> hstcs;
    ComponentHandle(hstcs, data.actorname, data.componentname);
    if (!hstcs.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actorname.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CTransformSetParentNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.componentname.String());
            } while (0);
        } while (0);
        return;
    }
    CTransformCS::MT *tcs = hstcs.ComponentSystem<CTransformCS>();
    const SCompactPoolHandle trscomp = hstcs.Component();
    tcs->DeferredDetachFromParent(trscomp, data.ignorephysics == 0);
    if (data.parenttype == 0) {
        CComponentHandle<CTransformCS> httcs;
        ComponentHandle(httcs, data.targetactorname, data.transformcomponentname);
        if (!httcs.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.targetactorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CTransformSetParentNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.transformcomponentname.String());
                } while (0);
            } while (0);
            return;
        }
        EAttachOffsetType attach = eAttachOffsetSnap;
        if (data.transformoffsettype == 0)
            attach = eAttachOffsetSnap;
        else if (data.transformoffsettype == 1)
            attach = eAttachOffsetAuto;
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unrecognized transform offset type %d", data.transformoffsettype);
            } while (0);
        tcs->DeferredAttachToTransform(trscomp, httcs, attach, C3Vector::zero, data.ignorephysics);
    } else if (data.parenttype == 1) {
        CComponentHandle<CModelCS> htmcs;
        ComponentHandle(htmcs, data.targetactorname, data.jointcomponentname);
        if (!htmcs.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.targetactorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CTransformSetParentNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.jointcomponentname.String());
                } while (0);
            } while (0);
            return;
        }
        EAttachOffsetType attach = eAttachOffsetSnap;
        if (data.jointoffsettype == 0)
            attach = eAttachOffsetSnap;
        else if (data.jointoffsettype == 1)
            attach = eAttachOffsetAuto;
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unrecognized joint offset type %d", data.jointoffsettype);
            } while (0);
        tcs->DeferredAttachToJoint(trscomp, htmcs, data.jointname, attach, C3Vector::zero, data.ignorephysics);
    } else if (data.parenttype == 2) {
        CComponentHandle<CModelCS> htmcs;
        ComponentHandle(htmcs, data.targetactorname, data.refpointcomponentname);
        if (!htmcs.Valid()) {
            do {
                CFixedStringT<256> actorname_(data.targetactorname.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context->script->name.String(), "CTransformSetParentNode", context->currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.refpointcomponentname.String());
                } while (0);
            } while (0);
            return;
        }
        EAttachOffsetType attach = eAttachOffsetSnap;
        if (data.refpointoffsettype == 0)
            attach = eAttachOffsetSnap;
        else if (data.refpointoffsettype == 1)
            attach = eAttachOffsetAuto;
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unrecognized ref point offset type %d", data.refpointoffsettype);
            } while (0);
        tcs->DeferredAttachToRefPoint(trscomp, htmcs, data.refpointname, attach, C3Vector::zero, data.ignorephysics);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unrecognized parenttype in CTransformSetParentNode %d", data.parenttype);
        } while (0);
    }
}
}

void NRadEngine::CTransformSetParentNode::Exit(const ::NRadEngine::STransformSetParentNodeData &) {}
unsigned int NRadEngine::CTransformSetParentNode::Update(const ::NRadEngine::STransformSetParentNodeData &) { return 0; }
