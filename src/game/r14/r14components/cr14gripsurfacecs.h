#pragma once

#include "engine/libs/numerics/csphere.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CSymbol64; }
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { namespace NRadGame { struct SR14GripSurfaceCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14GripSurfaceCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { struct SR14GripSurfaceQuery; }}
namespace NRadEngine { namespace NRadGame { struct SR14GripSurfaceEstimate; }}
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame {
struct SR14GripSurfaceCD {
public:
    struct SResource;
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceCD) == 1, "sizeof NRadEngine::NRadGame::SR14GripSurfaceCD");
struct NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::COBB> boxes;
    ::NRadEngine::CTable<::NRadEngine::CSphere> spheres;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties) == 144, "sizeof NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties, boxes) == 32, "offsetof NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties::boxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties, spheres) == 88, "offsetof NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties::spheres");
struct NRadEngine::NRadGame::SR14GripSurfaceCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties> datatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        datatable.Grow(entry);
        return 0;
    }
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource) == 152, "sizeof NRadEngine::NRadGame::SR14GripSurfaceCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource, datatable) == 96, "offsetof NRadEngine::NRadGame::SR14GripSurfaceCD::SResource::datatable");
namespace NRadEngine { namespace NRadGame {
struct SR14GripSurfaceQuery {
public:
    ::NRadEngine_CncaGameSpace_MT * gs;
    ::NRadEngine::CTransfQS handtrans;
    unsigned int leftarm;
    ::NRadEngine::CPhSamplePoint samplept;
    ::NRadEngine::C3Vector colpt;
    ::NRadEngine::C3Vector colnml;
    ::NRadEngine::CPhTarget bodytgt;
    SR14GripSurfaceQuery();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceQuery) == 128, "sizeof NRadEngine::NRadGame::SR14GripSurfaceQuery");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, gs) == 0, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::gs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, handtrans) == 8, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::handtrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, leftarm) == 56, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::leftarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, samplept) == 60, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::samplept");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, colpt) == 80, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::colpt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, colnml) == 92, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::colnml");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceQuery, bodytgt) == 104, "offsetof NRadEngine::NRadGame::SR14GripSurfaceQuery::bodytgt");
namespace NRadEngine { namespace NRadGame {
struct SR14GripSurfaceEstimate {
public:
    unsigned __int64 surfacetype;
    ::NRadEngine::COBB box;
    ::NRadEngine::C3Vector planenormal;
    ::NRadEngine::C3Vector planepoint;
    ::NRadEngine::CPhTarget bodytarget;
    ::NRadEngine::CPhSamplePoint samplept;
    ::NRadEngine::SPad<4> pad_;
    unsigned int Valid();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate) == 120, "sizeof NRadEngine::NRadGame::SR14GripSurfaceEstimate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, surfacetype) == 0, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::surfacetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, box) == 8, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::box");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, planenormal) == 48, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::planenormal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, planepoint) == 60, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::planepoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, bodytarget) == 72, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::bodytarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, samplept) == 96, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::samplept");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceEstimate, pad_) == 116, "offsetof NRadEngine::NRadGame::SR14GripSurfaceEstimate::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14GripSurfaceCI {
public:
    unsigned __int64 dataidx;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GripSurfaceCI) == 8, "sizeof NRadEngine::NRadGame::SR14GripSurfaceCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GripSurfaceCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14GripSurfaceCI::dataidx");
namespace NRadEngine { namespace NRadGame {
class CR14GripSurfaceCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14GripSurfaceCI,::NRadEngine::SComponentID> components;
protected:
    int InitGripSurfaceCI(::NRadEngine::NRadGame::SR14GripSurfaceCI &, const ::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14GripSurfaceCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14GripSurfaceCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14GripSurfaceCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14GripSurfaceCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GripSurfaceCS::MT *> &);
    ::NRadEngine::NRadGame::CR14GripSurfaceCS * GetST();
    const ::NRadEngine::NRadGame::CR14GripSurfaceCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14GripSurfaceCS *> &);
    ::NRadEngine::NRadGame::CR14GripSurfaceCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14GripSurfaceCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14GripSurfaceCS, SR14GripSurfaceCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14GripSurfaceCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14GripSurfaceCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14GripSurfaceCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14GripSurfaceCD, 2>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14GripSurfaceCD>(*(SncaComponentData::SCombinedData<SR14GripSurfaceCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14GripSurfaceCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14GripSurfaceCD>(*(SncaComponentData::SCombinedData<SR14GripSurfaceCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource * p) { data = p; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties> *a0) { properties = a0; }
    CR14GripSurfaceCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14GripSurfaceCS();
    virtual int Initialize();
    virtual int Shutdown();
    unsigned int FindClosestBox(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::COBB &, float &);
    static void EstimateSurface(const ::NRadEngine::NRadGame::SR14GripSurfaceQuery &, ::NRadEngine::NRadGame::SR14GripSurfaceEstimate &);
    static unsigned int CalcEdgePalmNormal(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    static unsigned int CalcEdgePalmNormal(const ::NRadEngine::C3Vector &, ::NRadEngine::CPhBody *, unsigned int, ::NRadEngine::C3Vector &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14GripSurfaceCS) == 296, "sizeof NRadEngine::NRadGame::CR14GripSurfaceCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GripSurfaceCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14GripSurfaceCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GripSurfaceCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14GripSurfaceCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14GripSurfaceCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14GripSurfaceCS::components");
struct NRadEngine::NRadGame::CR14GripSurfaceCS::MT : public ::NRadEngine::NRadGame::CR14GripSurfaceCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14GripSurfaceCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14GripSurfaceCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14GripSurfaceCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(boxes, "boxes");
    RAD_INSPECT_TABLE(spheres, "spheres");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14GripSurfaceCD::SResource::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
    RAD_INSPECT_TABLE(datatable, "datatable");
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14GripSurfaceCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14GripSurfaceQuery::SR14GripSurfaceQuery() {}
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14GripSurfaceCS::InitGripSurfaceCI(::NRadEngine::NRadGame::SR14GripSurfaceCI & ci, const ::NRadEngine::NRadGame::SR14GripSurfaceCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14GripSurfaceCD::SProperties::ComponentType() { return RAD_SYM("R14GripSurface"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
