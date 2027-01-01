#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14SliderCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14SliderCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14SliderCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SliderCD) == 1, "sizeof NRadEngine::NRadGame::SR14SliderCD");
struct NRadEngine::NRadGame::SR14SliderCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float sliderinitialprogresspercentage;
    ::NRadEngine::COBB fingercollisionbox;
    ::NRadEngine::CTransfQ beginpoint;
    ::NRadEngine::CTransfQ endpoint;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CncaConnection slidertransformactor;
    ::NRadEngine::CSymbol64 progressiontype;
    unsigned __int64 numberoftickmarks;
    unsigned int snaptoclosesttickmark;
    unsigned int enabledebugdraw;
    SProperties() : progressiontype(::NRadEngine::CSymbol64((__int64)-1)), numberoftickmarks(2), snaptoclosesttickmark(0) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(sliderinitialprogresspercentage);
        RAD_INSPECT(fingercollisionbox);
        RAD_INSPECT(beginpoint);
        RAD_INSPECT(endpoint);
        RAD_INSPECT(pad);
        RAD_INSPECT(slidertransformactor);
        RAD_INSPECT(progressiontype);
        RAD_INSPECT(numberoftickmarks);
        RAD_INSPECT(snaptoclosesttickmark);
        RAD_INSPECT(enabledebugdraw);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SliderCD::SProperties) == 184, "sizeof NRadEngine::NRadGame::SR14SliderCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, sliderinitialprogresspercentage) == 32, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::sliderinitialprogresspercentage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, fingercollisionbox) == 36, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::fingercollisionbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, beginpoint) == 76, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::beginpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, endpoint) == 108, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::endpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, pad) == 140, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, slidertransformactor) == 144, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::slidertransformactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, progressiontype) == 160, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::progressiontype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, numberoftickmarks) == 168, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::numberoftickmarks");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, snaptoclosesttickmark) == 176, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::snaptoclosesttickmark");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCD::SProperties, enabledebugdraw) == 180, "offsetof NRadEngine::NRadGame::SR14SliderCD::SProperties::enabledebugdraw");
namespace NRadEngine { namespace NRadGame {
struct SR14SliderCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> xform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> sliderxform;
    unsigned int intersectedlastframe[2];
    ::NRadEngine::C3Vector indexposlastframe[2];
    float t;
    float speed;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SliderCI) == 144, "sizeof NRadEngine::NRadGame::SR14SliderCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SliderCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, xform) == 8, "offsetof NRadEngine::NRadGame::SR14SliderCI::xform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, sliderxform) == 56, "offsetof NRadEngine::NRadGame::SR14SliderCI::sliderxform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, intersectedlastframe) == 104, "offsetof NRadEngine::NRadGame::SR14SliderCI::intersectedlastframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, indexposlastframe) == 112, "offsetof NRadEngine::NRadGame::SR14SliderCI::indexposlastframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, t) == 136, "offsetof NRadEngine::NRadGame::SR14SliderCI::t");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SliderCI, speed) == 140, "offsetof NRadEngine::NRadGame::SR14SliderCI::speed");
namespace NRadEngine { namespace NRadGame {
class CR14SliderCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SliderCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SliderCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playercshandle;
protected:
    int InitSliderCI(::NRadEngine::NRadGame::SR14SliderCI &, const ::NRadEngine::NRadGame::SR14SliderCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SliderCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SliderCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SliderCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SliderCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SliderCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SliderCS * GetST();
    const ::NRadEngine::NRadGame::CR14SliderCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SliderCS *> &);
    ::NRadEngine::NRadGame::CR14SliderCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SliderCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SliderCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SliderCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SliderCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SliderCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SliderCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SliderCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SliderCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SliderCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SliderCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SliderCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SliderCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14SliderCD>(*(CTableXT<SR14SliderCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14SliderCD>(*(CTableXT<SR14SliderCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SliderCD::SProperties> * p) { datatable = p; }
    CR14SliderCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SliderCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned int LeftFingerIntersecting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RightFingerIntersecting(::NRadEngine::SCompactPoolHandle) const;
    unsigned int FingerIntersecting(::NRadEngine::SCompactPoolHandle) const;
    float PercentageAlongPath(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 TickAmountAlongPath(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 TickCount(::NRadEngine::SCompactPoolHandle) const;
    float Speed(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector SliderWorldPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector ClosestFingerWorldPosition(::NRadEngine::SCompactPoolHandle) const;
    float ClosestFingerDistance(::NRadEngine::SCompactPoolHandle) const;
    void SetSliderPercentage(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetSliderPercentage(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void,CR14SliderCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CR14SliderCS::SetSliderPercentage, handle, value);
    }
    void EmitOnChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnContact(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnContact"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnSeperated(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnSeperated"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderCS) == 336, "sizeof NRadEngine::NRadGame::CR14SliderCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14SliderCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14SliderCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SliderCS, playercshandle) == 288, "offsetof NRadEngine::NRadGame::CR14SliderCS::playercshandle");
struct NRadEngine::NRadGame::CR14SliderCS::MT : public ::NRadEngine::NRadGame::CR14SliderCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SliderCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14SliderCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SliderCD::SProperties::ComponentType() { return RAD_SYM("R14Slider"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
