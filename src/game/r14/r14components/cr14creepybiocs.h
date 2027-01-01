#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/smeteredcomponentevent.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "game/r14/r14components/cr14creepstates.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14CreepyBioCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14CreepyBioCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { struct SMeteredComponentEvent; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { namespace NRadGame {
struct SR14CreepyBioCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreepyBioCD) == 1, "sizeof NRadEngine::NRadGame::SR14CreepyBioCD");
struct NRadEngine::NRadGame::SR14CreepyBioCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int vtxcolor;
    float initialstate;
    ::NRadEngine::CAssetName qtzactiveamp;
    ::NRadEngine::CAssetName qtzactivehz;
    ::NRadEngine::CAssetName qtzaggroamp;
    ::NRadEngine::CAssetName qtzaggrohz;
    ::NRadEngine::SMeteredComponentEvent eventactive;
    ::NRadEngine::SMeteredComponentEvent eventinactive;
    ::NRadEngine::SMeteredComponentEvent eventaggressive;
    ::NRadEngine::SMeteredComponentEvent eventrelaxed;
    ::NRadEngine::SMeteredComponentEvent eventactivecutter;
    ::NRadEngine::SMeteredComponentEvent eventinactivecutter;
    SProperties() : initialstate(0.0f) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(vtxcolor);
        RAD_INSPECT(initialstate);
        RAD_INSPECT_AS(qtzactiveamp, "QuantizerActiveAmp");
        RAD_INSPECT_AS(qtzactivehz, "QuantizerActiveHz");
        RAD_INSPECT_AS(qtzaggroamp, "QuantizerAggroAmp");
        RAD_INSPECT_AS(qtzaggrohz, "QuantizerAggroHz");
        RAD_INSPECT(eventactive);
        RAD_INSPECT(eventinactive);
        RAD_INSPECT(eventaggressive);
        RAD_INSPECT(eventrelaxed);
        RAD_INSPECT(eventactivecutter);
        RAD_INSPECT(eventinactivecutter);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties) == 456, "sizeof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, vtxcolor) == 32, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::vtxcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, initialstate) == 36, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::initialstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, qtzactiveamp) == 40, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::qtzactiveamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, qtzactivehz) == 48, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::qtzactivehz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, qtzaggroamp) == 56, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::qtzaggroamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, qtzaggrohz) == 64, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::qtzaggrohz");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventactive) == 72, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventinactive) == 136, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventinactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventaggressive) == 200, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventaggressive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventrelaxed) == 264, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventrelaxed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventactivecutter) == 328, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventactivecutter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties, eventinactivecutter) == 392, "offsetof NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::eventinactivecutter");
