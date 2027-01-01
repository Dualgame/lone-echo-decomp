#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/sactor.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include <stddef.h>
namespace NRadEngine { class CAssetName; }
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SToolResourceSet; }}
namespace NRadEngine { namespace NRadGame { class CR14ScanningToolCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14ScanRenderer; }}
namespace NRadEngine { namespace NRadGame { struct SR14ScanningToolCI; }}
namespace NRadEngine { class CModel; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { struct SActorGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame {
struct SR14ScanningToolCD {
public:
    struct SResource;
    struct SProperties;
    struct SArmJointData;
    struct SRuntimePointScanData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCD) == 1, "sizeof NRadEngine::NRadGame::SR14ScanningToolCD");
struct NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData {
public:
    float scantime;
    float scandistance;
    float scandottol;
    float resumescandottol;
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData) == 16, "sizeof NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData, scantime) == 0, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData::scantime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData, scandistance) == 4, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData::scandistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData, scandottol) == 8, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData::scandottol");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData, resumescandottol) == 12, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData::resumescandottol");
struct NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData {
    ::NRadEngine::CSymbol64 screenjoint;
    ::NRadEngine::CSymbol64 screenmodelcomp;
    ::NRadEngine::CSymbol64 screenmodelattach;
    ::NRadEngine::CSymbol64 modeljoint;
    ::NRadEngine::CSymbol64 tooljoint;
    ::NRadEngine::CSymbol64 toolmodelcomp;
    ::NRadEngine::CSymbol64 toolrefpoint;
    ::NRadEngine::C3Vector screenrotation;
    ::NRadEngine::C3Vector screentranslation;
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData &, const ::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData &);
    static const unsigned __int64 kDataVersion;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(screenjoint);
        RAD_INSPECT(screenmodelcomp);
        RAD_INSPECT(screenmodelattach);
        RAD_INSPECT(modeljoint);
        RAD_INSPECT(tooljoint);
        RAD_INSPECT(toolmodelcomp);
        RAD_INSPECT(toolrefpoint);
        RAD_INSPECT(screenrotation);
        RAD_INSPECT(screentranslation);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData) == 80, "sizeof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, screenjoint) == 0, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::screenjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, screenmodelcomp) == 8, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::screenmodelcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, screenmodelattach) == 16, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::screenmodelattach");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, modeljoint) == 24, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::modeljoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, tooljoint) == 32, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::tooljoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, toolmodelcomp) == 40, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::toolmodelcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, toolrefpoint) == 48, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::toolrefpoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, screenrotation) == 56, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::screenrotation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData, screentranslation) == 68, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData::screentranslation");
struct NRadEngine::NRadGame::SR14ScanningToolCD::SProperties : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    float pointscantime;
    float pointscandistance;
    float pointscanangletolerance;
    float pointscanresumeangletolerance;
    ::NRadEngine::CTable<::NRadEngine::CAssetName> thumbnailassets;
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    ::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData leftarm;
    ::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData rightarm;
    float scanshakeamp;
    ::NRadEngine::SPad<4> pad_;
    static const unsigned __int64 kDataVersion;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties::Inspect(inspector));
        RAD_INSPECT(pointscantime);
        RAD_INSPECT(pointscandistance);
        RAD_INSPECT(pointscanangletolerance);
        RAD_INSPECT(pointscanresumeangletolerance);
        RAD_INSPECT_TABLE(thumbnailassets, "thumbnailassets");
        RAD_INSPECT_TABLE(inputs, "inputs");
        RAD_INSPECT(leftarm);
        RAD_INSPECT(rightarm);
        RAD_INSPECT(scanshakeamp);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties) == 328, "sizeof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, pointscantime) == 32, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::pointscantime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, pointscandistance) == 36, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::pointscandistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, pointscanangletolerance) == 40, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::pointscanangletolerance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, pointscanresumeangletolerance) == 44, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::pointscanresumeangletolerance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, thumbnailassets) == 48, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::thumbnailassets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, inputs) == 104, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, leftarm) == 160, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::leftarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, rightarm) == 240, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::rightarm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, scanshakeamp) == 320, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::scanshakeamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties, pad_) == 324, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::pad_");
