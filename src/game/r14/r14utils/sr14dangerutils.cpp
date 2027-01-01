#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14utils/sr14dangerutils.h"
namespace NRadEngine { namespace NRadGame {
SR14DangerUtils::ER14BioDanger SR14DangerUtils::QueryDanger(const SMeshHit &hit) {
    const ER14BioDanger balldanger = CR14SpaceballCS::QueryDanger(hit);
    return Max(CR14CreepyBioCS::QueryCreepDanger(hit), balldanger);
}
}}
