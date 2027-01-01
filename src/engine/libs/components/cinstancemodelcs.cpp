#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "components/cinstancemodelcs.h"
#include "gs/cgdyninstancemanager.h"
#include "numerics/ctransf.h"
#include "containers/ccompactpool.h"
#include "engine/libs/essentials/cglobal.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitInstanceModelCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitInstanceModelCI) == 8, "sizeof NRadEngine::SInitInstanceModelCI");
static_assert(offsetof(::NRadEngine::SInitInstanceModelCI, tcs) == 0, "offsetof NRadEngine::SInitInstanceModelCI::tcs");

#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
namespace NRadEngine {
int SInstanceModelCI::SaveLoad(CGameSaveStream &s, CComponentSystem &, SCompactPoolHandle) {
    s.Copy(color);
    return 0;
}
}

#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "essentials/utils.h"
#include "threading/cfiber.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"

namespace NRadEngine {
unsigned int CInstanceModelCS::FindLoadedAsset(const CTable<SLoadedAsset> &assets, CSymbol64 assetid, unsigned __int64 &assetidx)
{
    const auto comparefn = [](const SLoadedAsset &lhs, CSymbol64 id) { return (static_cast<__int64>(lhs.assetid) > static_cast<__int64>(id)) - (static_cast<__int64>(lhs.assetid) < static_cast<__int64>(id)); };
    return assets.BinarySearch(assetid, assetidx, comparefn);
}
int CInstanceModelCS::InitInstanceModelCI(SInstanceModelCI &ci, const SInstanceModelCD::SProperties &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *userdata)
{
    SInitInstanceModelCI *context = static_cast<SInitInstanceModelCI *>(userdata);
    ci.dataidx = dataidx;
    ci.htransform.Set(context->tcs->GetMT(), context->tcs->Component(compid.actor, kEmptySymbol));
    ci.color = cd.color;
    ci.insthandle.Invalidate();
    unsigned __int64 assetidx = 0xffffffffffffffff;
    const unsigned int found = FindLoadedAsset(loadedassets, cd.asset, assetidx);
    RAD_ASSERT_LOG(found);
    ++loadedassets[assetidx].maxinstances;
    ci.assetidx = assetidx;
    return 0;
}
}

namespace NRadEngine {
int CInstanceModelCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CInstanceModelCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

#include "engine/libs/components/cinstancemodelcs.h"
namespace NRadEngine {
void CInstanceModelCS::OnEnabledBeforeComponents() {}
}
namespace NRadEngine {
void CInstanceModelCS::OnDisabledAfterComponents() {}
}

namespace NRadEngine {
void CInstanceModelCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    if (CGlobal<CGDynInstanceManager>::Valid())
    {
        if (gamespace->invisiblecount == 0)
        {
            SInstanceModelCI &ci = components.Get(hcomp);
            const SLoadedAsset &asset = loadedassets[ci.assetidx];
            ci.insthandle = CGlobal<CGDynInstanceManager>(nullptr)->AllocInstance(gamespace->LevelName(), asset.assetid);
        }
    }
}
}

namespace NRadEngine {
void CInstanceModelCS::OnComponentDisabled(SCompactPoolHandle component) {
    CComponentSystem::OnComponentDisabled(component);
    CGlobal<CGDynInstanceManager> dynmanager(0);
    if (!dynmanager.Valid())
        return;
    SInstanceModelCI &ci = components.Get(component);
    dynmanager->FreeInstance(ci.insthandle);
    ci.insthandle.Invalidate();
}
}

namespace NRadEngine {
void CInstanceModelCS::OnComponentRecycled(SCompactPoolHandle hcomp) { components.Get(hcomp).htransform.comp.generation += 1; }
}

namespace NRadEngine {
void CInstanceModelCS::UpdateMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        CGlobal<CGDynInstanceManager> manager(nullptr);
        const SInstanceModelCI &ci = components.entries[i];
        const CTransformCS *transformcs = ci.htransform.ComponentSystem<CTransformCS>();
        if (ci.insthandle.Valid()) {
            CGDynInstanceManager::SInstanceData data;
            data.color = ci.color;
            data.transform = CTransfQS(transformcs->ComputeLocalToWorldTransfQ(ci.htransform.Component()));
            manager->UpdateInstance(ci.insthandle, data);
        }
    }
}
}

namespace NRadEngine {
CInstanceModelCS::CInstanceModelCS(const CComponentSystemInit &init)
    : CComponentSystem(init)
    , datatable(0)
    , components()
    , loadedassets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , gamespacevisible(1)
    , pad_(0) {
}
}

