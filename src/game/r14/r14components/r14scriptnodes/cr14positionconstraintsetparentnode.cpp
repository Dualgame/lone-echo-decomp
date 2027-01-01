#include "game/r14/r14components/r14scriptnodes/cr14positionconstraintsetparentnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14components/cr14positionconstraintcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14PositionConstraintSetParentNode::CR14PositionConstraintSetParentNode() {}

namespace NRadEngine {
void NRadGame::CR14PositionConstraintSetParentNode::Enter(const SR14PositionConstraintSetParentNodeData &data) {
    CComponentHandle<CR14PositionConstraintCS> hconstraint;
    ComponentHandle(hconstraint, data.actorname, data.componentname);
    CComponentHandle<CPhysicsCS> hparent;
    ComponentHandle(hparent, data.parentactorname, data.parentcomponentname);
    if (hconstraint.Valid() && hparent.Valid())
        hconstraint.ComponentSystem<CR14PositionConstraintCS>()->DeferredSetParent(hconstraint.Component(), hparent);
}
}

void NRadEngine::NRadGame::CR14PositionConstraintSetParentNode::Exit(const ::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData &) {}
__int64 NRadEngine::NRadGame::CR14PositionConstraintSetParentNode::Update(const ::NRadEngine::NRadGame::SR14PositionConstraintSetParentNodeData &) { return 0; }
