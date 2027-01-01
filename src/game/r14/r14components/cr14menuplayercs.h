#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/r14playershareddata.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14MenuPlayerCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace NRadGame { class CR14BodyCS; }}
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { struct SR14MenuPlayerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { enum EArm : unsigned int; } }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { namespace NRadGame {
struct SR14MenuPlayerCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuPlayerCD) == 1, "sizeof NRadEngine::NRadGame::SR14MenuPlayerCD");
struct NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    unsigned int usecamera;
    ::NRadEngine::SPad<4> pad_;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties) == 96, "sizeof NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties, usecamera) == 88, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::usecamera");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties, pad_) == 92, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14MenuPlayerCI {
public:
    unsigned __int64 dataidx;
    struct {
    public:
        unsigned __int64 leftinput;
        unsigned __int64 rightinput;
        unsigned __int64 leftthumbstick;
        unsigned __int64 rightthumbstick;
    } inputs;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14MenuPlayerCS> hself;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hmodel;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BodyCS> hbody;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> hanim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> hinput;
    ::NRadEngine::CFlagsT<unsigned int,1> ciflags;
    ::NRadEngine::SPad<4> mcpaddies_;
    ::NRadEngine::CTransfQS transform;
    ::NRadEngine::CTransfQS vrtransf;
    ::NRadEngine::CTransfQS vroffset;
    unsigned int RecenterRequested() const;
    void SetRecenterRequested(unsigned int);
    unsigned int Recentering() const;
    void SetRecentering(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14MenuPlayerCI) == 288, "sizeof NRadEngine::NRadGame::SR14MenuPlayerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, inputs) == 8, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, hself) == 40, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, htransform) == 56, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::htransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, hmodel) == 72, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::hmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, hbody) == 88, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::hbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, hanim) == 104, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::hanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, hinput) == 120, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::hinput");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, ciflags) == 136, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::ciflags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, mcpaddies_) == 140, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::mcpaddies_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, transform) == 144, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, vrtransf) == 192, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::vrtransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14MenuPlayerCI, vroffset) == 240, "offsetof NRadEngine::NRadGame::SR14MenuPlayerCI::vroffset");
