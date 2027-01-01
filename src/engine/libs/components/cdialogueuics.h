#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CDialogueSceneCS; }
namespace NRadEngine { struct SDialogueUICI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CDialogueUICS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SDialogueUICD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SDialogueUICD) == 1, "sizeof NRadEngine::SDialogueUICD");
struct NRadEngine::SDialogueUICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SDialogueUICD::SProperties) == 32, "sizeof NRadEngine::SDialogueUICD::SProperties");
namespace NRadEngine {
struct SDialogueUICI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CDialogueSceneCS> hdialogue;
};
}
static_assert(sizeof(::NRadEngine::SDialogueUICI) == 24, "sizeof NRadEngine::SDialogueUICI");
static_assert(offsetof(::NRadEngine::SDialogueUICI, dataidx) == 0, "offsetof NRadEngine::SDialogueUICI::dataidx");
static_assert(offsetof(::NRadEngine::SDialogueUICI, hdialogue) == 8, "offsetof NRadEngine::SDialogueUICI::hdialogue");
namespace NRadEngine {
class CDialogueUICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SDialogueUICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SDialogueUICI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CDialogueSceneCS::MT * dcs;
protected:
    int InitDialogueCI(::NRadEngine::SDialogueUICI &, const ::NRadEngine::SDialogueUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SDialogueUICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogueUICS::Category_() && a1 == ::NRadEngine::CDialogueUICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CDialogueUICS::MT * GetMT();
    const ::NRadEngine::CDialogueUICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CDialogueUICS::MT *> &);
    ::NRadEngine::CDialogueUICS * GetST();
    const ::NRadEngine::CDialogueUICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CDialogueUICS *> &);
    ::NRadEngine::CDialogueUICS * UnsafeGetST();
    const ::NRadEngine::CDialogueUICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SDialogueUICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SDialogueUICD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SDialogueUICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogueUICD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogueUICD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SDialogueUICD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SDialogueUICI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SDialogueUICD>(*(CTableXT<SDialogueUICD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SDialogueUICD>(*(CTableXT<SDialogueUICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SDialogueUICD::SProperties> * p) { datatable = p; }
    CDialogueUICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CDialogueUICS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}
static_assert(sizeof(::NRadEngine::CDialogueUICS) == 296, "sizeof NRadEngine::CDialogueUICS");
static_assert(offsetof(::NRadEngine::CDialogueUICS, datatable) == 168, "offsetof NRadEngine::CDialogueUICS::datatable");
static_assert(offsetof(::NRadEngine::CDialogueUICS, components) == 176, "offsetof NRadEngine::CDialogueUICS::components");
static_assert(offsetof(::NRadEngine::CDialogueUICS, dcs) == 288, "offsetof NRadEngine::CDialogueUICS::dcs");
struct NRadEngine::CDialogueUICS::MT : public ::NRadEngine::CDialogueUICS {
public:
};
static_assert(sizeof(::NRadEngine::CDialogueUICS::MT) == 296, "sizeof NRadEngine::CDialogueUICS::MT");
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SDialogueUICD::SProperties::SProperties() {}
}
namespace NRadEngine {
template <class I> int SDialogueUICD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline int CDialogueUICS::InitDialogueCI(::NRadEngine::SDialogueUICI & ci, const ::NRadEngine::SDialogueUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SDialogueUICD::SProperties::ComponentType() { return RAD_SYM("ncaDialogueUI"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