struct NRadEngine::NRadGame::SR14ScanningToolCD::SResource : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ScanningToolCD::SRuntimePointScanData> pointscandatatable;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CAssetName> > thumbnailassettable;
    ::NRadEngine::CTableXT<::NRadEngine::CTableXT<::NRadEngine::SInputActionData> > inputtable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData> leftarmtable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ScanningToolCD::SArmJointData> rightarmtable;
    ::NRadEngine::CTable<float> shakeamptable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SR14ToolAbilityCD::SResource::Grow(entry));
        SRuntimePointScanData psd;
        psd.scantime = entry.pointscantime;
        psd.scandistance = entry.pointscandistance;
        psd.scandottol = CMath::Cos(entry.pointscanangletolerance * 0.0174532924f);
        psd.resumescandottol = CMath::Cos(entry.pointscanresumeangletolerance * 0.0174532924f);
        pointscandatatable.Grow(psd);
        thumbnailassettable.Grow(entry.thumbnailassets);
        thumbnailassettable.GetLast().Sort(CompareSimpleTypes<CAssetName, CAssetName>::Compare);
        inputtable.Grow(entry.inputs);
        inputtable.GetLast().Sort();
        leftarmtable.Grow(entry.leftarm);
        leftarmtable.GetLast().screenrotation *= 0.0174532924f;
        rightarmtable.Grow(entry.rightarm);
        rightarmtable.GetLast().screenrotation *= 0.0174532924f;
        shakeamptable.Grow(entry.scanshakeamp);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(pointscandatatable, "pointscandatatable");
        RAD_INSPECT_TABLE(thumbnailassettable, "thumbnailassettable");
        RAD_INSPECT_TABLE(inputtable, "inputtable");
        RAD_INSPECT_TABLE(leftarmtable, "leftarmtable");
        RAD_INSPECT_TABLE(rightarmtable, "rightarmtable");
        RAD_INSPECT_TABLE(shakeamptable, "shakeamptable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource) == 432, "sizeof NRadEngine::NRadGame::SR14ScanningToolCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, pointscandatatable) == 96, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::pointscandatatable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, thumbnailassettable) == 152, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::thumbnailassettable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, inputtable) == 208, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::inputtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, leftarmtable) == 264, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::leftarmtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, rightarmtable) == 320, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::rightarmtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCD::SResource, shakeamptable) == 376, "offsetof NRadEngine::NRadGame::SR14ScanningToolCD::SResource::shakeamptable");
