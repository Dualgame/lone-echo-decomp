#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SForceFieldCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CForceFieldCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SForceFieldCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SForceFieldCD) == 1, "sizeof NRadEngine::SForceFieldCD");
struct NRadEngine::SForceFieldCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 fieldtype;
    ::NRadEngine::CSphere from;
    ::NRadEngine::CSphere to;
    float strength;
    float decay;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SForceFieldCD::SProperties) == 80, "sizeof NRadEngine::SForceFieldCD::SProperties");
static_assert(offsetof(::NRadEngine::SForceFieldCD::SProperties, fieldtype) == 32, "offsetof NRadEngine::SForceFieldCD::SProperties::fieldtype");
static_assert(offsetof(::NRadEngine::SForceFieldCD::SProperties, from) == 40, "offsetof NRadEngine::SForceFieldCD::SProperties::from");
static_assert(offsetof(::NRadEngine::SForceFieldCD::SProperties, to) == 56, "offsetof NRadEngine::SForceFieldCD::SProperties::to");
static_assert(offsetof(::NRadEngine::SForceFieldCD::SProperties, strength) == 72, "offsetof NRadEngine::SForceFieldCD::SProperties::strength");
static_assert(offsetof(::NRadEngine::SForceFieldCD::SProperties, decay) == 76, "offsetof NRadEngine::SForceFieldCD::SProperties::decay");
namespace NRadEngine {
struct SForceFieldCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CPhId forcefieldid;
    ::NRadEngine::SCompactPoolHandle th;
};
}
static_assert(sizeof(::NRadEngine::SForceFieldCI) == 16, "sizeof NRadEngine::SForceFieldCI");
static_assert(offsetof(::NRadEngine::SForceFieldCI, dataidx) == 0, "offsetof NRadEngine::SForceFieldCI::dataidx");
static_assert(offsetof(::NRadEngine::SForceFieldCI, forcefieldid) == 8, "offsetof NRadEngine::SForceFieldCI::forcefieldid");
static_assert(offsetof(::NRadEngine::SForceFieldCI, th) == 12, "offsetof NRadEngine::SForceFieldCI::th");
namespace NRadEngine {
class CForceFieldCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SForceFieldCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SForceFieldCI,::NRadEngine::SComponentID> components;
protected:
    int InitForceFieldCI(::NRadEngine::SForceFieldCI &, const ::NRadEngine::SForceFieldCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SForceFieldCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CForceFieldCS::Category_() && a1 == ::NRadEngine::CForceFieldCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CForceFieldCS::MT * GetMT();
    const ::NRadEngine::CForceFieldCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CForceFieldCS::MT *> &);
    ::NRadEngine::CForceFieldCS * GetST();
    const ::NRadEngine::CForceFieldCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CForceFieldCS *> &);
    ::NRadEngine::CForceFieldCS * UnsafeGetST();
    const ::NRadEngine::CForceFieldCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SForceFieldCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SForceFieldCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SForceFieldCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SForceFieldCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SForceFieldCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SForceFieldCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SForceFieldCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SForceFieldCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SForceFieldCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SForceFieldCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SForceFieldCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SForceFieldCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SForceFieldCD>(*(CTableXT<SForceFieldCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SForceFieldCD>(*(CTableXT<SForceFieldCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SForceFieldCD::SProperties> * p) { datatable = p; }
    CForceFieldCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CForceFieldCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}
static_assert(sizeof(::NRadEngine::CForceFieldCS) == 288, "sizeof NRadEngine::CForceFieldCS");
static_assert(offsetof(::NRadEngine::CForceFieldCS, datatable) == 168, "offsetof NRadEngine::CForceFieldCS::datatable");
static_assert(offsetof(::NRadEngine::CForceFieldCS, components) == 176, "offsetof NRadEngine::CForceFieldCS::components");
struct NRadEngine::CForceFieldCS::MT : public ::NRadEngine::CForceFieldCS {
public:
};
static_assert(sizeof(::NRadEngine::CForceFieldCS::MT) == 288, "sizeof NRadEngine::CForceFieldCS::MT");
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SForceFieldCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(fieldtype);
    RAD_INSPECT(from);
    RAD_INSPECT(to);
    RAD_INSPECT(strength);
    RAD_INSPECT(decay);
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "ExcludeOwnPhysics");
    return 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SForceFieldCD::SProperties::SProperties() : fieldtype(::NRadEngine::CSymbol64((__int64)-1)), strength(1.0f), decay(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SForceFieldCD::SProperties::ComponentType() { return RAD_SYM("ncaForceField"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SForceFieldCD::SProperties::DefaultName() { return ::NRadEngine::SForceFieldCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