namespace NRadEngine { namespace NRadGame {
struct SR14CreepyBioCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CSphere sphere;
    float activity;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int currentstate;
    unsigned int prevstate;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CreepyBioCS> hself;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int SpinUp() const;
    void SetSpinUp(unsigned int);
    unsigned int NormalPower() const;
    void SetNormalPower(unsigned int);
    unsigned int CutterPower() const;
    void SetCutterPower(unsigned int);
    unsigned int CutterPowerPrev() const;
    void SetCutterPowerPrev(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreepyBioCI) == 88, "sizeof NRadEngine::NRadGame::SR14CreepyBioCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, sphere) == 8, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::sphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, activity) == 24, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::activity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, flags) == 28, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, currentstate) == 32, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::currentstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, prevstate) == 36, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::prevstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreepyBioCI, hself) == 40, "offsetof NRadEngine::NRadGame::SR14CreepyBioCI::hself");
namespace NRadEngine { namespace NRadGame {
class CR14CreepyBioCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14CreepyBioCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::C4Vector> states;
    ::NRadEngine::CTable<::NRadEngine::C2Vector> funcparams;
    ::NRadEngine::CQuantizerInstance activeampqtz;
    ::NRadEngine::CQuantizerInstance activehzqtz;
    ::NRadEngine::CQuantizerInstance aggroampqtz;
    ::NRadEngine::CQuantizerInstance aggrohzqtz;
    ::NRadEngine::CR14CreepStates creepstates;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playercshandle;
    unsigned __int64 eventcbhandle;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SMeteredComponentEvent> eventbuffer;
    ::NRadEngine::SCompactPoolHandle hlasthit;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::C3Vector cachedplayerpos;
    float cacheddt;
    float thresholddanger;
    float thresholdaggressive;
protected:
    int InitCreepyBioCI(::NRadEngine::NRadGame::SR14CreepyBioCI &, const ::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    void FireEvents();
    void FireEvent(const SMeteredComponentEvent &event)
    {
        if (event.name != kEmptySymbol) {
            if (eventbuffer.FindKey(event.name) == (unsigned __int64)-1 && !eventbuffer.Full()) {
                eventbuffer.InsertSorted(event.name, &event);
                gamespace->SendComponentEventGlobal(event);
            }
        }
    }
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CreepyBioCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14CreepyBioCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14CreepyBioCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CreepyBioCS::MT *> &);
    ::NRadEngine::NRadGame::CR14CreepyBioCS * GetST();
    const ::NRadEngine::NRadGame::CR14CreepyBioCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CreepyBioCS *> &);
    ::NRadEngine::NRadGame::CR14CreepyBioCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14CreepyBioCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14CreepyBioCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CreepyBioCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CreepyBioCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14CreepyBioCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14CreepyBioCD>(*(CTableXT<SR14CreepyBioCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14CreepyBioCD>(*(CTableXT<SR14CreepyBioCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CreepyBioCD::SProperties> * p) { datatable = p; }
    CR14CreepyBioCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14CreepyBioCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    void Update();
    void UpdateMT(unsigned int, unsigned int);
    void UpdateCreepStates();
    void UpdateRenderingGlobal();
    float Radius(::NRadEngine::SCompactPoolHandle) const;
    void SetLastHit(::NRadEngine::SCompactPoolHandle);
    static void SetLastHit(const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CreepyBioCS> &);
    static ::NRadEngine::NRadGame::SR14DangerUtils::ER14BioDanger QueryCreepDanger(const ::NRadEngine::NRadGame::SMeshHit &);
    static ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CreepyBioCS> GetTarget(const ::NRadEngine::NRadGame::SMeshHit &);
    void Cut(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredCut(SCompactPoolHandle h, unsigned int cut) {
        CDeferredMethodQueue::SFunctor2<void,CR14CreepyBioCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14CreepyBioCS::Cut, h, cut);
    }
    template <class T0> unsigned int QueryCreepStates(const T0 &target) const
    {
        unsigned int result = 0;
        for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
            const SR14CreepyBioCI &ci = components.entries[i];
            const unsigned __int64 dataidx = ci.dataidx;
            if (ci.sphere.Intersects(target)) {
                result = 1;
                const C4Vector &state = states[(*datatable)[dataidx].vtxcolor];
                if (state.x >= thresholddanger) {
                    result = 2;
                    if (state.y >= thresholdaggressive)
                        result = 3;
                }
                break;
            }
        }
        return result;
    }
    template <class T0> CComponentHandle<CR14CreepyBioCS> GetTarget(const T0 &target) const
    {
        CComponentHandle<CR14CreepyBioCS> handle;
        for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
            const SR14CreepyBioCI &ci = components.entries[i];
            if (ci.sphere.Intersects(target))
                return ci.hself;
        }
        return handle;
    }
    template <class T0> SR14DangerUtils::ER14BioDanger QueryCreepDanger(const T0 &target) const
    {
        unsigned int intersects = 0;
        for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
            const SR14CreepyBioCI &ci = components.entries[i];
            const unsigned __int64 dataidx = ci.dataidx;
            if (ci.sphere.Intersects(target)) {
                const C4Vector &state = states[(*datatable)[dataidx].vtxcolor];
                intersects = 1;
                if (state.x >= thresholddanger)
                    return SR14DangerUtils::eBDActiveCreep;
            }
        }
        return intersects ? SR14DangerUtils::eBDInactiveCreep : SR14DangerUtils::eBDNoDanger;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepyBioCS) == 712, "sizeof NRadEngine::NRadGame::CR14CreepyBioCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, states) == 288, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::states");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, funcparams) == 344, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::funcparams");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, activeampqtz) == 400, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::activeampqtz");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, activehzqtz) == 424, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::activehzqtz");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, aggroampqtz) == 448, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::aggroampqtz");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, aggrohzqtz) == 472, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::aggrohzqtz");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, creepstates) == 496, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::creepstates");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, playercshandle) == 560, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::playercshandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, eventcbhandle) == 608, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::eventcbhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, eventbuffer) == 616, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::eventbuffer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, hlasthit) == 680, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::hlasthit");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, pad_) == 684, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, cachedplayerpos) == 688, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::cachedplayerpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, cacheddt) == 700, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::cacheddt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, thresholddanger) == 704, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::thresholddanger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreepyBioCS, thresholdaggressive) == 708, "offsetof NRadEngine::NRadGame::CR14CreepyBioCS::thresholdaggressive");
struct NRadEngine::NRadGame::CR14CreepyBioCS::MT : public ::NRadEngine::NRadGame::CR14CreepyBioCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreepyBioCS::MT) == 712, "sizeof NRadEngine::NRadGame::CR14CreepyBioCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline float CR14CreepyBioCS::Radius(SCompactPoolHandle h) const { return components.Get(h).sphere.r; }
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

inline void NRadEngine::NRadGame::CR14CreepyBioCS::UpdateCreepStates() { creepstates.UpdateCreepStates(states); }
inline void NRadEngine::NRadGame::CR14CreepyBioCS::SetLastHit(::NRadEngine::SCompactPoolHandle h) { hlasthit = h; }
inline unsigned int NRadEngine::NRadGame::CR14CreepyBioCS::GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CreepyBioCS *> &systems) { return GlobalGetSTInternal<CR14CreepyBioCS>(systems); }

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

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14CreepyBioCD::SProperties::ComponentType() { return RAD_SYM("R14CreepyBio"); }
inline unsigned int NRadEngine::NRadGame::SR14CreepyBioCI::CutterPower() const { return flags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14CreepyBioCI::CutterPowerPrev() const { return flags.True(8); }
inline unsigned int NRadEngine::NRadGame::SR14CreepyBioCI::NormalPower() const { return flags.True(2); }
inline void NRadEngine::NRadGame::SR14CreepyBioCI::SetCutterPower(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14CreepyBioCI::SetCutterPowerPrev(unsigned int a0) { flags.SetTo(8, a0); }
inline void NRadEngine::NRadGame::SR14CreepyBioCI::SetNormalPower(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14CreepyBioCI::SetSpinUp(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::NRadGame::SR14CreepyBioCI::SpinUp() const { return flags.True(1); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