namespace NRadEngine { namespace NRadGame {
class CR14ScanningToolInactiveState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolInactiveState) == 32, "sizeof NRadEngine::NRadGame::CR14ScanningToolInactiveState");
namespace NRadEngine { namespace NRadGame {
class CR14ScanningToolPointScanState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14ScanningToolCS> handle;
    ::NRadEngine::C3Vector initfwd;
    ::NRadEngine::SPad<4> pad_;
protected:
    void ResetScanState();
    void ScanTargetChanged();
    void DisplayScanInfo(const ::NRadEngine::C3Vector &, ::NRadEngine::CncaGameSpace::MT *);
    void ClearScanInfo();
    ::NRadEngine::CSymbol64 GetPointScanComponentName(::NRadEngine::SActorGUID &, ::NRadEngine::CncaGameSpace::MT *) const;
public:
    virtual void Enter();
    virtual void Exit();
    virtual void Update(float);
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolPointScanState) == 64, "sizeof NRadEngine::NRadGame::CR14ScanningToolPointScanState");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolPointScanState, handle) == 32, "offsetof NRadEngine::NRadGame::CR14ScanningToolPointScanState::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolPointScanState, initfwd) == 48, "offsetof NRadEngine::NRadGame::CR14ScanningToolPointScanState::initfwd");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolPointScanState, pad_) == 60, "offsetof NRadEngine::NRadGame::CR14ScanningToolPointScanState::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14ScanningToolCI {
public:
    struct {
    public:
        unsigned __int64 scan;
        unsigned __int64 scanleft;
    } inputs;
    unsigned __int64 dataidx;
    ::NRadEngine::CResourceInstanceT<::NRadEngine::NRadGame::CR14PointScanResource> pointscanresource;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayer;
    ::NRadEngine::SActorGUID dynactor;
    const ::NRadEngine::CGMaterialFX * scannedmat;
    ::NRadEngine::CSymbol64 staticgs;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float scantimer;
    unsigned __int64 activearm;
    ::NRadEngine::CPhId hitbody;
    ::NRadEngine::CPhSamplePoint hitpt;
    unsigned __int64 activethumbnailidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> displaymodellt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> displaymodelrt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> toolmodellt;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> toolmodelrt;
    ::NRadEngine::CTransfQ toolreflt;
    ::NRadEngine::CTransfQ toolrefrt;
    ::NRadEngine::SCompactPoolHandle model;
    float lastradiation;
    ::NRadEngine::CFixedStringT<64> lastlabel;
    ::NRadEngine::CFixedStringT<1024> lastdescription;
    ::NRadEngine::CSymbol64 lastactornodeid;
    ::NRadEngine::CSymbol64 lastactorgamespace;
    ::NRadEngine::CFuture<unsigned __int64> shakeid;
    ::NRadEngine::C3Vector hitpos;
    ::NRadEngine::C3Vector targetoffset;
    ::NRadEngine::NRadGame::CR14ScanningToolInactiveState inactivestate;
    ::NRadEngine::NRadGame::CR14ScanningToolPointScanState pointscanstate;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int ToolActive() const;
    void SetToolActive(unsigned int);
    unsigned int PreviouslyScanning() const;
    void SetPreviouslyScanning(unsigned int);
    unsigned int Scanned() const;
    void SetScanned(unsigned int);
    unsigned int ScanPressed() const;
    void SetScanPressed(unsigned int);
    unsigned int AngleFailed() const;
    void SetAngleFailed(unsigned int);
    unsigned int TriggerCapture() const;
    void SetTriggerCapture(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ScanningToolCI) == 1584, "sizeof NRadEngine::NRadGame::SR14ScanningToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, inputs) == 0, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, dataidx) == 16, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, pointscanresource) == 24, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::pointscanresource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, input) == 48, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, rumble) == 64, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, hplayer) == 80, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::hplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, dynactor) == 96, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::dynactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, scannedmat) == 112, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::scannedmat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, staticgs) == 120, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::staticgs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, flags) == 128, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, scantimer) == 132, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::scantimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, activearm) == 136, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::activearm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, hitbody) == 144, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::hitbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, hitpt) == 148, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::hitpt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, activethumbnailidx) == 168, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::activethumbnailidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, displaymodellt) == 176, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::displaymodellt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, displaymodelrt) == 192, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::displaymodelrt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, toolmodellt) == 208, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::toolmodellt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, toolmodelrt) == 224, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::toolmodelrt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, toolreflt) == 240, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::toolreflt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, toolrefrt) == 272, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::toolrefrt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, model) == 304, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::model");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, lastradiation) == 308, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::lastradiation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, lastlabel) == 312, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::lastlabel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, lastdescription) == 376, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::lastdescription");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, lastactornodeid) == 1400, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::lastactornodeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, lastactorgamespace) == 1408, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::lastactorgamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, shakeid) == 1416, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::shakeid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, hitpos) == 1464, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::hitpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, targetoffset) == 1476, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::targetoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, inactivestate) == 1488, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::inactivestate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ScanningToolCI, pointscanstate) == 1520, "offsetof NRadEngine::NRadGame::SR14ScanningToolCI::pointscanstate");
