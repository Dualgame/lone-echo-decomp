#include "game/r14/r14components/r14scriptnodes/cr14creepfxexpression.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
namespace NRadEngine { namespace NRadGame {
void CR14CreepFXExpression::operator()(SOutput &output, SScriptThread &context) const {
    const CTable<CPair<float, C3Vector>> *interactiondata = CR14PowerFieldSensorCS::GlobalCreepPlayerInteractions(appendage);
    output.valid = (interactiondata && index < interactiondata->Used() && (*interactiondata)[index].first < distance) ? true : false;
    if (output.valid)
        output.worldpos = (*interactiondata)[index].second;
}
}}
