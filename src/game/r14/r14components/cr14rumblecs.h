#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class SR14RumbleData; }}
namespace NRadEngine { namespace NRadGame { struct SRumble; }}
namespace NRadEngine { class CMotionControllerInputDevice; }
namespace NRadEngine { namespace NRadGame { struct SR14RumbleCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14RumbleCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleCD) == 1, "sizeof NRadEngine::NRadGame::SR14RumbleCD");
struct NRadEngine::NRadGame::SR14RumbleCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14RumbleCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SRumble {
public:
    ::NRadEngine::NRadGame::SR14RumbleData data;
    unsigned __int64 id;
    float timeelapsed;
    unsigned int usebufferedvalues;
    ::NRadEngine::CFixedTable<float,3> ltbufferedvalues;
    ::NRadEngine::CFixedTable<float,3> rtbufferedvalues;
    SRumble(const ::NRadEngine::NRadGame::SR14RumbleData &);
    SRumble();
    static __int64 Compare(::NRadEngine::NRadGame::SRumble &, const unsigned __int64 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRumble) == 96, "sizeof NRadEngine::NRadGame::SRumble");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, data) == 0, "offsetof NRadEngine::NRadGame::SRumble::data");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, id) == 40, "offsetof NRadEngine::NRadGame::SRumble::id");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, timeelapsed) == 48, "offsetof NRadEngine::NRadGame::SRumble::timeelapsed");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, usebufferedvalues) == 52, "offsetof NRadEngine::NRadGame::SRumble::usebufferedvalues");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, ltbufferedvalues) == 56, "offsetof NRadEngine::NRadGame::SRumble::ltbufferedvalues");
static_assert(offsetof(::NRadEngine::NRadGame::SRumble, rtbufferedvalues) == 76, "offsetof NRadEngine::NRadGame::SRumble::rtbufferedvalues");
namespace NRadEngine { namespace NRadGame {
struct SR14RumbleCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CMotionControllerInputDevice * mc;
    ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SRumble> shakes;
    unsigned int vibrationdisabled;
    ::NRadEngine::SPad<4> pad_;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RumbleCI) == 56, "sizeof NRadEngine::NRadGame::SR14RumbleCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RumbleCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleCI, mc) == 8, "offsetof NRadEngine::NRadGame::SR14RumbleCI::mc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleCI, shakes) == 16, "offsetof NRadEngine::NRadGame::SR14RumbleCI::shakes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleCI, vibrationdisabled) == 48, "offsetof NRadEngine::NRadGame::SR14RumbleCI::vibrationdisabled");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RumbleCI, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14RumbleCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14RumbleCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RumbleCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RumbleCI,::NRadEngine::SComponentID> components;
    unsigned __int64 nextshakeid;
