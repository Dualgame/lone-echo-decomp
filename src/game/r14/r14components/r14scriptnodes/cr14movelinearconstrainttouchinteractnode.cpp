#include "game/r14/r14components/r14scriptnodes/cr14movelinearconstrainttouchinteractnode.h"
#include "game/r14/r14components/cr14linearpositionconstraintcs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14MoveLinearConstraintTouchInteractNode::CR14MoveLinearConstraintTouchInteractNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14MoveLinearConstraintTouchInteractNode::Enter(const SR14MoveLinearConstraintTouchInteractNodeData &data) {
    CComponentHandle<CR14LinearPositionConstraintCS> hconstraint;
    ComponentHandle(hconstraint, data.actorname, data.componentname);
    if (hconstraint.Valid()) {
        if (data.type == 0)
            hconstraint.ComponentSystem<CR14LinearPositionConstraintCS>()->MoveToPos(hconstraint.Component(), data.alongaxis, data.warp);
        else if (data.type == 1) {
            C3Vector position = data.position;
            hconstraint.ComponentSystem<CR14LinearPositionConstraintCS>()->MoveToPos(hconstraint.Component(), position, data.warp);
        }
    } else
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14MoveLinearConstraintTouchInteract couldn't find component %s on actor %s", data.componentname.String(), data.actorname.String()); } while (0);
}
}}

void NRadEngine::NRadGame::CR14MoveLinearConstraintTouchInteractNode::Exit(const ::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14MoveLinearConstraintTouchInteractNode::Update(const ::NRadEngine::NRadGame::SR14MoveLinearConstraintTouchInteractNodeData &) { return 0; }
