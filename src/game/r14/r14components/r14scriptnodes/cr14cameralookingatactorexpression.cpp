#include "game/r14/r14components/r14scriptnodes/cr14cameralookingatactorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/containers/cflags.h"
namespace NRadEngine { namespace NRadGame {
void CR14CameraLookingAtActorExpression::operator()(SOutput &output, SScriptThread &context) const {
    output.output = 0.0f;
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    CComponentHandle<CR14PlayerNavCS> hplayernav(gs, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!hplayernav.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActorExpression couldn't find playernav.");
        } while (0);
        return;
    }
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    const CTransfQS cameratransform = playernavcs->FinalTransform(hplayernav.Component());
    if (useraycast) {
        const float raylength = 100.0f;
        const CRay ray(cameratransform.T(), cameratransform.R().LeftMultUnitZ() * raylength);
        const CFlagsT<unsigned int, 1> rayflags(3);
        SDynRayQueryResults phhitresult;
        const unsigned int dynintersected = gs->IntersectDynamicBody(ray, phhitresult, rayflags, CPhId(0xffffffff), 0);
        if (dynintersected) {
            CComponentHandle<CPhysicsCS> phcomp;
            phcomp.Find(gs, actor, kEmptySymbol);
            if (!phcomp.Valid()) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor no valid physics component found on actor '%s'",
                                        actor.String());
                } while (0);
                return;
            }
            CPhysicsCS::MT *pcs = phcomp.ComponentSystem<CPhysicsCS>();
            if (pcs == nullptr) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor failed to find CPhysicsCS in gamespace '%s'.",
                                        gs->LevelName().String());
                } while (0);
                return;
            }
            const CTable<CPhTarget> *bodies = pcs->Bodies(phcomp.Component());
            if (bodies == nullptr) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor found no physics bodies: '%s'",
                                        actor.String());
                } while (0);
                return;
            }
            CPhBody *body = phhitresult.phtarget.ResolveBody();
            for (unsigned __int64 idx = 0; idx < bodies->Used(); ++idx) {
                const CPhId bodyid = (*bodies)[idx].Id();
                if (body->Id() == bodyid)
                    output.output = 1.0f;
            }
        }
    } else {
        CComponentHandle<CTransformCS> tcomp;
        tcomp.Find(gs, actor, kEmptySymbol);
        if (!tcomp.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor no valid transform component found on actor '%s'",
                                    actor.String());
            } while (0);
            return;
        }
        CTransformCS::MT *tcs = tcomp.ComponentSystem<CTransformCS>();
        if (tcs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor failed to find CTransformCS in gamespace '%s'.",
                                    gs->LevelName().String());
            } while (0);
            return;
        }
        CComponentHandle<CAnimationCS> acomp;
        acomp.Find(gs, actor, kEmptySymbol);
        if (!acomp.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor no valid animation component found on actor '%s'",
                                    actor.String());
            } while (0);
            return;
        }
        CAnimationCS::MT *acs = acomp.ComponentSystem<CAnimationCS>();
        if (acs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14CameraLookingAtActor failed to find CAnimationCS in gamespace '%s'.",
                                    gs->LevelName().String());
            } while (0);
            return;
        }
        CTransfQ actorxform = acs->Joint(acomp.Component(), RAD_SYM("EXP_C1_Spine2"));
        const CTransfQ loctowortrans = tcs->ComputeLocalToWorldTransfQ(tcomp.Component());
        actorxform.Append(loctowortrans);
        const C3Vector actorposition = actorxform.T();
        const C3Vector cameraposition = cameratransform.T();
        C3Vector toactorvector = actorposition - cameraposition;
        toactorvector.Normalize();
        const C3Vector cameraforward = cameratransform.R().LeftMultUnitZ();
        if (C3Vector::AngleBetweenUnit(toactorvector, cameraforward) < angle * 0.0174532924f)
            output.output = 1.0f;
    }
}
}}
