#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SActorLODCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CActorLODCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SActorLODCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SActorLODCD) == 1, "sizeof NRadEngine::SActorLODCD");
struct NRadEngine::SActorLODCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SActorLODCD::SProperties) == 32, "sizeof NRadEngine::SActorLODCD::SProperties");
namespace NRadEngine {
struct SActorLODCI {
public:
    unsigned __int64 dataidx;
    unsigned int enabledbylod = 0;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SActorLODCI) == 16, "sizeof NRadEngine::SActorLODCI");
static_assert(offsetof(::NRadEngine::SActorLODCI, dataidx) == 0, "offsetof NRadEngine::SActorLODCI::dataidx");
static_assert(offsetof(::NRadEngine::SActorLODCI, enabledbylod) == 8, "offsetof NRadEngine::SActorLODCI::enabledbylod");
static_assert(offsetof(::NRadEngine::SActorLODCI, pad_) == 12, "offsetof NRadEngine::SActorLODCI::pad_");
namespace NRadEngine {
class CActorLODCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SActorLODCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SActorLODCI,::NRadEngine::SComponentID> components;
protected:
    int InitActorLODCI(::NRadEngine::SActorLODCI &, const ::NRadEngine::SActorLODCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void UpdateMT(unsigned int, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SActorLODCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CActorLODCS::Category_() && a1 == ::NRadEngine::CActorLODCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CActorLODCS::MT * GetMT();
    const ::NRadEngine::CActorLODCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CActorLODCS::MT *> &);
    ::NRadEngine::CActorLODCS * GetST();
    const ::NRadEngine::CActorLODCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CActorLODCS *> &);
    ::NRadEngine::CActorLODCS * UnsafeGetST();
    const ::NRadEngine::CActorLODCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SActorLODCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SActorLODCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SActorLODCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SActorLODCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SActorLODCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SActorLODCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SActorLODCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SActorLODCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SActorLODCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SActorLODCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SActorLODCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SActorLODCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SActorLODCD>(*(CTableXT<SActorLODCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SActorLODCD>(*(CTableXT<SActorLODCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SActorLODCD::SProperties> * p) { datatable = p; }
    CActorLODCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CActorLODCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}
static_assert(sizeof(::NRadEngine::CActorLODCS) == 288, "sizeof NRadEngine::CActorLODCS");
static_assert(offsetof(::NRadEngine::CActorLODCS, datatable) == 168, "offsetof NRadEngine::CActorLODCS::datatable");
static_assert(offsetof(::NRadEngine::CActorLODCS, components) == 176, "offsetof NRadEngine::CActorLODCS::components");
struct NRadEngine::CActorLODCS::MT : public ::NRadEngine::CActorLODCS {
public:
};
static_assert(sizeof(::NRadEngine::CActorLODCS::MT) == 288, "sizeof NRadEngine::CActorLODCS::MT");
namespace NRadEngine {
}

namespace NRadEngine {
inline SActorLODCD::SProperties::SProperties() {}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SActorLODCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "HighPropDensityModeOnly");
    return 0;
}
}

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

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SActorLODCD::SProperties::ComponentType() { return RAD_SYM("ActorLOD"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
