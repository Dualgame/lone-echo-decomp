#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SSimpleFullBodyCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CSimpleFullBodyCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
struct SSimpleFullBodyCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SSimpleFullBodyCD) == 1, "sizeof NRadEngine::SSimpleFullBodyCD");
struct NRadEngine::SSimpleFullBodyCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float size;
    unsigned int dynamic;
    unsigned int type;
    unsigned int bodytype;
    unsigned int bodymask;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(size);
        RAD_INSPECT(dynamic);
        RAD_INSPECT(type);
        RAD_INSPECT(bodytype);
        RAD_INSPECT(bodymask);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SSimpleFullBodyCD::SProperties) == 56, "sizeof NRadEngine::SSimpleFullBodyCD::SProperties");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, size) == 32, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::size");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, dynamic) == 36, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::dynamic");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, type) == 40, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::type");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, bodytype) == 44, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::bodytype");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, bodymask) == 48, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::bodymask");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCD::SProperties, pad_) == 52, "offsetof NRadEngine::SSimpleFullBodyCD::SProperties::pad_");
namespace NRadEngine {
struct SSimpleFullBodyCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CPhTarget bodytgt;
    ::NRadEngine::CPhysicsNode * node;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SSimpleFullBodyCI) == 40, "sizeof NRadEngine::SSimpleFullBodyCI");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCI, dataidx) == 0, "offsetof NRadEngine::SSimpleFullBodyCI::dataidx");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCI, bodytgt) == 8, "offsetof NRadEngine::SSimpleFullBodyCI::bodytgt");
