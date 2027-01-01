#include "game/r14/r14components/r14scriptnodes/cr14scannerexpression.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
namespace NRadEngine {
void NRadGame::CR14ScannerExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14ScanningToolCS> hscanner;
    SComponentNodeUtils::ComponentHandle(context, hscanner, actor, component);
    if (hscanner.Valid()) {
        CR14ScanningToolCS::MT *scanner = hscanner.ComponentSystem<CR14ScanningToolCS>();
        SCompactPoolHandle h = hscanner.Component();
        unsigned __int64 activearm = scanner->ActiveArm(h);
        unsigned int active = scanner->Active(h);
        output.leftequipped = (active && activearm == 0) != 0;
        output.rightequipped = (active && activearm == 1) != 0;
        output.targetws = scanner->HitPos(h);
        output.targetoffsetls = scanner->TargetOffset(h);
        output.lastradiation = scanner->LastRadiation(h);
        output.lastscanlabel = scanner->LastLabel(h);
        output.lastscandescription = scanner->LastDescription(h);
        output.lastactornodeid = scanner->LastActorNodeID(h);
        output.lastactorgamespace = scanner->LastActorGameSpace(h);
        output.progress = scanner->ScanPercent(h);
    }
}
}
