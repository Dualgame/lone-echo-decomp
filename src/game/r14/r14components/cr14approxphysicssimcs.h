#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14ApproxPhysicsSimCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { struct SApproxPhysicsUpdateContext; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ApproxPhysicsSimCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14ApproxPhysicsSimCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD) == 1, "sizeof NRadEngine::NRadGame::SR14ApproxPhysicsSimCD");
struct NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14ApproxPhysicsSimCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> hphysics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hxf;
    unsigned int usesimplemovement;
    float timetodest;
    ::NRadEngine::C3Vector velocity;
    ::NRadEngine::C3Vector angularvelocity;
    ::NRadEngine::C3Vector destpos;
    ::NRadEngine::C3Vector destvel;
    ::NRadEngine::C3Vector destnrm;
    float playerdistsqd;
    float timeuntilcanusesimplemovement;
    ::NRadEngine::SPad<4> pad_;
    SR14ApproxPhysicsSimCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI) == 120, "sizeof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, hphysics) == 8, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::hphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, hxf) == 24, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, usesimplemovement) == 40, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::usesimplemovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, timetodest) == 44, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::timetodest");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, velocity) == 48, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, angularvelocity) == 60, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::angularvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, destpos) == 72, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::destpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, destvel) == 84, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::destvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, destnrm) == 96, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::destnrm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, playerdistsqd) == 108, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::playerdistsqd");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, timeuntilcanusesimplemovement) == 112, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::timeuntilcanusesimplemovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI, pad_) == 116, "offsetof NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14ApproxPhysicsSimCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SUpdateRecord {
    public:
        enum EUpdateType : int { eEndSimple = 0, eBeginSimple = 1, eUpdateSimple = 2 };
        ::NRadEngine::SCompactPoolHandle hpool;
        ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::EUpdateType type;
        ::NRadEngine::C3Vector position;
        ::NRadEngine::SPad<4> pad;
        ::NRadEngine::CQuaternion orientation;
        ::NRadEngine::C3Vector velocity;
        ::NRadEngine::C3Vector angularvelocity;
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord> simpleupdates;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::NRadGame::SApproxPhysicsUpdateContext * context;
protected:
    int InitApproxPhysicsSimCI(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI &, const ::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void BeginSimpleMovement(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI &);
    void EndSimpleMovement(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord &, ::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI &);
    void SetupSimpleMovement(::NRadEngine::NRadGame::SR14ApproxPhysicsSimCI &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void UpdateSimpleMovement();
    void UpdateMovementMode();
    void SubmitDeferredCalls();
    void SetTimeUntilCanUseSimpleMovement(::NRadEngine::SCompactPoolHandle, float);
    void DeferredSubmitDeferredCalls();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS * GetST();
    const ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS *> &);
    ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ApproxPhysicsSimCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ApproxPhysicsSimCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14ApproxPhysicsSimCD>(*(CTableXT<SR14ApproxPhysicsSimCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ApproxPhysicsSimCD>(*(CTableXT<SR14ApproxPhysicsSimCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties> * p) { datatable = p; }
    CR14ApproxPhysicsSimCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ApproxPhysicsSimCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void Update();
    void DeferredSetTimeUntilCanUseSimpleMovement(SCompactPoolHandle h, float time) {
        CDeferredMethodQueue::SFunctor2<void, CR14ApproxPhysicsSimCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14ApproxPhysicsSimCS::SetTimeUntilCanUseSimpleMovement, h, time);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS) == 400, "sizeof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS, simpleupdates) == 288, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::simpleupdates");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS, hplayernav) == 344, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS, context) == 392, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::context");
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord) == 64, "sizeof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, hpool) == 0, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::hpool");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, type) == 4, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::type");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, position) == 8, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::position");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, pad) == 20, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, orientation) == 24, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::orientation");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, velocity) == 40, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::velocity");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord, angularvelocity) == 52, "offsetof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::SUpdateRecord::angularvelocity");
struct NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::MT : public ::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::MT) == 400, "sizeof NRadEngine::NRadGame::CR14ApproxPhysicsSimCS::MT");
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
inline SR14ApproxPhysicsSimCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ApproxPhysicsSimCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14ApproxPhysicsSimCI::SR14ApproxPhysicsSimCI() : velocity(0.0f), angularvelocity(0.0f), destpos(0.0f), destvel(0.0f), destnrm(0.0f), timeuntilcanusesimplemovement(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ApproxPhysicsSimCD::SProperties::ComponentType() { return RAD_SYM("R14ApproxPhysicsSim"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
