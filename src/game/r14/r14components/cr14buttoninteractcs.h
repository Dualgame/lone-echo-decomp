#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14ButtonInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14ButtonInteractCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { namespace NRadGame {
struct SR14ButtonInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ButtonInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14ButtonInteractCD");
struct NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties() : attachmodelname(::NRadEngine::CSymbol64((__int64)-1)), attachjointname(::NRadEngine::CSymbol64((__int64)-1)), attachrefpointname(::NRadEngine::CSymbol64((__int64)-1)), triggerminbounds(0.0f), triggermaxbounds(0.0f), modelattachpushdir(0.0f), modelattachoffset(0.0f), pressstartedevent(::NRadEngine::CSymbol64((__int64)-1)), pressedevent(::NRadEngine::CSymbol64((__int64)-1)), releasedevent(::NRadEngine::CSymbol64((__int64)-1)), fullydepressedevent(::NRadEngine::CSymbol64((__int64)-1)), initialdebugcolor(0.0f), readysceneset(::NRadEngine::CSymbol64((__int64)-1)), pressedsceneset(::NRadEngine::CSymbol64((__int64)-1)), disabledsceneset(::NRadEngine::CSymbol64((__int64)-1)) {}
    float requiredpressdistance;
    float maxpressdistance;
    float releasedownmargin;
    float releasesidemargin;
    float requiredpressangle;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSymbol64 attachmodelname;
    ::NRadEngine::CSymbol64 attachjointname;
    ::NRadEngine::CSymbol64 attachrefpointname;
    ::NRadEngine::C3Vector triggerminbounds;
    ::NRadEngine::C3Vector triggermaxbounds;
    ::NRadEngine::C3Vector modelattachpushdir;
    ::NRadEngine::C3Vector modelattachoffset;
    ::NRadEngine::COBB buttonbox;
    ::NRadEngine::CTransfQ buttonboxpushtransform;
    ::NRadEngine::CSymbol64 pressstartedevent;
    ::NRadEngine::CSymbol64 pressedevent;
    ::NRadEngine::CSymbol64 releasedevent;
    ::NRadEngine::CSymbol64 fullydepressedevent;
    unsigned int TouchOnly() const;
    unsigned int LockDownWhenPressed() const;
    unsigned int AttachToModel() const;
    unsigned int UseModelShape() const;
    unsigned int UseDebugDraw() const;
    unsigned int UseJointMovement() const;
    unsigned int ControllerOnly() const;
    unsigned int DebugDrawInactive() const;
    unsigned int NearGrabbableSurface() const;
    ::NRadEngine::C4Vector initialdebugcolor;
    ::NRadEngine::SActorComponentPair buttonmodel;
    ::NRadEngine::CSymbol64 readysceneset;
    ::NRadEngine::CSymbol64 pressedsceneset;
    ::NRadEngine::CSymbol64 disabledsceneset;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(requiredpressdistance);
        RAD_INSPECT(maxpressdistance);
        RAD_INSPECT(releasedownmargin);
        RAD_INSPECT(releasesidemargin);
        RAD_INSPECT(requiredpressangle);
        RAD_INSPECT(pad_);
        RAD_INSPECT(attachmodelname);
        RAD_INSPECT(attachjointname);
        RAD_INSPECT(attachrefpointname);
        RAD_INSPECT(triggerminbounds);
        RAD_INSPECT(triggermaxbounds);
        RAD_INSPECT(modelattachpushdir);
        RAD_INSPECT(modelattachoffset);
        RAD_INSPECT(buttonbox);
        RAD_INSPECT(buttonboxpushtransform);
        RAD_INSPECT(pressstartedevent);
        RAD_INSPECT(pressedevent);
        RAD_INSPECT(releasedevent);
        RAD_INSPECT(fullydepressedevent);
        RAD_INSPECT_FLAG(flags, 0x2u, "TouchOnly");
        RAD_INSPECT_FLAG(flags, 0x4u, "LockDownWhenPressed");
        RAD_INSPECT_FLAG(flags, 0x8u, "AttachToModel");
        RAD_INSPECT_FLAG(flags, 0x10u, "UseModelShape");
        RAD_INSPECT_FLAG(flags, 0x20u, "UseDebugDraw");
        RAD_INSPECT_FLAG(flags, 0x40u, "UseJointMovement");
        RAD_INSPECT_FLAG(flags, 0x80u, "ControllerOnly");
        RAD_INSPECT_FLAG(flags, 0x100u, "DebugDrawInactive");
        RAD_INSPECT_FLAG(flags, 0x200u, "NearGrabbableSurface");
        RAD_INSPECT_AS(initialdebugcolor, "debugcolor");
        RAD_INSPECT(buttonmodel);
        RAD_INSPECT(readysceneset);
        RAD_INSPECT(pressedsceneset);
        RAD_INSPECT(disabledsceneset);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties) == 296, "sizeof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, requiredpressdistance) == 32, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::requiredpressdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, maxpressdistance) == 36, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::maxpressdistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, releasedownmargin) == 40, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::releasedownmargin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, releasesidemargin) == 44, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::releasesidemargin");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, requiredpressangle) == 48, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::requiredpressangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, attachmodelname) == 56, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::attachmodelname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, attachjointname) == 64, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::attachjointname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, attachrefpointname) == 72, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::attachrefpointname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, triggerminbounds) == 80, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::triggerminbounds");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, triggermaxbounds) == 92, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::triggermaxbounds");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, modelattachpushdir) == 104, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::modelattachpushdir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, modelattachoffset) == 116, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::modelattachoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, buttonbox) == 128, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::buttonbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, buttonboxpushtransform) == 168, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::buttonboxpushtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, pressstartedevent) == 200, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::pressstartedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, pressedevent) == 208, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::pressedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, releasedevent) == 216, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::releasedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, fullydepressedevent) == 224, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::fullydepressedevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, initialdebugcolor) == 232, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::initialdebugcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, buttonmodel) == 248, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::buttonmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, readysceneset) == 272, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::readysceneset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, pressedsceneset) == 280, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::pressedsceneset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties, disabledsceneset) == 288, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::disabledsceneset");
