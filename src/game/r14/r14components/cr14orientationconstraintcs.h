#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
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
namespace NRadEngine { namespace NRadGame { struct SR14OrientationConstraintCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14OrientationConstraintCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14OrientationConstraintCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14OrientationConstraintCD) == 1, "sizeof NRadEngine::NRadGame::SR14OrientationConstraintCD");
struct NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    float counterclockwiseangle;
    float clockwiseangle;
    float startposition;
    float xdof;
    float ydof;
    float zdof;
    unsigned __int64 rotationaxis;
    ::NRadEngine::CTransfQ starttrans;
    float staticfrictiondeg;
    float dynamicfrictiondeg;
    float maxlocalangveldeg;
    ::NRadEngine::SPad<4> pad_;
    unsigned int StartLocked() const;
    unsigned int MultiAxis() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(counterclockwiseangle);
        RAD_INSPECT(clockwiseangle);
        RAD_INSPECT(startposition);
        RAD_INSPECT(xdof);
        RAD_INSPECT(ydof);
        RAD_INSPECT(zdof);
        RAD_INSPECT(rotationaxis);
        RAD_INSPECT(starttrans);
        RAD_INSPECT_AS(staticfrictiondeg, "staticfriction");
        RAD_INSPECT_AS(dynamicfrictiondeg, "dynamicfriction");
        RAD_INSPECT_AS(maxlocalangveldeg, "maxlocalangvel");
        RAD_INSPECT(pad_);
        RAD_INSPECT_FLAG(flags, 0x2u, "StartLocked");
        RAD_INSPECT_FLAG(flags, 0x8u, "MultiAxis");
        RAD_INSPECT_FLAG(flags, 0x10u, "IncreasePriorityWhenLocked");
        if (counterclockwiseangle < 0.0f || clockwiseangle < 0.0f)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14orientationconstraintcs.h", 107,
                                              RAD_SYM("RAD:DATA ERROR"), "Both CCW and CW angles should be positive");
        if (startposition < 0.0f || startposition > 1.0f)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\game\\r14\\r14components/cr14orientationconstraintcs.h", 109,
                                              RAD_SYM("RAD:DATA ERROR"), "Start position should be normalized between 0 and 1.");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties) == 112, "sizeof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, counterclockwiseangle) == 32, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::counterclockwiseangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, clockwiseangle) == 36, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::clockwiseangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, startposition) == 40, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::startposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, xdof) == 44, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::xdof");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, ydof) == 48, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::ydof");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, zdof) == 52, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::zdof");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, rotationaxis) == 56, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::rotationaxis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, starttrans) == 64, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::starttrans");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, staticfrictiondeg) == 96, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::staticfrictiondeg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, dynamicfrictiondeg) == 100, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::dynamicfrictiondeg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, maxlocalangveldeg) == 104, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::maxlocalangveldeg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties, pad_) == 108, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14OrientationConstraintJoint {
public:
    ::NRadEngine::CTransfQ dataworld;
    ::NRadEngine::CTransfQ deflocal;
    ::NRadEngine::CQuaternion circles;
    ::NRadEngine::CQuaternion pegs;
    ::NRadEngine::C3Vector angles;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CQuaternion prevlr;
    ::NRadEngine::C3Vector prevlocalangvel;
    float staticfriction;
    float dynamicfriction;
    float maxlocalangvel;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint) == 152, "sizeof NRadEngine::NRadGame::SR14OrientationConstraintJoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, dataworld) == 0, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::dataworld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, deflocal) == 32, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::deflocal");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, circles) == 64, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::circles");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, pegs) == 80, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::pegs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, angles) == 96, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::angles");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, pad_) == 108, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, prevlr) == 112, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::prevlr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, prevlocalangvel) == 128, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::prevlocalangvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, staticfriction) == 140, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::staticfriction");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, dynamicfriction) == 144, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::dynamicfriction");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintJoint, maxlocalangvel) == 148, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintJoint::maxlocalangvel");
