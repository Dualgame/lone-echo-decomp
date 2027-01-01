#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cobb.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14StickySurfaceCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14StickySurfaceCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14StickySurfaceCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickySurfaceCD) == 1, "sizeof NRadEngine::NRadGame::SR14StickySurfaceCD");
struct NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::COBB volume;
    ::NRadEngine::CSymbol64 category;
    unsigned int cylinderaxis;
    unsigned int cylinder;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(volume);
        RAD_INSPECT(category);
        RAD_INSPECT(cylinderaxis);
        RAD_INSPECT(cylinder);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties) == 88, "sizeof NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties, volume) == 32, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::volume");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties, category) == 72, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties, cylinderaxis) == 80, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::cylinderaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties, cylinder) == 84, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::cylinder");
namespace NRadEngine { namespace NRadGame {
struct SR14StickySurfaceCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> th;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickySurfaceCI) == 24, "sizeof NRadEngine::NRadGame::SR14StickySurfaceCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickySurfaceCI, th) == 8, "offsetof NRadEngine::NRadGame::SR14StickySurfaceCI::th");
namespace NRadEngine { namespace NRadGame {
class CR14StickySurfaceCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14StickySurfaceCI,::NRadEngine::SComponentID> components;
protected:
    int InitStickySurfaceCI(::NRadEngine::NRadGame::SR14StickySurfaceCI &, const ::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int InVolume(::NRadEngine::NRadGame::SR14StickySurfaceCI &, ::NRadEngine::C3Vector, unsigned int);
public:
    unsigned int InVolume(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StickySurfaceCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14StickySurfaceCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14StickySurfaceCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StickySurfaceCS::MT *> &);
    ::NRadEngine::NRadGame::CR14StickySurfaceCS * GetST();
    const ::NRadEngine::NRadGame::CR14StickySurfaceCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StickySurfaceCS *> &);
    ::NRadEngine::NRadGame::CR14StickySurfaceCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14StickySurfaceCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14StickySurfaceCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StickySurfaceCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StickySurfaceCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14StickySurfaceCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle h, EComponentEnableCategory category) { EnableComponentT<SR14StickySurfaceCI>(components, h, category); }
    virtual void DisableComponent(SCompactPoolHandle h, EComponentEnableCategory category) { DisableComponentT<SR14StickySurfaceCI>(components, h, category); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14StickySurfaceCD>(*(CTableXT<SR14StickySurfaceCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14StickySurfaceCD>(*(CTableXT<SR14StickySurfaceCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties> *a0) { datatable = a0; }
    CR14StickySurfaceCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14StickySurfaceCS();
    virtual int Initialize();
    virtual int Shutdown();
    ::NRadEngine::CSymbol64 StickyCategory(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SCompactPoolHandle InAnyVolume(::NRadEngine::C3Vector);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickySurfaceCS) == 288, "sizeof NRadEngine::NRadGame::CR14StickySurfaceCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StickySurfaceCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14StickySurfaceCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StickySurfaceCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14StickySurfaceCS::components");
struct NRadEngine::NRadGame::CR14StickySurfaceCS::MT : public ::NRadEngine::NRadGame::CR14StickySurfaceCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickySurfaceCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14StickySurfaceCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14StickySurfaceCS::CR14StickySurfaceCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14StickySurfaceCD::SProperties::SProperties() { category = ::NRadEngine::kEmptySymbol; cylinderaxis = 0; cylinder = 0; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14StickySurfaceCS::InVolume(SCompactPoolHandle component, C3Vector pos, unsigned int local) { return InVolume(components.Get(component), pos, local); }
inline CSymbol64 CR14StickySurfaceCS::StickyCategory(SCompactPoolHandle component) const { return (*datatable)[components.Get(component).dataidx].category; }
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14StickySurfaceCD::SProperties::ComponentType() { return RAD_SYM("R14StickySurface"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14StickySurfaceCS::~CR14StickySurfaceCS() {}
}}