static_assert(offsetof(::NRadEngine::SSimpleFullBodyCI, node) == 32, "offsetof NRadEngine::SSimpleFullBodyCI::node");
namespace NRadEngine {
class CSimpleFullBodyCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SSimpleFullBodyCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SSimpleFullBodyCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::C3Vector savedeltaworld;
    ::NRadEngine::SPad<4> pad_;
protected:
    int InitSimpleFullBodyCI(::NRadEngine::SSimpleFullBodyCI &, const ::NRadEngine::SSimpleFullBodyCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    void SetBodyContexts(::NRadEngine::SCompactPoolHandle);
    void ClearBodyContexts(::NRadEngine::SCompactPoolHandle);
    void GenerateBody(::NRadEngine::SCompactPoolHandle);
    void GenerateSphereBody(::NRadEngine::CPhBody &, float);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SSimpleFullBodyCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CSimpleFullBodyCS::Category_() && a1 == ::NRadEngine::CSimpleFullBodyCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CSimpleFullBodyCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CSimpleFullBodyCS::MT *> &);
    ::NRadEngine::CSimpleFullBodyCS * GetST();
    const ::NRadEngine::CSimpleFullBodyCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CSimpleFullBodyCS *> &);
    ::NRadEngine::CSimpleFullBodyCS * UnsafeGetST();
    const ::NRadEngine::CSimpleFullBodyCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SSimpleFullBodyCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SSimpleFullBodyCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SSimpleFullBodyCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SSimpleFullBodyCD, 0>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SCompactPoolHandle Component(::NRadEngine::SComponentID id) const { if (id.componentname == ::NRadEngine::kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SSimpleFullBodyCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SSimpleFullBodyCD>(*(CTableXT<SSimpleFullBodyCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SSimpleFullBodyCD>(*(CTableXT<SSimpleFullBodyCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SSimpleFullBodyCD::SProperties> *a0) { datatable = a0; }
    CSimpleFullBodyCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CSimpleFullBodyCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Update();
    static ::NRadEngine::CComponentHandle<::NRadEngine::CSimpleFullBodyCS> ComponentFromBody(const ::NRadEngine::CPhBody *);
    static ::NRadEngine::SActorGUID ActorFromBody(const ::NRadEngine::CPhBody *);
    ::NRadEngine::CSphere BoundingSphere(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CBox BoundingBox(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IntegrationEnabled(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CPhTarget & BodyTarget(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhBody * Body(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CFlagsT<unsigned int,1> BodyType(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CFlagsT<unsigned int,1> CollisionMask(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalVelocity(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalAngularVelocity(::NRadEngine::SCompactPoolHandle) const;
    unsigned int LocallyActive(::NRadEngine::SCompactPoolHandle) const;
    void SetEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetStaticMode(::NRadEngine::SCompactPoolHandle);
    void SetDynamicMode(::NRadEngine::SCompactPoolHandle);
    void EnableCollision(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int, unsigned int);
    void EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetBodyType(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CFlagsT<unsigned int,1>);
    void SetCollisionMask(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CFlagsT<unsigned int,1>);
    void SetLocallyActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetLocalVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, float);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void DeferredSetEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetStaticMode(::NRadEngine::SCompactPoolHandle);
    void DeferredSetDynamicMode(::NRadEngine::SCompactPoolHandle);
    void DeferredEnableCollision(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int, unsigned int, unsigned int);
    void DeferredEnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetBodyType(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CFlagsT<unsigned int,1>);
    void DeferredSetCollisionMask(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CFlagsT<unsigned int,1>);
    void DeferredSetLocallyActive(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetLocalVelocity(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CSimpleFullBodyCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CSimpleFullBodyCS::SetLocalVelocity, a0, a1);
    }
    void DeferredSetLocalAngularVelocity(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CSimpleFullBodyCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CSimpleFullBodyCS::SetLocalAngularVelocity, a0, a1);
    }
    void DeferredSetLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, float);
};
}
static_assert(sizeof(::NRadEngine::CSimpleFullBodyCS) == 312, "sizeof NRadEngine::CSimpleFullBodyCS");
static_assert(offsetof(::NRadEngine::CSimpleFullBodyCS, datatable) == 168, "offsetof NRadEngine::CSimpleFullBodyCS::datatable");
static_assert(offsetof(::NRadEngine::CSimpleFullBodyCS, components) == 176, "offsetof NRadEngine::CSimpleFullBodyCS::components");
static_assert(offsetof(::NRadEngine::CSimpleFullBodyCS, zone) == 288, "offsetof NRadEngine::CSimpleFullBodyCS::zone");
static_assert(offsetof(::NRadEngine::CSimpleFullBodyCS, savedeltaworld) == 296, "offsetof NRadEngine::CSimpleFullBodyCS::savedeltaworld");
static_assert(offsetof(::NRadEngine::CSimpleFullBodyCS, pad_) == 308, "offsetof NRadEngine::CSimpleFullBodyCS::pad_");
struct NRadEngine::CSimpleFullBodyCS::MT : public ::NRadEngine::CSimpleFullBodyCS {
public:
};
static_assert(sizeof(::NRadEngine::CSimpleFullBodyCS::MT) == 312, "sizeof NRadEngine::CSimpleFullBodyCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/nodes/cphysicsnode.h"
namespace NRadEngine {
inline C3Vector CSimpleFullBodyCS::LocalVelocity(SCompactPoolHandle h) const { return components.Get(h).node->Velocity(); }
inline C3Vector CSimpleFullBodyCS::LocalAngularVelocity(SCompactPoolHandle h) const { return components.Get(h).node->AngularVelocity(); }
inline CSimpleFullBodyCS *CSimpleFullBodyCS::GetST() { return GetSTInternal<CSimpleFullBodyCS>(); }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SSimpleFullBodyCD::SProperties::SProperties() : size(1.0f), dynamic(1), type(0), bodytype(0), bodymask(0) {}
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
inline void NRadEngine::CSimpleFullBodyCS::Update() {}
inline ::NRadEngine::CSymbol64 NRadEngine::SSimpleFullBodyCD::SProperties::ComponentType() { return RAD_SYM("ncaSimpleFullBody"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
