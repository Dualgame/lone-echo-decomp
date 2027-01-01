#include "game/r14/r14components/r14scriptnodes/cr14futurecuttablebodiesareattachedexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14FutureCuttableBodiesAreAttachedExpression::CR14FutureCuttableBodiesAreAttachedExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)), body0actor(::NRadEngine::CSymbol64((__int64)-1)), body0component(::NRadEngine::CSymbol64((__int64)-1)), body1actor(::NRadEngine::CSymbol64((__int64)-1)), body1component(::NRadEngine::CSymbol64((__int64)-1)) {}

namespace NRadEngine { namespace NRadGame {
void CR14FutureCuttableBodiesAreAttachedExpression::operator()(SOutput& output, SScriptThread& context) const {
    output.output = 0.0f;
    CComponentHandle<CPhysicsCS> hphys0;
    CComponentHandle<CPhysicsCS> hphys1;
    SComponentNodeUtils::ComponentHandle(context, hphys0, body0actor, body0component);
    if (!hphys0.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find actor '%s' with a physics component named '%s'", body0actor.String(), body0component.String()); } while (0);
        return;
    }
    SComponentNodeUtils::ComponentHandle(context, hphys1, body1actor, body1component);
    if (!hphys1.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find actor '%s' with a physics component named '%s'", body1actor.String(), body1component.String()); } while (0);
        return;
    }
    const CPhysicsCS::MT* pcs0 = hphys0.ComponentSystem<CPhysicsCS>();
    const CPhysicsCS::MT* pcs1 = hphys1.ComponentSystem<CPhysicsCS>();
    RAD_ASSERT(pcs0 == pcs1);
    CPhTarget t0 = pcs0->PrimaryBody(hphys0.Component());
    CPhTarget t1 = pcs1->PrimaryBody(hphys1.Component());
    if (actor != kEmptySymbol) {
        CComponentHandle<CR14FutureCuttableCS> hcut;
        SComponentNodeUtils::ComponentHandle(context, hcut, actor, component);
        if (!hcut.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find actor '%s' with a R14FutureCuttable component named '%s'", actor.String(), component.String()); } while (0);
            return;
        }
        const CR14FutureCuttableCS::MT* fccs = hcut.ComponentSystem<CR14FutureCuttableCS>();
        output.output = fccs->BodiesAreAttached(hcut.Component(), t0, t1) ? 1.0f : 0.0f;
    } else {
        const CR14FutureCuttableCS::MT* fccs = SComponentNodeUtils::ComponentSystemMT<CR14FutureCuttableCS>(context);
        if (!fccs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14FutureCuttableIsAttachedToBodyExpression couldn't find a R14FutureCuttable component system"); } while (0);
            return;
        }
        output.output = fccs->BodiesAreAttached(t0, t1) ? 1.0f : 0.0f;
    }
}
}}
