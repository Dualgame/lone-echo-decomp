#include "engine/libs/components/scomponenteventutils.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
unsigned int ResolveActor(const SComponentEvent &evt, CncaGame *game, CncaGameSpace::MT *&gs, SActor &actor) {
    gs = game->GameSpaceMT(evt.gamespace);
    if (gs)
        return gs->LocalActor(evt.nodeid, actor);
    return 0;
}
}
