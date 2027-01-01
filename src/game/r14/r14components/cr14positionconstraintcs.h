#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14PositionConstraintCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14PositionConstraintCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14PositionConstraintCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintCD) == 1, "sizeof NRadEngine::NRadGame::SR14PositionConstraintCD");
struct NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned __int64 overridepriorityrelationship;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties, overridepriorityrelationship) == 32, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties::overridepriorityrelationship");
namespace NRadEngine { namespace NRadGame {
struct SR14PositionConstraintJoint {
public:
    ::NRadEngine::CTransfQ dataworld;
    ::NRadEngine::CTransfQ deflocal;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintJoint) == 64, "sizeof NRadEngine::NRadGame::SR14PositionConstraintJoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintJoint, dataworld) == 0, "offsetof NRadEngine::NRadGame::SR14PositionConstraintJoint::dataworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintJoint, deflocal) == 32, "offsetof NRadEngine::NRadGame::SR14PositionConstraintJoint::deflocal");
namespace NRadEngine { namespace NRadGame {
struct SR14PositionConstraintCI {
    struct SConstraintData;
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transform_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parenttransform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> parentphysics;
    ::NRadEngine::NRadGame::SR14PositionConstraintJoint physicsconstraintdata;
    struct SConstraintData {
    public:
        ::NRadEngine::CPhId bodyid;
        ::NRadEngine::CPhId parentbodyid;
        unsigned int skip;
        ::NRadEngine::SPad<4> pad_;
        unsigned int ccanmove;
        unsigned int pcanmove;
    };
    ::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData constraintdata;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintCI) == 224, "sizeof NRadEngine::NRadGame::SR14PositionConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, physics) == 8, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, transform_) == 24, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::transform_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, parenttransform) == 40, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::parenttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, parentphysics) == 88, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::parentphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, physicsconstraintdata) == 136, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::physicsconstraintdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI, constraintdata) == 200, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::constraintdata");
static_assert(sizeof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData) == 24, "sizeof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, bodyid) == 0, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::bodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, parentbodyid) == 4, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::parentbodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, skip) == 8, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::skip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, ccanmove) == 16, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::ccanmove");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData, pcanmove) == 20, "offsetof NRadEngine::NRadGame::SR14PositionConstraintCI::SConstraintData::pcanmove");
namespace NRadEngine { namespace NRadGame {
class CR14PositionConstraintCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    unsigned __int64 constraintid;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PositionConstraintCI,::NRadEngine::SComponentID> components;
    int InitPositionConstraintCI(::NRadEngine::NRadGame::SR14PositionConstraintCI &, const ::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PositionConstraintCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PositionConstraintCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14PositionConstraintCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PositionConstraintCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PositionConstraintCS * GetST();
    const ::NRadEngine::NRadGame::CR14PositionConstraintCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PositionConstraintCS *> &);
    ::NRadEngine::NRadGame::CR14PositionConstraintCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PositionConstraintCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14PositionConstraintCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PositionConstraintCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PositionConstraintCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *, ::NRadEngine::SActor, ::NRadEngine::SComponentID) const;
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14PositionConstraintCD>(*(CTableXT<SR14PositionConstraintCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties> * p) { datatable = p; }
    CR14PositionConstraintCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PositionConstraintCS();
    static void Constraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void RegisterConstraint();
    void UnregisterConstraint();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    ::NRadEngine::C3Vector ParentToChildOffset(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector CurrentParentToChildOffset(::NRadEngine::SCompactPoolHandle) const;
    void SetParent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    void SetParentToChildOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void DeferredSetParent(SCompactPoolHandle a1, CComponentHandle<CPhysicsCS> a2) { CDeferredMethodQueue::SFunctor2<void, CR14PositionConstraintCS, SCompactPoolHandle, CComponentHandle<CPhysicsCS>>::QueueMethod(__MethodQueue(), this, &CR14PositionConstraintCS::SetParent, a1, a2); }
    void DeferredSetParentToChildOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PositionConstraintCS) == 296, "sizeof NRadEngine::NRadGame::CR14PositionConstraintCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PositionConstraintCS, constraintid) == 168, "offsetof NRadEngine::NRadGame::CR14PositionConstraintCS::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PositionConstraintCS, datatable) == 176, "offsetof NRadEngine::NRadGame::CR14PositionConstraintCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PositionConstraintCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14PositionConstraintCS::components");
struct NRadEngine::NRadGame::CR14PositionConstraintCS::MT : public ::NRadEngine::NRadGame::CR14PositionConstraintCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PositionConstraintCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14PositionConstraintCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14PositionConstraintCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PositionConstraintCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(overridepriorityrelationship);
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "WorldSpaceOffset");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14PositionConstraintCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PositionConstraintCD::SProperties::ComponentType() { return RAD_SYM("R14PositionConstraint"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
