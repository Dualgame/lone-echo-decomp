#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/input/cinputcontextstack.h"
#include "engine/libs/input/data/scontrollershakedata.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SInputAction; }
namespace NRadEngine { class SControllerShakeData; }
namespace NRadEngine { struct SControllerShake; }
namespace NRadEngine { class CInputListener; }
namespace NRadEngine { class CInputDevice; }
namespace NRadEngine { struct SInputCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CInputContext; }
namespace NRadEngine { struct SShakeValues; }
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { struct SInputBindingData; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SInputCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SInputCD) == 1, "sizeof NRadEngine::SInputCD");
struct NRadEngine::SInputCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SInputCD::SProperties) == 32, "sizeof NRadEngine::SInputCD::SProperties");
namespace NRadEngine {
struct SInputAction {
public:
    unsigned __int64 user;
    unsigned __int64 useralias;
    unsigned __int64 alias;
    SInputAction(unsigned __int64, unsigned __int64);
    static __int64 Compare(const ::NRadEngine::SInputAction &, const ::NRadEngine::SInputAction &);
};
}
static_assert(sizeof(::NRadEngine::SInputAction) == 24, "sizeof NRadEngine::SInputAction");
static_assert(offsetof(::NRadEngine::SInputAction, user) == 0, "offsetof NRadEngine::SInputAction::user");
static_assert(offsetof(::NRadEngine::SInputAction, useralias) == 8, "offsetof NRadEngine::SInputAction::useralias");
static_assert(offsetof(::NRadEngine::SInputAction, alias) == 16, "offsetof NRadEngine::SInputAction::alias");
namespace NRadEngine {
struct SControllerShake {
public:
    ::NRadEngine::SControllerShakeData data;
    unsigned __int64 id;
    float timeelapsed;
    ::NRadEngine::SPad<4> pad_;
    SControllerShake(const ::NRadEngine::SControllerShakeData &);
    static __int64 Compare(::NRadEngine::SControllerShake &, const unsigned __int64 &);
};
}
static_assert(sizeof(::NRadEngine::SControllerShake) == 72, "sizeof NRadEngine::SControllerShake");
static_assert(offsetof(::NRadEngine::SControllerShake, data) == 0, "offsetof NRadEngine::SControllerShake::data");
static_assert(offsetof(::NRadEngine::SControllerShake, id) == 56, "offsetof NRadEngine::SControllerShake::id");
static_assert(offsetof(::NRadEngine::SControllerShake, timeelapsed) == 64, "offsetof NRadEngine::SControllerShake::timeelapsed");
static_assert(offsetof(::NRadEngine::SControllerShake, pad_) == 68, "offsetof NRadEngine::SControllerShake::pad_");
namespace NRadEngine {
struct SShakeValues {
public:
    float heavyamp;
    float lightamp;
    float leftbuttonamp;
    float rightbuttonamp;
    SShakeValues(float = 0.0f);
    void Clamp();
};
}
static_assert(sizeof(::NRadEngine::SShakeValues) == 16, "sizeof NRadEngine::SShakeValues");
static_assert(offsetof(::NRadEngine::SShakeValues, heavyamp) == 0, "offsetof NRadEngine::SShakeValues::heavyamp");
static_assert(offsetof(::NRadEngine::SShakeValues, lightamp) == 4, "offsetof NRadEngine::SShakeValues::lightamp");
static_assert(offsetof(::NRadEngine::SShakeValues, leftbuttonamp) == 8, "offsetof NRadEngine::SShakeValues::leftbuttonamp");
static_assert(offsetof(::NRadEngine::SShakeValues, rightbuttonamp) == 12, "offsetof NRadEngine::SShakeValues::rightbuttonamp");
namespace NRadEngine {
struct SInputCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CTable<::NRadEngine::SInputAction> actions;
    unsigned __int64 nextalias;
    ::NRadEngine::CInputListener * listener;
    ::NRadEngine::CInputDevice * devices[6];
    ::NRadEngine::CInputContextStack inputcontextstack;
    ::NRadEngine::CTable<::NRadEngine::SControllerShake> shakes;
    unsigned int vibrationdisabled;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SInputCI) == 248, "sizeof NRadEngine::SInputCI");
