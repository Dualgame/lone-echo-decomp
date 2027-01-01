#pragma once

#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/resource/cassetcontext.h"
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine {
class CGameSpaceSelect : public ::NRadEngine::CAssetContextSelect {
public:
    CGameSpaceSelect(::NRadEngine::CncaGameSpace *gs)
        : CAssetContextSelect(CAssetContext(gs && gs->LevelArchiveLoaded() ? &gs->LevelArchive() : 0, gs ? &gs->ResourceTable() : 0)) {}
    CGameSpaceSelect(::NRadEngine::CncaGameSpace::MT *gs)
        : CAssetContextSelect(CAssetContext(gs && gs->LevelArchiveLoaded() ? &gs->LevelArchive() : 0, gs ? &gs->ResourceTable() : 0)) {}
    virtual ~CGameSpaceSelect() {}
};
}
static_assert(sizeof(::NRadEngine::CGameSpaceSelect) == 32, "sizeof NRadEngine::CGameSpaceSelect");
namespace NRadEngine {
}

#include "engine/libs/game/cncagamespace.h"
