#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/sr14deathrecord.h"
#include <stddef.h>
namespace NRadEngine { class CncaConnection; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CInstanceModelCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14HuskCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14HuskCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { namespace NRadGame { enum ER14DamageType : int; } }
namespace NRadEngine { namespace NRadGame { enum ER14DamageLimb : int; } }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame {
struct SR14HuskCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HuskCD) == 1, "sizeof NRadEngine::NRadGame::SR14HuskCD");
struct NRadEngine::NRadGame::SR14HuskCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int modeltype;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::CncaConnection> additionalactors;
    ::NRadEngine::COBB obb;
    SProperties() : modeltype(0) {}
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(modeltype);
        RAD_INSPECT(pad_);
        RAD_INSPECT_TABLE(additionalactors, "additionalactors");
        RAD_INSPECT(obb);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14HuskCD::SProperties) == 136, "sizeof NRadEngine::NRadGame::SR14HuskCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCD::SProperties, modeltype) == 32, "offsetof NRadEngine::NRadGame::SR14HuskCD::SProperties::modeltype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCD::SProperties, pad_) == 36, "offsetof NRadEngine::NRadGame::SR14HuskCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCD::SProperties, additionalactors) == 40, "offsetof NRadEngine::NRadGame::SR14HuskCD::SProperties::additionalactors");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCD::SProperties, obb) == 96, "offsetof NRadEngine::NRadGame::SR14HuskCD::SProperties::obb");
namespace NRadEngine { namespace NRadGame {
struct SR14HuskCI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInstanceModelCS> hmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14HuskCS> hself;
    unsigned __int64 dataidx = 0xffffffffffffffff;
    unsigned int modeltype = 0xffffffff;
    unsigned int husktype = 0xffffffff;
    unsigned int partstart = 0xffffffff;
    unsigned int partend = 0xffffffff;
    ::NRadEngine::NRadGame::SR14DeathRecord deathrecord;
    unsigned int huskvisible = 0;
    ::NRadEngine::SPad<4> pad_;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14HuskCI) == 408, "sizeof NRadEngine::NRadGame::SR14HuskCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, hmodel) == 0, "offsetof NRadEngine::NRadGame::SR14HuskCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, hphysics) == 16, "offsetof NRadEngine::NRadGame::SR14HuskCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, htransform) == 32, "offsetof NRadEngine::NRadGame::SR14HuskCI::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, hself) == 48, "offsetof NRadEngine::NRadGame::SR14HuskCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, dataidx) == 96, "offsetof NRadEngine::NRadGame::SR14HuskCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, modeltype) == 104, "offsetof NRadEngine::NRadGame::SR14HuskCI::modeltype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, husktype) == 108, "offsetof NRadEngine::NRadGame::SR14HuskCI::husktype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, partstart) == 112, "offsetof NRadEngine::NRadGame::SR14HuskCI::partstart");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, partend) == 116, "offsetof NRadEngine::NRadGame::SR14HuskCI::partend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, deathrecord) == 120, "offsetof NRadEngine::NRadGame::SR14HuskCI::deathrecord");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, huskvisible) == 400, "offsetof NRadEngine::NRadGame::SR14HuskCI::huskvisible");