namespace NRadEngine { namespace NRadGame {
struct SR14OrientationConstraintCI {
    struct SConstraintData;
    unsigned __int64 dataidx;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> transform_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> physics;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parenttransform;
    const ::NRadEngine::CNode3D * parentnode;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> parentphysics;
    ::NRadEngine::C3Vector axis;
    float halfrange;
    ::NRadEngine::C3Vector initialpeg;
    ::NRadEngine::C3Vector pegatminrotation;
    ::NRadEngine::CQuaternion invinitialrot;
    ::NRadEngine::CQuaternion initialorientparentspace;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14InteractOutputCS> interactoutput;
    float prelockpriority;
    float prevoutput;
    ::NRadEngine::CQuaternion lockedlocalori;
    ::NRadEngine::CFixedTable<float,3> rumblesamples;
    ::NRadEngine::SCompactPoolHandle touch;
    unsigned int washeld;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    ::NRadEngine::NRadGame::SR14OrientationConstraintJoint joint;
    struct SConstraintData {
    public:
        ::NRadEngine::CPhId bodyid;
        ::NRadEngine::CPhId parentbodyid;
        unsigned int skip;
        ::NRadEngine::SPad<4> pad_;
        unsigned int ccanmove;
        unsigned int pcanmove;
    };
    ::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData constraintdata;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14OrientationConstraintCI) == 576, "sizeof NRadEngine::NRadGame::SR14OrientationConstraintCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, transform_) == 8, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::transform_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, physics) == 56, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::physics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, parenttransform) == 104, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::parenttransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, parentnode) == 152, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::parentnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, parentphysics) == 160, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::parentphysics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, axis) == 208, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::axis");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, halfrange) == 220, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::halfrange");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, initialpeg) == 224, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::initialpeg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, pegatminrotation) == 236, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::pegatminrotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, invinitialrot) == 248, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::invinitialrot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, initialorientparentspace) == 264, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::initialorientparentspace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, interactoutput) == 280, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::interactoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, prelockpriority) == 296, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::prelockpriority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, prevoutput) == 300, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::prevoutput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, lockedlocalori) == 304, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::lockedlocalori");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, rumblesamples) == 320, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::rumblesamples");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, touch) == 340, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::touch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, washeld) == 344, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::washeld");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, pad_) == 348, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, shakeid) == 352, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::shakeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, joint) == 400, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::joint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI, constraintdata) == 552, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::constraintdata");
