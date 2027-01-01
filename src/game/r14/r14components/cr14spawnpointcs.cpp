#include "engine/libs/nodes/clevel.h"
#include "engine/libs/properties/cpropertylist.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitSpawnPointCI {
public:
    ::NRadEngine::CTransformCS * xfcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitSpawnPointCI) == 8, "sizeof NRadEngine::NRadGame::SInitSpawnPointCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitSpawnPointCI, xfcs) == 0, "offsetof NRadEngine::NRadGame::SInitSpawnPointCI::xfcs");
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/events/ceventdb.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/essentials/cglobal.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/containers/cmemblock.h"

namespace NRadEngine { namespace NRadGame {
int CR14SpawnPointCS::InitSpawnPointCI(SR14SpawnPointCI& ci, const SR14SpawnPointCD::SProperties& data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void* context) {
    const SInitSpawnPointCI& init = *static_cast<const SInitSpawnPointCI*>(context);
    ci.dataidx = dataidx;
    ci.htransform.Find(gamespace, compid.actor, kEmptySymbol);
    SCompactPoolHandle xform = init.xfcs->Component(compid.actor, kEmptySymbol);
    if (data.transform != CTransfQ::identity)
        init.xfcs->SetLocalTransform(xform, data.transform);
    if (data.flags.True(2)) {
        if (components.IsValidHandle(primaryspawnhandle))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spawnpointcs.cpp", 0x3b, RAD_SYM("RAD:DATA ERROR"), "Multiple spawn points are marked as primary");
        primaryspawnhandle = hcomp;
    }
    if (data.checkpointevent != kEmptySymbol)
        ci.checkpointevtid = gamespace->GetST()->RegisterEventListener<SComponentEvent, CR14SpawnPointCS, &CR14SpawnPointCS::CheckpointEvent>(this, data.checkpointevent);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SpawnPointCS::SaveLoadInternal(CGameSaveStream &s) {
    CSymbol64 primaryspawnactor = kEmptySymbol;
    CSymbol64 primaryspawncomponent = kEmptySymbol;
    CSymbol64 currspawnactor = kEmptySymbol;
    CSymbol64 currspawncomponent = kEmptySymbol;
    if (s.Saving()) {
        if (components.IsValidHandle(primaryspawnhandle)) {
            const SR14SpawnPointCD::SProperties &cd = (*datatable)[components.Get(primaryspawnhandle).dataidx];
            primaryspawnactor = cd.lookup.actornodeid;
            primaryspawncomponent = cd.lookup.name;
        }
        if (components.IsValidHandle(currspawnhandle)) {
            const SR14SpawnPointCD::SProperties &cd = (*datatable)[components.Get(currspawnhandle).dataidx];
            currspawnactor = cd.lookup.actornodeid;
            currspawncomponent = cd.lookup.name;
        }
    }
    s.Copy(primaryspawnactor);
    s.Copy(primaryspawncomponent);
    s.Copy(currspawnactor);
    s.Copy(currspawncomponent);
    if (s.Loading()) {
        primaryspawnhandle.Invalidate();
        if (primaryspawnactor != kEmptySymbol) {
            for (unsigned short i = 0; i < components.numitems; ++i) {
                const SR14SpawnPointCD::SProperties &cd = (*datatable)[components.entries[i].dataidx];
                if (cd.lookup.actornodeid == primaryspawnactor && cd.lookup.name == primaryspawncomponent) {
                    primaryspawnhandle = components.HandleFromCompactIndex(i);
                    break;
                }
            }
        }
        currspawnhandle.Invalidate();
        if (currspawnactor != kEmptySymbol) {
            for (unsigned short i = 0; i < components.numitems; ++i) {
                const SR14SpawnPointCD::SProperties &cd = (*datatable)[components.entries[i].dataidx];
                if (cd.lookup.actornodeid == currspawnactor && cd.lookup.name == currspawncomponent) {
                    currspawnhandle = components.HandleFromCompactIndex(i);
                    break;
                }
            }
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14SpawnPointCS::CR14SpawnPointCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(nullptr),
      components(),
      primaryspawnhandle(),
      currspawnhandle(),
      playercshandle() {}
}}

namespace NRadEngine { namespace NRadGame {
CR14SpawnPointCS::~CR14SpawnPointCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SpawnPointCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitSpawnPointCI init;
    init.xfcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!init.xfcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spawnpointcs.cpp", 0x9e, RAD_SYM("RAD:CODE ERROR"), "CTransformCS not found in game space during CR14SpawnPointCS::Initialize");
    playercshandle.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
    if (!playercshandle.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14spawnpointcs.cpp", 0xa3, RAD_SYM("RAD:CODE ERROR"), "CR14PlayerNavCS not found in game space during CR14SpawnPointCS::Initialize");
    return InitializeComponentsFromData(datatable, components, &CR14SpawnPointCS::InitSpawnPointCI, &init);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14SpawnPointCS::Shutdown() {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14SpawnPointCI &ci = components.entries[i];
        if (ci.checkpointevtid != (unsigned __int64)-1) {
            gamespace->GetST()->UnregisterEventListener<SComponentEvent>(ci.checkpointevtid);
            ci.checkpointevtid = (unsigned __int64)-1;
        }
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SpawnPointCS::ResetPlayer() {
    currspawnhandle = components.IsValidHandle(primaryspawnhandle) ? primaryspawnhandle : components.HandleFromCompactIndex(0);
    if (!CGlobal<CR14Game>::Instance()->Multiplayer()) {
        if (components.Enabled(currspawnhandle))
            ResetPlayerLastSpawnPoint();
        else
            do { NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(4), 0, "No valid/enabled spawnpoint found when trying to respawn in '%s'", gamespace->LevelNameStr()); } while (0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SpawnPointCS::ResetPlayerLastSpawnPoint() {
    CR14PlayerNavCS::MT *playercs = playercshandle.ComponentSystem<CR14PlayerNavCS>();
    SCompactPoolHandle hplayerpool = playercshandle.Component();
    playercs->DeferredResetPlayer(hplayerpool, TransformWorld());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SpawnPointCS::SetCurrent(SCompactPoolHandle handle) {
    RAD_ASSERT(components.IsValidHandle(handle));
    currspawnhandle = handle;
    CR14Game::MT *game = gamespace->GameMT<CR14Game>();
    if (game->CurrentSpawnGamespaceMT() != gamespace)
        game->SetCurrentSpawnGamespace(gamespace);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SpawnPointCS::SetCurrent(unsigned short id) {
    for (unsigned short spidx = 0; spidx < components.numenabled; ++spidx) {
        const SR14SpawnPointCI &ci = components.entries[spidx];
        const SR14SpawnPointCD::SProperties &props = (*datatable)[ci.dataidx];
        if (props.id == id) {
            currspawnhandle = components.HandleFromCompactIndex(spidx);
            CR14Game::MT *game = gamespace->GameMT<CR14Game>();
            if (game->CurrentSpawnGamespaceMT() != gamespace)
                game->SetCurrentSpawnGamespace(gamespace);
            return 1;
        }
    }
    do { NWriteLog::WriteLog(static_cast<NWriteLog::ELogLevel>(4), 0, "Tried to set spawnpoint with ID '%05i' but it was not found in gamespace '%s'. This level probably needs to have its spawnpoints updated.", id, gamespace->LevelNameStr()); } while (0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14SpawnPointCS::CheckpointEvent(const SComponentEvent &eventdata) {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        const SR14SpawnPointCI &ci = components.entries[i];
        if ((*datatable)[ci.dataidx].checkpointevent == eventdata.name) {
            SetCurrent(components.HandleFromCompactIndex(i));
            break;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14SpawnPointCS::CycleSpawnPoint(CR14Game &game, unsigned int forward) {
    CncaGameSpace *globalgs = game.GlobalGameSpace();
    if (globalgs == 0)
        return;
    if (!game.NumGameSpaces())
        return;
    const CncaGameSpace::MT *currgs = game.CurrentSpawnGamespaceMT();
    CStackAllocator *stkalloc = CThreadData<CStackAllocator, 0>::Instance();
    CMemParmsT<unsigned __int64> mparms(game.NumGameSpaces(), 0, stkalloc);
    CTable<CR14SpawnPointCS *> spcs(mparms);
    globalgs->GlobalFindComponentSystem(&spcs);
    if (!spcs.Used())
        return;
    unsigned __int64 curidx = 0;
    CR14SpawnPointCS *curspcs = spcs[0];
    for (unsigned __int64 i = 0; i < spcs.Used(); ++i) {
        if (spcs[i]->GameSpaceMT() == currgs) {
            curidx = i;
            curspcs = spcs[i];
            break;
        }
    }
    unsigned short ptidx = currgs != 0 ? curspcs->components.GetEntryIndex(curspcs->currspawnhandle) : 0;
    if (forward) {
        if (curspcs != 0 && ptidx < curspcs->components.numenabled - 1) {
            ++ptidx;
        } else {
            curidx = (curidx + 1) % spcs.Used();
            curspcs = spcs[curidx];
            ptidx = 0;
        }
    } else if (ptidx > 0) {
        --ptidx;
    } else {
        curidx = curidx > 0 ? curidx - 1 : spcs.Used() - 1;
        curspcs = spcs[curidx];
        ptidx = curspcs->components.numenabled - 1;
    }
    curspcs->SetCurrent(curspcs->components.HandleFromCompactIndex(ptidx));
    curspcs->ResetPlayerLastSpawnPoint();
}
}}
