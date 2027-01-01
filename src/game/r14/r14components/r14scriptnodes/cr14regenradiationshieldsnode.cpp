#include "game/r14/r14components/r14scriptnodes/cr14regenradiationshieldsnode.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
void NRadEngine::NRadGame::CR14RegenRadiationShieldsNode::Enter(const ::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData &) {}

void NRadEngine::NRadGame::CR14RegenRadiationShieldsNode::Exit(const ::NRadEngine::NRadGame::SR14RegenRadiationShieldsNodeData &) {}

namespace NRadEngine {
unsigned int NRadGame::CR14RegenRadiationShieldsNode::Update(const SR14RegenRadiationShieldsNodeData &data) {
    CComponentHandle<CR14RadiationShieldsCS> comp;
    ComponentHandle(comp, data.actorname, data.componentname);
    if (comp.Valid()) {
        const float &dt = DeltaTime();
        CR14RadiationShieldsCS::MT *rscs = comp.ComponentSystem<CR14RadiationShieldsCS>();
        rscs->DeferredIrradiateSUs(comp.Component(), data.regenrate * dt, GameSpaceMT(kEmptySymbol)->LevelName(), eDTRadiation);
    } else
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "R14RegenRadiationShieldsNode couldn't find actor %s, component %s", data.actorname.String(), data.componentname.String());
        } while (0);
    return 0;
}
}
