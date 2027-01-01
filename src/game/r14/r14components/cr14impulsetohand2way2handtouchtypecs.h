#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14ImpulseToHand2Way2HandTouchTypeCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2Way2HandTouchTypeCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { class CR14GameplayConstraintSolver; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ImpulseToHand2Way2HandTouchTypeCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD) == 1, "sizeof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD");
struct NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float handrotscalingfactor;
    float maxhandrotvel;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(handrotscalingfactor);
        RAD_INSPECT(maxhandrotvel);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties, handrotscalingfactor) == 32, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties::handrotscalingfactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties, maxhandrotvel) == 36, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties::maxhandrotvel");
namespace NRadEngine { namespace NRadGame {
struct SR14ImpulseToHand2Way2HandTouchTypeCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> touchinteract;
    ::NRadEngine::C3Vector lastgrabbedpos[2];
    ::NRadEngine::CTransfQ firstattachdeltatransf[2];
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI) == 112, "sizeof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI, touchinteract) == 8, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI, lastgrabbedpos) == 24, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI::lastgrabbedpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI, firstattachdeltatransf) == 48, "offsetof NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI::firstattachdeltatransf");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHand2Way2HandTouchTypeCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    unsigned __int64 constraintid;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI,::NRadEngine::SComponentID> components;
    int InitImpulseToHand2Way2HandTouchTypeCI(::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCI &, const ::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS * GetST();
    const ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS *> &);
    ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ImpulseToHand2Way2HandTouchTypeCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14ImpulseToHand2Way2HandTouchTypeCD>(*(CTableXT<SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ImpulseToHand2Way2HandTouchTypeCD>(*(CTableXT<SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties> * p) { datatable = p; }
    CR14ImpulseToHand2Way2HandTouchTypeCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ImpulseToHand2Way2HandTouchTypeCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void Update();
    void Constraint(::NRadEngine::NRadGame::CR14GameplayConstraintSolver &, ::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS) == 296, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS, constraintid) == 168, "offsetof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS, datatable) == 176, "offsetof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::components");
struct NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::MT : public ::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties::SProperties() : handrotscalingfactor(0.01f), maxhandrotvel(0.6f) {}
}}

namespace NRadEngine { namespace NRadGame {
inline CR14ImpulseToHand2Way2HandTouchTypeCS *CR14ImpulseToHand2Way2HandTouchTypeCS::UnsafeGetST() { return this; }
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14ImpulseToHand2Way2HandTouchTypeCS::RemoveReferences() { return CComponentSystem::RemoveReferences(); }
}}

#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ImpulseToHand2Way2HandTouchTypeCD::SProperties::ComponentType() { return RAD_SYM("R14ImpulseToHand2Way2HandTouchType"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
