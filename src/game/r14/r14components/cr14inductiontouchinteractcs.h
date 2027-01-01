#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/clinearramp.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14InductionTouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14InductionTouchInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14InductionTouchInteractCD {
public:
    struct SResource;
    struct SProperties;
    struct SInitData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14InductionTouchInteractCD");
struct NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData {
    static const unsigned __int64 kDataVersion;
    float retractspeed;
    ::NRadEngine::SPad<4> pad_;
    SInitData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData) == 8, "sizeof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData, retractspeed) == 0, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData::retractspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData::pad_");
struct NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData initdata;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties, initdata) == 32, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties::initdata");
struct NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource : public ::NRadEngine::SncaComponentData::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SInitData> initdatatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SncaComponentData::SResource::Grow(entry));
        SInitData id;
        id.retractspeed = entry.initdata.retractspeed;
        initdatatable.Grow(id);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(initdatatable, "initdatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource) == 152, "sizeof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource, initdatatable) == 96, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource::initdatatable");
namespace NRadEngine { namespace NRadGame {
struct SR14InductionTouchInteractCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle touchinteract;
    ::NRadEngine::SCompactPoolHandle interactoutput;
    ::NRadEngine::SCompactPoolHandle transform;
    ::NRadEngine::SCompactPoolHandle lincon;
    ::NRadEngine::CLinearRamp<float> slidespeedramp;
    ::NRadEngine::C3Vector initpos;
    ::NRadEngine::C3Vector prevpos;
    float lastoutput;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI) == 72, "sizeof NRadEngine::NRadGame::SR14InductionTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, touchinteract) == 8, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, interactoutput) == 12, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, transform) == 16, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, lincon) == 20, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::lincon");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, slidespeedramp) == 24, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::slidespeedramp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, initpos) == 36, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::initpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, prevpos) == 48, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::prevpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, lastoutput) == 60, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::lastoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, flags) == 64, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14InductionTouchInteractCI, pad_) == 68, "offsetof NRadEngine::NRadGame::SR14InductionTouchInteractCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14InductionTouchInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties> * properties;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14InductionTouchInteractCI,::NRadEngine::SComponentID> components;
protected:
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    int InitInductionTouchInteractCI(::NRadEngine::NRadGame::SR14InductionTouchInteractCI &, const ::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14InductionTouchInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14InductionTouchInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14InductionTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14InductionTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14InductionTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14InductionTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14InductionTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14InductionTouchInteractCS, SR14InductionTouchInteractCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InductionTouchInteractCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InductionTouchInteractCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14InductionTouchInteractCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14InductionTouchInteractCD, 2>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14InductionTouchInteractCD>(*(SncaComponentData::SCombinedData<SR14InductionTouchInteractCD> *)dest, destactor, *properties, compid);
    }
    virtual void FinalizeData(void *data_) const { OutputError(((SncaComponentData::SCombinedData<SR14InductionTouchInteractCD> *)data_)->resource.Finalize(), NWriteLog::eError); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorResourceDataT<SR14InductionTouchInteractCD>(*(SncaComponentData::SCombinedData<SR14InductionTouchInteractCD> *)dest, actor);
    }
    void SetData(const ::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SResource *a0) { data = a0; }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties> *a0) { properties = a0; }
    CR14InductionTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14InductionTouchInteractCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateAfterPlayer();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionTouchInteractCS) == 296, "sizeof NRadEngine::NRadGame::CR14InductionTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionTouchInteractCS, data) == 168, "offsetof NRadEngine::NRadGame::CR14InductionTouchInteractCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionTouchInteractCS, properties) == 176, "offsetof NRadEngine::NRadGame::CR14InductionTouchInteractCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14InductionTouchInteractCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14InductionTouchInteractCS::components");
struct NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14InductionTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14InductionTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14InductionTouchInteractCS::CR14InductionTouchInteractCS(const CComponentSystemInit &init) : CComponentSystem(init), data(0) {}
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14InductionTouchInteractCD::SInitData::SInitData() {}
}}
namespace NRadEngine { namespace NRadGame {
inline SR14InductionTouchInteractCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionTouchInteractCD::SInitData::Inspect(I &inspector) {
    RAD_INSPECT(retractspeed);
    RAD_INSPECT(pad_);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14InductionTouchInteractCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, initdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14InductionTouchInteractCD::SResource::Detach() {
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
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14InductionTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14InductionTouchInteract"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14InductionTouchInteractCS::~CR14InductionTouchInteractCS() {}
}}
