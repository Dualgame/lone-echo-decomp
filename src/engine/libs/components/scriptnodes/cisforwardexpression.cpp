#include "engine/libs/components/scriptnodes/cisforwardexpression.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
void CIsForwardExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    unsigned int actorusejoint = 0;
    CTransfQ actorxf;
    unsigned int targetactorusejoint = 0;
    CTransfQ targetactorxf;

    if (jointname != kEmptySymbol) {
        CComponentHandle<CAnimationCS> hanim;
        hanim.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), actor, component);
        CComponentHandle<CModelCS> hmodel;
        hmodel.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), actor, component);
        if (hanim.Valid()) {
            CAnimationCS::MT *acs = hanim.ComponentSystem<CAnimationCS>();
            unsigned int jointidx = acs->JointIndex(hanim.Component(), jointname);
            if (jointidx != -1) {
                actorusejoint = 1;
                actorxf = acs->Joint(hanim.Component(), jointidx);
                CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
                actorxf.Append(mcs->ComputeLocalToWorldTransfQ(hmodel.Component()));
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "IsForward expression couldn't find valid joint '%s' on  actor '%s'", jointname.String(), actor.String()); } while (0);
            }
        }
    }

    if (targetjointname != kEmptySymbol) {
        CComponentHandle<CAnimationCS> htaranim;
        htaranim.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), targetactor, targetcomponent);
        CComponentHandle<CModelCS> htarmodel;
        htarmodel.Find(SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol), targetactor, targetcomponent);
        if (htaranim.Valid()) {
            CAnimationCS::MT *tacs = htaranim.ComponentSystem<CAnimationCS>();
            unsigned int jointidx = tacs->JointIndex(htaranim.Component(), targetjointname);
            if (jointidx != -1) {
                targetactorusejoint = 1;
                targetactorxf = tacs->Joint(htaranim.Component(), jointidx);
                CModelCS::MT *tmcs = htarmodel.ComponentSystem<CModelCS>();
                targetactorxf.Append(tmcs->ComputeLocalToWorldTransfQ(htarmodel.Component()));
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "IsForward expression couldn't find valid joint '%s' on target actor '%s'", targetjointname.String(), targetactor.String()); } while (0);
            }
        }
    }

    if (!actorusejoint) {
        CComponentHandle<CTransformCS> hxform;
        SComponentNodeUtils::ComponentHandle(context, hxform, actor, component);
        if (!hxform.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "IsForward expression couldn't find valid transform component on actor '%s' in script '%s', nodeid: '%llx'.", actor.String(), context.script->name.String(), context.currentnode); } while (0);
            return;
        }
        CTransformCS::MT *tcs = hxform.ComponentSystem<CTransformCS>();
        actorxf = tcs->ComputeLocalToWorldTransfQ(hxform.Component());
    }

    if (!targetactorusejoint) {
        CComponentHandle<CTransformCS> htarxform;
        SComponentNodeUtils::ComponentHandle(context, htarxform, targetactor, targetcomponent);
        if (!htarxform.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "IsForward expression couldn't find valid transform component on target actor '%s' in script '%s', nodeid: '%llx'.", targetactor.String(), context.script->name.String(), context.currentnode); } while (0);
            return;
        }
        CTransformCS::MT *ttarcs = htarxform.ComponentSystem<CTransformCS>();
        targetactorxf = ttarcs->ComputeLocalToWorldTransfQ(htarxform.Component());
    }

    C3Vector actorup = actorxf.R().LeftMultUnitY();
    C3Vector actorforward = actorxf.R().LeftMultUnitZ();
    C3Vector actorposition = actorxf.T();
    C3Vector targetposition = targetactorxf.T();
    C3Vector totarget = targetposition - actorposition;
    totarget.Normalize();
    totarget = C3Vector::ProjectionOnPlane(totarget, actorup);
    totarget.Normalize();
    float anglebetweenvectors = C3Vector::AngleBetweenUnit(actorforward, totarget);
    float anglethresholdinradians = angle * 0.0174532924f;
    if (anglebetweenvectors < anglethresholdinradians)
        output.output = 1.0f;
}
}
