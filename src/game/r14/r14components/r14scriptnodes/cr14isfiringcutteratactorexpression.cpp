#include "game/r14/r14components/r14scriptnodes/cr14isfiringcutteratactorexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/animation/cjointcache.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"
namespace NRadEngine { namespace NRadGame {
void CR14IsFiringCutterAtActorExpression::operator()(SOutput& output, SScriptThread& context) const {
    output.output = 0.0f;
    CComponentHandle<CR14CutterToolCS> hcutter;
    SComponentNodeUtils::ComponentHandle(context, hcutter, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (hcutter.Valid()) {
        CR14CutterToolCS::MT* cs = hcutter.ComponentSystem<CR14CutterToolCS>();
        if (!cs) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsFiringCutterAtActorExpression couldn't find valid csactor %s", actor.String()); } while (0);
            return;
        }
        CncaGameSpace::MT* gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
        if (cs->FiringAtActor(hcutter.Component(), actor, gs))
            output.output = 1.0f;
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14IsFiringCutterAtActorExpression couldn't find valid component on actor %s", actor.String()); } while (0);
    }
}
}}