namespace NRadEngine { namespace NRadGame {
struct SR14ButtonInteractCI {
    enum EButtonState : int { eLockedDown = 0, eInactive = 1, ePressStarted = 2, eHeld = 3, eReleased = 4 };
    SR14ButtonInteractCI();
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle attachmodel;
    ::NRadEngine::SCompactPoolHandle anim;
    ::NRadEngine::SCompactPoolHandle hself;
    unsigned int jointidx;
    unsigned __int64 refpointidx;
    unsigned int parentjointidx;
    ::NRadEngine::CTransfQ parenttojoint;
    ::NRadEngine::CBox pressbox;
    unsigned int readyscenesetidx;
    unsigned int pressedscenesetidx;
    unsigned int disabledscenesetidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> buttonmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> buttontransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transform;
    ::NRadEngine::COBB modelpressbox;
    ::NRadEngine::CTransfQ boxtomodel;
    ::NRadEngine::NRadGame::SR14ButtonInteractCI::EButtonState buttonstate;
    float pressmovement;
    unsigned int fullydepressed;
    float pressvelocity;
    ::NRadEngine::C3Vector prevbuttonpos;
    unsigned int canactivate;
    ::NRadEngine::C4Vector debugcolor;
    unsigned __int64 pressingarm;
    ::NRadEngine::COBB pressbuttonobb;
    ::NRadEngine::COBB releasebuttonobb;
    ::NRadEngine::COBB drawnpressobb;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ButtonInteractCI) == 400, "sizeof NRadEngine::NRadGame::SR14ButtonInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, attachmodel) == 8, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::attachmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, anim) == 12, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::anim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, hself) == 16, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, jointidx) == 20, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::jointidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, refpointidx) == 24, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::refpointidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, parentjointidx) == 32, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::parentjointidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, parenttojoint) == 36, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::parenttojoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressbox) == 68, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, readyscenesetidx) == 92, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::readyscenesetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressedscenesetidx) == 96, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressedscenesetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, disabledscenesetidx) == 100, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::disabledscenesetidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, buttonmodel) == 104, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::buttonmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, buttontransform) == 120, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::buttontransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, transform) == 136, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, modelpressbox) == 152, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::modelpressbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, boxtomodel) == 192, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::boxtomodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, buttonstate) == 224, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::buttonstate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressmovement) == 228, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressmovement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, fullydepressed) == 232, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::fullydepressed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressvelocity) == 236, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressvelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, prevbuttonpos) == 240, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::prevbuttonpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, canactivate) == 252, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::canactivate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, debugcolor) == 256, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::debugcolor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressingarm) == 272, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressingarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, pressbuttonobb) == 280, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::pressbuttonobb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, releasebuttonobb) == 320, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::releasebuttonobb");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ButtonInteractCI, drawnpressobb) == 360, "offsetof NRadEngine::NRadGame::SR14ButtonInteractCI::drawnpressobb");