namespace NRadEngine { namespace NRadGame {
class CR14ScanningToolCS : public ::NRadEngine::NRadGame::CR14ToolAbilityCS {
public:
    struct MT;
    ::NRadEngine::NRadGame::CR14ScanRenderer * scanrenderer;
    const ::NRadEngine::NRadGame::SR14ScanningToolCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties> * properties;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::NRadGame::SR14ScanningToolCI> scanningcis;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CModel *> > cithumbnails;
protected:
    int InitScannerCI(::NRadEngine::NRadGame::SR14ScanningToolCI &, const ::NRadEngine::NRadGame::SR14ScanningToolCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void HideThumbnail(::NRadEngine::NRadGame::SR14ScanningToolCI &);
    int SetThumbnail(::NRadEngine::NRadGame::SR14ScanningToolCI &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int LoadPointScanResource(::NRadEngine::NRadGame::SR14ScanningToolCI &, const ::NRadEngine::CGMaterialFXData &, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *);
    int LoadPointScanResource(::NRadEngine::NRadGame::SR14ScanningToolCI &, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *);
    int UnloadPointScanResource(::NRadEngine::NRadGame::SR14ScanningToolCI &);
    int HideDisplay(::NRadEngine::NRadGame::SR14ScanningToolCI &);
    ::NRadEngine::CTransfQS ScannerTransform(const ::NRadEngine::NRadGame::SR14ScanningToolCI &) const;
    float ScanPercent(const ::NRadEngine::NRadGame::SR14ScanningToolCI &) const;
public:
    float ScanPercent(::NRadEngine::SCompactPoolHandle) const;
protected:
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    ::NRadEngine::CTable<::NRadEngine::CModel *> & Thumbnails(unsigned __int64) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14ScanningToolCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14ScanningToolCS::Category_() && type == ::NRadEngine::NRadGame::CR14ScanningToolCS::Identity_())
            return 1;
        return ::NRadEngine::NRadGame::CR14ToolAbilityCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_(); a1 = ::NRadEngine::NRadGame::CR14ToolAbilityCS::Identity_(); } else ::NRadEngine::NRadGame::CR14ToolAbilityCS::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CR14ScanningToolCS::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14ScanningToolCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ScanningToolCS::MT *> &);
    ::NRadEngine::NRadGame::CR14ScanningToolCS * GetST();
    const ::NRadEngine::NRadGame::CR14ScanningToolCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14ScanningToolCS *> &);
    ::NRadEngine::NRadGame::CR14ScanningToolCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14ScanningToolCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14ScanningToolCS, SR14ScanningToolCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ScanningToolCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ScanningToolCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14ScanningToolCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14ScanningToolCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14ScanningToolCD>(*(SncaComponentData::SCombinedData<SR14ScanningToolCD> *)dest, destactor, *properties, compid);
    }
    void SetData(const SR14ScanningToolCD::SResource *data_) {
        CR14ToolAbilityCS::SetData(data_);
        data = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties> *a0) { properties = a0; }
    CR14ScanningToolCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14ScanningToolCS();
    virtual int Initialize();
    virtual int Shutdown();
    void UpdateAfter();
    void OnLevelUnload(::NRadEngine::CSymbol64);
    virtual void OnArchiveUnload(::NRadEngine::CArchiveResource &);
    virtual unsigned int Active(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned __int64 ActiveArm(::NRadEngine::SCompactPoolHandle) const;
    virtual void SetActiveArm(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void TriggerCapture(::NRadEngine::SCompactPoolHandle);
    unsigned int Scanned(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Scanning(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SActorGUID TargetActor(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector HitPos(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector TargetOffset(::NRadEngine::SCompactPoolHandle) const;
    float LastRadiation(::NRadEngine::SCompactPoolHandle) const;
    const char * LastLabel(::NRadEngine::SCompactPoolHandle) const;
    const char * LastDescription(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 LastActorNodeID(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CSymbol64 LastActorGameSpace(::NRadEngine::SCompactPoolHandle) const;
    virtual void DeferredSetActiveArm(SCompactPoolHandle a0, unsigned __int64 a1) {
        CDeferredMethodQueue::SFunctor2<void, CR14ScanningToolCS, SCompactPoolHandle, unsigned __int64>::QueueMethod(gamespace->__MethodQueue(), this, &CR14ScanningToolCS::SetActiveArm, a0, a1);
    }
    void DeferredTriggerCapture(SCompactPoolHandle a1) { CDeferredMethodQueue::SFunctor1<void, CR14ScanningToolCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14ScanningToolCS::TriggerCapture, a1); }
    void EmitScanStarted(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ScanStarted"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitScanCompleted(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ScanCompleted"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitScannerEquipped(::NRadEngine::SCompactPoolHandle handle) const
    {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ScannerEquipped"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    void EmitScannerUnequipped(SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_ScannerUnequipped"), ComponentOwner(handle), ComponentID(handle).componentname);
    }
    friend class ::NRadEngine::NRadGame::CR14ScanningToolPointScanState;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolCS) == 416, "sizeof NRadEngine::NRadGame::CR14ScanningToolCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolCS, scanrenderer) == 296, "offsetof NRadEngine::NRadGame::CR14ScanningToolCS::scanrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolCS, data) == 304, "offsetof NRadEngine::NRadGame::CR14ScanningToolCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolCS, properties) == 312, "offsetof NRadEngine::NRadGame::CR14ScanningToolCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolCS, scanningcis) == 320, "offsetof NRadEngine::NRadGame::CR14ScanningToolCS::scanningcis");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanningToolCS, cithumbnails) == 360, "offsetof NRadEngine::NRadGame::CR14ScanningToolCS::cithumbnails");
struct NRadEngine::NRadGame::CR14ScanningToolCS::MT : public ::NRadEngine::NRadGame::CR14ScanningToolCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanningToolCS::MT) == 416, "sizeof NRadEngine::NRadGame::CR14ScanningToolCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {

