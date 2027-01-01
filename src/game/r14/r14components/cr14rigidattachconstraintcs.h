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
namespace NRadEngine { namespace NRadGame { struct SR14RigidAttachConstraintCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14RigidAttachConstraintCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCD) == 1, "sizeof NRadEngine::NRadGame::SR14RigidAttachConstraintCD");
struct NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned __int64 overridepriorityrelationship;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties, overridepriorityrelationship) == 32, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties::overridepriorityrelationship");
namespace NRadEngine { namespace NRadGame {
struct SR14RigidAttachConstraintCI {
    struct SConstraintData;
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> transform_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parenttransform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> parentphysics;
    ::NRadEngine::CTransfQ deflocal;
    struct SConstraintData {
    public:
        ::NRadEngine::CPhId bodyid;
        ::NRadEngine::CPhId parentbodyid;
        unsigned int skip;
        ::NRadEngine::SPad<4> pad_;
        unsigned int ccanmove;
        unsigned int pcanmove;
    };
    ::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData constraintdata;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI) == 256, "sizeof NRadEngine::NRadGame::SR14RigidAttachConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, physics) == 8, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, transform_) == 56, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::transform_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, parenttransform) == 104, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::parenttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, parentphysics) == 152, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::parentphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, deflocal) == 200, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::deflocal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI, constraintdata) == 232, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::constraintdata");
static_assert(sizeof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData) == 24, "sizeof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, bodyid) == 0, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::bodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, parentbodyid) == 4, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::parentbodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, skip) == 8, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::skip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, ccanmove) == 16, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::ccanmove");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData, pcanmove) == 20, "offsetof NRadEngine::NRadGame::SR14RigidAttachConstraintCI::SConstraintData::pcanmove");
namespace NRadEngine { namespace NRadGame {
class CR14RigidAttachConstraintCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    unsigned __int64 constraintid;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RigidAttachConstraintCI,::NRadEngine::SComponentID> components;
    int InitRigidAttachConstraintCI(::NRadEngine::NRadGame::SR14RigidAttachConstraintCI &, const ::NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static CSymbol64 Identity_() { return SR14RigidAttachConstraintCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS * GetST();
    const ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS *> &);
    ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RigidAttachConstraintCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RigidAttachConstraintCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RigidAttachConstraintCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RigidAttachConstraintCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14RigidAttachConstraintCD>(*(CTableXT<SR14RigidAttachConstraintCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RigidAttachConstraintCD>(*(CTableXT<SR14RigidAttachConstraintCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties> * p) { datatable = p; }
    CR14RigidAttachConstraintCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RigidAttachConstraintCS();
    ::NRadEngine::CTransfQ LocalTransform(::NRadEngine::SCompactPoolHandle);
    void AttachToParent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    void DetachFromParent(::NRadEngine::SCompactPoolHandle);
    void SetRigidLocalTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTransfQ);
    virtual int Initialize();
    void ReinitializeToPhysics(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS>);
    virtual int Shutdown();
    static void Constraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void RegisterConstraint();
    void UnregisterConstraint();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    void DeferredAttachToParent(SCompactPoolHandle handle, CComponentHandle<CTransformCS> transform, CComponentHandle<CPhysicsCS> physics) {
        CDeferredMethodQueue::SFunctor3<void,CR14RigidAttachConstraintCS,SCompactPoolHandle,CComponentHandle<CTransformCS>,CComponentHandle<CPhysicsCS>>::QueueMethod(__MethodQueue(), this, &CR14RigidAttachConstraintCS::AttachToParent, handle, transform, physics);
    }
    void DeferredDetachFromParent(SCompactPoolHandle a1) { CDeferredMethodQueue::SFunctor1<void, CR14RigidAttachConstraintCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14RigidAttachConstraintCS::DetachFromParent, a1); }
    void DeferredSetRigidLocalTransform(SCompactPoolHandle component, CTransfQ transform) {
        CDeferredMethodQueue::SFunctor2<void, CR14RigidAttachConstraintCS, SCompactPoolHandle, CTransfQ>::QueueMethod(__MethodQueue(), this, &CR14RigidAttachConstraintCS::SetRigidLocalTransform, component, transform);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCS) == 296, "sizeof NRadEngine::NRadGame::CR14RigidAttachConstraintCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCS, constraintid) == 168, "offsetof NRadEngine::NRadGame::CR14RigidAttachConstraintCS::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCS, datatable) == 176, "offsetof NRadEngine::NRadGame::CR14RigidAttachConstraintCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14RigidAttachConstraintCS::components");
struct NRadEngine::NRadGame::CR14RigidAttachConstraintCS::MT : public ::NRadEngine::NRadGame::CR14RigidAttachConstraintCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RigidAttachConstraintCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14RigidAttachConstraintCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14RigidAttachConstraintCS *CR14RigidAttachConstraintCS::GetST() { return GetSTInternal<CR14RigidAttachConstraintCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14RigidAttachConstraintCD::SProperties::SProperties() : overridepriorityrelationship(0) {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RigidAttachConstraintCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(overridepriorityrelationship);
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "StartDetached");
    return 0;
}
}}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RigidAttachConstraintCD::SProperties::ComponentType() { return RAD_SYM("R14RigidAttachConstraint"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
