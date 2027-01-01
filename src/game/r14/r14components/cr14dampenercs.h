#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14DampenerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14DampenerCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14DampenerCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DampenerCD) == 1, "sizeof NRadEngine::NRadGame::SR14DampenerCD");
struct NRadEngine::NRadGame::SR14DampenerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float lineardecel;
    float angulardecel;
    float conditionaldampeningoffscreentime;
    float conditionaldampeningdistance;
    float conditionallineardecel;
    float conditionalangulardecel;
    float pooledlineardecel;
    float pooledangulardecel;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(lineardecel);
        RAD_INSPECT(angulardecel);
        RAD_INSPECT_FLAG(flags, 0x2u, "ConditionalDampening");
        RAD_INSPECT_FLAG(flags, 0x4u, "ConditionalDampeningWhenOffScreen");
        RAD_INSPECT_FLAG(flags, 0x8u, "ConditionalDampeningWhenDistance");
        RAD_INSPECT(conditionaldampeningoffscreentime);
        RAD_INSPECT(conditionaldampeningdistance);
        RAD_INSPECT(conditionallineardecel);
        RAD_INSPECT(conditionalangulardecel);
        RAD_INSPECT_FLAG(flags, 0x10u, "PooledDampening");
        RAD_INSPECT(pooledlineardecel);
        RAD_INSPECT(pooledangulardecel);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties) == 64, "sizeof NRadEngine::NRadGame::SR14DampenerCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, lineardecel) == 32, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::lineardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, angulardecel) == 36, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::angulardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, conditionaldampeningoffscreentime) == 40, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::conditionaldampeningoffscreentime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, conditionaldampeningdistance) == 44, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::conditionaldampeningdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, conditionallineardecel) == 48, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::conditionallineardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, conditionalangulardecel) == 52, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::conditionalangulardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, pooledlineardecel) == 56, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::pooledlineardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCD::SProperties, pooledangulardecel) == 60, "offsetof NRadEngine::NRadGame::SR14DampenerCD::SProperties::pooledangulardecel");
namespace NRadEngine { namespace NRadGame {
struct SR14DampenerCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle ph;
    ::NRadEngine::SCompactPoolHandle th;
    unsigned int dampening;
    float defaultlineardecel;
    float defaultangulardecel;
    ::NRadEngine::SCompactPoolHandle modelhandle;
    ::NRadEngine::SCompactPoolHandle transformhandle;
    float firsttimeoffscreen;
    unsigned int pooleddampening;
    float lastusedtime;
    ::NRadEngine::C3Vector pooleddampeningprevvel;
    ::NRadEngine::C3Vector pooleddampeningprevomega;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14DampenerCI) == 72, "sizeof NRadEngine::NRadGame::SR14DampenerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14DampenerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, ph) == 8, "offsetof NRadEngine::NRadGame::SR14DampenerCI::ph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, th) == 12, "offsetof NRadEngine::NRadGame::SR14DampenerCI::th");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, dampening) == 16, "offsetof NRadEngine::NRadGame::SR14DampenerCI::dampening");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, defaultlineardecel) == 20, "offsetof NRadEngine::NRadGame::SR14DampenerCI::defaultlineardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, defaultangulardecel) == 24, "offsetof NRadEngine::NRadGame::SR14DampenerCI::defaultangulardecel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, modelhandle) == 28, "offsetof NRadEngine::NRadGame::SR14DampenerCI::modelhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, transformhandle) == 32, "offsetof NRadEngine::NRadGame::SR14DampenerCI::transformhandle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, firsttimeoffscreen) == 36, "offsetof NRadEngine::NRadGame::SR14DampenerCI::firsttimeoffscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, pooleddampening) == 40, "offsetof NRadEngine::NRadGame::SR14DampenerCI::pooleddampening");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, lastusedtime) == 44, "offsetof NRadEngine::NRadGame::SR14DampenerCI::lastusedtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, pooleddampeningprevvel) == 48, "offsetof NRadEngine::NRadGame::SR14DampenerCI::pooleddampeningprevvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14DampenerCI, pooleddampeningprevomega) == 60, "offsetof NRadEngine::NRadGame::SR14DampenerCI::pooleddampeningprevomega");
namespace NRadEngine { namespace NRadGame {
class CR14DampenerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DampenerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14DampenerCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
protected:
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    int InitDampenerCI(::NRadEngine::NRadGame::SR14DampenerCI &, const ::NRadEngine::NRadGame::SR14DampenerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14DampenerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14DampenerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14DampenerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14DampenerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DampenerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14DampenerCS * GetST();
    const ::NRadEngine::NRadGame::CR14DampenerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14DampenerCS *> &);
    ::NRadEngine::NRadGame::CR14DampenerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14DampenerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14DampenerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14DampenerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14DampenerCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14DampenerCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14DampenerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DampenerCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DampenerCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14DampenerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14DampenerCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14DampenerCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14DampenerCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14DampenerCD>(*(CTableXT<SR14DampenerCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14DampenerCD>(*(CTableXT<SR14DampenerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14DampenerCD::SProperties> *a0) { datatable = a0; }
    CR14DampenerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14DampenerCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void UpdateGlobal();
    unsigned int Dampening(::NRadEngine::SCompactPoolHandle) const;
    void SetLinearDecel(::NRadEngine::SCompactPoolHandle, float) const;
    void SetAngularDecel(::NRadEngine::SCompactPoolHandle, float) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14DampenerCS) == 336, "sizeof NRadEngine::NRadGame::CR14DampenerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DampenerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14DampenerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DampenerCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14DampenerCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14DampenerCS, playernav) == 288, "offsetof NRadEngine::NRadGame::CR14DampenerCS::playernav");
struct NRadEngine::NRadGame::CR14DampenerCS::MT : public ::NRadEngine::NRadGame::CR14DampenerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14DampenerCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14DampenerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14DampenerCD::SProperties::SProperties() : lineardecel(0.0f), angulardecel(0.0f), pooledlineardecel(0.0f), pooledangulardecel(0.0f) {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14DampenerCS *CR14DampenerCS::GetST() { return GetSTInternal<CR14DampenerCS>(); }
inline unsigned int CR14DampenerCS::GlobalGetST(CTable<CR14DampenerCS *> &systems) { return GlobalGetSTInternal<CR14DampenerCS>(systems); }
}}

namespace NRadEngine { namespace NRadGame {
inline CR14DampenerCS::CR14DampenerCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr) {}
} }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14DampenerCD::SProperties::ComponentType() { return RAD_SYM("R14Dampener"); }

inline unsigned int ::NRadEngine::NRadGame::CR14DampenerCS::Dampening(::NRadEngine::SCompactPoolHandle h) const { return components.Get(h).dampening; }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14DampenerCS::~CR14DampenerCS() {}
}}
