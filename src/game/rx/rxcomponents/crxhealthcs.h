#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SRxHealthCI; }}
namespace NRadEngine { namespace NRadGame { struct SOnHealthModifiedCb; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CRxHealthCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SOnHealthModifiedCb {
public:
    void (* func)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float);
    void *context;
    SOnHealthModifiedCb();
    SOnHealthModifiedCb(void (*)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float), void *);
    static __int64 Compare(const ::NRadEngine::NRadGame::SOnHealthModifiedCb &, const ::NRadEngine::NRadGame::SOnHealthModifiedCb &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SOnHealthModifiedCb) == 16, "sizeof NRadEngine::NRadGame::SOnHealthModifiedCb");
static_assert(offsetof(::NRadEngine::NRadGame::SOnHealthModifiedCb, func) == 0, "offsetof NRadEngine::NRadGame::SOnHealthModifiedCb::func");
static_assert(offsetof(::NRadEngine::NRadGame::SOnHealthModifiedCb, context) == 8, "offsetof NRadEngine::NRadGame::SOnHealthModifiedCb::context");
namespace NRadEngine { namespace NRadGame {
struct SRxHealthCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxHealthCD) == 1, "sizeof NRadEngine::NRadGame::SRxHealthCD");
struct NRadEngine::NRadGame::SRxHealthCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float damagereduction;
    float maxhealth;
    unsigned int startinvulnerable;
    unsigned int startneverdie;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SRxHealthCD::SProperties) == 48, "sizeof NRadEngine::NRadGame::SRxHealthCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCD::SProperties, damagereduction) == 32, "offsetof NRadEngine::NRadGame::SRxHealthCD::SProperties::damagereduction");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCD::SProperties, maxhealth) == 36, "offsetof NRadEngine::NRadGame::SRxHealthCD::SProperties::maxhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCD::SProperties, startinvulnerable) == 40, "offsetof NRadEngine::NRadGame::SRxHealthCD::SProperties::startinvulnerable");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCD::SProperties, startneverdie) == 44, "offsetof NRadEngine::NRadGame::SRxHealthCD::SProperties::startneverdie");
namespace NRadEngine { namespace NRadGame {
struct SRxHealthCI {
public:
    ::NRadEngine::CSymbol64 deathevent;
    float health;
    float maxhealth;
    float minhealth;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int dataidx;
    ::NRadEngine::SCompactPoolHandle sound;
    ::NRadEngine::CSymbol64 lastdamagetype;
    unsigned __int64 invulnerablerefcount;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SOnHealthModifiedCb> healthmodcallbacks;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxHealthCI) == 104, "sizeof NRadEngine::NRadGame::SRxHealthCI");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, deathevent) == 0, "offsetof NRadEngine::NRadGame::SRxHealthCI::deathevent");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, health) == 8, "offsetof NRadEngine::NRadGame::SRxHealthCI::health");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, maxhealth) == 12, "offsetof NRadEngine::NRadGame::SRxHealthCI::maxhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, minhealth) == 16, "offsetof NRadEngine::NRadGame::SRxHealthCI::minhealth");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, flags) == 20, "offsetof NRadEngine::NRadGame::SRxHealthCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, dataidx) == 24, "offsetof NRadEngine::NRadGame::SRxHealthCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, sound) == 28, "offsetof NRadEngine::NRadGame::SRxHealthCI::sound");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, lastdamagetype) == 32, "offsetof NRadEngine::NRadGame::SRxHealthCI::lastdamagetype");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, invulnerablerefcount) == 40, "offsetof NRadEngine::NRadGame::SRxHealthCI::invulnerablerefcount");
