#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SBillboardCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CBillboardCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SBillboardCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SBillboardCD) == 1, "sizeof NRadEngine::SBillboardCD");
struct NRadEngine::SBillboardCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int UseYaw() const;
    unsigned int UsePitch() const;
    unsigned int UseRoll() const;
    unsigned int ViewOriented() const;
    unsigned int LocalSpace() const;
    ::NRadEngine::CSymbol64 transformname;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT_FLAG(flags, 0x2u, "UseYaw");
        RAD_INSPECT_FLAG(flags, 0x4u, "UsePitch");
        RAD_INSPECT_FLAG(flags, 0x8u, "UseRoll");
        RAD_INSPECT_FLAG(flags, 0x10u, "ViewOriented");
        RAD_INSPECT_FLAG(flags, 0x20u, "LocalSpace");
        RAD_INSPECT(transformname);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SBillboardCD::SProperties) == 40, "sizeof NRadEngine::SBillboardCD::SProperties");
static_assert(offsetof(::NRadEngine::SBillboardCD::SProperties, transformname) == 32, "offsetof NRadEngine::SBillboardCD::SProperties::transformname");
namespace NRadEngine {
struct SBillboardCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SCompactPoolHandle htransf;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SBillboardCI) == 16, "sizeof NRadEngine::SBillboardCI");
static_assert(offsetof(::NRadEngine::SBillboardCI, dataidx) == 0, "offsetof NRadEngine::SBillboardCI::dataidx");
static_assert(offsetof(::NRadEngine::SBillboardCI, flags) == 8, "offsetof NRadEngine::SBillboardCI::flags");
static_assert(offsetof(::NRadEngine::SBillboardCI, htransf) == 12, "offsetof NRadEngine::SBillboardCI::htransf");
namespace NRadEngine {
class CBillboardCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SBillboardCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SBillboardCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTransformCS::MT * tcs;
    ::NRadEngine::CTransfQ camxf;
    ::NRadEngine::C3Vector camup;
    ::NRadEngine::SPad<4> pad_;
protected:
    int InitBillboardCI(::NRadEngine::SBillboardCI &, const ::NRadEngine::SBillboardCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void UpdateBillboardMT(unsigned int, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SBillboardCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CBillboardCS::Category_() && a1 == ::NRadEngine::CBillboardCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CBillboardCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CBillboardCS::MT *> &);
    ::NRadEngine::CBillboardCS * GetST();
    const ::NRadEngine::CBillboardCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CBillboardCS *> &);
    ::NRadEngine::CBillboardCS * UnsafeGetST();
    const ::NRadEngine::CBillboardCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SBillboardCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SBillboardCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SBillboardCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SBillboardCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SBillboardCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SBillboardCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SBillboardCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SBillboardCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SBillboardCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SBillboardCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SBillboardCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SBillboardCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SBillboardCD>(*(CTableXT<SBillboardCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SBillboardCD>(*(CTableXT<SBillboardCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SBillboardCD::SProperties> *a0) { datatable = a0; }
    CBillboardCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CBillboardCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void SetLocalSpace(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetViewOriented(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetUseYaw(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetUsePitch(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetUseRoll(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int LocalSpace(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ViewOriented(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UseYaw(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UsePitch(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UseRoll(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetLocalSpace(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetViewOriented(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetUseYaw(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetUsePitch(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetUseRoll(::NRadEngine::SCompactPoolHandle, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CBillboardCS) == 344, "sizeof NRadEngine::CBillboardCS");
static_assert(offsetof(::NRadEngine::CBillboardCS, datatable) == 168, "offsetof NRadEngine::CBillboardCS::datatable");
static_assert(offsetof(::NRadEngine::CBillboardCS, components) == 176, "offsetof NRadEngine::CBillboardCS::components");
static_assert(offsetof(::NRadEngine::CBillboardCS, tcs) == 288, "offsetof NRadEngine::CBillboardCS::tcs");
static_assert(offsetof(::NRadEngine::CBillboardCS, camxf) == 296, "offsetof NRadEngine::CBillboardCS::camxf");
static_assert(offsetof(::NRadEngine::CBillboardCS, camup) == 328, "offsetof NRadEngine::CBillboardCS::camup");
static_assert(offsetof(::NRadEngine::CBillboardCS, pad_) == 340, "offsetof NRadEngine::CBillboardCS::pad_");
struct NRadEngine::CBillboardCS::MT : public ::NRadEngine::CBillboardCS {
public:
};
static_assert(sizeof(::NRadEngine::CBillboardCS::MT) == 344, "sizeof NRadEngine::CBillboardCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
inline SBillboardCD::SProperties::SProperties() {}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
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
inline ::NRadEngine::CSymbol64 NRadEngine::SBillboardCD::SProperties::ComponentType() { return RAD_SYM("Billboard"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SBillboardCD::SProperties::DefaultName() { return ::NRadEngine::SBillboardCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
