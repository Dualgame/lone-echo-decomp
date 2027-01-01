#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "components/ccomponentsystem.h"

#include "game/r14/r14components/cr14nolinearvelocityuntiltouchedcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "physics/cphsystem.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/numerics/ctransf.h"
namespace NRadEngine {
namespace NRadGame {
int SR14NoLinearVelocityUntilTouchedCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(everdisturbed);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14NoLinearVelocityUntilTouchedCS::InitNoLinearVelocityUntilTouchedCI(SR14NoLinearVelocityUntilTouchedCI &ci, const SR14NoLinearVelocityUntilTouchedCD::SProperties &data, SComponentID compid, SCompactPoolHandle hcomp, unsigned __int64 dataidx, void *context) {
    CR14NoLinearVelocityUntilTouchedCS *cs = static_cast<CR14NoLinearVelocityUntilTouchedCS *>(context);
    ci.dataidx = dataidx;
    if (cs->pcs)
        ci.phycomp = cs->pcs->Component(compid.actor, kEmptySymbol);
    if (cs->tcs)
        ci.transcomp = cs->tcs->Component(compid.actor, kEmptySymbol);
    ci.targetlocalpos = cs->tcs->LocalPosition(ci.transcomp);
    ci.everdisturbed = 0;
    ci.body = cs->pcs->PrimaryBody_(ci.phycomp);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NoLinearVelocityUntilTouchedCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14NoLinearVelocityUntilTouchedCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {

CR14NoLinearVelocityUntilTouchedCS::CR14NoLinearVelocityUntilTouchedCS(const CComponentSystemInit & init)
    : CComponentSystem(init), datatable(nullptr), components(), collcallback(0xffffffffffffffffull) {}

}
}

namespace NRadEngine { namespace NRadGame {
CR14NoLinearVelocityUntilTouchedCS::~CR14NoLinearVelocityUntilTouchedCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NoLinearVelocityUntilTouchedCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    pcs = gamespace->FindComponentSystem<CPhysicsCS>()->GetMT();
    if (!pcs)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14NoLinearVelocityUntilTouchedCS could not find PhysicsCS"); } while (0);
    tcs = gamespace->FindComponentSystem<CTransformCS>()->GetMT();
    if (!tcs)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "R14NoLinearVelocityUntilTouchedCS could not find PhysicsCS"); } while (0);
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14NoLinearVelocityUntilTouchedCS::InitNoLinearVelocityUntilTouchedCI, this));
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    collcallback = eventdb.RegisterListener<SPhCollisionEventRecord>(RAD_SYM("contact"), CCallback<const SPhCollisionEventRecord &, unsigned int>::Create<CR14NoLinearVelocityUntilTouchedCS, &CR14NoLinearVelocityUntilTouchedCS::PhysicsBodyImpactCB>(this));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NoLinearVelocityUntilTouchedCS::Shutdown() {
    if (collcallback != 0xffffffffffffffff) {
        CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
        eventdb.UnregisterListener<SPhCollisionEventRecord>(collcallback);
        collcallback = 0xffffffffffffffff;
    }
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NoLinearVelocityUntilTouchedCS::NotifyHeld(SCompactPoolHandle comp) { components.Get(comp).everdisturbed = 1; }
}}

void NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::Update() {}

namespace NRadEngine { namespace NRadGame {
void CR14NoLinearVelocityUntilTouchedCS::Teleport(SCompactPoolHandle hpool, const CTransfQ &transform) {
    SR14NoLinearVelocityUntilTouchedCI &ci = components.Get(hpool);
    CTransfQ leveltoparent = tcs->ComputeLevelToParentTransfQ(ci.transcomp);
    ci.everdisturbed = 0;
    ci.targetlocalpos = CTransfQ::Combine(transform, leveltoparent).T();
}
}}
