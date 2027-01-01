#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14RigidAttachConstraintCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14StickyCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14StickyCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14StickyCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickyCD) == 1, "sizeof NRadEngine::NRadGame::SR14StickyCD");
struct NRadEngine::NRadGame::SR14StickyCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::COBB volume;
    ::NRadEngine::CTransfQ refpoint;
    float refangle;
    float impactspeed;
    float detachmomentum;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSymbol64 category;
    unsigned int cylinderaxis;
    ::NRadEngine::SPad<4> pad_;
    SProperties() : volume(), refpoint(C3Vector(0.0f), CQuaternion()), flags(0), category(), pad_(0) {
        detachmomentum = 0.0f;
        impactspeed = 0.0f;
        refangle = 0.0f;
        cylinderaxis = 0;
        flags = 0;
        category = kEmptySymbol;
    }
    unsigned int ImpactSpeedIsMax() const;
    unsigned int Cylinder() const;
    unsigned int Static() const;
    unsigned int DetachOnGrab() const;
    unsigned int DetachOnImpact() const;
    unsigned int DetachWhenPulled() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(volume);
        RAD_INSPECT(refpoint);
        RAD_INSPECT(refangle);
        RAD_INSPECT(impactspeed);
        RAD_INSPECT(detachmomentum);
        RAD_INSPECT(flags);
        RAD_INSPECT_FLAG(flags, 0x1u, "ImpactSpeedIsMax");
        RAD_INSPECT_FLAG(flags, 0x2u, "Cylinder");
        RAD_INSPECT_FLAG(flags, 0x4u, "Static");
        RAD_INSPECT_FLAG(flags, 0x8u, "UsePhysics");
        RAD_INSPECT_FLAG(flags, 0x10u, "DetachOnGrab");
        RAD_INSPECT_FLAG(flags, 0x20u, "DetachOnImpact");
        RAD_INSPECT_FLAG(flags, 0x40u, "DetachWhenPulled");
        RAD_INSPECT_FLAG(flags, 0x80u, "StartStuckToStatic");
        RAD_INSPECT(category);
        RAD_INSPECT(cylinderaxis);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickyCD::SProperties) == 136, "sizeof NRadEngine::NRadGame::SR14StickyCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, volume) == 32, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::volume");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, refpoint) == 72, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::refpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, refangle) == 104, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::refangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, impactspeed) == 108, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::impactspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, detachmomentum) == 112, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::detachmomentum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, flags) == 116, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, category) == 120, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::category");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, cylinderaxis) == 128, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::cylinderaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCD::SProperties, pad_) == 132, "offsetof NRadEngine::NRadGame::SR14StickyCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14StickyCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> surfacetrans;
    unsigned __int64 collcallback = 0xffffffffffffffff;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> tih;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> th;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> ph;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RigidAttachConstraintCS> constraint;
    ::NRadEngine::C3Vector collnormal;
    float initpriority;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float timer;
    ::NRadEngine::CPhId stucksurfacebody;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StickyCI) == 160, "sizeof NRadEngine::NRadGame::SR14StickyCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14StickyCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, surfacetrans) == 8, "offsetof NRadEngine::NRadGame::SR14StickyCI::surfacetrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, collcallback) == 56, "offsetof NRadEngine::NRadGame::SR14StickyCI::collcallback");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, tih) == 64, "offsetof NRadEngine::NRadGame::SR14StickyCI::tih");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, th) == 80, "offsetof NRadEngine::NRadGame::SR14StickyCI::th");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, ph) == 96, "offsetof NRadEngine::NRadGame::SR14StickyCI::ph");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, constraint) == 112, "offsetof NRadEngine::NRadGame::SR14StickyCI::constraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, collnormal) == 128, "offsetof NRadEngine::NRadGame::SR14StickyCI::collnormal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, initpriority) == 140, "offsetof NRadEngine::NRadGame::SR14StickyCI::initpriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, flags) == 144, "offsetof NRadEngine::NRadGame::SR14StickyCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, timer) == 148, "offsetof NRadEngine::NRadGame::SR14StickyCI::timer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, stucksurfacebody) == 152, "offsetof NRadEngine::NRadGame::SR14StickyCI::stucksurfacebody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14StickyCI, pad_) == 156, "offsetof NRadEngine::NRadGame::SR14StickyCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14StickyCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StickyCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14StickyCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
protected:
    int InitStickyCI(::NRadEngine::NRadGame::SR14StickyCI &, const ::NRadEngine::NRadGame::SR14StickyCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void Detach(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::C3Vector, const ::NRadEngine::C3Vector);
    void Detach(::NRadEngine::NRadGame::SR14StickyCI &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
public:
    void Detach(::NRadEngine::SCompactPoolHandle);
protected:
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void DeferredDetach(SCompactPoolHandle a1, C3Vector a2, C3Vector a3) { CDeferredMethodQueue::SFunctor3<void, CR14StickyCS, SCompactPoolHandle, C3Vector, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14StickyCS::Detach, a1, a2, a3); }
public:
    void DeferredDetach(::NRadEngine::SCompactPoolHandle);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14StickyCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StickyCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14StickyCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14StickyCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StickyCS::MT *> &);
    ::NRadEngine::NRadGame::CR14StickyCS * GetST();
    const ::NRadEngine::NRadGame::CR14StickyCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StickyCS *> &);
    ::NRadEngine::NRadGame::CR14StickyCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14StickyCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14StickyCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14StickyCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14StickyCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14StickyCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14StickyCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StickyCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StickyCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14StickyCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StickyCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14StickyCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14StickyCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14StickyCD>(*(CTableXT<SR14StickyCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14StickyCD>(*(CTableXT<SR14StickyCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StickyCD::SProperties> *a0) { datatable = a0; }
    CR14StickyCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14StickyCS();
    virtual int Initialize();
    virtual int Shutdown();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void Update();
    ::NRadEngine::CSymbol64 StickyCategory(::NRadEngine::SCompactPoolHandle) const;
    unsigned int InVolume(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    unsigned int Stuck(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickyCS) == 336, "sizeof NRadEngine::NRadGame::CR14StickyCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StickyCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14StickyCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StickyCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14StickyCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StickyCS, playernav) == 288, "offsetof NRadEngine::NRadGame::CR14StickyCS::playernav");
struct NRadEngine::NRadGame::CR14StickyCS::MT : public ::NRadEngine::NRadGame::CR14StickyCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14StickyCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14StickyCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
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
inline CR14StickyCS::CR14StickyCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr) {}
} }

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14rigidattachconstraintcs.h"
#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14StickyCD::SProperties::ComponentType() { return RAD_SYM("R14Sticky"); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::Cylinder() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::DetachOnGrab() const { return flags.True(16); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::DetachOnImpact() const { return flags.True(32); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::DetachWhenPulled() const { return flags.True(64); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::ImpactSpeedIsMax() const { return flags.True(1); }
inline unsigned int NRadEngine::NRadGame::SR14StickyCD::SProperties::Static() const { return flags.True(4); }

inline unsigned int ::NRadEngine::NRadGame::CR14StickyCS::Stuck(::NRadEngine::SCompactPoolHandle h) const { return components.Get(h).flags.True(0x1); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14StickyCS::~CR14StickyCS() {}
}}