inline CR14ScanningToolCS::CR14ScanningToolCS(const CComponentSystemInit & init)
    : CR14ToolAbilityCS(init)
    , scanrenderer(nullptr)
    , data(nullptr)
    , scanningcis()
    , cithumbnails()
{
}

}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14ScanningToolCD::SRuntimePointScanData::Inspect(I &inspector) {
    RAD_INSPECT(scantime);
    RAD_INSPECT(scandistance);
    RAD_INSPECT(scandottol);
    RAD_INSPECT(resumescandottol);
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/input/data/sinputdata.h"
inline unsigned int NRadEngine::NRadGame::SR14ScanningToolCI::ToolActive() const { return flags.True(1); }

namespace NRadEngine {
inline void NRadGame::SR14ScanningToolCI::SetToolActive(unsigned int on) { flags.SetTo(1, on); }
}

namespace NRadEngine {
inline unsigned int NRadGame::SR14ScanningToolCI::PreviouslyScanning() const { return flags.True(2); }
inline void NRadGame::SR14ScanningToolCI::SetPreviouslyScanning(unsigned int on) { flags.SetTo(2, on); }
inline unsigned int NRadGame::SR14ScanningToolCI::Scanned() const { return flags.True(4); }
inline void NRadGame::SR14ScanningToolCI::SetScanned(unsigned int on) { flags.SetTo(4, on); }
inline unsigned int NRadGame::SR14ScanningToolCI::ScanPressed() const { return flags.True(8); }
inline void NRadGame::SR14ScanningToolCI::SetScanPressed(unsigned int on) { flags.SetTo(8, on); }
inline unsigned int NRadGame::SR14ScanningToolCI::AngleFailed() const { return flags.True(0x10); }
inline void NRadGame::SR14ScanningToolCI::SetAngleFailed(unsigned int on) { flags.SetTo(0x10, on); }
inline unsigned int NRadGame::SR14ScanningToolCI::TriggerCapture() const { return flags.True(0x20); }
inline void NRadGame::SR14ScanningToolCI::SetTriggerCapture(unsigned int on) { flags.SetTo(0x20, on); }
}

inline const char *NRadEngine::NRadGame::CR14ScanningToolCS::LastLabel(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).lastlabel.Ascii(); }
inline const char *NRadEngine::NRadGame::CR14ScanningToolCS::LastDescription(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).lastdescription.Ascii(); }

inline ::NRadEngine::C3Vector NRadEngine::NRadGame::CR14ScanningToolCS::HitPos(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).hitpos; }
inline ::NRadEngine::C3Vector NRadEngine::NRadGame::CR14ScanningToolCS::TargetOffset(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).targetoffset; }
inline float NRadEngine::NRadGame::CR14ScanningToolCS::LastRadiation(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).lastradiation; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanningToolCS::LastActorNodeID(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).lastactornodeid; }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanningToolCS::LastActorGameSpace(::NRadEngine::SCompactPoolHandle h) const { return scanningcis.Get(h).lastactorgamespace; }
inline float NRadEngine::NRadGame::CR14ScanningToolCS::ScanPercent(::NRadEngine::SCompactPoolHandle h) const { return ScanPercent(scanningcis.Get(h)); }

#include "engine/libs/containers/ccompactpool.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}
#include "engine/libs/components/sactor.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14ScanningToolCS::Scanned(SCompactPoolHandle component) const { return scanningcis.Get(component).Scanned(); }
inline unsigned int CR14ScanningToolCS::Scanning(SCompactPoolHandle component) const { return 1.1920929e-07f < scanningcis.Get(component).scantimer; }
inline SActorGUID CR14ScanningToolCS::TargetActor(SCompactPoolHandle component) const { return scanningcis.Get(component).dynactor; }
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "game/r14/r14components/cr14toolabilitycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14ScanningToolInactiveState::UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet) {}
}}

#include "components/cinputcs.h"
#include "components/cmodelcs.h"
#include "game/r14/r14components/cr14rumblecs.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14ScanningToolCS::ActiveArm(SCompactPoolHandle h) const { return scanningcis.Get(h).activearm; }
inline void CR14ScanningToolCS::SetActiveArm(SCompactPoolHandle h, unsigned __int64 arm) {
    NRadGame::SR14ScanningToolCI &ci = scanningcis.Get(h);
    ci.activearm = arm;
    ci.pointscanstate.resources.Clear(arm == 0 ? NRadGame::eToolResourceRightArm : NRadGame::eToolResourceLeftArm);
    ci.pointscanstate.resources.Set(arm == 0 ? NRadGame::eToolResourceLeftArm : NRadGame::eToolResourceRightArm);
}
inline void CR14ScanningToolCS::TriggerCapture(SCompactPoolHandle h) { scanningcis.Get(h).flags.Set(0x20); }
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanningToolInactiveState::ID() { return RAD_SYM("CR14ScanningToolInactiveState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanningToolPointScanState::ID() { return RAD_SYM("CR14ScanningToolPointScanState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::ComponentType() { return RAD_SYM("R14ScanningTool"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14ScanningToolCD::SProperties::ComponentType(); }

namespace NRadEngine { namespace NRadGame {
inline CR14ScanningToolCS::~CR14ScanningToolCS() {}
}}
