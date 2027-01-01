#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { namespace NRadGame { class CR14InteractOutputCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14LinearPositionConstraintCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14LinearPositionConstraintCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14LinearPositionConstraintCD {
public:
    enum ELinearPositionConstraintType : int { ePoints = 0, eTransforms = 1, eDynPosAndDelta = 2 };
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD) == 1, "sizeof NRadEngine::NRadGame::SR14LinearPositionConstraintCD");
struct NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties() : startposition(0.0f), endposition(0.0f), overridepriorityrelationship(0) {}
    unsigned __int64 type;
    ::NRadEngine::C3Vector startposition;
    ::NRadEngine::C3Vector endposition;
    ::NRadEngine::SActorComponentPair starttransform;
    ::NRadEngine::SActorComponentPair endtransform;
    float startprogress;
    float collrestitution;
    float frictioncoefficient;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 overridepriorityrelationship;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(type);
        RAD_INSPECT(startposition);
        RAD_INSPECT(endposition);
        RAD_INSPECT(starttransform);
        RAD_INSPECT(endtransform);
        RAD_INSPECT(startprogress);
        RAD_INSPECT(collrestitution);
        RAD_INSPECT(frictioncoefficient);
        RAD_INSPECT(pad_);
        RAD_INSPECT(overridepriorityrelationship);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties) == 136, "sizeof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, type) == 32, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, startposition) == 40, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::startposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, endposition) == 52, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::endposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, starttransform) == 64, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::starttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, endtransform) == 88, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::endtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, startprogress) == 112, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::startprogress");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, collrestitution) == 116, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::collrestitution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, frictioncoefficient) == 120, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::frictioncoefficient");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, pad_) == 124, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties, overridepriorityrelationship) == 128, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::overridepriorityrelationship");
namespace NRadEngine { namespace NRadGame {
struct SR14LinearPositionConstraintCI {
    struct SConstraintData;
    float lockedposition;
    float prevpct;
    unsigned __int64 dataidx;
    ::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::ELinearPositionConstraintType type;
    ::NRadEngine::SPad<4> pad0_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> transform_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parenttransform;
    const ::NRadEngine::CNode3D * parentnode;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> parentphysics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> starttransform;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> endtransform;
    ::NRadEngine::C3Vector dynstartpos;
    ::NRadEngine::C3Vector starttoend;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14InteractOutputCS> interactoutput;
    ::NRadEngine::CFixedTable<float,3> rumblesamples;
    ::NRadEngine::SCompactPoolHandle touch;
    unsigned int washeld;
    ::NRadEngine::SPad<4> pad_;
    struct SConstraintData {
    public:
        ::NRadEngine::CPhId bodyid;
        ::NRadEngine::CPhId parentbodyid;
        unsigned int skip;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::C3Vector startpos;
        ::NRadEngine::C3Vector endpos;
        unsigned int ccanmove;
        unsigned int pcanmove;
    };
    ::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData constraintdata;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI) == 488, "sizeof NRadEngine::NRadGame::SR14LinearPositionConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, lockedposition) == 0, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::lockedposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, prevpct) == 4, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::prevpct");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, dataidx) == 8, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, type) == 16, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, pad0_) == 20, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::pad0_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, transform_) == 24, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::transform_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, physics) == 72, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, parenttransform) == 120, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::parenttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, parentnode) == 168, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::parentnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, parentphysics) == 176, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::parentphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, starttransform) == 224, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::starttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, endtransform) == 272, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::endtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, dynstartpos) == 320, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::dynstartpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, starttoend) == 332, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::starttoend");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, interactoutput) == 344, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, rumblesamples) == 360, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::rumblesamples");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, touch) == 380, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::touch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, washeld) == 384, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::washeld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, pad_) == 388, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, constraintdata) == 392, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::constraintdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI, shakeid) == 440, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::shakeid");
static_assert(sizeof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData) == 48, "sizeof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, bodyid) == 0, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::bodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, parentbodyid) == 4, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::parentbodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, skip) == 8, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::skip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, startpos) == 16, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::startpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, endpos) == 28, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::endpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, ccanmove) == 40, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::ccanmove");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData, pcanmove) == 44, "offsetof NRadEngine::NRadGame::SR14LinearPositionConstraintCI::SConstraintData::pcanmove");
namespace NRadEngine { namespace NRadGame {
class CR14LinearPositionConstraintCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14LinearPositionConstraintCI,::NRadEngine::SComponentID> components;
    int InitR14LinearPositionConstraintCI(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI &, const ::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    ::NRadEngine::C3Vector MoveToPosInternal(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI &, float, unsigned int);
    ::NRadEngine::C3Vector MoveToPosInternal(::NRadEngine::NRadGame::SR14LinearPositionConstraintCI &, ::NRadEngine::C3Vector, unsigned int);
    unsigned int ComponentFromBody(::NRadEngine::CPhBody *, ::NRadEngine::SCompactPoolHandle &);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    unsigned __int64 gamepadactivateinput;
    unsigned __int64 constraintid;
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS::MT *> &);
    ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS * GetST();
    const ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LinearPositionConstraintCS *> &);
    ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14LinearPositionConstraintCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14LinearPositionConstraintCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14LinearPositionConstraintCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14LinearPositionConstraintCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14LinearPositionConstraintCD>(*(CTableXT<SR14LinearPositionConstraintCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14LinearPositionConstraintCD>(*(CTableXT<SR14LinearPositionConstraintCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties> * p) { datatable = p; }
    CR14LinearPositionConstraintCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14LinearPositionConstraintCS();
    static void Constraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void RegisterConstraint();
    void UnregisterConstraint();
    virtual int Initialize();
    void Reinitialize(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    void UpdateAfterPlayer();
    void MoveToPos(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector, unsigned int);
    void MoveToPos(::NRadEngine::SCompactPoolHandle, float, unsigned int);
    void LockToPos(::NRadEngine::SCompactPoolHandle, float);
    void Unlock(::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS) == 400, "sizeof NRadEngine::NRadGame::CR14LinearPositionConstraintCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, inputhandle) == 288, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, rumble) == 336, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, gamepadactivateinput) == 384, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::gamepadactivateinput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS, constraintid) == 392, "offsetof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::constraintid");
struct NRadEngine::NRadGame::CR14LinearPositionConstraintCS::MT : public ::NRadEngine::NRadGame::CR14LinearPositionConstraintCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14LinearPositionConstraintCS::MT) == 400, "sizeof NRadEngine::NRadGame::CR14LinearPositionConstraintCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14LinearPositionConstraintCS *CR14LinearPositionConstraintCS::GetST() { return GetSTInternal<CR14LinearPositionConstraintCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14LinearPositionConstraintCD::SProperties::ComponentType() { return RAD_SYM("R14LinearPositionConstraint"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