namespace NRadEngine {
CInstanceModelCS::~CInstanceModelCS() {}
}

namespace NRadEngine {
int CInstanceModelCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    SInitInstanceModelCI context;
    context.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    CTable<SLoadedAsset> assets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    assets.SetAllocator(CMemoryContext::System());
    for (const SInstanceModelCD::SProperties &cd : *datatable) {
        if (cd.asset == kEmptySymbol)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cinstancemodelcs.cpp", 0xfa, RAD_SYM("RAD:CODE ERROR"),
                                              "InstanceModel component on actor '%s' (%s) has an empty asset ID", cd.lookup.name.String(), cd.lookup.actornodeid.String());
        unsigned __int64 idx = 0xffffffffffffffff;
        if (!FindLoadedAsset(assets, cd.asset, idx)) {
            SLoadedAsset asset;
            asset.assetid = cd.asset;
            assets.Insert(idx, &asset, 1);
        }
    }
    loadedassets.Reserve(assets.Used());
    for (SLoadedAsset &asset : assets)
        loadedassets.Grow(asset);
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CInstanceModelCS::InitInstanceModelCI, &context));
    CGlobal<CGDynInstanceManager> manager(nullptr);
    if (!manager.Valid())
        return 0;
    for (SLoadedAsset &asset : loadedassets) {
        CFiber::Suspend(0);
        RAD_CHECK_RETURN(manager->LoadInstanceSlot(gamespace->LevelName(), asset.assetid, asset.maxinstances, CMemoryContext::Current()));
    }
    return 0;
}
}

namespace NRadEngine {
int CInstanceModelCS::Shutdown()
{
    CGlobal<CGDynInstanceManager> manager(nullptr);
    if (manager.Valid()) {
        for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
            SInstanceModelCI &ci = components.entries[i];
            if (ci.insthandle.Valid()) {
                manager->FreeInstance(ci.insthandle);
                ci.insthandle.Invalidate();
            }
        }
        for (SLoadedAsset &asset : loadedassets) {
            CFiber::Suspend(0);
            OutputError(manager->UnloadInstanceSlot(gamespace->LevelName(), asset.assetid), NWriteLog::eError);
        }
    }
    loadedassets.Reset();
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CInstanceModelCS::Update()
{
    CGlobal<CGDynInstanceManager> manager(nullptr);
    if (!manager.Valid())
        return;
    if (gamespacevisible != gamespace->Visible()) {
        gamespacevisible = gamespace->Visible();
        if (gamespacevisible) {
            for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
                SInstanceModelCI &ci = components.entries[i];
                const SLoadedAsset &asset = loadedassets[ci.assetidx];
                ci.insthandle = manager->AllocInstance(gamespace->LevelName(), asset.assetid);
            }
        } else {
            for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
                SInstanceModelCI &ci = components.entries[i];
                manager->FreeInstance(ci.insthandle);
                ci.insthandle.Invalidate();
            }
        }
    }
    if (!gamespacevisible)
        return;
    TaskedUpdate(&CInstanceModelCS::UpdateMT, components.numenabled, 0x14, "CInstanceModelCS");
}
}

namespace NRadEngine {

void CInstanceModelCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &)
{
    SInstanceModelCI &ci = components.Get(hcomp);
    if (ci.insthandle.instidx != (unsigned __int64)-1)
        CGlobal<CGDynInstanceManager>(nullptr)->SetTeleported(ci.insthandle);
}

}

namespace NRadEngine {
void CInstanceModelCS::SetInstanceColor(SCompactPoolHandle h, CColor4f c) { components.Get(h).color = c; }
}
namespace NRadEngine {
CBox CInstanceModelCS::LocalAABB(SCompactPoolHandle comp) const {
    const SInstanceModelCI &ci = components.Get(comp);
    CGlobal<CGDynInstanceManager> manager(0);
    if (!manager.Valid())
        return CBox();
    return manager->LocalAABB(ci.insthandle);
}
CBox CInstanceModelCS::LoadedAssetLocalAABB(SCompactPoolHandle comp) const {
    const SInstanceModelCD::SProperties &cd = (*datatable)[components.Get(comp).dataidx];
    CGlobal<CGDynInstanceManager> manager(0);
    if (!manager.Valid())
        return CBox();
    return manager->LocalAABB(gamespace->LevelName(), cd.asset);
}
}