namespace NRadEngine { namespace NRadGame {
class CR14MenuPlayerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14MenuPlayerCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CRay menuray;
    float menuraylength;
    ::NRadEngine::NRadGame::EArm activearm;
protected:
    int InitMenuPlayerCI(::NRadEngine::NRadGame::SR14MenuPlayerCI &, const ::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void ApplyPlayerCamera(::NRadEngine::NRadGame::SR14MenuPlayerCI &);
    void CalibrateTransform(::NRadEngine::NRadGame::SR14MenuPlayerCI &);
    void CalibrateTransform(::NRadEngine::NRadGame::SR14MenuPlayerCI &, const ::NRadEngine::CTransfQ &);
    void RecenterTransform(::NRadEngine::NRadGame::SR14MenuPlayerCI &);
    ::NRadEngine::CTransfQS FinalTransformNoVR(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalTransformNoVRRot(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &) const;
    ::NRadEngine::CTransfQS HeadOffsetTransform(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &) const;
    ::NRadEngine::CTransfQS HeadTransform(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &) const;
    void UpdateVRTransform(::NRadEngine::NRadGame::SR14MenuPlayerCI &);
    void UpdateModels(::NRadEngine::NRadGame::SR14MenuPlayerCI &, float, __int64);
    void BindInput(::NRadEngine::NRadGame::SR14MenuPlayerCI &);
    void UpdateLaserPointer();
    unsigned int Pressed(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &, unsigned __int64) const;
    __int64 Digital(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &, unsigned __int64) const;
    unsigned int ResetHeld(const ::NRadEngine::NRadGame::SR14MenuPlayerCI &) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14MenuPlayerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14MenuPlayerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14MenuPlayerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14MenuPlayerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14MenuPlayerCS * GetST();
    const ::NRadEngine::NRadGame::CR14MenuPlayerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14MenuPlayerCS *> &);
    ::NRadEngine::NRadGame::CR14MenuPlayerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14MenuPlayerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14MenuPlayerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14MenuPlayerCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14MenuPlayerCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14MenuPlayerCD, 0>::SaveLoadData(data, s); }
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
        return GetComponentPropertiesDataT<SR14MenuPlayerCD>(*(CTableXT<SR14MenuPlayerCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14MenuPlayerCD>(*(CTableXT<SR14MenuPlayerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties> * p) { datatable = p; }
    CR14MenuPlayerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14MenuPlayerCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Translate(const ::NRadEngine::C3Vector &);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    void UpdateBeginFrame();
    void UpdateBeforeRaycasts();
    void UpdateAfterPlayerPhysics();
    ::NRadEngine::CTransfQS HelmetTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS VRTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQS FinalTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ FinalTransformLevelSpace(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CncaGameSpace::MT *) const;
    ::NRadEngine::CTransfQS FinalLeftHandTransform(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQS FinalRightHandTransform(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    ::NRadEngine::CTransfQS FinalHandTransform(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQS &) const;
    ::NRadEngine::CTransfQS FinalHandTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::EArm, unsigned int) const;
    virtual void OnGamespaceEnabled(::NRadEngine::CncaGameSpace *);
    bool UseRightHand() const;
    const ::NRadEngine::CRay & MenuRay() const;
    float MenuRayLength() const;
    void SetMenuRayLength(float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerCS) == 320, "sizeof NRadEngine::NRadGame::CR14MenuPlayerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14MenuPlayerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14MenuPlayerCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerCS, menuray) == 288, "offsetof NRadEngine::NRadGame::CR14MenuPlayerCS::menuray");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerCS, menuraylength) == 312, "offsetof NRadEngine::NRadGame::CR14MenuPlayerCS::menuraylength");
static_assert(offsetof(::NRadEngine::NRadGame::CR14MenuPlayerCS, activearm) == 316, "offsetof NRadEngine::NRadGame::CR14MenuPlayerCS::activearm");
struct NRadEngine::NRadGame::CR14MenuPlayerCS::MT : public ::NRadEngine::NRadGame::CR14MenuPlayerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14MenuPlayerCS::MT) == 320, "sizeof NRadEngine::NRadGame::CR14MenuPlayerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/input/data/sinputdata.h"

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14MenuPlayerCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(inputs, "inputs");
    RAD_INSPECT(usecamera);
    RAD_INSPECT(pad_);
    return 0;
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cinputcs.h"
#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
#include "game/r14/r14components/cr14bodycs.h"
namespace NRadEngine { namespace NRadGame {
inline bool CR14MenuPlayerCS::UseRightHand() const { return activearm == eRightArm; }
inline float CR14MenuPlayerCS::MenuRayLength() const { return menuraylength; }
}}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CRay & NRadEngine::NRadGame::CR14MenuPlayerCS::MenuRay() const { return menuray; }
inline void NRadEngine::NRadGame::CR14MenuPlayerCS::SetMenuRayLength(float a0) { menuraylength = a0; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::ComponentType() { return RAD_SYM("R14MenuPlayer"); }
inline unsigned int NRadEngine::NRadGame::SR14MenuPlayerCI::RecenterRequested() const { return ciflags.True(1); }
inline unsigned int NRadEngine::NRadGame::SR14MenuPlayerCI::Recentering() const { return ciflags.True(2); }
inline void NRadEngine::NRadGame::SR14MenuPlayerCI::SetRecenterRequested(unsigned int a0) { ciflags.SetTo(1, a0); }
inline void NRadEngine::NRadGame::SR14MenuPlayerCI::SetRecentering(unsigned int a0) { ciflags.SetTo(2, a0); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SR14MenuPlayerCD::SProperties::SProperties() {}