namespace NRadEngine { namespace NRadGame {
class CR14ButtonInteractCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::C3Vector prevfingerpos[2];
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14ButtonInteractCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playercshandle;
    ::NRadEngine::CComponentHandle<::NRadEngine::CInputCS> inputhandle;
    unsigned __int64 gamepadactivateinput;
    ::NRadEngine::CSphere leftpressvol;
    ::NRadEngine::CSphere rightpressvol;
    float closestgrabbabledistance[2];
    ::NRadEngine::SCompactPoolHandle hclosestgrabbablebutton[2];
protected:
    int InitR14ButtonInteractCI(::NRadEngine::NRadGame::SR14ButtonInteractCI &, const ::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void CalcCurrentPressBox(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &, ::NRadEngine::COBB &, ::NRadEngine::C3Vector &);
    void CalcCurrentReleaseBox(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::COBB &, const ::NRadEngine::C3Vector &, ::NRadEngine::COBB &);
    void UpdateClosestGrabbableButton(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::COBB &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void InvalidateClosestGrabbableButton();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ButtonInteractCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14ButtonInteractCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ButtonInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ButtonInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ButtonInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14ButtonInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ButtonInteractCS *> &);
    ::NRadEngine::NRadGame::CR14ButtonInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ButtonInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14ButtonInteractCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ButtonInteractCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ButtonInteractCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ButtonInteractCD, 0>::SaveLoadData(data, s); }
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
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const {
        return SComponentGUID(gamespace->LevelName(), components.Owner(handle));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14ButtonInteractCD>(*(CTableXT<SR14ButtonInteractCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14ButtonInteractCD>(*(CTableXT<SR14ButtonInteractCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties> * p) { datatable = p; }
    CR14ButtonInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ButtonInteractCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void Update();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    float MaxPressDistancePercent(::NRadEngine::SCompactPoolHandle) const;
    float RequiredPressDistancePercent(::NRadEngine::SCompactPoolHandle) const;
    float PressVelocity(::NRadEngine::SCompactPoolHandle) const;
    float PressMovement(::NRadEngine::SCompactPoolHandle) const;
    unsigned __int64 PressingArm(::NRadEngine::SCompactPoolHandle) const;
    void SetDebugColor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C4Vector);
    void SetLockedDown(::NRadEngine::SCompactPoolHandle, unsigned int);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    unsigned int ClosestGrabbableButton(::NRadEngine::NRadGame::EArm, ::NRadEngine::SCompactPoolHandle &, float &) const;
    static unsigned int ClosestGrabbableButtonGlobal(::NRadEngine::NRadGame::EArm, ::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::SCompactPoolHandle &, float &);
    void DeferredSetDebugColor(SCompactPoolHandle component, C4Vector color) {
        CDeferredMethodQueue::SFunctor2<void,CR14ButtonInteractCS,SCompactPoolHandle,C4Vector>::QueueMethod(__MethodQueue(), this, &CR14ButtonInteractCS::SetDebugColor, component, color);
    }
    void DeferredSetLockedDown(SCompactPoolHandle cmpt, unsigned int locked) {
        CDeferredMethodQueue::SFunctor2<void,CR14ButtonInteractCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14ButtonInteractCS::SetLockedDown, cmpt, locked);
    }
    void EmitOnPressStarted(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnPressStarted"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnPress(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnPress"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnRelease(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnRelease"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnFullyDepressed(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnFullyDepressed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractCS) == 464, "sizeof NRadEngine::NRadGame::CR14ButtonInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, prevfingerpos) == 168, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::prevfingerpos");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, datatable) == 192, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, components) == 200, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, playercshandle) == 312, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::playercshandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, inputhandle) == 360, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::inputhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, gamepadactivateinput) == 408, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::gamepadactivateinput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, leftpressvol) == 416, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::leftpressvol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, rightpressvol) == 432, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::rightpressvol");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, closestgrabbabledistance) == 448, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::closestgrabbabledistance");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ButtonInteractCS, hclosestgrabbablebutton) == 456, "offsetof NRadEngine::NRadGame::CR14ButtonInteractCS::hclosestgrabbablebutton");
struct NRadEngine::NRadGame::CR14ButtonInteractCS::MT : public ::NRadEngine::NRadGame::CR14ButtonInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ButtonInteractCS::MT) == 464, "sizeof NRadEngine::NRadGame::CR14ButtonInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline void CR14ButtonInteractCS::SetDebugColor(SCompactPoolHandle component, C4Vector color) { RAD_ASSERT(IsComponentValid(component));
    components.Get(component).debugcolor = color;
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14ButtonInteractCS::SetLockedDown(SCompactPoolHandle cmpt, unsigned int locked) {
    NRadGame::SR14ButtonInteractCI &ci = components.Get(cmpt);
    if (locked) {
        ci.buttonstate = NRadGame::SR14ButtonInteractCI::eLockedDown;
    } else if (ci.buttonstate == NRadGame::SR14ButtonInteractCI::eLockedDown) {
        ci.buttonstate = NRadGame::SR14ButtonInteractCI::eInactive;
        ci.pressmovement = 0.0f;
    }
}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
inline unsigned int NRadGame::SR14ButtonInteractCD::SProperties::UseModelShape() const { return flags.True(0x10); }
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14ButtonInteractCD::SProperties::TouchOnly() const { return flags.True(2); }
inline unsigned int SR14ButtonInteractCD::SProperties::LockDownWhenPressed() const { return flags.True(4); }
inline unsigned int SR14ButtonInteractCD::SProperties::AttachToModel() const { return flags.True(8); }
inline unsigned int SR14ButtonInteractCD::SProperties::UseDebugDraw() const { return flags.True(0x20); }
inline unsigned int SR14ButtonInteractCD::SProperties::UseJointMovement() const { return flags.True(0x40); }
inline unsigned int SR14ButtonInteractCD::SProperties::ControllerOnly() const { return flags.True(0x80); }
inline unsigned int SR14ButtonInteractCD::SProperties::DebugDrawInactive() const { return flags.True(0x100); }
inline unsigned int SR14ButtonInteractCD::SProperties::NearGrabbableSurface() const { return flags.True(0x200); }
}}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/c4vector.h"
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
inline const char *CR14ButtonInteractCS::ActorDisplayName(SCompactPoolHandle hpool) const {
    RAD_ASSERT(IsComponentValid(hpool));
    const SR14ButtonInteractCI &ci = components.Get(hpool);
    const SR14ButtonInteractCD::SProperties &cd = (*datatable)[ci.dataidx];
    return gamespace->ActorDisplayName(cd.lookup.actorid);
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cinputcs.h"
#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::ComponentType() { return RAD_SYM("R14ButtonInteract"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14ButtonInteractCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
