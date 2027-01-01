#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SComponentLODZoneCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CComponentLODZoneCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
struct SComponentLODZoneCD {
public:
    struct SProperties;
    struct SShape;
    struct SAffectedComponentType;
};
}
static_assert(sizeof(::NRadEngine::SComponentLODZoneCD) == 1, "sizeof NRadEngine::SComponentLODZoneCD");
struct NRadEngine::SComponentLODZoneCD::SAffectedComponentType {
public:
    ::NRadEngine::CSymbol64 componenttype;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SComponentLODZoneCD::SAffectedComponentType) == 8, "sizeof NRadEngine::SComponentLODZoneCD::SAffectedComponentType");
static_assert(offsetof(::NRadEngine::SComponentLODZoneCD::SAffectedComponentType, componenttype) == 0, "offsetof NRadEngine::SComponentLODZoneCD::SAffectedComponentType::componenttype");
struct NRadEngine::SComponentLODZoneCD::SShape {
public:
    ::NRadEngine::CncaConnection shape;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SComponentLODZoneCD::SShape) == 16, "sizeof NRadEngine::SComponentLODZoneCD::SShape");
static_assert(offsetof(::NRadEngine::SComponentLODZoneCD::SShape, shape) == 0, "offsetof NRadEngine::SComponentLODZoneCD::SShape::shape");
struct NRadEngine::SComponentLODZoneCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::SComponentLODZoneCD::SAffectedComponentType> affectedcomponenttypes;
    ::NRadEngine::CTable<::NRadEngine::SComponentLODZoneCD::SShape> shapes;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SComponentLODZoneCD::SProperties) == 144, "sizeof NRadEngine::SComponentLODZoneCD::SProperties");
static_assert(offsetof(::NRadEngine::SComponentLODZoneCD::SProperties, affectedcomponenttypes) == 32, "offsetof NRadEngine::SComponentLODZoneCD::SProperties::affectedcomponenttypes");
static_assert(offsetof(::NRadEngine::SComponentLODZoneCD::SProperties, shapes) == 88, "offsetof NRadEngine::SComponentLODZoneCD::SProperties::shapes");
namespace NRadEngine {
struct SComponentLODZoneCI {
public:
    unsigned __int64 dataidx;
};
}
static_assert(sizeof(::NRadEngine::SComponentLODZoneCI) == 8, "sizeof NRadEngine::SComponentLODZoneCI");
static_assert(offsetof(::NRadEngine::SComponentLODZoneCI, dataidx) == 0, "offsetof NRadEngine::SComponentLODZoneCI::dataidx");
namespace NRadEngine {
class CComponentLODZoneCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SComponentLODZoneCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SComponentLODZoneCI,::NRadEngine::SComponentID> components;
protected:
    int InitComponentLODZoneCI(::NRadEngine::SComponentLODZoneCI &, const ::NRadEngine::SComponentLODZoneCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SComponentLODZoneCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CComponentLODZoneCS::Category_() && a1 == ::NRadEngine::CComponentLODZoneCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CComponentLODZoneCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CComponentLODZoneCS::MT *> &);
    ::NRadEngine::CComponentLODZoneCS * GetST();
    const ::NRadEngine::CComponentLODZoneCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CComponentLODZoneCS *> &);
    ::NRadEngine::CComponentLODZoneCS * UnsafeGetST();
    const ::NRadEngine::CComponentLODZoneCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SComponentLODZoneCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODZoneCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODZoneCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODZoneCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SComponentLODZoneCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SComponentLODZoneCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SComponentLODZoneCD>(*(CTableXT<SComponentLODZoneCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SComponentLODZoneCD>(*(CTableXT<SComponentLODZoneCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SComponentLODZoneCD::SProperties> * p) { datatable = p; }
    CComponentLODZoneCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CComponentLODZoneCS();
    virtual int Initialize();
    virtual int Shutdown();
    ::NRadEngine::SCompactPoolHandle FindZone(::NRadEngine::C3Vector);
    unsigned int IsWithinZone(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    unsigned int ZoneAffectsComponentType(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CComponentLODZoneCS) == 288, "sizeof NRadEngine::CComponentLODZoneCS");
static_assert(offsetof(::NRadEngine::CComponentLODZoneCS, datatable) == 168, "offsetof NRadEngine::CComponentLODZoneCS::datatable");
static_assert(offsetof(::NRadEngine::CComponentLODZoneCS, components) == 176, "offsetof NRadEngine::CComponentLODZoneCS::components");
struct NRadEngine::CComponentLODZoneCS::MT : public ::NRadEngine::CComponentLODZoneCS {
public:
};
static_assert(sizeof(::NRadEngine::CComponentLODZoneCS::MT) == 288, "sizeof NRadEngine::CComponentLODZoneCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SComponentLODZoneCD::SAffectedComponentType::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(componenttype);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SComponentLODZoneCD::SShape::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(shape);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SComponentLODZoneCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "ApplyToAllComponentTypes");
    RAD_INSPECT_TABLE(affectedcomponenttypes, "affectedcomponenttypes");
    RAD_INSPECT_TABLE(shapes, "shapes");
    return 0;
}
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
inline NRadEngine::SComponentLODZoneCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SComponentLODZoneCD::SProperties::ComponentType() { return RAD_SYM("ComponentLODZone"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
