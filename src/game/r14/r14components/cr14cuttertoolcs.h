#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14CutterToolCS; }}
namespace NRadEngine { namespace NRadGame { struct SToolResourceSet; }}
namespace NRadEngine { namespace NRadGame { class CR14FutureCuttableCS; }}
namespace NRadEngine { namespace NRadGame { class CR14BioSporeCS; }}
namespace NRadEngine { namespace NRadGame { class CR14SpaceballCS; }}
namespace NRadEngine { namespace NRadGame { class CR14CreepyBioCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { class CR14BatteryPackCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14BatteryPack; }}
namespace NRadEngine { namespace NRadGame { struct SR14CutterToolCI; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14CutterToolCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeData;
    struct SArmJointData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCD) == 1, "sizeof NRadEngine::NRadGame::SR14CutterToolCD");
struct NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData {
public:
    ::NRadEngine::CSymbol64 toolmodelcomp;
    ::NRadEngine::CSymbol64 toolrefpoint;
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData) == 16, "sizeof NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData, toolmodelcomp) == 0, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData::toolmodelcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData, toolrefpoint) == 8, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData::toolrefpoint");
struct NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData {
public:
    float impulsemagnitude;
    ::NRadEngine::SPad<4> pad_;
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData) == 8, "sizeof NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData, impulsemagnitude) == 0, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData::impulsemagnitude");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData::pad_");
struct NRadEngine::NRadGame::SR14CutterToolCD::SProperties : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    float cutshakeamp;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData leftarm;
    ::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData rightarm;
    ::NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData runtime;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties::Inspect(inspector));
        RAD_INSPECT_TABLE(inputs, "inputs");
        RAD_INSPECT(cutshakeamp);
        RAD_INSPECT(pad_);
        RAD_INSPECT(leftarm);
        RAD_INSPECT(rightarm);
        RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, runtime, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties) == 136, "sizeof NRadEngine::NRadGame::SR14CutterToolCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, cutshakeamp) == 88, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::cutshakeamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, pad_) == 92, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, leftarm) == 96, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::leftarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, rightarm) == 112, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::rightarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SProperties, runtime) == 128, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SProperties::runtime");
struct NRadEngine::NRadGame::SR14CutterToolCD::SResource : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach() {
        CContainerDetachInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CTableXT<::NRadEngine::SInputActionData> > inputtable;
    ::NRadEngine::CTable<float> shakeamptable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData> leftarmtable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CutterToolCD::SArmJointData> rightarmtable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CutterToolCD::SRuntimeData> runtimedatatable;
    int Grow(const SProperties &entry)
    {
        RAD_RETURN_ON_ERROR(SR14ToolAbilityCD::SResource::Grow(entry));
        inputtable.Grow(entry.inputs);
        inputtable.GetLast().Sort();
        shakeamptable.Grow(entry.cutshakeamp);
        leftarmtable.Grow(entry.leftarm);
        rightarmtable.Grow(entry.rightarm);
        SRuntimeData rd;
        rd.impulsemagnitude = entry.runtime.impulsemagnitude;
        runtimedatatable.Grow(rd);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(inputtable, "inputtable");
        RAD_INSPECT_TABLE(shakeamptable, "shakeamptable");
        RAD_INSPECT_TABLE(leftarmtable, "leftarmtable");
        RAD_INSPECT_TABLE(rightarmtable, "rightarmtable");
        RAD_INSPECT_TABLE(runtimedatatable, "runtimedatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource) == 376, "sizeof NRadEngine::NRadGame::SR14CutterToolCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource, inputtable) == 96, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SResource::inputtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource, shakeamptable) == 152, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SResource::shakeamptable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource, leftarmtable) == 208, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SResource::leftarmtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource, rightarmtable) == 264, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SResource::rightarmtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCD::SResource, runtimedatatable) == 320, "offsetof NRadEngine::NRadGame::SR14CutterToolCD::SResource::runtimedatatable");
