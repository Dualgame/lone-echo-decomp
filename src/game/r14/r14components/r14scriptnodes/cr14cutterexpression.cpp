#include "game/r14/r14components/r14scriptnodes/cr14cutterexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/animation/cjointcache.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/r14playershareddata.h"
namespace NRadEngine { namespace NRadGame {
void CR14CutterExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14CutterToolCS> hcutter;
    SComponentNodeUtils::ComponentHandle(context, hcutter, actor, component);
    if (hcutter.Valid()) {
        CR14CutterToolCS::MT *cs = hcutter.ComponentSystem<CR14CutterToolCS>();
        const SCompactPoolHandle hpool = hcutter.Component();
        const unsigned __int64 activearm = cs->ActiveArm(hpool);
        const unsigned int active = cs->Active(hpool);
        output.hitposws = cs->HitPos(hpool);
        output.convergence = cs->Convergence(hpool);
        output.beamrange = cs->BeamRange(hpool);
        output.leftequipped = (active && activearm == eLeftArm) != 0;
        output.rightequipped = (active && activearm == eRightArm) != 0;
        output.buttonheld = cs->ButtonHeld(hpool) != 0;
        output.beamactive = cs->IsCutterOn(hpool) != 0;
        output.aimingatcuttable = cs->AimingAtCuttable(hpool) != 0;
    }
}
}}
