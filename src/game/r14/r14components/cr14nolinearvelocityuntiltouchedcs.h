#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14NoLinearVelocityUntilTouchedCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NoLinearVelocityUntilTouchedCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14NoLinearVelocityUntilTouchedCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD) == 1, "sizeof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD");
struct NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14NoLinearVelocityUntilTouchedCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle phycomp;
    ::NRadEngine::SCompactPoolHandle transcomp;
    ::NRadEngine::C3Vector targetlocalpos;
    unsigned int everdisturbed;
    ::NRadEngine::CPhTarget body;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI) == 56, "sizeof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, phycomp) == 8, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::phycomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, transcomp) == 12, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::transcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, targetlocalpos) == 16, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::targetlocalpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, everdisturbed) == 28, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::everdisturbed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI, body) == 32, "offsetof NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI::body");
namespace NRadEngine { namespace NRadGame {
class CR14NoLinearVelocityUntilTouchedCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI,::NRadEngine::SComponentID> components;
protected:
    int InitNoLinearVelocityUntilTouchedCI(::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCI &, const ::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    ::NRadEngine::CPhysicsCS::MT * pcs;
    ::NRadEngine::CTransformCS::MT * tcs;
    unsigned __int64 collcallback;
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS * GetST();
    const ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS *> &);
    ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NoLinearVelocityUntilTouchedCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NoLinearVelocityUntilTouchedCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NoLinearVelocityUntilTouchedCD>(*(CTableXT<SR14NoLinearVelocityUntilTouchedCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NoLinearVelocityUntilTouchedCD>(*(CTableXT<SR14NoLinearVelocityUntilTouchedCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties> * p) { datatable = p; }
    CR14NoLinearVelocityUntilTouchedCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NoLinearVelocityUntilTouchedCS();
    virtual int Initialize();
    virtual int Shutdown();
    void NotifyHeld(::NRadEngine::SCompactPoolHandle);
    void Update();
    unsigned int PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void DeferredNotifyHeld(SCompactPoolHandle h) {
        CDeferredMethodQueue::SFunctor1<void, CR14NoLinearVelocityUntilTouchedCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14NoLinearVelocityUntilTouchedCS::NotifyHeld, h);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS) == 312, "sizeof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS, pcs) == 288, "offsetof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::pcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS, tcs) == 296, "offsetof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::tcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS, collcallback) == 304, "offsetof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::collcallback");
struct NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::MT : public ::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::MT) == 312, "sizeof NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::MT");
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
inline SR14NoLinearVelocityUntilTouchedCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NoLinearVelocityUntilTouchedCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::NRadGame::CR14NoLinearVelocityUntilTouchedCS::PhysicsBodyImpactCB(const ::NRadEngine::SPhCollisionEventRecord &) { return 0; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NoLinearVelocityUntilTouchedCD::SProperties::ComponentType() { return RAD_SYM("R14NoLinearVelocityUntilTouched"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
