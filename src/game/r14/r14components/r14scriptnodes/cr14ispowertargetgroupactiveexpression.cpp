#include "game/r14/r14components/r14scriptnodes/cr14ispowertargetgroupactiveexpression.h"
#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14IsPowerTargetGroupActiveExpression::CR14IsPowerTargetGroupActiveExpression() : actor(::NRadEngine::CSymbol64((__int64)-1)), component(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14IsPowerTargetGroupActiveExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14PowerCS> hpower;
    SComponentNodeUtils::ComponentHandle(context, hpower, actor, component);
    if (hpower.Valid()) {
        CR14PowerCS::MT *powercs = hpower.ComponentSystem<CR14PowerCS>();
        SCompactPoolHandle powercomp = hpower.Component();
        if (powercs->IsTargetGroupActive(powercomp, (SR14PowerCD::EPowerTargetGroup)group))
            output.output = 1.0f;
        else
            output.output = 0.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14IsPowerTargetGroupActiveExpression couldn't find actor '%s' with component '%s'", actor.String(), component.String()); } while (0);
    }
}
}}
