#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/resource/cassetname.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SInstanceModelCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CInstanceModelCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CColor4f; }
namespace NRadEngine { class CBox; }
namespace NRadEngine {
struct SInstanceModelCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SInstanceModelCD) == 1, "sizeof NRadEngine::SInstanceModelCD");
struct NRadEngine::SInstanceModelCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName asset;
    ::NRadEngine::CColor4f color = ::NRadEngine::C4Vector::one;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SInstanceModelCD::SProperties) == 56, "sizeof NRadEngine::SInstanceModelCD::SProperties");
static_assert(offsetof(::NRadEngine::SInstanceModelCD::SProperties, asset) == 32, "offsetof NRadEngine::SInstanceModelCD::SProperties::asset");
static_assert(offsetof(::NRadEngine::SInstanceModelCD::SProperties, color) == 40, "offsetof NRadEngine::SInstanceModelCD::SProperties::color");
namespace NRadEngine {
struct SInstanceModelCI {
public:
    unsigned __int64 dataidx = 0xffffffffffffffff;
    unsigned __int64 assetidx = 0xffffffffffffffff;
    ::NRadEngine::CColor4f color;
    ::NRadEngine::CGDynInstanceManager::SHandle insthandle;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SInstanceModelCI) == 64, "sizeof NRadEngine::SInstanceModelCI");
static_assert(offsetof(::NRadEngine::SInstanceModelCI, dataidx) == 0, "offsetof NRadEngine::SInstanceModelCI::dataidx");
static_assert(offsetof(::NRadEngine::SInstanceModelCI, assetidx) == 8, "offsetof NRadEngine::SInstanceModelCI::assetidx");
static_assert(offsetof(::NRadEngine::SInstanceModelCI, color) == 16, "offsetof NRadEngine::SInstanceModelCI::color");
static_assert(offsetof(::NRadEngine::SInstanceModelCI, insthandle) == 32, "offsetof NRadEngine::SInstanceModelCI::insthandle");
static_assert(offsetof(::NRadEngine::SInstanceModelCI, htransform) == 48, "offsetof NRadEngine::SInstanceModelCI::htransform");
namespace NRadEngine {
class CInstanceModelCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SLoadedAsset {
    public:
        ::NRadEngine::CSymbol64 assetid;
        unsigned int maxinstances = 0;
        unsigned int debugvis = 0;
    };
    const ::NRadEngine::CTableXT<::NRadEngine::SInstanceModelCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SInstanceModelCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::CInstanceModelCS::SLoadedAsset> loadedassets;
    unsigned int gamespacevisible;
    ::NRadEngine::SPad<4> pad_;
protected:
    static unsigned int FindLoadedAsset(const ::NRadEngine::CTable<::NRadEngine::CInstanceModelCS::SLoadedAsset> &, ::NRadEngine::CSymbol64, unsigned __int64 &);
    int InitInstanceModelCI(::NRadEngine::SInstanceModelCI &, const ::NRadEngine::SInstanceModelCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    void UpdateMT(unsigned int, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SInstanceModelCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CInstanceModelCS::Category_() && a1 == ::NRadEngine::CInstanceModelCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CInstanceModelCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CInstanceModelCS::MT *> &);
    ::NRadEngine::CInstanceModelCS * GetST();
    const ::NRadEngine::CInstanceModelCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CInstanceModelCS *> &);
    ::NRadEngine::CInstanceModelCS * UnsafeGetST();
    const ::NRadEngine::CInstanceModelCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SInstanceModelCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SInstanceModelCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SInstanceModelCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SInstanceModelCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SInstanceModelCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SInstanceModelCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SInstanceModelCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SInstanceModelCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SInstanceModelCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SInstanceModelCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SInstanceModelCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SInstanceModelCI>(components, a, id)) return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const
    {
        return GetComponentPropertiesDataT<SInstanceModelCD>(*static_cast<CTableXT<SInstanceModelCD::SProperties> *>(dest), destactor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SInstanceModelCD>(*(CTableXT<SInstanceModelCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SInstanceModelCD::SProperties> * p) { datatable = p; }
    CInstanceModelCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CInstanceModelCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    ::NRadEngine::CColor4f InstanceColor(::NRadEngine::SCompactPoolHandle) const;
    void SetInstanceColor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CColor4f);
    ::NRadEngine::CSymbol64 AssetName(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox LocalAABB(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox LoadedAssetLocalAABB(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetInstanceColor(SCompactPoolHandle a0, CColor4f a1) {
        CDeferredMethodQueue::SFunctor2<void, CInstanceModelCS, SCompactPoolHandle, CColor4f>::QueueMethod(__MethodQueue(), this, &CInstanceModelCS::SetInstanceColor, a0, a1);
    }
};
}
static_assert(sizeof(::NRadEngine::CInstanceModelCS) == 352, "sizeof NRadEngine::CInstanceModelCS");
static_assert(offsetof(::NRadEngine::CInstanceModelCS, datatable) == 168, "offsetof NRadEngine::CInstanceModelCS::datatable");
static_assert(offsetof(::NRadEngine::CInstanceModelCS, components) == 176, "offsetof NRadEngine::CInstanceModelCS::components");
static_assert(offsetof(::NRadEngine::CInstanceModelCS, loadedassets) == 288, "offsetof NRadEngine::CInstanceModelCS::loadedassets");
static_assert(offsetof(::NRadEngine::CInstanceModelCS, gamespacevisible) == 344, "offsetof NRadEngine::CInstanceModelCS::gamespacevisible");
static_assert(offsetof(::NRadEngine::CInstanceModelCS, pad_) == 348, "offsetof NRadEngine::CInstanceModelCS::pad_");
static_assert(sizeof(::NRadEngine::CInstanceModelCS::SLoadedAsset) == 16, "sizeof NRadEngine::CInstanceModelCS::SLoadedAsset");
static_assert(offsetof(::NRadEngine::CInstanceModelCS::SLoadedAsset, assetid) == 0, "offsetof NRadEngine::CInstanceModelCS::SLoadedAsset::assetid");
static_assert(offsetof(::NRadEngine::CInstanceModelCS::SLoadedAsset, maxinstances) == 8, "offsetof NRadEngine::CInstanceModelCS::SLoadedAsset::maxinstances");
static_assert(offsetof(::NRadEngine::CInstanceModelCS::SLoadedAsset, debugvis) == 12, "offsetof NRadEngine::CInstanceModelCS::SLoadedAsset::debugvis");
struct NRadEngine::CInstanceModelCS::MT : public ::NRadEngine::CInstanceModelCS {
public:
};
static_assert(sizeof(::NRadEngine::CInstanceModelCS::MT) == 352, "sizeof NRadEngine::CInstanceModelCS::MT");
#include "engine/libs/numerics/ccolor4f.h"
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
template <> void CTableXT<SInstanceModelCD::SProperties>::Grow(const SInstanceModelCD::SProperties *);

}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SInstanceModelCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(asset);
    RAD_INSPECT(color);
    return 0;
}
}

namespace NRadEngine {
inline CSymbol64 CInstanceModelCS::AssetName(SCompactPoolHandle component) const
{
    const unsigned __int64 dataidx = components.Get(component).dataidx;
    return (*datatable)[dataidx].asset;
}
}

namespace NRadEngine { inline CInstanceModelCS *CInstanceModelCS::GetST() { return GetSTInternal<CInstanceModelCS>(); } }

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "components/ctransformcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SInstanceModelCD::SProperties::ComponentType() { return RAD_SYM("InstanceModel"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SInstanceModelCD::SProperties::DefaultName() { return ::NRadEngine::SInstanceModelCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
