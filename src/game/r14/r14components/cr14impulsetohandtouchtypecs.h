#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { struct SR14ImpulseToHandTouchTypeCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHandTouchTypeCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14ImpulseToHandTouchTypeCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD) == 1, "sizeof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD");
struct NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14ImpulseToHandTouchTypeCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CTransfQ dataworld;
    ::NRadEngine::CTransfQ targetworld;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> touchinteract;
    ::NRadEngine::C3Vector lastgrabbedpos;
    ::NRadEngine::SPad<4> paddingissuffering_;
    unsigned __int64 constraintcontestedcount;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI) == 112, "sizeof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, dataworld) == 8, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::dataworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, targetworld) == 40, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::targetworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, touchinteract) == 72, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::touchinteract");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, lastgrabbedpos) == 88, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::lastgrabbedpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, paddingissuffering_) == 100, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::paddingissuffering_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI, constraintcontestedcount) == 104, "offsetof NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI::constraintcontestedcount");
namespace NRadEngine { namespace NRadGame {
class CR14ImpulseToHandTouchTypeCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    unsigned __int64 constraintid;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI,::NRadEngine::SComponentID> components;
    int InitImpulseToHandTouchTypeCI(::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCI &, const ::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS * GetST();
    const ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS *> &);
    ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { datatable = static_cast<const CTableXT<SR14ImpulseToHandTouchTypeCD::SProperties> *>(p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ImpulseToHandTouchTypeCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory);
    virtual void DisableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory);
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
        return GetComponentPropertiesDataT<SR14ImpulseToHandTouchTypeCD>(*(CTableXT<SR14ImpulseToHandTouchTypeCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ImpulseToHandTouchTypeCD>(*(CTableXT<SR14ImpulseToHandTouchTypeCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties> * p) { datatable = p; }
    CR14ImpulseToHandTouchTypeCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ImpulseToHandTouchTypeCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void Constraint(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS) == 296, "sizeof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS, constraintid) == 168, "offsetof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS, datatable) == 176, "offsetof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS, components) == 184, "offsetof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::components");
struct NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::MT : public ::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::MT) == 296, "sizeof NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14ImpulseToHandTouchTypeCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ImpulseToHandTouchTypeCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "UseWorldSpaceGhostHands");
    return 0;
}
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14ImpulseToHandTouchTypeCS *CR14ImpulseToHandTouchTypeCS::UnsafeGetST() { return this; }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14touchinteractcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ImpulseToHandTouchTypeCD::SProperties::ComponentType() { return RAD_SYM("R14ImpulseToHandTouchType"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
