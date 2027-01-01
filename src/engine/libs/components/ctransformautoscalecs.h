#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct STransformAutoScaleCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CTransformAutoScaleCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct STransformAutoScaleCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::STransformAutoScaleCD) == 1, "sizeof NRadEngine::STransformAutoScaleCD");
struct NRadEngine::STransformAutoScaleCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 transformname;
    float minscreenpercentage;
    float maxscreenpercentage;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(transformname);
        RAD_INSPECT(minscreenpercentage);
        RAD_INSPECT(maxscreenpercentage);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::STransformAutoScaleCD::SProperties) == 48, "sizeof NRadEngine::STransformAutoScaleCD::SProperties");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCD::SProperties, transformname) == 32, "offsetof NRadEngine::STransformAutoScaleCD::SProperties::transformname");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCD::SProperties, minscreenpercentage) == 40, "offsetof NRadEngine::STransformAutoScaleCD::SProperties::minscreenpercentage");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCD::SProperties, maxscreenpercentage) == 44, "offsetof NRadEngine::STransformAutoScaleCD::SProperties::maxscreenpercentage");
namespace NRadEngine {
struct STransformAutoScaleCI {
public:
    ::NRadEngine::SCompactPoolHandle htransf;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 dataidx;
};
}
static_assert(sizeof(::NRadEngine::STransformAutoScaleCI) == 16, "sizeof NRadEngine::STransformAutoScaleCI");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCI, htransf) == 0, "offsetof NRadEngine::STransformAutoScaleCI::htransf");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCI, pad) == 4, "offsetof NRadEngine::STransformAutoScaleCI::pad");
static_assert(offsetof(::NRadEngine::STransformAutoScaleCI, dataidx) == 8, "offsetof NRadEngine::STransformAutoScaleCI::dataidx");
namespace NRadEngine {
class CTransformAutoScaleCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::STransformAutoScaleCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::STransformAutoScaleCI,::NRadEngine::SComponentID> components;
protected:
    int InitTransformAutoScaleCI(::NRadEngine::STransformAutoScaleCI &, const ::NRadEngine::STransformAutoScaleCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::STransformAutoScaleCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CTransformAutoScaleCS::Category_() && a1 == ::NRadEngine::CTransformAutoScaleCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CTransformAutoScaleCS::MT * GetMT();
    const ::NRadEngine::CTransformAutoScaleCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CTransformAutoScaleCS::MT *> &);
    ::NRadEngine::CTransformAutoScaleCS * GetST();
    const ::NRadEngine::CTransformAutoScaleCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CTransformAutoScaleCS *> &);
    ::NRadEngine::CTransformAutoScaleCS * UnsafeGetST();
    const ::NRadEngine::CTransformAutoScaleCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<STransformAutoScaleCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STransformAutoScaleCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STransformAutoScaleCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<STransformAutoScaleCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<STransformAutoScaleCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<STransformAutoScaleCD>(*(CTableXT<STransformAutoScaleCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<STransformAutoScaleCD>(*(CTableXT<STransformAutoScaleCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::STransformAutoScaleCD::SProperties> *a0) { datatable = a0; }
    CTransformAutoScaleCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CTransformAutoScaleCS();
    void Update();
    virtual int Initialize();
    virtual int Shutdown();
};
}
static_assert(sizeof(::NRadEngine::CTransformAutoScaleCS) == 288, "sizeof NRadEngine::CTransformAutoScaleCS");
static_assert(offsetof(::NRadEngine::CTransformAutoScaleCS, datatable) == 168, "offsetof NRadEngine::CTransformAutoScaleCS::datatable");
static_assert(offsetof(::NRadEngine::CTransformAutoScaleCS, components) == 176, "offsetof NRadEngine::CTransformAutoScaleCS::components");
struct NRadEngine::CTransformAutoScaleCS::MT : public ::NRadEngine::CTransformAutoScaleCS {
public:
};
static_assert(sizeof(::NRadEngine::CTransformAutoScaleCS::MT) == 288, "sizeof NRadEngine::CTransformAutoScaleCS::MT");
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline STransformAutoScaleCD::SProperties::SProperties() : minscreenpercentage(0.0f), maxscreenpercentage(1.0f) {}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::STransformAutoScaleCD::SProperties::ComponentType() { return RAD_SYM("TransformAutoScale"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
