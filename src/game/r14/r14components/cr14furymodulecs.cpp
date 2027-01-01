#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14components/cr14furymodulecs.h"
#include "components/ccomponentsystem.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "essentials/csymbol64.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include <float.h>

namespace NRadEngine {
namespace NRadGame {
int CR14FuryModuleCS::InitFuryModuleCI(SR14FuryModuleCI &ci, const SR14FuryModuleCD::SProperties &props, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    SActor actor(props.lookup.actorid);
    ci.trans.Find(GameSpaceMT(), actor, kEmptySymbol);
    ci.phys.Find(GameSpaceMT(), actor, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {

template <>
CComponentHandle<NRadGame::CR14PlayerNavCS>::CComponentHandle()
    : game(nullptr), gamespace(CSymbol64(-1LL)), compsys(CSymbol64(-1LL)), actor(), comp(), compname(CSymbol64(-1LL)) {}

}

namespace NRadEngine {
namespace NRadGame {

CR14FuryModuleCS::CR14FuryModuleCS(const CComponentSystemInit & init)
    : CComponentSystem(init), player(), datatable(nullptr), components() {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14FuryModuleCS::~CR14FuryModuleCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14FuryModuleCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14FuryModuleCS::InitFuryModuleCI, 0);
    if (erval != 0)
        return erval;
    player.Find(GameSpaceMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadGame {
int CR14FuryModuleCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14FuryModuleCS::UpdateGlobal()
{
    CTable<CR14FuryModuleCS *> css(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(css);
    const C3Vector playerworldpos = css[0]->player.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(css[0]->player.Component()).T();
    float minsqdist = FLT_MAX;
    CPhTarget closestfuryph;
    const unsigned short cssused = (unsigned short)css.Used();
    for (unsigned short i = 0; i < cssused; ++i) {
        CR14FuryModuleCS *cs = css[i];
        const unsigned short ciused = cs->components.numenabled;
        for (unsigned short j = 0; j < ciused; ++j) {
            SR14FuryModuleCI &ci = cs->components.entries[j];
            const C3Vector pos = ci.trans.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.trans.Component()).T();
            const float sqdist = (pos - playerworldpos).SquaredMag();
            if (sqdist < minsqdist) {
                minsqdist = sqdist;
                closestfuryph = ci.phys.ComponentSystem<CPhysicsCS>()->PrimaryBody_(ci.phys.Component());
            }
        }
    }
    gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT()->SetClosestFury(closestfuryph);
}
}
}