static_assert(offsetof(::NRadEngine::NRadGame::SRxHealthCI, healthmodcallbacks) == 48, "offsetof NRadEngine::NRadGame::SRxHealthCI::healthmodcallbacks");
namespace NRadEngine { namespace NRadGame {
class CRxHealthCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxHealthCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SRxHealthCI,::NRadEngine::SComponentID> components;
protected:
    int InitHealthCI(::NRadEngine::NRadGame::SRxHealthCI &, const ::NRadEngine::NRadGame::SRxHealthCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void NotifyHealthModCbs(::NRadEngine::NRadGame::SRxHealthCI &, float, float);
    void SetSoundSwitch(::NRadEngine::NRadGame::SRxHealthCI &, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SRxHealthCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxHealthCS::Category_() && a1 == ::NRadEngine::NRadGame::CRxHealthCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CRxHealthCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxHealthCS::MT *> &);
    ::NRadEngine::NRadGame::CRxHealthCS * GetST();
    const ::NRadEngine::NRadGame::CRxHealthCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxHealthCS *> &);
    ::NRadEngine::NRadGame::CRxHealthCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CRxHealthCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SRxHealthCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SRxHealthCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SRxHealthCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SRxHealthCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SRxHealthCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxHealthCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxHealthCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SRxHealthCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxHealthCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxHealthCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SRxHealthCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SRxHealthCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SRxHealthCD>(*(CTableXT<SRxHealthCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SRxHealthCD>(*(CTableXT<SRxHealthCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxHealthCD::SProperties> *a0) { datatable = a0; }
    CRxHealthCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CRxHealthCS();
    virtual int Initialize();
    virtual int Shutdown();
    float Health(::NRadEngine::SCompactPoolHandle) const;
    float MaxHealth(::NRadEngine::SCompactPoolHandle) const;
    float MinHealth(::NRadEngine::SCompactPoolHandle) const;
    float HealthPercentage(::NRadEngine::SCompactPoolHandle) const;
    unsigned int AtMaxHealth(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsDead(::NRadEngine::SCompactPoolHandle) const;
    unsigned int HasDamageReduction(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Invulnerable(::NRadEngine::SCompactPoolHandle) const;
    unsigned int NeverDie(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UseMinHealth(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 LastDamageType(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 DeathEvent(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 DeathDamageType(::NRadEngine::SCompactPoolHandle) const;
    void SetHealth(::NRadEngine::SCompactPoolHandle, float);
    void SetMaxHealth(::NRadEngine::SCompactPoolHandle, float);
    void SetMinHealth(::NRadEngine::SCompactPoolHandle, float);
    void Heal(::NRadEngine::SCompactPoolHandle, float);
    void AddHealthModifiedCb(::NRadEngine::SCompactPoolHandle, void (*)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float), void *);
    void RemoveHealthModifiedCb(::NRadEngine::SCompactPoolHandle, void (*)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float), void *);
    void SetInvulnerable(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetDamageReduction(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetNeverDie(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetUseMinHealth(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetDeathEvent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void DealDamage(::NRadEngine::SCompactPoolHandle, float, ::NRadEngine::CSymbol64);
    void Revive(::NRadEngine::SCompactPoolHandle);
    void ReviveWithSetHealth(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetHealth(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetMaxHealth(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSetMinHealth(SCompactPoolHandle h, float v) {
        CDeferredMethodQueue::SFunctor2<void,CRxHealthCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::SetMinHealth, h, v);
    }
    void DeferredHeal(SCompactPoolHandle h, float amount) {
        CDeferredMethodQueue::SFunctor2<void, CRxHealthCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::Heal, h, amount);
    }
    void DeferredAddHealthModifiedCb(::NRadEngine::SCompactPoolHandle, void (*)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float), void *);
    void DeferredRemoveHealthModifiedCb(::NRadEngine::SCompactPoolHandle, void (*)(void *, ::NRadEngine::NRadGame::SRxHealthCI *, float, float), void *);
    void DeferredSetInvulnerable(SCompactPoolHandle handle, unsigned int value) {
        CDeferredMethodQueue::SFunctor2<void, CRxHealthCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::SetInvulnerable, handle, value);
    }
    void DeferredSetDamageReduction(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetNeverDie(SCompactPoolHandle handle, unsigned int value) {
        CDeferredMethodQueue::SFunctor2<void, CRxHealthCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::SetNeverDie, handle, value);
    }
    void DeferredSetUseMinHealth(SCompactPoolHandle handle, unsigned int value) {
        CDeferredMethodQueue::SFunctor2<void, CRxHealthCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::SetUseMinHealth, handle, value);
    }
    void DeferredSetDeathEvent(SCompactPoolHandle h, CSymbol64 deathevent) {
        CDeferredMethodQueue::SFunctor2<void, CRxHealthCS, SCompactPoolHandle, CSymbol64>::QueueMethod(__MethodQueue(), this, &CRxHealthCS::SetDeathEvent, h, deathevent);
    }
    void DeferredDealDamage(::NRadEngine::SCompactPoolHandle, float, ::NRadEngine::CSymbol64);
    void DeferredRevive(::NRadEngine::SCompactPoolHandle);
    void DeferredReviveWithSetHealth(::NRadEngine::SCompactPoolHandle, float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxHealthCS) == 288, "sizeof NRadEngine::NRadGame::CRxHealthCS");
static_assert(offsetof(::NRadEngine::NRadGame::CRxHealthCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CRxHealthCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CRxHealthCS, components) == 176, "offsetof NRadEngine::NRadGame::CRxHealthCS::components");
struct NRadEngine::NRadGame::CRxHealthCS::MT : public ::NRadEngine::NRadGame::CRxHealthCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CRxHealthCS::MT) == 288, "sizeof NRadEngine::NRadGame::CRxHealthCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine { namespace NRadGame {
static ::NRadEngine::CSymbol64 kDeathDamageType = RAD_SYM("Death");
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SRxHealthCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(damagereduction);
    RAD_INSPECT(maxhealth);
    RAD_INSPECT(startinvulnerable);
    RAD_INSPECT(startneverdie);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
inline SRxHealthCD::SProperties::SProperties() : damagereduction(0.0f), maxhealth(1e+02f), startinvulnerable(0), startneverdie(0) {}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CRxHealthCS::IsDead(SCompactPoolHandle h) const { return components.Get(h).flags.True(1); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CRxHealthCS::SetInvulnerable(SCompactPoolHandle handle, unsigned int invulnerable) {
    SRxHealthCI &ci = components.Get(handle);
    RAD_ASSERT(invulnerable || ci.invulnerablerefcount > 0);
    ci.invulnerablerefcount += invulnerable ? 1 : -1;
}
inline void CRxHealthCS::SetNeverDie(SCompactPoolHandle handle, unsigned int value) { components.Get(handle).flags.SetTo(2, value); }
inline void CRxHealthCS::SetUseMinHealth(SCompactPoolHandle handle, unsigned int value) { components.Get(handle).flags.SetTo(8, value); }
} }

namespace NRadEngine { namespace NRadGame {
} }

namespace NRadEngine { namespace NRadGame {
} }

namespace NRadEngine { namespace NRadGame {
} }

#include "engine/libs/components/csoundcs.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
inline void CRxHealthCS::SetSoundSwitch(SRxHealthCI &ci, unsigned int) {
    CSoundCS::MT *sound = gamespace->FindComponentSystemMT<CSoundCS>();
    if (sound)
        sound->IsComponentValid(ci.sound);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CRxHealthCS::SetMinHealth(SCompactPoolHandle h, float v) {
    SRxHealthCI &c = components.Get(h);
    float m = CMath::Min(c.maxhealth, v);
    c.minhealth = m;
    if (m > c.health) c.health = m;
}
inline void CRxHealthCS::SetDeathEvent(SCompactPoolHandle component, CSymbol64 evt) { components.Get(component).deathevent = evt; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::NRadGame::CRxHealthCS::NotifyHealthModCbs(::NRadEngine::NRadGame::SRxHealthCI &, float, float) {}
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SRxHealthCD::SProperties::ComponentType() { return RAD_SYM("RxHealth"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SRxHealthCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SRxHealthCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
