#pragma once

#include "engine/libs/components/ccomponentlodzonecs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SComponentLODCI; }
namespace NRadEngine { struct CComponentSystemMT; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CComponentLODCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SComponentLODCD {
public:
    struct SProperties;
    struct SLODEntry;
};
}
static_assert(sizeof(::NRadEngine::SComponentLODCD) == 1, "sizeof NRadEngine::SComponentLODCD");
struct NRadEngine::SComponentLODCD::SLODEntry {
public:
    ::NRadEngine::CncaConnection actor;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 componenttype;
    ::NRadEngine::CSymbol64 sceneset;
    unsigned int lowrange;
    unsigned int highrange;
    float customlowdist;
    float customhighdist;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(componentname);
        RAD_INSPECT(componenttype);
        RAD_INSPECT(sceneset);
        RAD_INSPECT(lowrange);
        RAD_INSPECT(highrange);
        RAD_INSPECT(customlowdist);
        RAD_INSPECT(customhighdist);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SComponentLODCD::SLODEntry) == 56, "sizeof NRadEngine::SComponentLODCD::SLODEntry");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, actor) == 0, "offsetof NRadEngine::SComponentLODCD::SLODEntry::actor");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, componentname) == 16, "offsetof NRadEngine::SComponentLODCD::SLODEntry::componentname");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, componenttype) == 24, "offsetof NRadEngine::SComponentLODCD::SLODEntry::componenttype");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, sceneset) == 32, "offsetof NRadEngine::SComponentLODCD::SLODEntry::sceneset");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, lowrange) == 40, "offsetof NRadEngine::SComponentLODCD::SLODEntry::lowrange");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, highrange) == 44, "offsetof NRadEngine::SComponentLODCD::SLODEntry::highrange");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, customlowdist) == 48, "offsetof NRadEngine::SComponentLODCD::SLODEntry::customlowdist");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SLODEntry, customhighdist) == 52, "offsetof NRadEngine::SComponentLODCD::SLODEntry::customhighdist");