static_assert(sizeof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData) == 24, "sizeof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, bodyid) == 0, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::bodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, parentbodyid) == 4, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::parentbodyid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, skip) == 8, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::skip");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, ccanmove) == 16, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::ccanmove");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData, pcanmove) == 20, "offsetof NRadEngine::NRadGame::SR14OrientationConstraintCI::SConstraintData::pcanmove");
namespace NRadEngine { namespace NRadGame {
class CR14OrientationConstraintCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14OrientationConstraintCI,::NRadEngine::SComponentID> components;
    unsigned __int64 constraintid;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    unsigned __int64 gamepadactivateinput;
    int InitR14OrientationConstraintCI(::NRadEngine::NRadGame::SR14OrientationConstraintCI &, const ::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    float CurrentOutputAngle(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::CQuaternion &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14OrientationConstraintCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14OrientationConstraintCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14OrientationConstraintCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14OrientationConstraintCS::MT *> &);
    ::NRadEngine::NRadGame::CR14OrientationConstraintCS * GetST();
    const ::NRadEngine::NRadGame::CR14OrientationConstraintCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14OrientationConstraintCS *> &);
    ::NRadEngine::NRadGame::CR14OrientationConstraintCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14OrientationConstraintCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14OrientationConstraintCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14OrientationConstraintCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14OrientationConstraintCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14OrientationConstraintCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14OrientationConstraintCD>(*(CTableXT<SR14OrientationConstraintCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14OrientationConstraintCD>(*(CTableXT<SR14OrientationConstraintCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties> * p) { datatable = p; }
    CR14OrientationConstraintCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14OrientationConstraintCS();
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    static void Constraint(::NRadEngine::NRadGame::SR14ConstraintUtils::SConstraintProjectionContext &);
    void RegisterConstraint();
    void UnregisterConstraint();
    virtual int Initialize();
    void Reinitialize(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &, ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> &, ::NRadEngine::CQuaternion);
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    void UpdateBeforePhysics();
    void UpdateAfterPhysics();
    float Output(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector Angles(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CQuaternion LocalOriFromPct(::NRadEngine::NRadGame::SR14OrientationConstraintCI &, float);
    void RotateToOutputInternal(::NRadEngine::NRadGame::SR14OrientationConstraintCI &, float, unsigned int);
    void RotateToOutput(::NRadEngine::SCompactPoolHandle, float, unsigned int);
    void LockToOri(::NRadEngine::SCompactPoolHandle, float);
    void SetLocked(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int LockedInternal(const ::NRadEngine::NRadGame::SR14OrientationConstraintCI &) const;
    unsigned int Locked(::NRadEngine::SCompactPoolHandle) const;
    void SetAngles(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetMaxLocalAngularVelocity(::NRadEngine::SCompactPoolHandle, float);
    void DeferredLockToOri(SCompactPoolHandle hcomp, float t) {
        CDeferredMethodQueue::SFunctor2<void,CR14OrientationConstraintCS,SCompactPoolHandle,float>::QueueMethod(__MethodQueue(), this, &CR14OrientationConstraintCS::LockToOri, hcomp, t);
    }
    void DeferredSetLocked(SCompactPoolHandle component, unsigned int locked) {
        CDeferredMethodQueue::SFunctor2<void,CR14OrientationConstraintCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14OrientationConstraintCS::SetLocked, component, locked);
    }
    void DeferredSetAngles(SCompactPoolHandle cmpt, C3Vector angles) {
        CDeferredMethodQueue::SFunctor2<void, CR14OrientationConstraintCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CR14OrientationConstraintCS::SetAngles, cmpt, angles);
    }
    void DeferredSetMaxLocalAngularVelocity(SCompactPoolHandle component, float maxangvel) {
        CDeferredMethodQueue::SFunctor2<void, CR14OrientationConstraintCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14OrientationConstraintCS::SetMaxLocalAngularVelocity, component, maxangvel);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientationConstraintCS) == 400, "sizeof NRadEngine::NRadGame::CR14OrientationConstraintCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, constraintid) == 288, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::constraintid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, inputhandle) == 296, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, rumble) == 344, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14OrientationConstraintCS, gamepadactivateinput) == 392, "offsetof NRadEngine::NRadGame::CR14OrientationConstraintCS::gamepadactivateinput");
struct NRadEngine::NRadGame::CR14OrientationConstraintCS::MT : public ::NRadEngine::NRadGame::CR14OrientationConstraintCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14OrientationConstraintCS::MT) == 400, "sizeof NRadEngine::NRadGame::CR14OrientationConstraintCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14OrientationConstraintCS *CR14OrientationConstraintCS::GetST() { return GetSTInternal<CR14OrientationConstraintCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14OrientationConstraintCD::SProperties::StartLocked() const { return flags.True(2); }
inline unsigned int SR14OrientationConstraintCD::SProperties::MultiAxis() const { return flags.True(8); }
inline unsigned int CR14OrientationConstraintCS::LockedInternal(const SR14OrientationConstraintCI &ci) const { return ci.prelockpriority != -1.0f; }
inline unsigned int CR14OrientationConstraintCS::Locked(SCompactPoolHandle hcomp) const { RAD_ASSERT(IsComponentValid(component)); const SR14OrientationConstraintCI &ci = components.Get(hcomp); return LockedInternal(ci); }
}}

#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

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

namespace NRadEngine { namespace NRadGame {
} }

namespace NRadEngine { namespace NRadGame {
} }

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14interactoutputcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::SProperties() : staticfrictiondeg(0.0f), dynamicfrictiondeg(0.0f), maxlocalangveldeg(0.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::ComponentType() { return RAD_SYM("R14OrientationConstraint"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14OrientationConstraintCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