static_assert(offsetof(::NRadEngine::NRadGame::SR14HuskCI, pad_) == 404, "offsetof NRadEngine::NRadGame::SR14HuskCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14HuskCS : public ::NRadEngine::CComponentSystem {
public:
    enum ER14ModelType : unsigned int { eMTCreepedHead = 0, eMTCreepedLHand = 1, eMTCreepedRHand = 2, eMTIntact = 3, eMTDismantled = 4, eMTRagdoll = 5, eModelTypeCount = 6, eInvalidModelType = 4294967295u };
    enum ER14HuskType : unsigned int { eHTCreeped = 0, eHTIntact = 1, eHTDismantled = 2, eHTRagdoll = 3, eHuskTypeCount = 4, eInvalidHuskType = 4294967295u };
    struct MT;
    struct SBodyQuery {
    public:
        unsigned int bodyfound = 0;
        void ProcessBody(const ::NRadEngine::CPhBody &, unsigned short);
    };
    struct SBodyPart {
    public:
        ::NRadEngine::SActor actor;
        ::NRadEngine::CTransfQ originaltf;
        ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> htransform;
        ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HuskCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14HuskCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> availables[6];
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> activetypes[4];
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> activeq;
    ::NRadEngine::CSimpleQueue<::NRadEngine::SCompactPoolHandle> disabledq;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    ::NRadEngine::CSimpleQueue<::NRadEngine::CTransfQS> playertransforms;
    float transformtimer;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HuskCS::SBodyPart> bodyparts;
protected:
    int InitHuskCI(::NRadEngine::NRadGame::SR14HuskCI &, const ::NRadEngine::NRadGame::SR14HuskCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    void ActivateHusk(::NRadEngine::SCompactPoolHandle);
    void DeactivateHusk(::NRadEngine::SCompactPoolHandle);
    void DisableHusk(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::NRadGame::CR14HuskCS::ER14ModelType DeathToModel(::NRadEngine::NRadGame::ER14DamageType, ::NRadEngine::NRadGame::ER14DamageLimb) const;
    ::NRadEngine::NRadGame::CR14HuskCS::ER14HuskType ModelToHusk(::NRadEngine::NRadGame::CR14HuskCS::ER14ModelType) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14HuskCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14HuskCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14HuskCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14HuskCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HuskCS::MT *> &);
    ::NRadEngine::NRadGame::CR14HuskCS * GetST();
    const ::NRadEngine::NRadGame::CR14HuskCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14HuskCS *> &);
    ::NRadEngine::NRadGame::CR14HuskCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14HuskCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14HuskCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14HuskCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14HuskCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HuskCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14HuskCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HuskCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HuskCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14HuskCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14HuskCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14HuskCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14HuskCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14HuskCD>(*(CTableXT<SR14HuskCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14HuskCD>(*(CTableXT<SR14HuskCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14HuskCD::SProperties> * p) { datatable = p; }
    CR14HuskCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14HuskCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    virtual void OnGamespaceUnload(::NRadEngine::CncaGameSpace *);
    virtual void OnGamespaceDisabled(::NRadEngine::CncaGameSpace *);
    virtual void OnGamespaceEnabled(::NRadEngine::CncaGameSpace *);
    virtual void Translate(const ::NRadEngine::C3Vector &);
    ::NRadEngine::CSymbol64 SpawnHusk();
    void ClearHusks(::NRadEngine::CSymbol64);
    void DeferredClearHusks(::NRadEngine::CSymbol64);
    void ClearAllHusks();
    void DeferredClearAllHusks();
    void ShowHusk(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredShowHusk(SCompactPoolHandle hpool, unsigned int show) {
        CDeferredMethodQueue::SFunctor2<void,CR14HuskCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14HuskCS::ShowHusk, hpool, show);
    }
    unsigned int GetValidTransform(::NRadEngine::NRadGame::ER14DamageType, ::NRadEngine::NRadGame::ER14DamageLimb, ::NRadEngine::CTransfQS &);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCS) == 920, "sizeof NRadEngine::NRadGame::CR14HuskCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14HuskCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14HuskCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, availables) == 288, "offsetof NRadEngine::NRadGame::CR14HuskCS::availables");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, activetypes) == 528, "offsetof NRadEngine::NRadGame::CR14HuskCS::activetypes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, activeq) == 688, "offsetof NRadEngine::NRadGame::CR14HuskCS::activeq");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, disabledq) == 728, "offsetof NRadEngine::NRadGame::CR14HuskCS::disabledq");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, hplayer) == 768, "offsetof NRadEngine::NRadGame::CR14HuskCS::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, playertransforms) == 816, "offsetof NRadEngine::NRadGame::CR14HuskCS::playertransforms");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, transformtimer) == 856, "offsetof NRadEngine::NRadGame::CR14HuskCS::transformtimer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, pad_) == 860, "offsetof NRadEngine::NRadGame::CR14HuskCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS, bodyparts) == 864, "offsetof NRadEngine::NRadGame::CR14HuskCS::bodyparts");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCS::SBodyPart) == 136, "sizeof NRadEngine::NRadGame::CR14HuskCS::SBodyPart");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS::SBodyPart, actor) == 0, "offsetof NRadEngine::NRadGame::CR14HuskCS::SBodyPart::actor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS::SBodyPart, originaltf) == 8, "offsetof NRadEngine::NRadGame::CR14HuskCS::SBodyPart::originaltf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS::SBodyPart, htransform) == 40, "offsetof NRadEngine::NRadGame::CR14HuskCS::SBodyPart::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS::SBodyPart, hphysics) == 88, "offsetof NRadEngine::NRadGame::CR14HuskCS::SBodyPart::hphysics");
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCS::SBodyQuery) == 4, "sizeof NRadEngine::NRadGame::CR14HuskCS::SBodyQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14HuskCS::SBodyQuery, bodyfound) == 0, "offsetof NRadEngine::NRadGame::CR14HuskCS::SBodyQuery::bodyfound");
struct NRadEngine::NRadGame::CR14HuskCS::MT : public ::NRadEngine::NRadGame::CR14HuskCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14HuskCS::MT) == 920, "sizeof NRadEngine::NRadGame::CR14HuskCS::MT");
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

inline void NRadEngine::NRadGame::CR14HuskCS::SBodyQuery::ProcessBody(const ::NRadEngine::CPhBody &, unsigned short) { bodyfound = 1; }

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinstancemodelcs.h"
#include "components/cphysicscs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/runtime/data/cncaconnection.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14HuskCD::SProperties::ComponentType() { return RAD_SYM("R14Husk"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
