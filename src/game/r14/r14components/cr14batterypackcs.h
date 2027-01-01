#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14BatteryPackCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14BatteryPackCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14BatteryPackCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BatteryPackCD) == 1, "sizeof NRadEngine::NRadGame::SR14BatteryPackCD");
struct NRadEngine::NRadGame::SR14BatteryPackCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float maxpower;
    float overchargemaxpower;
    float rechargerate;
    float rechargedelay;
    float powerdrainrecoverpct;
    float overchargedecayrate;
    float powertransferrate;
    float overchargeradiusmin;
    float overchargeradiusmax;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(maxpower);
        RAD_INSPECT(overchargemaxpower);
        RAD_INSPECT(rechargerate);
        RAD_INSPECT(rechargedelay);
        RAD_INSPECT(powerdrainrecoverpct);
        RAD_INSPECT(overchargedecayrate);
        RAD_INSPECT(powertransferrate);
        RAD_INSPECT(overchargeradiusmin);
        RAD_INSPECT(overchargeradiusmax);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties) == 72, "sizeof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, maxpower) == 32, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::maxpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, overchargemaxpower) == 36, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::overchargemaxpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, rechargerate) == 40, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::rechargerate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, rechargedelay) == 44, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::rechargedelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, powerdrainrecoverpct) == 48, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::powerdrainrecoverpct");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, overchargedecayrate) == 52, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::overchargedecayrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, powertransferrate) == 56, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::powertransferrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, overchargeradiusmin) == 60, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::overchargeradiusmin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, overchargeradiusmax) == 64, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::overchargeradiusmax");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties, pad_) == 68, "offsetof NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14BatteryPackCI {
public:
    unsigned __int64 dataidx;
    float power;
    float overchargepower;
    float recoveramt;
    float rechargedelay;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hpower;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BatteryPackCI) == 40, "sizeof NRadEngine::NRadGame::SR14BatteryPackCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, power) == 8, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::power");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, overchargepower) == 12, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::overchargepower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, recoveramt) == 16, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::recoveramt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, rechargedelay) == 20, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::rechargedelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BatteryPackCI, hpower) == 24, "offsetof NRadEngine::NRadGame::SR14BatteryPackCI::hpower");
