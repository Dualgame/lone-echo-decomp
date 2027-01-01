#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
unsigned int ResolveActor(const SComponentEvent &evt, CncaGame *game, CncaGameSpace::MT *&gs, SActor &actor);
template <class T> unsigned int ResolveComponent(const SComponentEvent &evt, CncaGame *game, CComponentHandle<T> &hcomp)
{
    CncaGameSpace::MT *gs;
    SActor actor;
    if (ResolveActor(evt, game, gs, actor)) {
        hcomp.Find(gs, actor, evt.component);
        return hcomp.Valid();
    }
    return 0;
}
}
