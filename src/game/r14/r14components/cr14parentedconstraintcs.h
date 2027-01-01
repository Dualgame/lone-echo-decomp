#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { namespace NRadGame { struct SR14ParentedConstraintCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ParentedConstraintCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14ParentedConstraintCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ParentedConstraintCD) == 1, "sizeof NRadEngine::NRadGame::SR14ParentedConstraintCD");
struct NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14ParentedConstraintCI {
    struct SFilter;
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> transform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parenttransform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> parentphysics;
    const ::NRadEngine::CNode3D * parentnode;
    ::NRadEngine::CTransfQ previouslocaltoparent;
    struct SFilter {
    public:
        struct SLowPassFilter;
        struct SLowPassFilter {
        public:
            unsigned int firsttime = 0;
            ::NRadEngine::CTransfQ hatxprev;
        };
        unsigned int firsttime = 0;
        float updateratehz = 90.0f;
        float mincutofffreqhz = 1.0f;
        float beta = 9.99999975e-05f;
        ::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter xfilt;
        float dcutofffreqhz = 1.0f;
        ::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter dxfilt;
    };
    ::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter filter;
    unsigned int attached;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ParentedConstraintCI) == 336, "sizeof NRadEngine::NRadGame::SR14ParentedConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, transform) == 8, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, physics) == 56, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, parenttransform) == 104, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::parenttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, parentphysics) == 152, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::parentphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, parentnode) == 200, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::parentnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, previouslocaltoparent) == 208, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::previouslocaltoparent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, filter) == 240, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::filter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI, attached) == 332, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::attached");
static_assert(sizeof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter) == 92, "sizeof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, firsttime) == 0, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::firsttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, updateratehz) == 4, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::updateratehz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, mincutofffreqhz) == 8, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::mincutofffreqhz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, beta) == 12, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::beta");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, xfilt) == 16, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::xfilt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, dcutofffreqhz) == 52, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::dcutofffreqhz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter, dxfilt) == 56, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::dxfilt");
static_assert(sizeof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter) == 36, "sizeof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter, firsttime) == 0, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter::firsttime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter, hatxprev) == 4, "offsetof NRadEngine::NRadGame::SR14ParentedConstraintCI::SFilter::SLowPassFilter::hatxprev");
namespace NRadEngine { namespace NRadGame {
class CR14ParentedConstraintCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ParentedConstraintCI,::NRadEngine::SComponentID> components;
protected:
    int InitParentedConstraintCI(::NRadEngine::NRadGame::SR14ParentedConstraintCI &, const ::NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ParentedConstraintCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ParentedConstraintCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14ParentedConstraintCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14ParentedConstraintCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ParentedConstraintCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ParentedConstraintCS * GetST();
    const ::NRadEngine::NRadGame::CR14ParentedConstraintCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ParentedConstraintCS *> &);
    ::NRadEngine::NRadGame::CR14ParentedConstraintCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ParentedConstraintCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ParentedConstraintCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ParentedConstraintCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14ParentedConstraintCD>(*(CTableXT<SR14ParentedConstraintCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ParentedConstraintCD>(*(CTableXT<SR14ParentedConstraintCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties> * p) { datatable = p; }
    CR14ParentedConstraintCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ParentedConstraintCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateBeforePhysics();
    void UpdateAfterPhysics();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ParentedConstraintCS) == 288, "sizeof NRadEngine::NRadGame::CR14ParentedConstraintCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ParentedConstraintCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14ParentedConstraintCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ParentedConstraintCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14ParentedConstraintCS::components");
struct NRadEngine::NRadGame::CR14ParentedConstraintCS::MT : public ::NRadEngine::NRadGame::CR14ParentedConstraintCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ParentedConstraintCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14ParentedConstraintCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14ParentedConstraintCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ParentedConstraintCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "FilterParentedTransform");
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ParentedConstraintCD::SProperties::ComponentType() { return RAD_SYM("R14ParentedConstraint"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