namespace NRadEngine { namespace NRadGame {
class CR14CutterToolActiveState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CutterToolCS> cihandle;
    virtual void Enter();
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    virtual void Update(float);
    virtual void Exit();
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolActiveState) == 80, "sizeof NRadEngine::NRadGame::CR14CutterToolActiveState");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolActiveState, cihandle) == 32, "offsetof NRadEngine::NRadGame::CR14CutterToolActiveState::cihandle");
namespace NRadEngine { namespace NRadGame {
class CR14CutterToolInactiveState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolInactiveState) == 32, "sizeof NRadEngine::NRadGame::CR14CutterToolInactiveState");
namespace NRadEngine { namespace NRadGame {
struct SR14CutterToolCI {
    struct SCutTarget;
    struct SR14GuideBeam;
    struct SR14GuideBeam {
    public:
        ::NRadEngine::C3Vector position;
        unsigned int enabled;
    };
    struct {
    public:
        unsigned __int64 cut;
        unsigned __int64 cutleft;
        unsigned __int64 cutx;
        unsigned __int64 cuty;
    } inputs;
    struct SCutTarget {
    public:
        enum TargetType : unsigned int { eNone = 1, eFuture = 2, eSpore = 4, eCyst = 8, eOtherActor = 16, ePlayer = 32, eCreep = 64, eCuttable = 78 };
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14FutureCuttableCS> hfuture;
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14BioSporeCS> hspore;
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14SpaceballCS> hcyst;
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CreepyBioCS> hcreep;
        ::NRadEngine::C3Vector poc;
        ::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::TargetType type;
        unsigned __int64 voxel;
        unsigned int body;
        ::NRadEngine::CPhId hitid;
        void Invalidate();
    };
    ::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget closesttarget;
    ::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget prevtarget;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14BatteryPackCS> battery;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    unsigned __int64 dataidx;
    ::NRadEngine::C3Vector laserdir;
    ::NRadEngine::CTransfQS worldtransform;
    ::NRadEngine::CTransfQS playertransform;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CRay cutray;
    float heatdelay;
    float convergence;
    unsigned int state;
    float beamlength;
    float guidesize;
    ::NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam guidebeams[4];
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 activearm;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> toolmodellt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> toolmodelrt;
    ::NRadEngine::CTransfQ toolreflt;
    ::NRadEngine::CTransfQ toolrefrt;
    ::NRadEngine::NRadGame::CR14CutterToolActiveState activestate;
    ::NRadEngine::NRadGame::CR14CutterToolInactiveState inactivestate;
    unsigned int ToolActive() const;
    void SetToolActive(unsigned int);
    unsigned int CutterOn() const;
    void SetCutterOn(unsigned int);
    unsigned int ButtonHeld() const;
    void SetButtonHeld(unsigned int);
    unsigned int PrevCutterOn() const;
    void SetPrevCutterOn(unsigned int);
    unsigned int PrevButtonHeld() const;
    void SetPrevButtonHeld(unsigned int);
    SR14CutterToolCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCI) == 1040, "sizeof NRadEngine::NRadGame::SR14CutterToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, inputs) == 0, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, closesttarget) == 32, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::closesttarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, prevtarget) == 256, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::prevtarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, input) == 480, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, battery) == 496, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::battery");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, hplayer) == 512, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, rumble) == 528, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, dataidx) == 544, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, laserdir) == 552, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::laserdir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, worldtransform) == 564, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::worldtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, playertransform) == 612, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::playertransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, flags) == 660, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, cutray) == 664, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::cutray");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, heatdelay) == 688, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::heatdelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, convergence) == 692, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::convergence");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, state) == 696, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::state");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, beamlength) == 700, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::beamlength");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, guidesize) == 704, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::guidesize");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, guidebeams) == 708, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::guidebeams");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, pad) == 772, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, activearm) == 776, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::activearm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, shakeid) == 784, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::shakeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, toolmodellt) == 832, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::toolmodellt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, toolmodelrt) == 848, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::toolmodelrt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, toolreflt) == 864, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::toolreflt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, toolrefrt) == 896, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::toolrefrt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, activestate) == 928, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::activestate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI, inactivestate) == 1008, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::inactivestate");
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget) == 224, "sizeof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, hfuture) == 0, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::hfuture");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, hspore) == 48, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::hspore");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, hcyst) == 96, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::hcyst");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, hcreep) == 144, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::hcreep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, poc) == 192, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::poc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, type) == 204, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, voxel) == 208, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::voxel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, body) == 216, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::body");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget, hitid) == 220, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::hitid");
static_assert(sizeof(::NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam) == 16, "sizeof NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam, position) == 0, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam::position");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam, enabled) == 12, "offsetof NRadEngine::NRadGame::SR14CutterToolCI::SR14GuideBeam::enabled");
namespace NRadEngine { namespace NRadGame {
class CR14CutterToolCS : public ::NRadEngine::NRadGame::CR14ToolAbilityCS {
public:
    struct MT;
    ::NRadEngine::NRadGame::CR14BatteryPack * battery;
    ::NRadEngine::C3Vector laseroffset;
    ::NRadEngine::SPad<4> pad_;
    const ::NRadEngine::NRadGame::SR14CutterToolCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CutterToolCD::SProperties> * properties;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::NRadGame::SR14CutterToolCI> cuttercis;
    int InitCutterCI(::NRadEngine::NRadGame::SR14CutterToolCI &, const ::NRadEngine::NRadGame::SR14CutterToolCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    ::NRadEngine::CTransfQS CutterTipTransform(const ::NRadEngine::NRadGame::SR14CutterToolCI &) const;
    ::NRadEngine::C3Vector LaserOffset() const;
    void FindCuttable(::NRadEngine::NRadGame::SR14CutterToolCI &);
    void UpdateState(::NRadEngine::SCompactPoolHandle, float);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14CutterToolCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14CutterToolCS::Category_() && type == ::NRadEngine::NRadGame::CR14CutterToolCS::Identity_())
            return 1;
        return ::NRadEngine::NRadGame::CR14ToolAbilityCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CR14ToolAbilityCS::Category_(); identity = CR14ToolAbilityCS::Identity_(); } else CR14ToolAbilityCS::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14CutterToolCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CutterToolCS::MT *> &);
    ::NRadEngine::NRadGame::CR14CutterToolCS * GetST();
    const ::NRadEngine::NRadGame::CR14CutterToolCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CutterToolCS *> &);
    ::NRadEngine::NRadGame::CR14CutterToolCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14CutterToolCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14CutterToolCS, SR14CutterToolCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CutterToolCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CutterToolCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14CutterToolCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14CutterToolCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14CutterToolCD>(*(SncaComponentData::SCombinedData<SR14CutterToolCD> *)dest, destactor, *properties, compid);
    }
    void SetData(const SR14CutterToolCD::SResource *data_) {
        CR14ToolAbilityCS::SetData(data_);
        data = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CutterToolCD::SProperties> *a0) { properties = a0; }
    CR14CutterToolCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14CutterToolCS();
    virtual int Initialize();
    virtual int Shutdown();
    void RenderDebug();
    void HackSet_(::NRadEngine::NRadGame::CR14BatteryPack *);
    virtual void InitUI();
    const ::NRadEngine::CTransfQS Transform(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CRay & CutRay(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsCutterOn(::NRadEngine::SCompactPoolHandle) const;
    unsigned int ButtonHeld(::NRadEngine::SCompactPoolHandle) const;
    unsigned int AimingAtCuttable(::NRadEngine::SCompactPoolHandle) const;
    float Convergence(::NRadEngine::SCompactPoolHandle) const;
    float BeamRange(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector HitPos(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int Active(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned __int64 ActiveArm(::NRadEngine::SCompactPoolHandle) const;
    virtual void SetActiveArm(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    virtual void DeferredSetActiveArm(SCompactPoolHandle a0, unsigned __int64 a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14CutterToolCS, SCompactPoolHandle, unsigned __int64>::QueueMethod(gamespace->__MethodQueue(), this, &CR14CutterToolCS::SetActiveArm, a0, a1);
    }
    void ForceFoundCuttable(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredForceFoundCuttable(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int AimingAtActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *) const;
    unsigned int AimingAtActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SActorGUID) const;
    unsigned int FiringAtActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *) const;
    unsigned int FiringAtActor(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SActorGUID) const;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14CreepyBioCS> CreepTarget(::NRadEngine::SCompactPoolHandle) const;
    static void InitializeTweaks();
    static void OverrideTweaks(float, float, float, float, float, unsigned int);
    void EmitEquipped(SCompactPoolHandle handle) const
    {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Equipped"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitUnequipped(SCompactPoolHandle handle) const
    {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Unequipped"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitFireStart(SCompactPoolHandle handle) const
    {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_FireStart"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitFireStop(SCompactPoolHandle handle) const
    {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_FireStop"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitPressed(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Pressed"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitReleased(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Released"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitNoPower(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_NoPower"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolCS) == 376, "sizeof NRadEngine::NRadGame::CR14CutterToolCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, battery) == 296, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::battery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, laseroffset) == 304, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::laseroffset");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, pad_) == 316, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, data) == 320, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, properties) == 328, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CutterToolCS, cuttercis) == 336, "offsetof NRadEngine::NRadGame::CR14CutterToolCS::cuttercis");
struct NRadEngine::NRadGame::CR14CutterToolCS::MT : public ::NRadEngine::NRadGame::CR14CutterToolCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14CutterToolCS::MT) == 376, "sizeof NRadEngine::NRadGame::CR14CutterToolCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14CutterToolCS::AimingAtCuttable(SCompactPoolHandle component) const {
    const SR14CutterToolCI &ci = cuttercis.Get(component);
    return (ci.closesttarget.type & SR14CutterToolCI::SCutTarget::eCuttable) || ci.flags.True(8);
}
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CutterToolCD::SArmJointData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(toolmodelcomp);
    RAD_INSPECT(toolrefpoint);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CutterToolCD::SRuntimeData::Inspect(I &inspector) {
    RAD_INSPECT(impulsemagnitude);
    RAD_INSPECT(pad_);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/input/data/sinputdata.h"

inline void NRadEngine::NRadGame::SR14CutterToolCI::SCutTarget::Invalidate()
{
    type = eNone;
    hfuture.Invalidate();
    hspore.Invalidate();
    hcyst.Invalidate();
    hcreep.Invalidate();
}
namespace NRadEngine { namespace NRadGame { inline CR14CutterToolCS *CR14CutterToolCS::GetST() { return GetSTInternal<CR14CutterToolCS>(); } }}

#include "engine/libs/containers/ccompactpool.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14CutterToolCS::ButtonHeld(SCompactPoolHandle component) const { return cuttercis.Get(component).ButtonHeld(); }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14toolabilitycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14CutterToolCS::Shutdown() { return 0; }
inline void CR14CutterToolInactiveState::UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet) {}
}}

