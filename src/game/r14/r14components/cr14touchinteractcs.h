#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/r14/r14components/sr14graboffset.h"
#include "game/r14/r14utils/sr14constraintutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2WayTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TranslateToHandTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14OrientWithHandAroundAxisTouchTypeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14ImpulseToHand2Way2HandTouchTypeCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14TouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame { struct SR14GrabOffset; }}
namespace NRadEngine { namespace NRadGame { struct SPlayerState; }}
namespace NRadEngine { namespace NRadGame {
struct SR14TouchInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14TouchInteractCD");
struct NRadEngine::NRadGame::SR14TouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 attachhandevent;
    ::NRadEngine::CSymbol64 detachhandevent;
    unsigned int moveablepriority;
    float distancequery;
    float playertoobjectmassratio;
    float gripbreakangle;
    SProperties();
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(attachhandevent);
        RAD_INSPECT(detachhandevent);
        RAD_INSPECT(moveablepriority);
        RAD_INSPECT(distancequery);
        RAD_INSPECT(playertoobjectmassratio);
        RAD_INSPECT(gripbreakangle);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "AttachHandEventGlobal");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "DetachHandEventGlobal");
        RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "OverrideCanMove");
        RAD_INSPECT_FLAG(flags.flags[0], 0x10u, "CantMovePlayer");
        RAD_INSPECT_FLAG(flags.flags[0], 0x20u, "OverrideMass");
        RAD_INSPECT_FLAG(flags.flags[0], 0x40u, "AngularGripBreak");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties) == 64, "sizeof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, attachhandevent) == 32, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::attachhandevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, detachhandevent) == 40, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::detachhandevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, moveablepriority) == 48, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::moveablepriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, distancequery) == 52, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::distancequery");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, playertoobjectmassratio) == 56, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::playertoobjectmassratio");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties, gripbreakangle) == 60, "offsetof NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::gripbreakangle");
namespace NRadEngine { namespace NRadGame {
struct SR14TouchInteractCIOneToOneHoldConstraint {
public:
    ::NRadEngine::CTransfQ dataworld;
    ::NRadEngine::CTransfQ targetworld;
    ::NRadEngine::C3Vector lastgrabbedpos;
    float lasterr;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint) == 80, "sizeof NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint, dataworld) == 0, "offsetof NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint::dataworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint, targetworld) == 32, "offsetof NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint::targetworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint, lastgrabbedpos) == 64, "offsetof NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint::lastgrabbedpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint, lasterr) == 76, "offsetof NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint::lasterr");