protected:
    int InitRumbleCI(::NRadEngine::NRadGame::SR14RumbleCI &, const ::NRadEngine::NRadGame::SR14RumbleCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void AddShake(::NRadEngine::NRadGame::SR14RumbleCI &, const ::NRadEngine::NRadGame::SRumble &);
    float ApplyShakeValue(float, float, unsigned __int64);
    void UpdateRumble(::NRadEngine::NRadGame::SR14RumbleCI &);
    void ProcessShakes(::NRadEngine::NRadGame::SR14RumbleCI &, float);
    void DisableMotor(::NRadEngine::NRadGame::SR14RumbleCI &);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14RumbleCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RumbleCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RumbleCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RumbleCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RumbleCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RumbleCS * GetST();
    const ::NRadEngine::NRadGame::CR14RumbleCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RumbleCS *> &);
    ::NRadEngine::NRadGame::CR14RumbleCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RumbleCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RumbleCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RumbleCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RumbleCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RumbleCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RumbleCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RumbleCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const
    {
        return GetComponentPropertiesDataT<SR14RumbleCD>(*(CTableXT<SR14RumbleCD::SProperties> *)dest, destactor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RumbleCD>(*(CTableXT<SR14RumbleCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RumbleCD::SProperties> *a0) { datatable = a0; }
    CR14RumbleCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RumbleCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned __int64 Shake(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14RumbleData);
    void RemoveShake(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void RemoveFutureShake(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CFuture<unsigned __int64>);
    unsigned int IsShakeActive(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void UpdateShake(::NRadEngine::SCompactPoolHandle, unsigned __int64, float, float);
    void UpdateShake(::NRadEngine::SCompactPoolHandle, unsigned __int64, ::NRadEngine::CFixedTable<float,3> *, ::NRadEngine::CFixedTable<float,3> *);
    unsigned int VibrationDisabled(::NRadEngine::SCompactPoolHandle) const;
    void SetVibrationDisabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetMCInputDevice(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    static void Noise(float, float, float, float, float, ::NRadEngine::CFixedTable<float,3> &);
    void DeferredSetVibrationDisabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    CFuture<unsigned __int64> DeferredShake(SCompactPoolHandle component, SR14RumbleData data) {
        return CDeferredMethodQueue::SFunctor2<unsigned __int64, CR14RumbleCS, SCompactPoolHandle, SR14RumbleData>::QueueMethod(__MethodQueue(), this, &CR14RumbleCS::Shake, component, data);
    }
    void DeferredRemoveShake(SCompactPoolHandle component, unsigned __int64 shakeid) {
        CDeferredMethodQueue::SFunctor2<void, CR14RumbleCS, SCompactPoolHandle, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CR14RumbleCS::RemoveShake, component, shakeid);
    }
    void DeferredRemoveFutureShake(SCompactPoolHandle component, CFuture<unsigned __int64> shakeid)
    {
        CDeferredMethodQueue::SFunctor2<void, CR14RumbleCS, SCompactPoolHandle, CFuture<unsigned __int64> >::QueueMethod(__MethodQueue(), this, &CR14RumbleCS::RemoveFutureShake, component, shakeid);
    }
    void DeferredUpdateShake(SCompactPoolHandle a1, unsigned __int64 a2, float a3, float a4)
    {
        CDeferredMethodQueue::SFunctor4<void, CR14RumbleCS, SCompactPoolHandle, unsigned __int64, float, float>::QueueMethod(__MethodQueue(), this, &CR14RumbleCS::UpdateShake, a1, a2, a3, a4);
    }
    void DeferredUpdateShake(SCompactPoolHandle component, unsigned __int64 shakeid, CFixedTable<float, 3> *left, CFixedTable<float, 3> *right) {
        CDeferredMethodQueue::SFunctor4<void, CR14RumbleCS, SCompactPoolHandle, unsigned __int64, CFixedTable<float, 3> *, CFixedTable<float, 3> *>::QueueMethod(__MethodQueue(), this, &CR14RumbleCS::UpdateShake, component, shakeid, left, right);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleCS) == 296, "sizeof NRadEngine::NRadGame::CR14RumbleCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RumbleCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14RumbleCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RumbleCS, nextshakeid) == 288, "offsetof NRadEngine::NRadGame::CR14RumbleCS::nextshakeid");
struct NRadEngine::NRadGame::CR14RumbleCS::MT : public ::NRadEngine::NRadGame::CR14RumbleCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RumbleCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14RumbleCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {

}}

namespace NRadEngine { namespace NRadGame {
inline CR14RumbleCS::CR14RumbleCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RumbleCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RumbleCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

inline __int64 NRadEngine::NRadGame::SRumble::Compare(SRumble &a, const unsigned __int64 &b) {
    if (a.data.priority > b)
        return 1;
    else if (a.data.priority != b)
        return -1;
    return 0;
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SRumble::SRumble() { timeelapsed = 0.0f; id = 0; usebufferedvalues = 0; }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RumbleCD::SProperties::ComponentType() { return RAD_SYM("R14Rumble"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14RumbleCS::~CR14RumbleCS() {}
}}
