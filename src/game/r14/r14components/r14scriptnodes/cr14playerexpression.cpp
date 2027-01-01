#include "game/r14/r14components/r14scriptnodes/cr14playerexpression.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
void CR14PlayerExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PlayerNavCS> hnav;
    SComponentNodeUtils::ComponentHandle(context, hnav, actor, kEmptySymbol);
    CComponentHandle<CR14RadiationShieldsCS> hshields;
    SComponentNodeUtils::ComponentHandle(context, hshields, actor, kEmptySymbol);
    if (hnav.Valid()) {
        CR14PlayerNavCS::MT *cs = hnav.ComponentSystem<CR14PlayerNavCS>();
        SCompactPoolHandle hpool = hnav.Component();
        CTransfQS transform = cs->FinalTransform(hpool);
        CTransfQS lhand = cs->FinalLeftHandTransform(hpool, 1);
        CTransfQS rhand = cs->FinalRightHandTransform(hpool, 1);
        output.finalposition = transform.T();
        output.finalrotation = transform.R();
        output.velocity = cs->Velocity(hpool);
        output.lefthandposition = lhand.T();
        output.righthandposition = rhand.T();
        output.lefthandholdingstatic = cs->AttachedToStaticCollision(hpool, (EArm)0) ? true : false;
        output.righthandholdingstatic = cs->AttachedToStaticCollision(hpool, (EArm)1) ? true : false;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14PlayerExpression couldn't find valid R14PlayerNav on actor %s", actor.String()); } while (0);
    }
    if (hshields.Valid()) {
        CR14RadiationShieldsCS::MT *cs = hshields.ComponentSystem<CR14RadiationShieldsCS>();
        SCompactPoolHandle hpool = hshields.Component();
        output.invulnerable = cs->Invulnerable(hpool) ? true : false;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14PlayerExpression couldn't find valid R14RadiationShields on actor %s", actor.String()); } while (0);
    }
}
}}