namespace NRadEngine { namespace NRadGame {
struct SR14TouchInteractCI {
    struct STarget;
    SR14TouchInteractCI() : dataidx((unsigned __int64)-1), pad_(0), moveablepriority(0)
    {
        heldbyarm[0] = 0;
        heldbyarm[1] = 0;
        graboffset.priority = SR14GrabOffset::eTouchInteract;
    }
    struct STarget {
    public:
        ::NRadEngine::CSymbol64 gamespace;
        ::NRadEngine::CPhTarget bodytgt;
    };
    ::NRadEngine::NRadGame::SR14TouchInteractCI::STarget objdata;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector lastheldworldpos;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transform;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> holder;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> lastholder;
    ::NRadEngine::C3Vector staticartattachpt[2];
    unsigned __int64 dataidx;
    unsigned int heldbyarm[2];
    float holdingtime;
    float querydistance;
    unsigned int strainedframes;
    ::NRadEngine::NRadGame::EArm lastattachedarm;
    ::NRadEngine::NRadGame::EArm lastdetachedarm;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 moveablepriority;
    ::NRadEngine::NRadGame::SR14TouchInteractCIOneToOneHoldConstraint onetooneholdconstraint;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14ImpulseToHandTouchTypeCS> impulsett;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14ImpulseToHand2WayTouchTypeCS> impulse2wtt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14TranslateToHandTouchTypeCS> translatett;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14OrientWithHandAroundAxisTouchTypeCS> orienttt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14ImpulseToHand2Way2HandTouchTypeCS> impulse2w2htt;
    ::NRadEngine::NRadGame::SR14GrabOffset graboffset;
    unsigned __int64 overrideuseonetooneframe;
    unsigned __int64 overrideusealwaysmoveplayerframe;
    unsigned int Held();
    unsigned int AttachedThisFrame() const;
    void SetAttachedThisFrame(unsigned int);
    unsigned int ReleasedThisFrame() const;
    void SetReleasedThisFrame(unsigned int);
    unsigned int OverideCanMove() const;
    void SetOverideCanMove(unsigned int);
    unsigned int OverideCantMove() const;
    void SetOverideCantMove(unsigned int);
    unsigned int IgnoreTouchDeadzone() const;
    void SetIgnoreTouchDeadzone(unsigned int);
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractCI) == 488, "sizeof NRadEngine::NRadGame::SR14TouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, objdata) == 0, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::objdata");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, flags) == 32, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, lastheldworldpos) == 36, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::lastheldworldpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, physics) == 48, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, transform) == 64, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, holder) == 80, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::holder");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, lastholder) == 128, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::lastholder");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, staticartattachpt) == 176, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::staticartattachpt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, dataidx) == 200, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, heldbyarm) == 208, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::heldbyarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, holdingtime) == 216, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::holdingtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, querydistance) == 220, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::querydistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, strainedframes) == 224, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::strainedframes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, lastattachedarm) == 228, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::lastattachedarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, lastdetachedarm) == 232, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::lastdetachedarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, pad_) == 236, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, moveablepriority) == 240, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::moveablepriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, onetooneholdconstraint) == 248, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::onetooneholdconstraint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, impulsett) == 328, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::impulsett");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, impulse2wtt) == 344, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::impulse2wtt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, translatett) == 360, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::translatett");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, orienttt) == 376, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::orienttt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, impulse2w2htt) == 392, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::impulse2w2htt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, graboffset) == 408, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::graboffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, overrideuseonetooneframe) == 472, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::overrideuseonetooneframe");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI, overrideusealwaysmoveplayerframe) == 480, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::overrideusealwaysmoveplayerframe");
static_assert(sizeof(::NRadEngine::NRadGame::SR14TouchInteractCI::STarget) == 32, "sizeof NRadEngine::NRadGame::SR14TouchInteractCI::STarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI::STarget, gamespace) == 0, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::STarget::gamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TouchInteractCI::STarget, bodytgt) == 8, "offsetof NRadEngine::NRadGame::SR14TouchInteractCI::STarget::bodytgt");
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SQuery {
    public:
        ::NRadEngine::SCompactPoolHandle handle;
        ::NRadEngine::C3Vector prevlocalpos;
    };
    struct SR14TouchInteractQuery {
    public:
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> handle;
        ::NRadEngine::C3Vector pos;
        float founddistsq;
        SR14TouchInteractQuery();
        SR14TouchInteractQuery(const ::NRadEngine::C3Vector &);
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14TouchInteractCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSimplePool<::NRadEngine::NRadGame::CR14TouchInteractCS::SQuery,unsigned __int64> querytable;
protected:
    int InitR14TouchInteractCI(::NRadEngine::NRadGame::SR14TouchInteractCI &, const ::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void AddRemoveToQueryTable(::NRadEngine::SCompactPoolHandle, float);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    unsigned __int64 defaultconstriantid;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> player;
protected:
    virtual void EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TouchInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14TouchInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14TouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14TouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14TouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14TouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14TouchInteractCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14TouchInteractCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14TouchInteractCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14TouchInteractCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle h) const { return components.Enabled(h); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle h, EComponentEnableCategory category) { EnableComponentT(components, h, category); }
    virtual void DisableComponent(SCompactPoolHandle h, EComponentEnableCategory category) { DisableComponentT(components, h, category); }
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
    virtual ::NRadEngine::SComponentID ComponentID(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h); }
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14TouchInteractCD>(*(CTableXT<SR14TouchInteractCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14TouchInteractCD>(*(CTableXT<SR14TouchInteractCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TouchInteractCD::SProperties> * p) { datatable = p; }
    CR14TouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14TouchInteractCS();
    ::NRadEngine::SCompactPoolHandle CheckForComponent(const ::NRadEngine::SActor &) const;
    void FindClosestGrabbable(::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery &) const;
    static void FindClosestGrabbableGlobal(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery &);
    void ForceWarpPhysics(::NRadEngine::SCompactPoolHandle);
    static void DefaultHoldConstraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void OneToOneHoldConstraint(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
    void TwoHandOneToOneHoldConstraint(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
    void AlwaysMovePlayerHoldConstraint(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned __int64, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SPlayerData &, unsigned int, ::NRadEngine::NRadGame::SR14ConstraintUtils::SGrabConstraintState &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &, ::NRadEngine::NRadGame::SR14ConstraintUtils::CBodyLock &);
    static void CalculateThrowVel(::NRadEngine::NRadGame::CR14PlayerNavCS::MT *, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, const ::NRadEngine::CTransfQ &, ::NRadEngine::CPhBody *, unsigned int, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    virtual unsigned int CanPlayerMoveObject(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanPlayerCarryObject(::NRadEngine::SCompactPoolHandle) const;
    void UpdateToHandPos(::NRadEngine::SCompactPoolHandle);
    virtual ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeWorldToParentTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeWorldToLocalTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeLevelToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeWorldToLevelTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ LocalTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalPosition(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion LocalOrientation(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ TransformWorldImmediate(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 TargetGameSpace(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CPhBody * PhBody(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CPhTarget PhTarget(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Held(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ReleasedThisFrame(::NRadEngine::SCompactPoolHandle) const;
    unsigned int AttachedThisFrame(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanMovePlayer(::NRadEngine::SCompactPoolHandle) const;
    unsigned int SupportsTwoHandedGrab(::NRadEngine::SCompactPoolHandle) const;
    unsigned int UpdateLatestAttachOnlyOnDetach(::NRadEngine::SCompactPoolHandle) const;
    float PlayerToObjectMassRatioOverride(::NRadEngine::SCompactPoolHandle) const;
    float GripBreakAngle(::NRadEngine::SCompactPoolHandle) const;
    unsigned int GrabbedByArm(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::NRadGame::EArm LastAttachedArm(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::NRadGame::EArm LastDetachedArm(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CPhysicsCS> Physics(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> Holder(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> LastHolder(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ HandWorldTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ HandParentTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ AttachObjectToHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CTransfQ LatestObjectToHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::C3Vector LatestAttachToHandWorld(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    ::NRadEngine::CQuaternion LatestAttachToHandWorldRotation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm) const;
    void AddGrabOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveGrabOffset(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14GrabOffset &);
    void RemoveAllGrabOffsets(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm);
    ::NRadEngine::C3Vector LastHeldWorldPosition(::NRadEngine::SCompactPoolHandle) const;
    float TimeHeld(::NRadEngine::SCompactPoolHandle) const;
    float QueryDistance(::NRadEngine::SCompactPoolHandle) const;
    void SetQueryDistance(::NRadEngine::SCompactPoolHandle, float);
    unsigned int UseDefaultUpdateInternal(const ::NRadEngine::NRadGame::SR14TouchInteractCI &) const;
    unsigned int UseDefaultUpdate(::NRadEngine::SCompactPoolHandle) const;
    void EnableDefaultUpdate(::NRadEngine::SCompactPoolHandle, unsigned int, unsigned int);
    void OverrideCanMoveObject(::NRadEngine::SCompactPoolHandle, unsigned int);
    void OverrideCantMoveObject(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetIgnoreTouchDeadzone(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DisablesIntegrationWhileHeld(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetCanBeGrabbed(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetCantMovePlayer(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int CanBeGrabbed(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IgnoreTouchDeadzone(::NRadEngine::SCompactPoolHandle);
    const ::NRadEngine::NRadGame::SR14TouchInteractCI::STarget & Target(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 MoveablePriority(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ConstraintsRegistered() const;
    virtual void MoveToGrabbingHand(::NRadEngine::SCompactPoolHandle);
    virtual void DeferredSetLocalTransform(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    virtual void DeferredSetLocalPosition(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::C3Vector &);
    virtual void DeferredSetLocalOrientation(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CQuaternion &);
    virtual void DeferredEnableCollision(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetAttachedThisFrame(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetMoveablePriority(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void AttachToHand(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::NRadGame::SR14TouchInteractCI::STarget, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS>, unsigned int);
    void DetachFromHand(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, ::NRadEngine::CTransfQ);
    void SetLastHeldWorldPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void OverrideUseOneToOneThisFrame(::NRadEngine::SCompactPoolHandle);
    void OverrideUseAlwaysMovePlayerThisFrame(::NRadEngine::SCompactPoolHandle);
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    void RegisterConstraints();
    void RegisterConstraintUpdateExclusive();
    void UnregisterConstraints();
    virtual void UpdateBeforePhysics(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SPlayerState &);
    virtual void UpdateAfterPhysics(::NRadEngine::SCompactPoolHandle);
    void UpdateEndOfFrame();
    virtual void Translate(const ::NRadEngine::C3Vector &);
    void DeferredAttachToHand(SCompactPoolHandle h, EArm arm, C3Vector attachpt, C3Vector attachnml, SR14TouchInteractCI::STarget target, CComponentHandle<CR14PlayerNavCS> hplayernav, unsigned int audio)
    {
        CDeferredMethodQueue::SFunctor7<void, CR14TouchInteractCS, SCompactPoolHandle, EArm, C3Vector, C3Vector, SR14TouchInteractCI::STarget, CComponentHandle<CR14PlayerNavCS>, unsigned int>::QueueMethod(
            __MethodQueue(), this, &CR14TouchInteractCS::AttachToHand, h, arm, attachpt, attachnml, target, hplayernav, audio);
    }
    void DeferredDetachFromHand(SCompactPoolHandle h, EArm arm, CTransfQ objecttohand)
    {
        CDeferredMethodQueue::SFunctor3<void, CR14TouchInteractCS, SCompactPoolHandle, EArm, CTransfQ>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::DetachFromHand, h, arm, objecttohand);
    }
    void DeferredSetLastHeldWorldPosition(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::SetLastHeldWorldPosition, a0, a1);
    }
    void DeferredSetQueryDistance(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::SetQueryDistance, a0, a1);
    }
    void DeferredSetAttachedThisFrame(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::SetAttachedThisFrame, a0, a1);
    }
    void DeferredOverrideCanMoveObject(SCompactPoolHandle h, unsigned int canmove) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::OverrideCanMoveObject, h, canmove);
    }
    void DeferredOverrideCantMoveObject(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::OverrideCantMoveObject, a0, a1);
    }
    void DeferredSetCanBeGrabbed(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::SetCanBeGrabbed, a0, a1);
    }
    void DeferredSetCantMovePlayer(SCompactPoolHandle a0, unsigned int a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14TouchInteractCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14TouchInteractCS::SetCantMovePlayer, a0, a1);
    }
    void EmitAttachHand(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_AttachHand"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitDetachHand(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_DetachHand"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCS) == 464, "sizeof NRadEngine::NRadGame::CR14TouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS, querytable) == 288, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::querytable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS, defaultconstriantid) == 408, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::defaultconstriantid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS, player) == 416, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::player");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery) == 64, "sizeof NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery, handle) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery, pos) == 48, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery::pos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery, founddistsq) == 60, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::SR14TouchInteractQuery::founddistsq");
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCS::SQuery) == 16, "sizeof NRadEngine::NRadGame::CR14TouchInteractCS::SQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS::SQuery, handle) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::SQuery::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractCS::SQuery, prevlocalpos) == 4, "offsetof NRadEngine::NRadGame::CR14TouchInteractCS::SQuery::prevlocalpos");
struct NRadEngine::NRadGame::CR14TouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14TouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractCS::MT) == 464, "sizeof NRadEngine::NRadGame::CR14TouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14TouchInteractCS::Held(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    const unsigned int held = ci.heldbyarm[0] || ci.heldbyarm[1];
    RAD_ASSERT(!held || ci.holder.Valid());
    return held;
}
inline unsigned int CR14TouchInteractCS::GrabbedByArm(SCompactPoolHandle hcomponent, EArm arm) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.heldbyarm[arm];
}
}}
namespace NRadEngine { namespace NRadGame {
inline CR14TouchInteractCS::SR14TouchInteractQuery::SR14TouchInteractQuery(const C3Vector &p) : pos(p), founddistsq(3.402823466e+38f) {}
inline unsigned int CR14TouchInteractCS::CanBeGrabbed(SCompactPoolHandle h) const
{
    const SR14TouchInteractCI &ci = components.Get(h);
    return ci.flags.True(0x100);
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14TouchInteractCS::UseDefaultUpdateInternal(const SR14TouchInteractCI &ci) const { return ci.flags.True(4); }
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14TouchInteractCS::UseDefaultUpdate(SCompactPoolHandle h) const {
    const NRadGame::SR14TouchInteractCI &ci = components.Get(h);
    return UseDefaultUpdateInternal(ci);
}
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14TouchInteractCS::SetAttachedThisFrame(SCompactPoolHandle h, unsigned int attached) {
    components.Get(h).flags.SetTo(2, attached);
}
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14TouchInteractCD::SProperties::SProperties() : attachhandevent(::NRadEngine::kEmptySymbol), detachhandevent(::NRadEngine::kEmptySymbol), moveablepriority(0), distancequery(0.0f), playertoobjectmassratio(1.0f), gripbreakangle(1.6e+02f) {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline void NRadEngine::NRadGame::CR14TouchInteractCS::EnableDefaultUpdate(SCompactPoolHandle component, unsigned int enabled, unsigned int disableintegrationwhileheld) {
    SR14TouchInteractCI &ci = components.Get(component);
    ci.flags.SetTo(4, enabled);
    const unsigned int disableintegration = !enabled && disableintegrationwhileheld;
    ci.flags.SetTo(0x40, disableintegration);
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14TouchInteractCI::Held() { return heldbyarm[0] || heldbyarm[1]; }
inline unsigned int SR14TouchInteractCI::AttachedThisFrame() const { return flags.True(2); }
inline unsigned int SR14TouchInteractCI::ReleasedThisFrame() const { return flags.True(1); }
inline EArm CR14TouchInteractCS::LastAttachedArm(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.lastattachedarm;
}
inline EArm CR14TouchInteractCS::LastDetachedArm(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.lastdetachedarm;
}
inline unsigned int CR14TouchInteractCS::ReleasedThisFrame(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.flags.True(1);
}
inline unsigned int CR14TouchInteractCS::AttachedThisFrame(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.flags.True(2);
}
inline unsigned int CR14TouchInteractCS::CanMovePlayer(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    const SR14TouchInteractCI &ci = components.Get(hcomponent);
    return ci.flags.False(0x200);
}
inline C3Vector CR14TouchInteractCS::LastHeldWorldPosition(SCompactPoolHandle hcomponent) const { const SR14TouchInteractCI &ci = components.Get(hcomponent); return ci.lastheldworldpos; }
inline float CR14TouchInteractCS::QueryDistance(SCompactPoolHandle component) const {
    RAD_ASSERT(IsComponentValid(component));
    const SR14TouchInteractCI &ci = components.Get(component);
    return ci.querydistance;
}
inline void CR14TouchInteractCS::OverrideCanMoveObject(SCompactPoolHandle h, unsigned int canmove) { SR14TouchInteractCI &ci = components.Get(h); ci.flags.SetTo(8, canmove); }
inline void CR14TouchInteractCS::SetCanBeGrabbed(SCompactPoolHandle h, unsigned int cangrab) { components.Get(h).flags.SetTo(0x100, cangrab); }
inline unsigned __int64 CR14TouchInteractCS::MoveablePriority(SCompactPoolHandle h) const { const SR14TouchInteractCI &ci = components.Get(h); return ci.moveablepriority; }
inline unsigned int CR14TouchInteractCS::ConstraintsRegistered() const { return defaultconstriantid != (unsigned __int64)-1; }
inline void CR14TouchInteractCS::SetMoveablePriority(SCompactPoolHandle h, unsigned __int64 priority) { components.Get(h).moveablepriority = priority; }
inline void CR14TouchInteractCS::SetLastHeldWorldPosition(SCompactPoolHandle h, C3Vector pos) { components.Get(h).lastheldworldpos = pos; }
}}

namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14TouchInteractCS::SetCantMovePlayer(SCompactPoolHandle handle, unsigned int value) { SR14TouchInteractCI &ci = components.Get(handle); ci.flags.SetTo(512, value); }
}}
namespace NRadEngine { namespace NRadGame { inline CR14TouchInteractCS *CR14TouchInteractCS::GetST() { return GetSTInternal<CR14TouchInteractCS>(); } }}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/threading/cdeferredmethodqueue.h"

namespace NRadEngine { extern const unsigned __int64 kAllowDoubleGrabOnUnmoveables; }

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline const SR14TouchInteractCI::STarget &CR14TouchInteractCS::Target(SCompactPoolHandle component) const { return components.Get(component).objdata; }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14TouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14TouchInteract"); }
inline unsigned int NRadEngine::NRadGame::SR14TouchInteractCI::OverideCanMove() const { return flags.True(8); }
inline unsigned int NRadEngine::NRadGame::SR14TouchInteractCI::OverideCantMove() const { return flags.True(16); }
inline void NRadEngine::NRadGame::SR14TouchInteractCI::SetAttachedThisFrame(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::SR14TouchInteractCI::SetReleasedThisFrame(unsigned int a0) { flags.SetTo(1, a0); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
