#include "engine/libs/components/scriptnodes/cdistanceexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
void CDistanceExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    C3Vector sourcepos(0.0f);
    C3Vector targetpos(0.0f);
    switch (sourcetype) {
    case 0: {
        CComponentHandle<CTransformCS> htf;
        SComponentNodeUtils::ComponentHandle(context, htf, actor, component);
        if (!htf.Valid()) {
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "CDistanceExpression", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
                } while (0);
            } while (0);
            return;
        }
        CTransformCS::MT *tcs = htf.ComponentSystem<CTransformCS>();
        sourcepos = tcs->ComputeLocalToWorldTransfQ(htf.Component()).T();
        break;
    }
    case 1:
    case 2: {
        CComponentHandle<CModelCS> hmodel;
        SComponentNodeUtils::ComponentHandle(context, hmodel, actor, sourcemodel);
        if (!hmodel.Valid()) {
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "CDistanceExpression", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), sourcemodel.String());
                } while (0);
            } while (0);
            return;
        }
        CModelCS::MT *modelcs = hmodel.ComponentSystem<CModelCS>();
        const SCompactPoolHandle hmodelpool = hmodel.Component();
        if (sourcetype == 1) {
            const unsigned int jointidx = modelcs->JointIndex(hmodelpool, sourcejointorrefpoint);
            if (jointidx == -1)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid source joint ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tSource Joint:     %s\n",
                                        context.script->name.String(), context.currentnode, sourcejointorrefpoint.String());
                } while (0);
            sourcepos = modelcs->ComputeJointToWorldTransfQ(hmodelpool, jointidx).T();
        } else {
            const unsigned __int64 refpointidx = modelcs->RefPointIndex(hmodelpool, sourcejointorrefpoint);
            if (refpointidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid source refpoint ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tSource Refpoint:  %s\n",
                                        context.script->name.String(), context.currentnode, sourcejointorrefpoint.String());
                } while (0);
            sourcepos = modelcs->ComputeRefPointToWorldTransfQ(hmodelpool, refpointidx).T();
        }
        break;
    }
    default:
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid source type ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tSource Type:      %d\n",
                                context.script->name.String(), context.currentnode, sourcetype);
        } while (0);
        return;
    }
    switch (targettype) {
    case 0: {
        CComponentHandle<CTransformCS> htf;
        SComponentNodeUtils::ComponentHandle(context, htf, targetactor, targetcomponent);
        if (!htf.Valid()) {
            do {
                CFixedStringT<256> actorname_(targetactor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "CDistanceExpression", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), targetcomponent.String());
                } while (0);
            } while (0);
            return;
        }
        CTransformCS::MT *targettcs = htf.ComponentSystem<CTransformCS>();
        targetpos = targettcs->ComputeLocalToWorldTransfQ(htf.Component()).T();
        break;
    }
    case 1:
    case 2: {
        CComponentHandle<CModelCS> hmodel;
        SComponentNodeUtils::ComponentHandle(context, hmodel, targetactor, targetmodel);
        if (!hmodel.Valid()) {
            do {
                CFixedStringT<256> actorname_(actor.String());
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0,
                                        "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                        context.script->name.String(), "CDistanceExpression", context.currentnode,
                                        actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), targetmodel.String());
                } while (0);
            } while (0);
            return;
        }
        CModelCS::MT *modelcs = hmodel.ComponentSystem<CModelCS>();
        const SCompactPoolHandle hmodelpool = hmodel.Component();
        if (targettype == 1) {
            const unsigned int jointidx = modelcs->JointIndex(hmodelpool, targetjointorrefpoint);
            if (jointidx == -1)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid target joint ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tTarget Joint:     %s\n",
                                        context.script->name.String(), context.currentnode, targetjointorrefpoint.String());
                } while (0);
            targetpos = modelcs->ComputeJointToWorldTransfQ(hmodelpool, jointidx).T();
        } else {
            const unsigned __int64 refpointidx = modelcs->RefPointIndex(hmodelpool, targetjointorrefpoint);
            if (refpointidx == 0xffffffff)
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid target refpoint ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tTarget Refpoint:  %s\n",
                                        context.script->name.String(), context.currentnode, targetjointorrefpoint.String());
                } while (0);
            targetpos = modelcs->ComputeRefPointToWorldTransfQ(hmodelpool, refpointidx).T();
        }
        break;
    }
    default:
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CDistanceExpression has invalid target type ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tSource Type:      %d\n",
                                context.script->name.String(), context.currentnode, targettype);
        } while (0);
        return;
    }
    output.output = (sourcepos - targetpos).Mag();
}
}
