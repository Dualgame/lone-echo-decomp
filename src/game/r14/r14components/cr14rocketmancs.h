#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14RocketManCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RocketManCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14RocketManCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RocketManCD) == 1, "sizeof NRadEngine::NRadGame::SR14RocketManCD");
struct NRadEngine::NRadGame::SR14RocketManCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RocketManCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14RocketManCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14RocketManCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> trans;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> ti;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    float speed;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CQuaternion curplayerori;
    ::NRadEngine::CQuaternion lastrocketori;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RocketManCI) == 128, "sizeof NRadEngine::NRadGame::SR14RocketManCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RocketManCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, trans) == 8, "offsetof NRadEngine::NRadGame::SR14RocketManCI::trans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, ti) == 24, "offsetof NRadEngine::NRadGame::SR14RocketManCI::ti");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, hplayer) == 40, "offsetof NRadEngine::NRadGame::SR14RocketManCI::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, speed) == 88, "offsetof NRadEngine::NRadGame::SR14RocketManCI::speed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, pad_) == 92, "offsetof NRadEngine::NRadGame::SR14RocketManCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, curplayerori) == 96, "offsetof NRadEngine::NRadGame::SR14RocketManCI::curplayerori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RocketManCI, lastrocketori) == 112, "offsetof NRadEngine::NRadGame::SR14RocketManCI::lastrocketori");
namespace NRadEngine { namespace NRadGame {
class CR14RocketManCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RocketManCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RocketManCI,::NRadEngine::SComponentID> components;
protected:
    int InitRocketManCI(::NRadEngine::NRadGame::SR14RocketManCI &, const ::NRadEngine::NRadGame::SR14RocketManCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14RocketManCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RocketManCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RocketManCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RocketManCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RocketManCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RocketManCS * GetST();
    const ::NRadEngine::NRadGame::CR14RocketManCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RocketManCS *> &);
    ::NRadEngine::NRadGame::CR14RocketManCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RocketManCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RocketManCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RocketManCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RocketManCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RocketManCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RocketManCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RocketManCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14RocketManCD>(*(CTableXT<SR14RocketManCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RocketManCD>(*(CTableXT<SR14RocketManCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RocketManCD::SProperties> * p) { datatable = p; }
    CR14RocketManCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RocketManCS();
    void FlyMeToTheMoon();
    void TellMeHowFastYouWannaGo(::NRadEngine::SCompactPoolHandle, float);
    void DeferredTellMeHowFastYouWannaGo(SCompactPoolHandle handle, float value) {
        CDeferredMethodQueue::SFunctor2<void, CR14RocketManCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14RocketManCS::TellMeHowFastYouWannaGo, handle, value);
    }
    virtual int Initialize();
    virtual int Shutdown();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RocketManCS) == 288, "sizeof NRadEngine::NRadGame::CR14RocketManCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RocketManCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RocketManCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RocketManCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14RocketManCS::components");
struct NRadEngine::NRadGame::CR14RocketManCS::MT : public ::NRadEngine::NRadGame::CR14RocketManCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RocketManCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14RocketManCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14RocketManCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RocketManCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14RocketManCS::TellMeHowFastYouWannaGo(SCompactPoolHandle handle, float value) { SR14RocketManCI &ci = components.Get(handle); ci.speed = value; }
} }

namespace NRadEngine { namespace NRadGame {
} }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RocketManCD::SProperties::ComponentType() { return RAD_SYM("R14RocketMan"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