struct NRadEngine::SComponentLODCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::SComponentLODCD::SLODEntry> lodentries;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SComponentLODCD::SProperties) == 88, "sizeof NRadEngine::SComponentLODCD::SProperties");
static_assert(offsetof(::NRadEngine::SComponentLODCD::SProperties, lodentries) == 32, "offsetof NRadEngine::SComponentLODCD::SProperties::lodentries");
namespace NRadEngine {
struct SComponentLODCI {
public:
    struct SLODEntry;
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle targettransf;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::SComponentLODCI::SLODEntry> lodentries;
    ::NRadEngine::CTable<::NRadEngine::SComponentLODCI::SLODEntry> scenesetlodentries;
    void Transfer(SComponentLODCI &rhs) {
        dataidx = rhs.dataidx;
        targettransf = rhs.targettransf;
        lodentries.Transfer(rhs.lodentries);
        scenesetlodentries.Transfer(rhs.scenesetlodentries);
    }
};
}
static_assert(sizeof(::NRadEngine::SComponentLODCI) == 128, "sizeof NRadEngine::SComponentLODCI");
static_assert(offsetof(::NRadEngine::SComponentLODCI, dataidx) == 0, "offsetof NRadEngine::SComponentLODCI::dataidx");
static_assert(offsetof(::NRadEngine::SComponentLODCI, targettransf) == 8, "offsetof NRadEngine::SComponentLODCI::targettransf");
static_assert(offsetof(::NRadEngine::SComponentLODCI, pad_) == 12, "offsetof NRadEngine::SComponentLODCI::pad_");
static_assert(offsetof(::NRadEngine::SComponentLODCI, lodentries) == 16, "offsetof NRadEngine::SComponentLODCI::lodentries");
static_assert(offsetof(::NRadEngine::SComponentLODCI, scenesetlodentries) == 72, "offsetof NRadEngine::SComponentLODCI::scenesetlodentries");
struct NRadEngine::SComponentLODCI::SLODEntry {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentSystemMT * targetcs;
    ::NRadEngine::SCompactPoolHandle targetcomp;
    unsigned int sceneset;
    ::NRadEngine::CRange enabledrangesq;
};
static_assert(sizeof(::NRadEngine::SComponentLODCI::SLODEntry) == 32, "sizeof NRadEngine::SComponentLODCI::SLODEntry");
static_assert(offsetof(::NRadEngine::SComponentLODCI::SLODEntry, dataidx) == 0, "offsetof NRadEngine::SComponentLODCI::SLODEntry::dataidx");
static_assert(offsetof(::NRadEngine::SComponentLODCI::SLODEntry, targetcs) == 8, "offsetof NRadEngine::SComponentLODCI::SLODEntry::targetcs");
static_assert(offsetof(::NRadEngine::SComponentLODCI::SLODEntry, targetcomp) == 16, "offsetof NRadEngine::SComponentLODCI::SLODEntry::targetcomp");
static_assert(offsetof(::NRadEngine::SComponentLODCI::SLODEntry, sceneset) == 20, "offsetof NRadEngine::SComponentLODCI::SLODEntry::sceneset");
static_assert(offsetof(::NRadEngine::SComponentLODCI::SLODEntry, enabledrangesq) == 24, "offsetof NRadEngine::SComponentLODCI::SLODEntry::enabledrangesq");
namespace NRadEngine {
class CComponentLODCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SComponentLODCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SComponentLODCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTransformCS::MT * transfcs;
    ::NRadEngine::CComponentLODZoneCS::MT * lodzonecs;
    float categorydists[7];
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTransfQ camxf;
protected:
    int InitComponentLODCI(::NRadEngine::SComponentLODCI &, const ::NRadEngine::SComponentLODCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    void UpdateMT(unsigned int, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SComponentLODCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CComponentLODCS::Category_() && a1 == ::NRadEngine::CComponentLODCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CComponentLODCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CComponentLODCS::MT *> &);
    ::NRadEngine::CComponentLODCS * GetST();
    const ::NRadEngine::CComponentLODCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CComponentLODCS *> &);
    ::NRadEngine::CComponentLODCS * UnsafeGetST();
    const ::NRadEngine::CComponentLODCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SComponentLODCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SComponentLODCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SComponentLODCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SComponentLODCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SComponentLODCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SComponentLODCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SComponentLODCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SComponentLODCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SComponentLODCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SComponentLODCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SComponentLODCD>(*(CTableXT<SComponentLODCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SComponentLODCD>(*(CTableXT<SComponentLODCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SComponentLODCD::SProperties> * p) { datatable = p; }
    CComponentLODCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CComponentLODCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}
static_assert(sizeof(::NRadEngine::CComponentLODCS) == 368, "sizeof NRadEngine::CComponentLODCS");
static_assert(offsetof(::NRadEngine::CComponentLODCS, datatable) == 168, "offsetof NRadEngine::CComponentLODCS::datatable");
static_assert(offsetof(::NRadEngine::CComponentLODCS, components) == 176, "offsetof NRadEngine::CComponentLODCS::components");
static_assert(offsetof(::NRadEngine::CComponentLODCS, transfcs) == 288, "offsetof NRadEngine::CComponentLODCS::transfcs");
static_assert(offsetof(::NRadEngine::CComponentLODCS, lodzonecs) == 296, "offsetof NRadEngine::CComponentLODCS::lodzonecs");
static_assert(offsetof(::NRadEngine::CComponentLODCS, categorydists) == 304, "offsetof NRadEngine::CComponentLODCS::categorydists");
static_assert(offsetof(::NRadEngine::CComponentLODCS, pad_) == 332, "offsetof NRadEngine::CComponentLODCS::pad_");
static_assert(offsetof(::NRadEngine::CComponentLODCS, camxf) == 336, "offsetof NRadEngine::CComponentLODCS::camxf");
struct NRadEngine::CComponentLODCS::MT : public ::NRadEngine::CComponentLODCS {
public:
};
static_assert(sizeof(::NRadEngine::CComponentLODCS::MT) == 368, "sizeof NRadEngine::CComponentLODCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SComponentLODCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(lodentries, "lodentries");
    return 0;
}
}

namespace NRadEngine {
inline CComponentLODCS *CComponentLODCS::GetST() { return GetSTInternal<CComponentLODCS>(); }
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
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

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SComponentLODCD::SProperties::ComponentType() { return RAD_SYM("ComponentLOD"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SComponentLODCD::SProperties::DefaultName() { return ::NRadEngine::SComponentLODCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
