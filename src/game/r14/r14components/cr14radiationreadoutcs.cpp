#include "game/r14/r14components/cr14radiationreadoutcs.h"
#include "components/ccomponentsystem.h"
#include "containers/ccompactpool.h"
#include "containers/csimplequeue.h"
#include "containers/cmemparms.h"
#include "essentials/cmemorycontext.h"
#include "components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "numerics/ctransf.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine { namespace NRadGame {
int SR14RadiationReadoutCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(gamespace);
    s.Copy(posws);
    CncaGame &game = *cs.GameSpaceMT()->GetST()->Game();
    hparenttf.SaveLoad(s, game);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14RadiationReadoutCI::Reset()
{
    if (hparenttf.Valid())
    {
        SCompactPoolHandle htfpool = htf.comp;
        CTransformCS* tfcs = htf.compsys;
        tfcs->DeferredDetachFromParent(htfpool, 0);
        tfcs->DeferredSetLocalRotation(htfpool, CQuaternion());
    }
    hparenttf.Invalidate();
    gamespace = kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationReadoutCS::InitRadiationReadoutCI(SR14RadiationReadoutCI &ci, const SR14RadiationReadoutCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    CTransformCS::MT *xfcs = gamespace->FindComponentSystem<CTransformCS>()->GetMT();
    ci.htf.Set(xfcs, xfcs->Component(compid.actor, kEmptySymbol));
    ci.hself.Set(GetMT(), comphandle);
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14RadiationReadoutCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    s.Copy(active);
    s.Copy(inactive);
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationReadoutCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::OnGamespaceUnload(CncaGameSpace* gs)
{
    CComponentSystem::OnGamespaceUnload(gs);
    CSymbol64 gsname = gs->LevelName();
    if (!active.IsEmpty())
    {
        unsigned int index = active.GetFirstIndex();
        while (index != (unsigned int)-1)
        {
            const SCompactPoolHandle& hpool = active[index];
            if (components.Get(hpool).gamespace == gsname)
            {
                EmitDestroyed(hpool);
                inactive.Enqueue(hpool);
                active.Remove(index);
                index = active.GetFirstIndex();
            }
            else
                index = active.GetNextIndex(index);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::OnGamespaceDisabled(CncaGameSpace* gs)
{
    CComponentSystem::OnGamespaceDisabled(gs);
    CSymbol64 gsname = gs->LevelName();
    if (!active.IsEmpty())
    {
        unsigned int index = active.GetFirstIndex();
        while (index != (unsigned int)-1)
        {
            const SCompactPoolHandle& hpool = active[index];
            if (components.Get(hpool).gamespace == gsname)
            {
                EmitDisabled(hpool);
                inactive.Enqueue(hpool);
                active.Remove(index);
                index = active.GetFirstIndex();
            }
            else
                index = active.GetNextIndex(index);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CR14RadiationReadoutCS::CR14RadiationReadoutCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), components(), active(), inactive() {}
}}

namespace NRadEngine { namespace NRadGame {
CR14RadiationReadoutCS::~CR14RadiationReadoutCS() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14RadiationReadoutCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval != 0)
        return erval;
    erval = InitializeComponentsFromData(datatable, components, &CR14RadiationReadoutCS::InitRadiationReadoutCI, 0);
    if (erval != 0)
        return erval;
    CMemParmsT<unsigned __int64> mp(datatable->Used());
    active.Setup(mp);
    inactive.Setup(mp);
    for (unsigned short i = 0; i < components.numenabled; ++i)
        inactive.Enqueue(components.HandleFromCompactIndex(i));
    return 0;
}
}}

namespace NRadEngine {
int NRadEngine::NRadGame::CR14RadiationReadoutCS::Shutdown()
{
    components.Shutdown();
    datatable = nullptr;
    active.current = 0;
    active.end = 0;
    active.SetUsed(0);
    inactive.current = 0;
    inactive.end = 0;
    inactive.SetUsed(0);
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
NRadEngine::SCompactPoolHandle NRadEngine::NRadGame::CR14RadiationReadoutCS::SpawnInternal()
{
    if (inactive.IsEmpty()) {
        NRadEngine::SCompactPoolHandle hremovepool;
        if (active.Dequeue(hremovepool)) {
            inactive.Enqueue(hremovepool);
            components.Get(hremovepool).Reset();
            EmitDestroyed(hremovepool);
        } else {
            do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eError, 0, "Unable to find available actor for R14RadiationReadout::Spawn()"); } while (0);
            return NRadEngine::SCompactPoolHandle();
        }
    }

    NRadEngine::SCompactPoolHandle hpool;
    inactive.Dequeue(hpool);
    active.Enqueue(hpool);
    EmitSpawned(hpool);

    return hpool;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::Spawn(CComponentHandle<CTransformCS> parenttf, C3Vector offset)
{
    RAD_ASSERT(parenttf.Valid());
    SCompactPoolHandle hpool = SpawnInternal();
    SR14RadiationReadoutCI& ci = components.Get(hpool);
    RAD_ASSERT(ci.htf.Valid());
    RAD_ASSERT(!ci.hparenttf.Valid());
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    ci.hparenttf = parenttf;
    CQuaternion ori = parenttf.ComponentSystem<CTransformCS>()->LocalRotation(parenttf.Component()).Inverse();
    CTransformCS* tfcs = ci.htf.ComponentSystem<CTransformCS>();
    SCompactPoolHandle htfpool = ci.htf.Component();
    tfcs->DeferredAttachToTransform(htfpool, parenttf, EAttachOffsetType(2), offset, 0);
    tfcs->DeferredSetLocalRotation(htfpool, ori);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::Spawn(C3Vector posws)
{
    SCompactPoolHandle hpool = SpawnInternal();
    SR14RadiationReadoutCI& ci = components.Get(hpool);
    CTransfQ worldtolevel;
    gamespace->ComputeWorldToLevel(worldtolevel);
    CTransformCS *tfcs = ci.htf.ComponentSystem<CTransformCS>();
    const SCompactPoolHandle tfcomp = ci.htf.Component();
    C3Vector posls = posws * worldtolevel;
    tfcs->DeferredSetLocalPosition(tfcomp, posls);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::Remove(CComponentHandle<CR14RadiationReadoutCS> readout)
{
    SCompactPoolHandle hpool = readout.Component();
    if (!active.IsEmpty())
    {
        unsigned int index = active.GetFirstIndex();
        while (index != (unsigned int)-1)
        {
            if (active[index] == hpool)
            {
                active.Remove(index);
                inactive.Enqueue(hpool);
                components.Get(hpool).Reset();
                EmitDestroyed(hpool);
                return;
            }
            index = active.GetNextIndex(index);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RadiationReadoutCS::RemoveAll() {
    SCompactPoolHandle hpool;
    while (active.Dequeue(hpool)) {
        inactive.Enqueue(hpool);
        components.Get(hpool).Reset();
        EmitDestroyed(hpool);
    }
}
}}
