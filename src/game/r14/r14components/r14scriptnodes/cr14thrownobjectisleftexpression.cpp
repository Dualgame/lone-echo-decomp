#include "game/r14/r14components/r14scriptnodes/cr14thrownobjectisleftexpression.h"
#include "game/r14/r14components/cr14contacttrackercs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"

namespace NRadEngine {
void NRadGame::CR14ThrownObjectIsLeftExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = false;
    CncaGameSpace::MT *gamespace = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    unsigned int actorusejoint = 0;
    CTransfQ actorxf(C3Vector(0.0f), CQuaternion(), 1.0f);

    if (jointname != kEmptySymbol) {
        CComponentHandle<CAnimationCS> hanim;
        hanim.Find(gamespace, actor, component);
        CComponentHandle<CModelCS> hmodel;
        hmodel.Find(gamespace, actor, component);
        if (hanim.Valid()) {
            CAnimationCS::MT *acs = hanim.ComponentSystem<CAnimationCS>();
            unsigned int jointidx = acs->JointIndex(hanim.Component(), jointname);
            if (jointidx != -1) {
                actorusejoint = 1;
                actorxf = acs->Joint(hanim.Component(), jointidx);
                CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
                actorxf.Append(mcs->ComputeLocalToWorldTransfQ(hmodel.Component()));
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CR14ThrownObjectIsLeftExpression expression couldn't find valid  joint '%s' on actor '%s'", jointname.String(), actor.String()); } while (0);
            }
        }
    }

    if (!actorusejoint) {
        CComponentHandle<CTransformCS> hxform;
        SComponentNodeUtils::ComponentHandle(context, hxform, actor, component);
        if (!hxform.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ThrownObjectIsLeftExpression expression couldn't find valid transform component on actor %s", actor.String()); } while (0);
            return;
        }
        CTransformCS::MT *tcs = hxform.ComponentSystem<CTransformCS>();
        actorxf = tcs->ComputeLocalToWorldTransfQ(hxform.Component());
    }

    CComponentHandle<NRadGame::CR14ContactTrackerCS> hcontacttracker;
    hcontacttracker.Find(gamespace, NRadGame::CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hcontacttracker.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ThrownObjectIsLeftExpression couldn't find valid CR14ContactTrackerCS component on player."); } while (0);
        return;
    }

    CncaGameSpace::MT *thrownactorgamespace = gamespace;
    if (thrownactorgs != kEmptySymbol) {
        thrownactorgamespace = gamespace->GameSpaceMT(thrownactorgs);
        if (!thrownactorgamespace) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ThrownObjectIsLeftExpression couldn't find gamespace '%s'.", thrownactorgs.String()); } while (0);
            return;
        }
    }

    CComponentHandle<CTransformCS> hthrownxform;
    hthrownxform.Find(thrownactorgamespace, thrownactor, throwncomponent);
    if (!hthrownxform.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14ThrownObjectIsLeftExpression couldn't find transform component on '%s'.", thrownactor.String()); } while (0);
        return;
    }
    CTransformCS::MT *throwntcs = hthrownxform.ComponentSystem<CTransformCS>();
    CTransfQ thrownactorxf = throwntcs->ComputeLocalToWorldTransfQ(hthrownxform.Component());

    C3Vector actorright = actorxf.R().LeftMultUnitX();
    C3Vector actorforward = actorxf.R().LeftMultUnitZ();
    C3Vector actorposition = actorxf.T();
    C3Vector thrownposition = thrownactorxf.T();
    C3Vector totarget = thrownposition - actorposition;
    totarget = C3Vector::ProjectionOnPlane(totarget, actorforward);
    totarget.Normalize();
    float anglebetweenvectors = C3Vector::AngleBetweenUnit(actorright, totarget);
    float anglethresholdinradians = angle * 0.0174532924f;
    if (anglebetweenvectors < anglethresholdinradians)
        output.output = true;
}
}