namespace NRadEngine { namespace NRadGame {
class CR14BatteryPackCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14BatteryPackCI,::NRadEngine::SComponentID> components;
protected:
    int InitBatteryPackCI(::NRadEngine::NRadGame::SR14BatteryPackCI &, const ::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void UpdateBatteryPowerUI(::NRadEngine::NRadGame::SR14BatteryPackCI &);
public:
    void UpdateBatteryPowerUI(::NRadEngine::SCompactPoolHandle);
protected:
    void UpdateRegen(::NRadEngine::NRadGame::SR14BatteryPackCI &, float);
    float TotalPower(::NRadEngine::NRadGame::SR14BatteryPackCI &) const;
public:
    float TotalPower(::NRadEngine::SCompactPoolHandle) const;
protected:
    float RemovePower(::NRadEngine::NRadGame::SR14BatteryPackCI &, float);
    void UpdatePowerField(::NRadEngine::NRadGame::SR14BatteryPackCI &) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BatteryPackCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14BatteryPackCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14BatteryPackCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BatteryPackCS::MT *> &);
    ::NRadEngine::NRadGame::CR14BatteryPackCS * GetST();
    const ::NRadEngine::NRadGame::CR14BatteryPackCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BatteryPackCS *> &);
    ::NRadEngine::NRadGame::CR14BatteryPackCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14BatteryPackCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14BatteryPackCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BatteryPackCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BatteryPackCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14BatteryPackCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14BatteryPackCD>(*(CTableXT<SR14BatteryPackCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14BatteryPackCD>(*(CTableXT<SR14BatteryPackCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties> *a0) { datatable = a0; }
    CR14BatteryPackCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14BatteryPackCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    float Power(::NRadEngine::SCompactPoolHandle) const;
    float MaxPower(::NRadEngine::SCompactPoolHandle) const;
    float Overcharge(::NRadEngine::SCompactPoolHandle) const;
    float MaxOvercharge(::NRadEngine::SCompactPoolHandle) const;
    void SetPower(::NRadEngine::SCompactPoolHandle, float, unsigned int);
    unsigned int DrainBattery(::NRadEngine::SCompactPoolHandle, float, unsigned int);
    void DrainSource(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, float, float);
    void ChargeSource(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, float, float);
    void SetRecoverAmount(::NRadEngine::SCompactPoolHandle, float);
    void Reset();
    void Reset(::NRadEngine::SCompactPoolHandle);
    void OverrideTweaks(float, float, float, float);
    static void GlobalOverrideTweaks(::NRadEngine::CncaGameSpace::MT *, float, float, float, float);
    void DeferredReset();
    void DeferredReset(SCompactPoolHandle component) {
        CDeferredMethodQueue::SFunctor1<void,CR14BatteryPackCS,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BatteryPackCS::Reset, component);
    }
    ::NRadEngine::CFuture<unsigned int> DeferredDrainBattery(::NRadEngine::SCompactPoolHandle a1, float a2, unsigned int a3) {
        return ::NRadEngine::CDeferredMethodQueue::SFunctor3<unsigned int, CR14BatteryPackCS, ::NRadEngine::SCompactPoolHandle, float, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14BatteryPackCS::DrainBattery, a1, a2, a3);
    }
    void DeferredDrainSource(SCompactPoolHandle h, CComponentHandle<CR14PowerCS> powersource, float dt, float transferspeedpct) {
        CDeferredMethodQueue::SFunctor4<void,CR14BatteryPackCS,SCompactPoolHandle,CComponentHandle<CR14PowerCS>,float,float>::QueueMethod(__MethodQueue(), this, &CR14BatteryPackCS::DrainSource, h, powersource, dt, transferspeedpct);
    }
    void DeferredChargeSource(SCompactPoolHandle h, CComponentHandle<CR14PowerCS> powersource, float dt, float transferspeedpct) {
        CDeferredMethodQueue::SFunctor4<void,CR14BatteryPackCS,SCompactPoolHandle,CComponentHandle<CR14PowerCS>,float,float>::QueueMethod(__MethodQueue(), this, &CR14BatteryPackCS::ChargeSource, h, powersource, dt, transferspeedpct);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryPackCS) == 288, "sizeof NRadEngine::NRadGame::CR14BatteryPackCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryPackCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14BatteryPackCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BatteryPackCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14BatteryPackCS::components");
struct NRadEngine::NRadGame::CR14BatteryPackCS::MT : public ::NRadEngine::NRadGame::CR14BatteryPackCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BatteryPackCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14BatteryPackCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static ::NRadEngine::CSymbol64 kOverchargeSphereName = RAD_SYM("overcharge_field");
static ::NRadEngine::CSymbol64 kOverchargeComponentName = RAD_SYM("Player_Overcharge");
}}
namespace NRadEngine { namespace NRadGame {
inline float CR14BatteryPackCS::TotalPower(NRadGame::SR14BatteryPackCI &ci) const {
    return ci.power + ci.overchargepower;
}
inline float CR14BatteryPackCS::TotalPower(SCompactPoolHandle handle) const {
    return TotalPower(components.Get(handle));
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14BatteryPackCS::Reset(SCompactPoolHandle component) {
    SR14BatteryPackCI &ci = components.Get(component);
    const SR14BatteryPackCD::SProperties &props = (*datatable)[ci.dataidx];
    ci.power = props.maxpower;
    ci.recoveramt = 0.0f;
    ci.overchargepower = 0.0f;
    ci.rechargedelay = 0.0f;
}
}}
namespace NRadEngine { namespace NRadGame {
inline float CR14BatteryPackCS::MaxPower(SCompactPoolHandle component) const {
    const SR14BatteryPackCI &ci = components.Get(component);
    const SR14BatteryPackCD::SProperties &cd = (*datatable)[ci.dataidx];
    return cd.maxpower;
}
}}

namespace NRadEngine { namespace NRadGame {
inline CR14BatteryPackCS::CR14BatteryPackCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14BatteryPackCD::SProperties::SProperties() : maxpower(0.0f), overchargemaxpower(0.0f), rechargerate(0.0f), rechargedelay(0.0f), powerdrainrecoverpct(0.0f), overchargedecayrate(0.0f), powertransferrate(0.0f), overchargeradiusmin(0.0f), overchargeradiusmax(0.0f) {}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponenthandle.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "game/r14/r14components/cr14powercs.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14BatteryPackCS::UpdatePowerField(SR14BatteryPackCI &ci) const {
    if (ci.hpower.Valid())
        ci.hpower.ComponentSystem<CR14PowerCS>()->DeferredSetPower(ci.hpower.Component(), ci.overchargepower);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14BatteryPackCS::Reset() {
    for (unsigned short i = 0, count = components.numitems; i < count; ++i)
        Reset(components.HandleFromCompactIndex(i));
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::ComponentType() { return RAD_SYM("R14BatteryPack"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14BatteryPackCD::SProperties::ComponentType(); }

inline float ::NRadEngine::NRadGame::CR14BatteryPackCS::Power(::NRadEngine::SCompactPoolHandle h) const { return components.Get(h).power; }
inline float ::NRadEngine::NRadGame::CR14BatteryPackCS::Overcharge(::NRadEngine::SCompactPoolHandle h) const { return components.Get(h).overchargepower; }
namespace NRadEngine {
inline float NRadGame::CR14BatteryPackCS::MaxOvercharge(SCompactPoolHandle component) const
{
    return (*datatable)[components.Get(component).dataidx].overchargemaxpower;
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14BatteryPackCS::~CR14BatteryPackCS() {}
}}
