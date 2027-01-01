#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14AtmosphereChangeCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14AtmosphereChangeCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14AtmosphereChangeCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AtmosphereChangeCD) == 1, "sizeof NRadEngine::NRadGame::SR14AtmosphereChangeCD");
struct NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::COBB> actorvolumes;
    unsigned int startinatmosphere;
    ::NRadEngine::SPad<4> pad_;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties) == 96, "sizeof NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties, actorvolumes) == 32, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties::actorvolumes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties, startinatmosphere) == 88, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties::startinatmosphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties, pad_) == 92, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14AtmosphereChangeCI {
public:
    ::NRadEngine::CTableXT<::NRadEngine::CPhTarget> targets;
    ::NRadEngine::CPhTarget phtarget;
    unsigned __int64 phcallback = 0xffffffffffffffff;
    unsigned int inatmosphere;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI) == 96, "sizeof NRadEngine::NRadGame::SR14AtmosphereChangeCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI, targets) == 0, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCI::targets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI, phtarget) == 56, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCI::phtarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI, phcallback) == 80, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCI::phcallback");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI, inatmosphere) == 88, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCI::inatmosphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AtmosphereChangeCI, pad_) == 92, "offsetof NRadEngine::NRadGame::SR14AtmosphereChangeCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14AtmosphereChangeCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14AtmosphereChangeCI,::NRadEngine::SComponentID> components;
protected:
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    int InitAtmosphereChangeCI(::NRadEngine::NRadGame::SR14AtmosphereChangeCI &, const ::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    static unsigned int PhysEventCB(const ::NRadEngine::SPhRegionEventRecord &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14AtmosphereChangeCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14AtmosphereChangeCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14AtmosphereChangeCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AtmosphereChangeCS::MT *> &);
    ::NRadEngine::NRadGame::CR14AtmosphereChangeCS * GetST();
    const ::NRadEngine::NRadGame::CR14AtmosphereChangeCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14AtmosphereChangeCS *> &);
    ::NRadEngine::NRadGame::CR14AtmosphereChangeCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14AtmosphereChangeCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14AtmosphereChangeCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AtmosphereChangeCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AtmosphereChangeCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14AtmosphereChangeCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14AtmosphereChangeCD, 0>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SCompactPoolHandle AnyComponent(::NRadEngine::SActor) const;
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14AtmosphereChangeCD>(*(CTableXT<SR14AtmosphereChangeCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14AtmosphereChangeCD>(*(CTableXT<SR14AtmosphereChangeCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties> *a0) { datatable = a0; }
    CR14AtmosphereChangeCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14AtmosphereChangeCS();
    virtual int Initialize();
    virtual int Shutdown();
    void SetInAtmosphere(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetInAtmosphere(SCompactPoolHandle h, unsigned int f) {
        CDeferredMethodQueue::SFunctor2<void,CR14AtmosphereChangeCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14AtmosphereChangeCS::SetInAtmosphere, h, f);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AtmosphereChangeCS) == 288, "sizeof NRadEngine::NRadGame::CR14AtmosphereChangeCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AtmosphereChangeCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14AtmosphereChangeCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14AtmosphereChangeCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14AtmosphereChangeCS::components");
struct NRadEngine::NRadGame::CR14AtmosphereChangeCS::MT : public ::NRadEngine::NRadGame::CR14AtmosphereChangeCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14AtmosphereChangeCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14AtmosphereChangeCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14AtmosphereChangeCS::CR14AtmosphereChangeCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14AtmosphereChangeCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(actorvolumes, "actorvolumes");
    RAD_INSPECT(startinatmosphere);
    RAD_INSPECT(pad_);
    return 0;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cobb.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14AtmosphereChangeCD::SProperties::ComponentType() { return RAD_SYM("R14AtmosphereChange"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14AtmosphereChangeCS::~CR14AtmosphereChangeCS() {}
}}
