#include "game/r14/r14components/r14scriptnodes/cr14hackheldobjectispoweredbatteryexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/physics/cphbody.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14components/cr14tagcs.h"
#include "game/r14/r14components/cr14powercs.h"
namespace NRadEngine { namespace NRadGame {
void CR14HackHeldObjectIsPoweredBatteryExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    SComponentNodeUtils::ComponentHandle(context, hplayer, actor, kEmptySymbol);
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *cs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        const SCompactPoolHandle hpool = hplayer.Component();
        output.ispoweredbattery = false;
        for (unsigned __int64 i = 0; i < eArmCount; ++i) {
            if (!cs->IsHoldingAnyObject(hpool, (EArm)i))
                continue;
            CComponentHandle<CR14TouchInteractCS> ti = cs->HoldableObject(hpool, (EArm)i);
            if (!ti.Valid())
                continue;
            CPhBody *body = ti.ComponentSystem<CR14TouchInteractCS>()->PhBody(ti.Component());
            if (body == nullptr)
                continue;
            CComponentHandle<CPhysicsCS> phys = CPhysicsCS::ComponentFromBody(body);
            if (!phys.Valid())
                continue;
            CComponentHandle<CR14TagCS> tag;
            tag.Find(phys, kEmptySymbol);
            if (!tag.Valid())
                continue;
            const unsigned int result = tag.ComponentSystem<CR14TagCS>()->HasTag(tag.Component(), batterytag);
            if (!result)
                continue;
            CComponentHandle<CR14PowerCS> power;
            power.Find(phys, RAD_SYM("R14PowerSource"));
            if (!power.Valid())
                continue;
            if (!power.ComponentSystem<CR14PowerCS>()->IsActive(power.Component()))
                continue;
            output.ispoweredbattery = true;
            break;
        }
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14HackHeldObjectIsPoweredBattery couldn't find valid R14PlayerNav on actor %s",
                                actor.String());
        } while (0);
    }
}
}}