static_assert(offsetof(::NRadEngine::SInputCI, dataidx) == 0, "offsetof NRadEngine::SInputCI::dataidx");
static_assert(offsetof(::NRadEngine::SInputCI, actions) == 8, "offsetof NRadEngine::SInputCI::actions");
static_assert(offsetof(::NRadEngine::SInputCI, nextalias) == 64, "offsetof NRadEngine::SInputCI::nextalias");
static_assert(offsetof(::NRadEngine::SInputCI, listener) == 72, "offsetof NRadEngine::SInputCI::listener");
static_assert(offsetof(::NRadEngine::SInputCI, devices) == 80, "offsetof NRadEngine::SInputCI::devices");
static_assert(offsetof(::NRadEngine::SInputCI, inputcontextstack) == 128, "offsetof NRadEngine::SInputCI::inputcontextstack");
static_assert(offsetof(::NRadEngine::SInputCI, shakes) == 184, "offsetof NRadEngine::SInputCI::shakes");
static_assert(offsetof(::NRadEngine::SInputCI, vibrationdisabled) == 240, "offsetof NRadEngine::SInputCI::vibrationdisabled");
static_assert(offsetof(::NRadEngine::SInputCI, pad_) == 244, "offsetof NRadEngine::SInputCI::pad_");
namespace NRadEngine {
class CInputCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SInputCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SInputCI,::NRadEngine::SComponentID> components;
    unsigned __int64 nextshakeid;
protected:
    int InitInputCI(::NRadEngine::SInputCI &, const ::NRadEngine::SInputCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned __int64 FindAlias(::NRadEngine::SInputCI &, unsigned __int64, unsigned __int64) const;
    unsigned __int64 FindAliasWithContext(::NRadEngine::SInputCI &, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    void AddShake(::NRadEngine::SInputCI &, const ::NRadEngine::SControllerShake &);
    void UpdateMotorState(::NRadEngine::SInputCI &);
    void ProcessShakes(::NRadEngine::SInputCI &);
    void EnableMotor(::NRadEngine::SInputCI &, ::NRadEngine::SShakeValues &);
    void DisableMotor(::NRadEngine::SInputCI &);
    float ApplyShakeValue(float, float, unsigned __int64);
    void BindInput(::NRadEngine::SInputCI &, unsigned __int64, const ::NRadEngine::SInputActionData &, unsigned __int64);
    void BindInput(::NRadEngine::SInputCI &, unsigned __int64, unsigned __int64, const ::NRadEngine::SInputBindingData &);
    void BindInput(::NRadEngine::SInputCI &, unsigned __int64, unsigned __int64, ::NRadEngine::CInputDevice &, unsigned __int64);
public:
    void BindInput(::NRadEngine::SCompactPoolHandle, unsigned __int64, const ::NRadEngine::SInputActionData *, unsigned __int64);
protected:
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SInputCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CInputCS::Category_() && a1 == ::NRadEngine::CInputCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CInputCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CInputCS::MT *> &);
    ::NRadEngine::CInputCS * GetST();
    const ::NRadEngine::CInputCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CInputCS *> &);
    ::NRadEngine::CInputCS * UnsafeGetST();
    const ::NRadEngine::CInputCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SInputCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SInputCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SInputCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SInputCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SInputCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SInputCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SInputCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SInputCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SInputCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SInputCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SInputCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SInputCD>(*(CTableXT<SInputCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SInputCD>(*(CTableXT<SInputCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SInputCD::SProperties> *a0) { datatable = a0; }
    CInputCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CInputCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual int Finalize();
    void Update();
    void SetInputDevices(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
    void BindInputs(::NRadEngine::SCompactPoolHandle, unsigned __int64, const ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> &, unsigned __int64);
    void ClearBinding(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64);
    void ClearAllBindingsForUser(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    __int64 Digital(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    float Analog(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    unsigned int Pressed(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    unsigned int Released(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    unsigned int Released(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    unsigned int Held(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *) const;
    float DeviceInputState(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64) const;
    float DeviceInputState(::NRadEngine::SCompactPoolHandle, unsigned __int64, ::NRadEngine::CSymbol64) const;
    void RefreshInput(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::CInputContext *);
    void StopMotor(::NRadEngine::SCompactPoolHandle);
    unsigned __int64 Shake(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SControllerShakeData);
    void RemoveShakes(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void RemoveShake(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    unsigned int IsShakeActive(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void UpdateShake(::NRadEngine::SCompactPoolHandle, unsigned __int64, ::NRadEngine::SControllerShakeData);
    unsigned int VibrationDisabled(::NRadEngine::SCompactPoolHandle) const;
    void SetVibrationDisabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void PushInputContext(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CInputContext *);
    void PopInputContext(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CInputContext *);
    void DeferredStopMotor(::NRadEngine::SCompactPoolHandle);
    void DeferredSetVibrationDisabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    ::NRadEngine::CFuture<unsigned __int64> DeferredShake(::NRadEngine::SCompactPoolHandle a1, ::NRadEngine::SControllerShakeData a2) {
        return ::NRadEngine::CDeferredMethodQueue::SFunctor2<unsigned __int64, NRadEngine::CInputCS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::SControllerShakeData>::QueueMethod(__MethodQueue(), this, &NRadEngine::CInputCS::Shake, a1, a2);
    }
    void DeferredRemoveShake(SCompactPoolHandle a1, unsigned __int64 a2) { CDeferredMethodQueue::SFunctor2<void, CInputCS, SCompactPoolHandle, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CInputCS::RemoveShake, a1, a2); }
    void DeferredUpdateShake(SCompactPoolHandle cmpt, unsigned __int64 id, SControllerShakeData data) {
        CDeferredMethodQueue::SFunctor3<void,CInputCS,SCompactPoolHandle,unsigned __int64,SControllerShakeData>::QueueMethod(__MethodQueue(), this, &CInputCS::UpdateShake, cmpt, id, data);
    }
    void DeferredPushInputContext(SCompactPoolHandle a1, CInputContext *a2) { CDeferredMethodQueue::SFunctor2<void, CInputCS, SCompactPoolHandle, CInputContext *>::QueueMethod(__MethodQueue(), this, &CInputCS::PushInputContext, a1, a2); }
    void DeferredPopInputContext(SCompactPoolHandle h, CInputContext * context) {
        CDeferredMethodQueue::SFunctor2<void,CInputCS,SCompactPoolHandle,CInputContext *>::QueueMethod(__MethodQueue(), this, &CInputCS::PopInputContext, h, context);
    }
    void DeferredBindInput(SCompactPoolHandle a1, unsigned __int64 a2, const SInputActionData *a3, unsigned __int64 a4) { CDeferredMethodQueue::SFunctor4<void, CInputCS, SCompactPoolHandle, unsigned __int64, const SInputActionData *, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CInputCS::BindInput, a1, a2, a3, a4); }
    void DeferredClearBinding(SCompactPoolHandle component, unsigned __int64 user, unsigned __int64 useralias) {
        CDeferredMethodQueue::SFunctor3<void,CInputCS,SCompactPoolHandle,unsigned __int64,unsigned __int64>::QueueMethod(__MethodQueue(), this, &CInputCS::ClearBinding, component, user, useralias);
    }
};
}
static_assert(sizeof(::NRadEngine::CInputCS) == 296, "sizeof NRadEngine::CInputCS");
static_assert(offsetof(::NRadEngine::CInputCS, datatable) == 168, "offsetof NRadEngine::CInputCS::datatable");
static_assert(offsetof(::NRadEngine::CInputCS, components) == 176, "offsetof NRadEngine::CInputCS::components");
static_assert(offsetof(::NRadEngine::CInputCS, nextshakeid) == 288, "offsetof NRadEngine::CInputCS::nextshakeid");
struct NRadEngine::CInputCS::MT : public ::NRadEngine::CInputCS {
public:
};
static_assert(sizeof(::NRadEngine::CInputCS::MT) == 296, "sizeof NRadEngine::CInputCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
inline __int64 SInputAction::Compare(const SInputAction &a, const SInputAction &b) {
    if (a.user < b.user)
        return -1;
    else if (a.user > b.user)
        return 1;
    return a.useralias < b.useralias ? -1 : (a.useralias > b.useralias ? 1 : 0);
}
}
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CInputCS::PushInputContext(::NRadEngine::SCompactPoolHandle component, ::NRadEngine::CInputContext *context)
{
    SInputCI &ci = components.Get(component);
    ci.inputcontextstack.PushContext(context);
}
}
#include "engine/libs/input/data/sinputdata.h"

namespace NRadEngine {
inline CInputCS::CInputCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
inline SInputCD::SProperties::SProperties() {}
}
namespace NRadEngine {
template <class I> int SInputCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}

namespace NRadEngine {
inline CInputCS *CInputCS::GetST() { return GetSTInternal<CInputCS>(); }
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

#include "engine/libs/input/data/scontrollershakedata.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CInputCS::~CInputCS() {}
}

#include "engine/libs/input/data/scontrollershakedata.h"
inline NRadEngine::SControllerShake::SControllerShake(const SControllerShakeData &d) {
    data = d;
    timeelapsed = 0.0f;
    id = 0;
}

namespace NRadEngine {
inline __int64 SControllerShake::Compare(SControllerShake &a, const unsigned __int64 &priority) {
    if (a.data.priority > priority)
        return 1;
    else if (a.data.priority != priority)
        return -1;
    return 0;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/input/cinputdevice.h"
namespace NRadEngine {
inline SShakeValues::SShakeValues(float amp) : heavyamp(amp), lightamp(amp), leftbuttonamp(amp), rightbuttonamp(amp) {}
inline void SShakeValues::Clamp() {
    heavyamp = CMath::Clamp(heavyamp, 0.0f, 1.0f);
    lightamp = CMath::Clamp(lightamp, 0.0f, 1.0f);
    leftbuttonamp = CMath::Clamp(leftbuttonamp, 0.0f, 1.0f);
    rightbuttonamp = CMath::Clamp(rightbuttonamp, 0.0f, 1.0f);
}
inline void CInputCS::DisableMotor(SInputCI &ci) {
    if (ci.devices[0])
        ((const CGamepadInputDevice *)ci.devices[0])->DisableMotor();
}
inline void CInputCS::EnableMotor(SInputCI &ci, SShakeValues &values) {
    if (ci.devices[0])
        ((const CGamepadInputDevice *)ci.devices[0])->EnableMotor(values.heavyamp, values.lightamp, values.leftbuttonamp, values.rightbuttonamp);
}
}

namespace NRadEngine {
inline void CInputCS::PopInputContext(SCompactPoolHandle h, CInputContext *context) {
    SInputCI &ci = components.Get(h);
    ci.inputcontextstack.PopContext(context);
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SInputCD::SProperties::ComponentType() { return RAD_SYM("ncaInput"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SInputCD::SProperties::DefaultName() { return ::NRadEngine::SInputCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
