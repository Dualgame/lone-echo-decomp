#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14CollisionCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14CollisionCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14CollisionCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CollisionCD) == 1, "sizeof NRadEngine::NRadGame::SR14CollisionCD");
struct NRadEngine::NRadGame::SR14CollisionCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 strainevent;
    ::NRadEngine::CSymbol64 impactevent;
    float impactspeed;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(strainevent);
        RAD_INSPECT(impactevent);
        RAD_INSPECT(impactspeed);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CollisionCD::SProperties) == 56, "sizeof NRadEngine::NRadGame::SR14CollisionCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCD::SProperties, strainevent) == 32, "offsetof NRadEngine::NRadGame::SR14CollisionCD::SProperties::strainevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCD::SProperties, impactevent) == 40, "offsetof NRadEngine::NRadGame::SR14CollisionCD::SProperties::impactevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCD::SProperties, impactspeed) == 48, "offsetof NRadEngine::NRadGame::SR14CollisionCD::SProperties::impactspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCD::SProperties, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14CollisionCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14CollisionCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 collcallback = 0xffffffffffffffff;
    ::NRadEngine::SCompactPoolHandle ph;
    ::NRadEngine::C3Vector collnormal;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CollisionCI) == 48, "sizeof NRadEngine::NRadGame::SR14CollisionCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14CollisionCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, collcallback) == 8, "offsetof NRadEngine::NRadGame::SR14CollisionCI::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, ph) == 16, "offsetof NRadEngine::NRadGame::SR14CollisionCI::ph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, collnormal) == 20, "offsetof NRadEngine::NRadGame::SR14CollisionCI::collnormal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, poc) == 32, "offsetof NRadEngine::NRadGame::SR14CollisionCI::poc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CollisionCI, pad_) == 44, "offsetof NRadEngine::NRadGame::SR14CollisionCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14CollisionCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CollisionCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14CollisionCI,::NRadEngine::SComponentID> components;
protected:
    void HandleCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    int InitCollisionCI(::NRadEngine::NRadGame::SR14CollisionCI &, const ::NRadEngine::NRadGame::SR14CollisionCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14CollisionCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CollisionCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14CollisionCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14CollisionCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CollisionCS::MT *> &);
    ::NRadEngine::NRadGame::CR14CollisionCS * GetST();
    const ::NRadEngine::NRadGame::CR14CollisionCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CollisionCS *> &);
    ::NRadEngine::NRadGame::CR14CollisionCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14CollisionCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14CollisionCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14CollisionCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14CollisionCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14CollisionCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14CollisionCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CollisionCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CollisionCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14CollisionCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CollisionCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CollisionCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14CollisionCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14CollisionCD>(*(CTableXT<SR14CollisionCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14CollisionCD>(*(CTableXT<SR14CollisionCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CollisionCD::SProperties> *a0) { datatable = a0; }
    CR14CollisionCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14CollisionCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateAfterPhysics();
    ::NRadEngine::C3Vector PointOfCollision(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector CollisionNormal(::NRadEngine::SCompactPoolHandle) const;
    void DeferredHandleCollision(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    void EmitOnImpact(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnImpact"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnStrain(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnStrain"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionCS) == 288, "sizeof NRadEngine::NRadGame::CR14CollisionCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14CollisionCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14CollisionCS::components");
struct NRadEngine::NRadGame::CR14CollisionCS::MT : public ::NRadEngine::NRadGame::CR14CollisionCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14CollisionCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14CollisionCS::CR14CollisionCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14CollisionCD::SProperties::SProperties() { impactevent = ::NRadEngine::kEmptySymbol; strainevent = ::NRadEngine::kEmptySymbol; impactspeed = 0.0f; }

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14CollisionCS::PointOfCollision(SCompactPoolHandle h) const { return components.Get(h).poc; }
inline C3Vector CR14CollisionCS::CollisionNormal(SCompactPoolHandle h) const { return components.Get(h).collnormal; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14CollisionCD::SProperties::ComponentType() { return RAD_SYM("R14Collision"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14CollisionCS::~CR14CollisionCS() {}
}}
