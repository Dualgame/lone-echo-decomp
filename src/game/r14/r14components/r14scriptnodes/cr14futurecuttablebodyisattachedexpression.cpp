#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablebodyisattachedexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14FutureCuttableBodyIsAttachedExpression::CR14FutureCuttableBodyIsAttachedExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)), bodyactor(::NRadEngine::CSymbol64((__int64)-1)), bodycomponent(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableBodyIsAttachedExpression::operator()(SOutput& output, SScriptThread& context) const {
    output.output = 0.0f;
    CComponentHandle<CPhysicsCS> hphys;
    SComponentNodeUtils::ComponentHandle(context, hphys, bodyactor, bodycomponent);
    if (!hphys.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find actor '%s' with a physics component named '%s'", bodyactor.String(), bodycomponent.String());
        } while (0);
        return;
    }
    const CPhysicsCS::MT* pcs = hphys.ComponentSystem<CPhysicsCS>();
    CPhTarget t = pcs->PrimaryBody(hphys.Component());
    if (actor != kEmptySymbol) {
        CComponentHandle<CR14FutureCuttableCS> hcut;
        SComponentNodeUtils::ComponentHandle(context, hcut, actor, component);
        if (!hcut.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find actor '%s' with a R14FutureCuttable component named '%s'", actor.String(), component.String());
            } while (0);
            return;
        }
        const CR14FutureCuttableCS::MT* fccs = hcut.ComponentSystem<CR14FutureCuttableCS>();
        output.output = fccs->BodyIsAttached(hcut.Component(), t) ? 1.0f : 0.0f;
    } else {
        const CR14FutureCuttableCS::MT* fccs = SComponentNodeUtils::ComponentSystemMT<CR14FutureCuttableCS>(context);
        if (!fccs) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find a R14FutureCuttable component system");
            } while (0);
            return;
        }
        output.output = fccs->BodyIsAttached(t) ? 1.0f : 0.0f;
    }
}
}}