#include "components/cinputcs.h"
#include "components/cmodelcs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14CutterToolCS::ActiveArm(SCompactPoolHandle cmpt) const {
    return cuttercis.Get(cmpt).activearm;
}
inline void CR14CutterToolCS::SetActiveArm(SCompactPoolHandle h, unsigned __int64 arm) {
    NRadGame::SR14CutterToolCI &ci = cuttercis.Get(h);
    ci.activearm = arm;
    ci.activestate.resources.Clear(arm == 0 ? NRadGame::eToolResourceRightArm : NRadGame::eToolResourceLeftArm);
    ci.activestate.resources.Set(arm == 0 ? NRadGame::eToolResourceLeftArm : NRadGame::eToolResourceRightArm);
}
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CutterToolActiveState::ID() { return RAD_SYM("CR14CutterToolActiveState"); }
inline ::NRadEngine::C3Vector NRadEngine::NRadGame::CR14CutterToolCS::LaserOffset() const { return laseroffset; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CutterToolInactiveState::ID() { return RAD_SYM("CR14CutterToolInactiveState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14CutterToolCD::SProperties::ComponentType() { return RAD_SYM("R14CutterTool"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14CutterToolCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14CutterToolCD::SProperties::ComponentType(); }
inline unsigned int NRadEngine::NRadGame::SR14CutterToolCI::ButtonHeld() const { return flags.True(16); }
inline unsigned int NRadEngine::NRadGame::SR14CutterToolCI::CutterOn() const { return flags.True(4); }
inline unsigned int NRadEngine::NRadGame::SR14CutterToolCI::PrevButtonHeld() const { return flags.True(64); }
inline unsigned int NRadEngine::NRadGame::SR14CutterToolCI::PrevCutterOn() const { return flags.True(32); }
inline void NRadEngine::NRadGame::SR14CutterToolCI::SetButtonHeld(unsigned int a0) { flags.SetTo(16, a0); }
inline void NRadEngine::NRadGame::SR14CutterToolCI::SetCutterOn(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::NRadGame::SR14CutterToolCI::SetPrevButtonHeld(unsigned int a0) { flags.SetTo(64, a0); }
inline void NRadEngine::NRadGame::SR14CutterToolCI::SetPrevCutterOn(unsigned int a0) { flags.SetTo(32, a0); }
inline void NRadEngine::NRadGame::SR14CutterToolCI::SetToolActive(unsigned int a0) { flags.SetTo(2, a0); }
inline unsigned int NRadEngine::NRadGame::SR14CutterToolCI::ToolActive() const { return flags.True(2); }

namespace NRadEngine {
inline unsigned int NRadGame::CR14CutterToolCS::IsCutterOn(SCompactPoolHandle component) const
{
    const SR14CutterToolCI &ci = cuttercis.Get(component);
    return ci.CutterOn();
}
}
namespace NRadEngine {
inline float NRadGame::CR14CutterToolCS::Convergence(SCompactPoolHandle component) const
{
    return cuttercis.Get(component).convergence;
}
}
