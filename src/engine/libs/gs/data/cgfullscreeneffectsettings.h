#pragma once
#include <stddef.h>
#pragma warning(disable: 4201)
#ifndef RADX_PMEM
#define RADX_PMEM
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdynstruct.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CFullScreenEffectData; }
namespace NRadEngine { class CAmbientParams; }
namespace NRadEngine { class CDOFQualityParams; }
namespace NRadEngine { class CBokehParams; }
namespace NRadEngine { class CToneMappingParams; }
namespace NRadEngine { class CExposureParams; }
namespace NRadEngine { class CBloomParams; }
namespace NRadEngine { class CMotionBlurParams; }
namespace NRadEngine { class CSSAOParams; }
namespace NRadEngine { class CFogParams; }
namespace NRadEngine { class CScreenTintParams; }
namespace NRadEngine { class CShadowParams; }
namespace NRadEngine { class CFXAAParams; }
namespace NRadEngine { class CTesselationParams; }
namespace NRadEngine { class CLensFlareParams; }
namespace NRadEngine { class CLensDirtParams; }
namespace NRadEngine { class CVignetteParams; }
namespace NRadEngine { class CFilmGrainParams; }
namespace NRadEngine { class COutlineParams; }
namespace NRadEngine { class CAltDOFParams; }
namespace NRadEngine { class CAltExposureParams; }
namespace NRadEngine { class CAltBloomParams; }
namespace NRadEngine { class CAltFogParams; }
namespace NRadEngine { class CAltScreenTintParams; }
namespace NRadEngine { class CAltLensFlareParams; }
namespace NRadEngine { class CAltLensDirtParams; }
namespace NRadEngine { class CAltDistortionParams; }
namespace NRadEngine { class CAltVignetteParams; }
namespace NRadEngine { class CAltFilmGrainParams; }
namespace NRadEngine { class CAltChromAberParams; }
namespace NRadEngine { class CAltFXParams; }
namespace NRadEngine { class CDOFParams; }
namespace NRadEngine { class CChromAberParams; }
namespace NRadEngine { class CLensBokehParams; }
namespace NRadEngine { class CLensFlareAssetParams; }
namespace NRadEngine { class CDistortionParams; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CFullScreenEffectUseData; }
namespace NRadEngine { class CFullScreenEffectUseList; }
namespace NRadEngine {
enum EToneMappingType : int { eTMLinear = 0, eTMHable_Custom = 1, eTMHable_LowContrast = 2, eTMHable_HiContrast = 3, eTMDuiker = 4, eTMHejl2015 = 5, eTMACES_RRT_10 = 6, eTMACES_RRT_18 = 7, kNumToneMappingTypes = 8, eTMDefault = 2 };
}
namespace NRadEngine {
enum EBokehType : int { eBTCircle = 0, eBTNonagon = 1, eBTOctagon = 2, eBTHeptagon = 3, eBTHex = 4, eBTPentagon = 5, eBTCross = 6, eBTSquare = 7, kNumBokehTypes = 8 };
}
namespace NRadEngine {
enum EFXAAMode : int { eFXAADisabled = 0, eFXAALevel0 = 1, eFXAALevel1 = 2, eFXAALevel2 = 3, eFXAALevel3 = 4, eFXAALevel4 = 5, eFXAALevel5 = 6, kNumFXAAModes = 7 };
}
namespace NRadEngine {
class CTargetFSSettingsSelect {
public:
    ::NRadEngine::CGFullScreenEffectSettings * prev;
    CTargetFSSettingsSelect(::NRadEngine::CGFullScreenEffectSettings *);
    ~CTargetFSSettingsSelect();
};
}
static_assert(sizeof(::NRadEngine::CTargetFSSettingsSelect) == 8, "sizeof NRadEngine::CTargetFSSettingsSelect");
static_assert(offsetof(::NRadEngine::CTargetFSSettingsSelect, prev) == 0, "offsetof NRadEngine::CTargetFSSettingsSelect::prev");
namespace NRadEngine {
class CFullScreenEffectData : public ::NRadEngine::CDynStruct {
public:
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CFullScreenEffectData(const ::NRadEngine::CFullScreenEffectData &);
public:
    CFullScreenEffectData(const ::NRadEngine::CFullScreenEffectData::CDef &, unsigned __int64);
    CFullScreenEffectData();
private:
    const ::NRadEngine::CFullScreenEffectData & operator=(const ::NRadEngine::CFullScreenEffectData &);
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static const ::NRadEngine::CFullScreenEffectData::CDef & Definition();
    unsigned int AmbientParamsValid() const;
    ::NRadEngine::CSymbol64 AmbientParamsType() const;
    const ::NRadEngine::CAmbientParams & AmbientParams() const;
    ::NRadEngine::CAmbientParams & AmbientParams();
    unsigned int AmbientParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int DOFQualityParamsValid() const;
    ::NRadEngine::CSymbol64 DOFQualityParamsType() const;
    const ::NRadEngine::CDOFQualityParams & DOFQualityParams() const;
    ::NRadEngine::CDOFQualityParams & DOFQualityParams();
    unsigned int DOFQualityParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int BokehParamsValid() const;
    ::NRadEngine::CSymbol64 BokehParamsType() const;
    const ::NRadEngine::CBokehParams & BokehParams() const;
    ::NRadEngine::CBokehParams & BokehParams();
    unsigned int BokehParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int ToneMappingParamsValid() const;
    ::NRadEngine::CSymbol64 ToneMappingParamsType() const;
    const ::NRadEngine::CToneMappingParams & ToneMappingParams() const;
    ::NRadEngine::CToneMappingParams & ToneMappingParams();
    unsigned int ToneMappingParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int ExposureParamsValid() const;
    ::NRadEngine::CSymbol64 ExposureParamsType() const;
    const ::NRadEngine::CExposureParams & ExposureParams() const;
    ::NRadEngine::CExposureParams & ExposureParams();
    unsigned int ExposureParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int BloomParamsValid() const;
    ::NRadEngine::CSymbol64 BloomParamsType() const;
    const ::NRadEngine::CBloomParams & BloomParams() const;
    ::NRadEngine::CBloomParams & BloomParams();
    unsigned int BloomParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int MotionBlurParamsValid() const;
    ::NRadEngine::CSymbol64 MotionBlurParamsType() const;
    const ::NRadEngine::CMotionBlurParams & MotionBlurParams() const;
    ::NRadEngine::CMotionBlurParams & MotionBlurParams();
    unsigned int MotionBlurParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int SSAOParamsValid() const;
    ::NRadEngine::CSymbol64 SSAOParamsType() const;
    const ::NRadEngine::CSSAOParams & SSAOParams() const;
    ::NRadEngine::CSSAOParams & SSAOParams();
    unsigned int SSAOParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int FogParamsValid() const;
    ::NRadEngine::CSymbol64 FogParamsType() const;
    const ::NRadEngine::CFogParams & FogParams() const;
    ::NRadEngine::CFogParams & FogParams();
    unsigned int FogParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int ScreenTintParamsValid() const;
    ::NRadEngine::CSymbol64 ScreenTintParamsType() const;
    const ::NRadEngine::CScreenTintParams & ScreenTintParams() const;
    ::NRadEngine::CScreenTintParams & ScreenTintParams();
    unsigned int ScreenTintParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int ShadowParamsValid() const;
    ::NRadEngine::CSymbol64 ShadowParamsType() const;
    const ::NRadEngine::CShadowParams & ShadowParams() const;
    ::NRadEngine::CShadowParams & ShadowParams();
    unsigned int ShadowParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int FXAAParamsValid() const;
    ::NRadEngine::CSymbol64 FXAAParamsType() const;
    const ::NRadEngine::CFXAAParams & FXAAParams() const;
    ::NRadEngine::CFXAAParams & FXAAParams();
    unsigned int FXAAParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int TesselationParamsValid() const;
    ::NRadEngine::CSymbol64 TesselationParamsType() const;
    const ::NRadEngine::CTesselationParams & TesselationParams() const;
    ::NRadEngine::CTesselationParams & TesselationParams();
    unsigned int TesselationParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int LensFlareParamsValid() const;
    ::NRadEngine::CSymbol64 LensFlareParamsType() const;
    const ::NRadEngine::CLensFlareParams & LensFlareParams() const;
    ::NRadEngine::CLensFlareParams & LensFlareParams();
    unsigned int LensFlareParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int LensDirtParamsValid() const;
    ::NRadEngine::CSymbol64 LensDirtParamsType() const;
    const ::NRadEngine::CLensDirtParams & LensDirtParams() const;
    ::NRadEngine::CLensDirtParams & LensDirtParams();
    unsigned int LensDirtParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int VignetteParamsValid() const;
    ::NRadEngine::CSymbol64 VignetteParamsType() const;
    const ::NRadEngine::CVignetteParams & VignetteParams() const;
    ::NRadEngine::CVignetteParams & VignetteParams();
    unsigned int VignetteParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int FilmGrainParamsValid() const;
    ::NRadEngine::CSymbol64 FilmGrainParamsType() const;
    const ::NRadEngine::CFilmGrainParams & FilmGrainParams() const;
    ::NRadEngine::CFilmGrainParams & FilmGrainParams();
    unsigned int FilmGrainParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int OutlineParamsValid() const;
    ::NRadEngine::CSymbol64 OutlineParamsType() const;
    const ::NRadEngine::COutlineParams & OutlineParams() const;
    ::NRadEngine::COutlineParams & OutlineParams();
    unsigned int OutlineParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltDOFParamsValid() const;
    ::NRadEngine::CSymbol64 AltDOFParamsType() const;
    const ::NRadEngine::CAltDOFParams & AltDOFParams() const;
    ::NRadEngine::CAltDOFParams & AltDOFParams();
    unsigned int AltDOFParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltExposureParamsValid() const;
    ::NRadEngine::CSymbol64 AltExposureParamsType() const;
    const ::NRadEngine::CAltExposureParams & AltExposureParams() const;
    ::NRadEngine::CAltExposureParams & AltExposureParams();
    unsigned int AltExposureParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltBloomParamsValid() const;
    ::NRadEngine::CSymbol64 AltBloomParamsType() const;
    const ::NRadEngine::CAltBloomParams & AltBloomParams() const;
    ::NRadEngine::CAltBloomParams & AltBloomParams();
    unsigned int AltBloomParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltFogParamsValid() const;
    ::NRadEngine::CSymbol64 AltFogParamsType() const;
    const ::NRadEngine::CAltFogParams & AltFogParams() const;
    ::NRadEngine::CAltFogParams & AltFogParams();
    unsigned int AltFogParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltScreenTintParamsValid() const;
    ::NRadEngine::CSymbol64 AltScreenTintParamsType() const;
    const ::NRadEngine::CAltScreenTintParams & AltScreenTintParams() const;
    ::NRadEngine::CAltScreenTintParams & AltScreenTintParams();
    unsigned int AltScreenTintParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltLensFlareParamsValid() const;
    ::NRadEngine::CSymbol64 AltLensFlareParamsType() const;
    const ::NRadEngine::CAltLensFlareParams & AltLensFlareParams() const;
    ::NRadEngine::CAltLensFlareParams & AltLensFlareParams();
    unsigned int AltLensFlareParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltLensDirtParamsValid() const;
    ::NRadEngine::CSymbol64 AltLensDirtParamsType() const;
    const ::NRadEngine::CAltLensDirtParams & AltLensDirtParams() const;
    ::NRadEngine::CAltLensDirtParams & AltLensDirtParams();
    unsigned int AltLensDirtParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltDistortionParamsValid() const;
    ::NRadEngine::CSymbol64 AltDistortionParamsType() const;
    const ::NRadEngine::CAltDistortionParams & AltDistortionParams() const;
    ::NRadEngine::CAltDistortionParams & AltDistortionParams();
    unsigned int AltDistortionParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltVignetteParamsValid() const;
    ::NRadEngine::CSymbol64 AltVignetteParamsType() const;
    const ::NRadEngine::CAltVignetteParams & AltVignetteParams() const;
    ::NRadEngine::CAltVignetteParams & AltVignetteParams();
    unsigned int AltVignetteParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltFilmGrainParamsValid() const;
    ::NRadEngine::CSymbol64 AltFilmGrainParamsType() const;
    const ::NRadEngine::CAltFilmGrainParams & AltFilmGrainParams() const;
    ::NRadEngine::CAltFilmGrainParams & AltFilmGrainParams();
    unsigned int AltFilmGrainParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltCAParamsValid() const;
    ::NRadEngine::CSymbol64 AltCAParamsType() const;
    const ::NRadEngine::CAltChromAberParams & AltCAParams() const;
    ::NRadEngine::CAltChromAberParams & AltCAParams();
    unsigned int AltCAParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int AltFXParamsValid() const;
    ::NRadEngine::CSymbol64 AltFXParamsType() const;
    const ::NRadEngine::CAltFXParams & AltFXParams() const;
    ::NRadEngine::CAltFXParams & AltFXParams();
    unsigned int AltFXParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int DOFParamsValid() const;
    ::NRadEngine::CSymbol64 DOFParamsType() const;
    const ::NRadEngine::CDOFParams & DOFParams() const;
    ::NRadEngine::CDOFParams & DOFParams();
    unsigned int DOFParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int CAParamsValid() const;
    ::NRadEngine::CSymbol64 CAParamsType() const;
    const ::NRadEngine::CChromAberParams & CAParams() const;
    ::NRadEngine::CChromAberParams & CAParams();
    unsigned int CAParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int LensBokehParamsValid() const;
    ::NRadEngine::CSymbol64 LensBokehParamsType() const;
    const ::NRadEngine::CLensBokehParams & LensBokehParams() const;
    ::NRadEngine::CLensBokehParams & LensBokehParams();
    unsigned int LensBokehParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int LensFlareAssetParamsValid() const;
    ::NRadEngine::CSymbol64 LensFlareAssetParamsType() const;
    const ::NRadEngine::CLensFlareAssetParams & LensFlareAssetParams() const;
    ::NRadEngine::CLensFlareAssetParams & LensFlareAssetParams();
    unsigned int LensFlareAssetParamsIsA(::NRadEngine::CSymbol64) const;
    unsigned int DistortionParamsValid() const;
    ::NRadEngine::CSymbol64 DistortionParamsType() const;
    const ::NRadEngine::CDistortionParams & DistortionParams() const;
    ::NRadEngine::CDistortionParams & DistortionParams();
    unsigned int DistortionParamsIsA(::NRadEngine::CSymbol64) const;
    void SetArchive(::NRadEngine::CArchive *);
};
}
static_assert(sizeof(::NRadEngine::CFullScreenEffectData) == 8, "sizeof NRadEngine::CFullScreenEffectData");
namespace NRadEngine {
class CFullScreenEffectUseData : public ::NRadEngine::CDynStruct {
public:
    float blendin;
    float blendout;
    unsigned int priority;
    ::NRadEngine::SPad<4> padding;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CFullScreenEffectUseData(const ::NRadEngine::CFullScreenEffectUseData &);
public:
    CFullScreenEffectUseData(const ::NRadEngine::CFullScreenEffectUseData::CDef &, unsigned __int64);
    CFullScreenEffectUseData();
private:
    const ::NRadEngine::CFullScreenEffectUseData & operator=(const ::NRadEngine::CFullScreenEffectUseData &);
public:
    class CDef : public ::NRadEngine::CDynStruct::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static const ::NRadEngine::CFullScreenEffectUseData::CDef & Definition();
    unsigned int EffectDataValid() const;
    ::NRadEngine::CSymbol64 EffectDataType() const;
    const ::NRadEngine::CFullScreenEffectData & EffectData() const;
    ::NRadEngine::CFullScreenEffectData & EffectData();
    unsigned int EffectDataIsA(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CFullScreenEffectUseData) == 24, "sizeof NRadEngine::CFullScreenEffectUseData");
static_assert(offsetof(::NRadEngine::CFullScreenEffectUseData, blendin) == 8, "offsetof NRadEngine::CFullScreenEffectUseData::blendin");
static_assert(offsetof(::NRadEngine::CFullScreenEffectUseData, blendout) == 12, "offsetof NRadEngine::CFullScreenEffectUseData::blendout");
static_assert(offsetof(::NRadEngine::CFullScreenEffectUseData, priority) == 16, "offsetof NRadEngine::CFullScreenEffectUseData::priority");
static_assert(offsetof(::NRadEngine::CFullScreenEffectUseData, padding) == 20, "offsetof NRadEngine::CFullScreenEffectUseData::padding");
namespace NRadEngine {
class CFullScreenEffectUseList : public ::NRadEngine::CDynList {
public:
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CFullScreenEffectUseList(const ::NRadEngine::CFullScreenEffectUseList &);
public:
    CFullScreenEffectUseList(const ::NRadEngine::CFullScreenEffectUseList::CDef &, unsigned __int64);
    CFullScreenEffectUseList();
private:
    const ::NRadEngine::CFullScreenEffectUseList & operator=(const ::NRadEngine::CFullScreenEffectUseList &);
public:
    class CDef : public ::NRadEngine::CDynList::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CFullScreenEffectUseList::CDef & Definition();
    const ::NRadEngine::CFullScreenEffectUseData & operator[](unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CFullScreenEffectUseList) == 8, "sizeof NRadEngine::CFullScreenEffectUseList");
static_assert(sizeof(::NRadEngine::CFullScreenEffectData::CDef) == 32, "sizeof NRadEngine::CFullScreenEffectData::CDef");
static_assert(sizeof(::NRadEngine::CFullScreenEffectUseData::CDef) == 32, "sizeof NRadEngine::CFullScreenEffectUseData::CDef");
static_assert(sizeof(::NRadEngine::CFullScreenEffectUseList::CDef) == 40, "sizeof NRadEngine::CFullScreenEffectUseList::CDef");
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
#define RAD_TYPES_H_DEFINES_CALTBLOOMPARAMS
#define RAD_TYPES_H_DEFINES_CALTCHROMABERPARAMS
#define RAD_TYPES_H_DEFINES_CALTDISTORTIONPARAMS
#define RAD_TYPES_H_DEFINES_CALTDOFPARAMS
#define RAD_TYPES_H_DEFINES_CALTEXPOSUREPARAMS
#define RAD_TYPES_H_DEFINES_CALTFILMGRAINPARAMS
#define RAD_TYPES_H_DEFINES_CALTFOGPARAMS
#define RAD_TYPES_H_DEFINES_CALTFXPARAMS
#define RAD_TYPES_H_DEFINES_CALTLENSDIRTPARAMS
#define RAD_TYPES_H_DEFINES_CALTLENSFLAREPARAMS
#define RAD_TYPES_H_DEFINES_CALTSCREENTINTPARAMS
#define RAD_TYPES_H_DEFINES_CALTVIGNETTEPARAMS
#define RAD_TYPES_H_DEFINES_CAMBIENTPARAMS
#define RAD_TYPES_H_DEFINES_CBLOOMPARAMS
#define RAD_TYPES_H_DEFINES_CBOKEHPARAMS
#define RAD_TYPES_H_DEFINES_CCHROMABERPARAMS
#define RAD_TYPES_H_DEFINES_CCOLOR3F
#define RAD_TYPES_H_DEFINES_CCOLOR4F
#define RAD_TYPES_H_DEFINES_CDEF
#define RAD_TYPES_H_DEFINES_CDISTORTIONPARAMS
#define RAD_TYPES_H_DEFINES_CDOFPARAMS
#define RAD_TYPES_H_DEFINES_CDOFQUALITYPARAMS
#define RAD_TYPES_H_DEFINES_CDYNBASE
#define RAD_TYPES_H_DEFINES_CDYNFIXED
#define RAD_TYPES_H_DEFINES_CEXPOSUREPARAMS
#define RAD_TYPES_H_DEFINES_CFILMGRAINPARAMS
#define RAD_TYPES_H_DEFINES_CFOGPARAMS
#define RAD_TYPES_H_DEFINES_CFXAAPARAMS
#define RAD_TYPES_H_DEFINES_CGFULLSCREENEFFECTSETTINGS
#define RAD_TYPES_H_DEFINES_CLENSBOKEHPARAMS
#define RAD_TYPES_H_DEFINES_CLENSDIRTPARAMS
#define RAD_TYPES_H_DEFINES_CLENSFLAREASSETPARAMS
#define RAD_TYPES_H_DEFINES_CLENSFLAREPARAMS
#define RAD_TYPES_H_DEFINES_CMOTIONBLURPARAMS
#define RAD_TYPES_H_DEFINES_COUTLINEPARAMS
#define RAD_TYPES_H_DEFINES_CSCREENTINTPARAMS
#define RAD_TYPES_H_DEFINES_CSHADOWPARAMS
#define RAD_TYPES_H_DEFINES_CSSAOPARAMS
#define RAD_TYPES_H_DEFINES_CTESSELATIONPARAMS
#define RAD_TYPES_H_DEFINES_CTONEMAPPINGPARAMS
#define RAD_TYPES_H_DEFINES_CVIGNETTEPARAMS
#include "containers/cflags.h"
#include "essentials/csymbol64.h"
#include "dyndata/cdynfixed.h"
#include "essentials/padding.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "numerics/crange.h"
namespace NRadEngine { class CAltBloomParams; }
namespace NRadEngine { class CAltChromAberParams; }
namespace NRadEngine { class CAltDOFParams; }
namespace NRadEngine { class CAltDistortionParams; }
namespace NRadEngine { class CAltExposureParams; }
namespace NRadEngine { class CAltFXParams; }
namespace NRadEngine { class CAltFilmGrainParams; }
namespace NRadEngine { class CAltFogParams; }
namespace NRadEngine { class CAltLensDirtParams; }
namespace NRadEngine { class CAltLensFlareParams; }
namespace NRadEngine { class CAltScreenTintParams; }
namespace NRadEngine { class CAltVignetteParams; }
namespace NRadEngine { class CAmbientParams; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CBloomParams; }
namespace NRadEngine { class CBokehParams; }
namespace NRadEngine { class CChromAberParams; }
namespace NRadEngine { class CColor3f; }
namespace NRadEngine { class CColor4f; }
namespace NRadEngine { class CDOFParams; }
namespace NRadEngine { class CDOFQualityParams; }
namespace NRadEngine { class CDistortionParams; }
namespace NRadEngine { class CExposureParams; }
namespace NRadEngine { class CFXAAParams; }
namespace NRadEngine { class CFilmGrainParams; }
namespace NRadEngine { class CFogParams; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CLensBokehParams; }
namespace NRadEngine { class CLensDirtParams; }
namespace NRadEngine { class CLensFlareAssetParams; }
namespace NRadEngine { class CLensFlareParams; }
namespace NRadEngine { class CMotionBlurParams; }
namespace NRadEngine { class COutlineParams; }
namespace NRadEngine { class CRange; }
namespace NRadEngine { class CSSAOParams; }
namespace NRadEngine { class CScreenTintParams; }
namespace NRadEngine { class CShadowParams; }
namespace NRadEngine { class CTesselationParams; }
namespace NRadEngine { class CToneMappingParams; }
namespace NRadEngine { class CVignetteParams; }
typedef ::NRadEngine::CFlagsT<unsigned int,1> NRadEngine_CFlagsT_unsigned_int_1;
typedef ::NRadEngine::SPad<4> NRadEngine_SPad_4;
#ifdef LAYOUTS_W0_ASSERTS
static_assert(sizeof(::NRadEngine::CSymbol64) == 8, "sizeof NRadEngine::CSymbol64");
#endif
#ifdef LAYOUTS_W0_ASSERTS
static_assert(sizeof(::NRadEngine::C3Vector) == 12, "sizeof NRadEngine::C3Vector");
#endif
#ifdef LAYOUTS_W0_ASSERTS
static_assert(sizeof(::NRadEngine_CFlagsT_unsigned_int_1) == 4, "sizeof NRadEngine_CFlagsT_unsigned_int_1");
#endif
namespace NRadEngine {
class CDOFParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CDOFParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("DOFParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CDOFParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CDOFParams(const ::NRadEngine::CDOFParams::CDef &, unsigned short);
    CDOFParams();
    float bluramount;
    float bluramountoffset;
    float neardepth;
    float focusneardepth;
    float focusfardepth;
    float fardepth;
    float referencedepth;
    float referencedepthoffset;
    ::NRadEngine::CFlagsT<unsigned int,1> masking;
    void Initialize();
    void EnableAllMasks();
    void Interpolate(float, const ::NRadEngine::CDOFParams &, const ::NRadEngine::CDOFParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CDOFParams) == 36, "sizeof NRadEngine::CDOFParams");
static_assert(offsetof(::NRadEngine::CDOFParams, bluramount) == 0, "offsetof NRadEngine::CDOFParams::bluramount");
static_assert(offsetof(::NRadEngine::CDOFParams, bluramountoffset) == 4, "offsetof NRadEngine::CDOFParams::bluramountoffset");
static_assert(offsetof(::NRadEngine::CDOFParams, neardepth) == 8, "offsetof NRadEngine::CDOFParams::neardepth");
static_assert(offsetof(::NRadEngine::CDOFParams, focusneardepth) == 12, "offsetof NRadEngine::CDOFParams::focusneardepth");
static_assert(offsetof(::NRadEngine::CDOFParams, focusfardepth) == 16, "offsetof NRadEngine::CDOFParams::focusfardepth");
static_assert(offsetof(::NRadEngine::CDOFParams, fardepth) == 20, "offsetof NRadEngine::CDOFParams::fardepth");
static_assert(offsetof(::NRadEngine::CDOFParams, referencedepth) == 24, "offsetof NRadEngine::CDOFParams::referencedepth");
static_assert(offsetof(::NRadEngine::CDOFParams, referencedepthoffset) == 28, "offsetof NRadEngine::CDOFParams::referencedepthoffset");
static_assert(offsetof(::NRadEngine::CDOFParams, masking) == 32, "offsetof NRadEngine::CDOFParams::masking");
namespace NRadEngine {
class CAltDOFParams : public ::NRadEngine::CDOFParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltDOFParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltDOFParams"); }
    class CDef : public ::NRadEngine::CDOFParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDOFParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltDOFParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltDOFParams(const ::NRadEngine::CAltDOFParams::CDef &, unsigned short);
    CAltDOFParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> padding;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltDOFParams &, const ::NRadEngine::CAltDOFParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltDOFParams) == 44, "sizeof NRadEngine::CAltDOFParams");
static_assert(offsetof(::NRadEngine::CAltDOFParams, flags) == 36, "offsetof NRadEngine::CAltDOFParams::flags");
static_assert(offsetof(::NRadEngine::CAltDOFParams, padding) == 40, "offsetof NRadEngine::CAltDOFParams::padding");
namespace NRadEngine {
class CColor4f {
public:
    float r;
    float g;
    float b;
    float a;
    CColor4f(float = 0.0f);
    CColor4f(float, float, float, float);
    CColor4f(const ::NRadEngine::C4Vector &);
    CColor4f(const ::NRadEngine::C3Vector &);
    operator const ::NRadEngine::C4Vector &() const;
    operator ::NRadEngine::C4Vector &();
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    const ::NRadEngine::CColor3f & ToRGB() const;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CColor4f) == 16, "sizeof NRadEngine::CColor4f");
static_assert(offsetof(::NRadEngine::CColor4f, r) == 0, "offsetof NRadEngine::CColor4f::r");
static_assert(offsetof(::NRadEngine::CColor4f, g) == 4, "offsetof NRadEngine::CColor4f::g");
static_assert(offsetof(::NRadEngine::CColor4f, b) == 8, "offsetof NRadEngine::CColor4f::b");
static_assert(offsetof(::NRadEngine::CColor4f, a) == 12, "offsetof NRadEngine::CColor4f::a");
namespace NRadEngine {
class CColor3f {
public:
    float r;
    float g;
    float b;
    CColor3f(float);
    CColor3f(float, float, float);
    CColor3f(const ::NRadEngine::C3Vector &);
    operator const ::NRadEngine::C3Vector &() const;
    operator ::NRadEngine::C3Vector &();
    const float & operator[](unsigned __int64) const;
    float & operator[](unsigned __int64);
    const ::NRadEngine::CColor4f ToRGBA() const;
};
}
static_assert(sizeof(::NRadEngine::CColor3f) == 12, "sizeof NRadEngine::CColor3f");
static_assert(offsetof(::NRadEngine::CColor3f, r) == 0, "offsetof NRadEngine::CColor3f::r");
static_assert(offsetof(::NRadEngine::CColor3f, g) == 4, "offsetof NRadEngine::CColor3f::g");
static_assert(offsetof(::NRadEngine::CColor3f, b) == 8, "offsetof NRadEngine::CColor3f::b");
#ifdef LAYOUTS_W0_ASSERTS
static_assert(sizeof(::NRadEngine_SPad_4) == 4, "sizeof NRadEngine_SPad_4");
#endif
namespace NRadEngine {
class CAmbientParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAmbientParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AmbientParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAmbientParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAmbientParams(const ::NRadEngine::CAmbientParams::CDef &, unsigned short);
    CAmbientParams();
    ::NRadEngine::CColor3f tint;
    float intensity;
    ::NRadEngine::CColor3f speculartint;
    float specularintensity;
    ::NRadEngine::CColor3f irradiancetint;
    float irradianceintensity;
    float sgroughcutoff;
    float cubemapoffset;
    float sgsharpness;
    float sgambientspec;
    float ggxirradianceintensity;
    float clothirradianceintensity;
    float skinirradianceintensity;
    float hairirradianceintensity;
    unsigned int enableparticletint;
    ::NRadEngine::CColor3f particletint;
    float particleintensity;
    float foliageanimationintensity;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void EnableAllMasks();
    void Interpolate(float, const ::NRadEngine::CAmbientParams &, const ::NRadEngine::CAmbientParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CAmbientParams) == 108, "sizeof NRadEngine::CAmbientParams");
static_assert(offsetof(::NRadEngine::CAmbientParams, tint) == 0, "offsetof NRadEngine::CAmbientParams::tint");
static_assert(offsetof(::NRadEngine::CAmbientParams, intensity) == 12, "offsetof NRadEngine::CAmbientParams::intensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, speculartint) == 16, "offsetof NRadEngine::CAmbientParams::speculartint");
static_assert(offsetof(::NRadEngine::CAmbientParams, specularintensity) == 28, "offsetof NRadEngine::CAmbientParams::specularintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, irradiancetint) == 32, "offsetof NRadEngine::CAmbientParams::irradiancetint");
static_assert(offsetof(::NRadEngine::CAmbientParams, irradianceintensity) == 44, "offsetof NRadEngine::CAmbientParams::irradianceintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, sgroughcutoff) == 48, "offsetof NRadEngine::CAmbientParams::sgroughcutoff");
static_assert(offsetof(::NRadEngine::CAmbientParams, cubemapoffset) == 52, "offsetof NRadEngine::CAmbientParams::cubemapoffset");
static_assert(offsetof(::NRadEngine::CAmbientParams, sgsharpness) == 56, "offsetof NRadEngine::CAmbientParams::sgsharpness");
static_assert(offsetof(::NRadEngine::CAmbientParams, sgambientspec) == 60, "offsetof NRadEngine::CAmbientParams::sgambientspec");
static_assert(offsetof(::NRadEngine::CAmbientParams, ggxirradianceintensity) == 64, "offsetof NRadEngine::CAmbientParams::ggxirradianceintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, clothirradianceintensity) == 68, "offsetof NRadEngine::CAmbientParams::clothirradianceintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, skinirradianceintensity) == 72, "offsetof NRadEngine::CAmbientParams::skinirradianceintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, hairirradianceintensity) == 76, "offsetof NRadEngine::CAmbientParams::hairirradianceintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, enableparticletint) == 80, "offsetof NRadEngine::CAmbientParams::enableparticletint");
static_assert(offsetof(::NRadEngine::CAmbientParams, particletint) == 84, "offsetof NRadEngine::CAmbientParams::particletint");
static_assert(offsetof(::NRadEngine::CAmbientParams, particleintensity) == 96, "offsetof NRadEngine::CAmbientParams::particleintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, foliageanimationintensity) == 100, "offsetof NRadEngine::CAmbientParams::foliageanimationintensity");
static_assert(offsetof(::NRadEngine::CAmbientParams, flags) == 104, "offsetof NRadEngine::CAmbientParams::flags");
namespace NRadEngine {
class CDOFQualityParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CDOFQualityParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("DOFQualityParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CDOFQualityParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CDOFQualityParams(const ::NRadEngine::CDOFQualityParams::CDef &, unsigned short);
    CDOFQualityParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int bluriterations;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CDOFQualityParams &, const ::NRadEngine::CDOFQualityParams &);
    void Apply() const;
    unsigned int HiQuality() const;
    void SetHiQuality(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CDOFQualityParams) == 8, "sizeof NRadEngine::CDOFQualityParams");
static_assert(offsetof(::NRadEngine::CDOFQualityParams, flags) == 0, "offsetof NRadEngine::CDOFQualityParams::flags");
static_assert(offsetof(::NRadEngine::CDOFQualityParams, bluriterations) == 4, "offsetof NRadEngine::CDOFQualityParams::bluriterations");
namespace NRadEngine {
class CBokehParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CBokehParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("BokehParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CBokehParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CBokehParams(const ::NRadEngine::CBokehParams::CDef &, unsigned short);
    CBokehParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float brightnessthreshold;
    float blurthreshold;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CBokehParams &, const ::NRadEngine::CBokehParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CBokehParams) == 12, "sizeof NRadEngine::CBokehParams");
static_assert(offsetof(::NRadEngine::CBokehParams, flags) == 0, "offsetof NRadEngine::CBokehParams::flags");
static_assert(offsetof(::NRadEngine::CBokehParams, brightnessthreshold) == 4, "offsetof NRadEngine::CBokehParams::brightnessthreshold");
static_assert(offsetof(::NRadEngine::CBokehParams, blurthreshold) == 8, "offsetof NRadEngine::CBokehParams::blurthreshold");
namespace NRadEngine {
class CLensBokehParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CLensBokehParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("LensBokehParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CLensBokehParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CLensBokehParams(const ::NRadEngine::CLensBokehParams::CDef &, unsigned short);
    CLensBokehParams();
    unsigned int type;
    float maxsize;
    float falloff;
    float depthcutoff;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CLensBokehParams &, const ::NRadEngine::CLensBokehParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CLensBokehParams) == 16, "sizeof NRadEngine::CLensBokehParams");
static_assert(offsetof(::NRadEngine::CLensBokehParams, type) == 0, "offsetof NRadEngine::CLensBokehParams::type");
static_assert(offsetof(::NRadEngine::CLensBokehParams, maxsize) == 4, "offsetof NRadEngine::CLensBokehParams::maxsize");
static_assert(offsetof(::NRadEngine::CLensBokehParams, falloff) == 8, "offsetof NRadEngine::CLensBokehParams::falloff");
static_assert(offsetof(::NRadEngine::CLensBokehParams, depthcutoff) == 12, "offsetof NRadEngine::CLensBokehParams::depthcutoff");
namespace NRadEngine {
class CToneMappingParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CToneMappingParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("ToneMappingParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CToneMappingParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CToneMappingParams(const ::NRadEngine::CToneMappingParams::CDef &, unsigned short);
    CToneMappingParams();
    unsigned int type;
    float shoulderstrength;
    float linearstrength;
    float linearangle;
    float toestrength;
    float whitepoint;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CToneMappingParams &, const ::NRadEngine::CToneMappingParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CToneMappingParams) == 24, "sizeof NRadEngine::CToneMappingParams");
static_assert(offsetof(::NRadEngine::CToneMappingParams, type) == 0, "offsetof NRadEngine::CToneMappingParams::type");
static_assert(offsetof(::NRadEngine::CToneMappingParams, shoulderstrength) == 4, "offsetof NRadEngine::CToneMappingParams::shoulderstrength");
static_assert(offsetof(::NRadEngine::CToneMappingParams, linearstrength) == 8, "offsetof NRadEngine::CToneMappingParams::linearstrength");
static_assert(offsetof(::NRadEngine::CToneMappingParams, linearangle) == 12, "offsetof NRadEngine::CToneMappingParams::linearangle");
static_assert(offsetof(::NRadEngine::CToneMappingParams, toestrength) == 16, "offsetof NRadEngine::CToneMappingParams::toestrength");
static_assert(offsetof(::NRadEngine::CToneMappingParams, whitepoint) == 20, "offsetof NRadEngine::CToneMappingParams::whitepoint");
namespace NRadEngine {
class CExposureParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CExposureParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("ExposureParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CExposureParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CExposureParams(const ::NRadEngine::CExposureParams::CDef &, unsigned short);
    CExposureParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float exposure;
    float autoexposurekeyvalue;
    float autoexposuremin;
    float autoexposuremax;
    float adaptationrate;
    unsigned int exposuredelay;
    float exposureoffset;
    void EnableAllMasks();
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CExposureParams &, const ::NRadEngine::CExposureParams &);
    void Apply() const;
    unsigned int EnableAutoExposure() const;
    unsigned int UseAutomaticKeyValue() const;
    unsigned int EnableAdaptation() const;
    void SetEnableAutoExposure(unsigned int);
    void SetUseAutomaticKeyValue(unsigned int);
    void SetEnableAdaptation(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CExposureParams) == 32, "sizeof NRadEngine::CExposureParams");
static_assert(offsetof(::NRadEngine::CExposureParams, flags) == 0, "offsetof NRadEngine::CExposureParams::flags");
static_assert(offsetof(::NRadEngine::CExposureParams, exposure) == 4, "offsetof NRadEngine::CExposureParams::exposure");
static_assert(offsetof(::NRadEngine::CExposureParams, autoexposurekeyvalue) == 8, "offsetof NRadEngine::CExposureParams::autoexposurekeyvalue");
static_assert(offsetof(::NRadEngine::CExposureParams, autoexposuremin) == 12, "offsetof NRadEngine::CExposureParams::autoexposuremin");
static_assert(offsetof(::NRadEngine::CExposureParams, autoexposuremax) == 16, "offsetof NRadEngine::CExposureParams::autoexposuremax");
static_assert(offsetof(::NRadEngine::CExposureParams, adaptationrate) == 20, "offsetof NRadEngine::CExposureParams::adaptationrate");
static_assert(offsetof(::NRadEngine::CExposureParams, exposuredelay) == 24, "offsetof NRadEngine::CExposureParams::exposuredelay");
static_assert(offsetof(::NRadEngine::CExposureParams, exposureoffset) == 28, "offsetof NRadEngine::CExposureParams::exposureoffset");
namespace NRadEngine {
class CAltExposureParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltExposureParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltExposureParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltExposureParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltExposureParams(const ::NRadEngine::CAltExposureParams::CDef &, unsigned short);
    CAltExposureParams();
    float offset;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltExposureParams &, const ::NRadEngine::CAltExposureParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CAltExposureParams) == 4, "sizeof NRadEngine::CAltExposureParams");
static_assert(offsetof(::NRadEngine::CAltExposureParams, offset) == 0, "offsetof NRadEngine::CAltExposureParams::offset");
namespace NRadEngine {
class CBloomParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CBloomParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("BloomParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CBloomParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CBloomParams(const ::NRadEngine::CBloomParams::CDef &, unsigned short);
    CBloomParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float magnitude;
    float exposureoffset;
    unsigned int bluriterations;
    float hiqualityspread;
    ::NRadEngine::SPad<4> padding;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CBloomParams &, const ::NRadEngine::CBloomParams &);
    void Apply() const;
    unsigned int HiQuality() const;
    void SetHiQuality(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CBloomParams) == 24, "sizeof NRadEngine::CBloomParams");
static_assert(offsetof(::NRadEngine::CBloomParams, flags) == 0, "offsetof NRadEngine::CBloomParams::flags");
static_assert(offsetof(::NRadEngine::CBloomParams, magnitude) == 4, "offsetof NRadEngine::CBloomParams::magnitude");
static_assert(offsetof(::NRadEngine::CBloomParams, exposureoffset) == 8, "offsetof NRadEngine::CBloomParams::exposureoffset");
static_assert(offsetof(::NRadEngine::CBloomParams, bluriterations) == 12, "offsetof NRadEngine::CBloomParams::bluriterations");
static_assert(offsetof(::NRadEngine::CBloomParams, hiqualityspread) == 16, "offsetof NRadEngine::CBloomParams::hiqualityspread");
static_assert(offsetof(::NRadEngine::CBloomParams, padding) == 20, "offsetof NRadEngine::CBloomParams::padding");
namespace NRadEngine {
class CAltBloomParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltBloomParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltBloomParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltBloomParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltBloomParams(const ::NRadEngine::CAltBloomParams::CDef &, unsigned short);
    CAltBloomParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float magnitude;
    float exposureoffset;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltBloomParams &, const ::NRadEngine::CAltBloomParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltBloomParams) == 12, "sizeof NRadEngine::CAltBloomParams");
static_assert(offsetof(::NRadEngine::CAltBloomParams, flags) == 0, "offsetof NRadEngine::CAltBloomParams::flags");
static_assert(offsetof(::NRadEngine::CAltBloomParams, magnitude) == 4, "offsetof NRadEngine::CAltBloomParams::magnitude");
static_assert(offsetof(::NRadEngine::CAltBloomParams, exposureoffset) == 8, "offsetof NRadEngine::CAltBloomParams::exposureoffset");
namespace NRadEngine {
class CMotionBlurParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CMotionBlurParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("MotionBlurParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CMotionBlurParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CMotionBlurParams(const ::NRadEngine::CMotionBlurParams::CDef &, unsigned short);
    CMotionBlurParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float amount;
    float maxvelocity;
    float geometrystretchamount;
    unsigned int velocitybluriterations;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CMotionBlurParams &, const ::NRadEngine::CMotionBlurParams &);
    void Apply() const;
    unsigned int EnableObjectMotionBlur() const;
    void SetEnableObjectMotionBlur(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CMotionBlurParams) == 20, "sizeof NRadEngine::CMotionBlurParams");
static_assert(offsetof(::NRadEngine::CMotionBlurParams, flags) == 0, "offsetof NRadEngine::CMotionBlurParams::flags");
static_assert(offsetof(::NRadEngine::CMotionBlurParams, amount) == 4, "offsetof NRadEngine::CMotionBlurParams::amount");
static_assert(offsetof(::NRadEngine::CMotionBlurParams, maxvelocity) == 8, "offsetof NRadEngine::CMotionBlurParams::maxvelocity");
static_assert(offsetof(::NRadEngine::CMotionBlurParams, geometrystretchamount) == 12, "offsetof NRadEngine::CMotionBlurParams::geometrystretchamount");
static_assert(offsetof(::NRadEngine::CMotionBlurParams, velocitybluriterations) == 16, "offsetof NRadEngine::CMotionBlurParams::velocitybluriterations");
namespace NRadEngine {
class CSSAOParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CSSAOParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("SSAOParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CSSAOParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CSSAOParams(const ::NRadEngine::CSSAOParams::CDef &, unsigned short);
    CSSAOParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float radius;
    float rejectradius;
    float ambientscale;
    float diffusescale;
    float fadestart;
    float fadedistance;
    unsigned int bluriterations;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CSSAOParams &, const ::NRadEngine::CSSAOParams &);
    void Apply() const;
    unsigned int HiQuality() const;
    void SetHiQuality(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSSAOParams) == 32, "sizeof NRadEngine::CSSAOParams");
static_assert(offsetof(::NRadEngine::CSSAOParams, flags) == 0, "offsetof NRadEngine::CSSAOParams::flags");
static_assert(offsetof(::NRadEngine::CSSAOParams, radius) == 4, "offsetof NRadEngine::CSSAOParams::radius");
static_assert(offsetof(::NRadEngine::CSSAOParams, rejectradius) == 8, "offsetof NRadEngine::CSSAOParams::rejectradius");
static_assert(offsetof(::NRadEngine::CSSAOParams, ambientscale) == 12, "offsetof NRadEngine::CSSAOParams::ambientscale");
static_assert(offsetof(::NRadEngine::CSSAOParams, diffusescale) == 16, "offsetof NRadEngine::CSSAOParams::diffusescale");
static_assert(offsetof(::NRadEngine::CSSAOParams, fadestart) == 20, "offsetof NRadEngine::CSSAOParams::fadestart");
static_assert(offsetof(::NRadEngine::CSSAOParams, fadedistance) == 24, "offsetof NRadEngine::CSSAOParams::fadedistance");
static_assert(offsetof(::NRadEngine::CSSAOParams, bluriterations) == 28, "offsetof NRadEngine::CSSAOParams::bluriterations");
namespace NRadEngine {
class CFogParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CFogParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("FogParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CFogParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CFogParams(const ::NRadEngine::CFogParams::CDef &, unsigned short);
    CFogParams();
    ::NRadEngine::CColor4f color;
    float intensity;
    float startdepth;
    float enddepth;
    float startheight;
    float endheight;
    ::NRadEngine::CColor4f startcolor;
    float startintensity;
    ::NRadEngine::CColor4f endcolor;
    float endintensity;
    float bluramount;
    float density;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSymbol64 rampassetid;
    ::NRadEngine::CSymbol64 heightrampassetid;
    ::NRadEngine::CArchive * archive;
    void Initialize();
    void EnableAllMasks();
    void Interpolate(float, const ::NRadEngine::CFogParams &, const ::NRadEngine::CFogParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CFogParams) == 112, "sizeof NRadEngine::CFogParams");
static_assert(offsetof(::NRadEngine::CFogParams, color) == 0, "offsetof NRadEngine::CFogParams::color");
static_assert(offsetof(::NRadEngine::CFogParams, intensity) == 16, "offsetof NRadEngine::CFogParams::intensity");
static_assert(offsetof(::NRadEngine::CFogParams, startdepth) == 20, "offsetof NRadEngine::CFogParams::startdepth");
static_assert(offsetof(::NRadEngine::CFogParams, enddepth) == 24, "offsetof NRadEngine::CFogParams::enddepth");
static_assert(offsetof(::NRadEngine::CFogParams, startheight) == 28, "offsetof NRadEngine::CFogParams::startheight");
static_assert(offsetof(::NRadEngine::CFogParams, endheight) == 32, "offsetof NRadEngine::CFogParams::endheight");
static_assert(offsetof(::NRadEngine::CFogParams, startcolor) == 36, "offsetof NRadEngine::CFogParams::startcolor");
static_assert(offsetof(::NRadEngine::CFogParams, startintensity) == 52, "offsetof NRadEngine::CFogParams::startintensity");
static_assert(offsetof(::NRadEngine::CFogParams, endcolor) == 56, "offsetof NRadEngine::CFogParams::endcolor");
static_assert(offsetof(::NRadEngine::CFogParams, endintensity) == 72, "offsetof NRadEngine::CFogParams::endintensity");
static_assert(offsetof(::NRadEngine::CFogParams, bluramount) == 76, "offsetof NRadEngine::CFogParams::bluramount");
static_assert(offsetof(::NRadEngine::CFogParams, density) == 80, "offsetof NRadEngine::CFogParams::density");
static_assert(offsetof(::NRadEngine::CFogParams, flags) == 84, "offsetof NRadEngine::CFogParams::flags");
static_assert(offsetof(::NRadEngine::CFogParams, rampassetid) == 88, "offsetof NRadEngine::CFogParams::rampassetid");
static_assert(offsetof(::NRadEngine::CFogParams, heightrampassetid) == 96, "offsetof NRadEngine::CFogParams::heightrampassetid");
static_assert(offsetof(::NRadEngine::CFogParams, archive) == 104, "offsetof NRadEngine::CFogParams::archive");
namespace NRadEngine {
class CAltFogParams : public ::NRadEngine::CFogParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltFogParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltFogParams"); }
    class CDef : public ::NRadEngine::CFogParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CFogParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltFogParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltFogParams(const ::NRadEngine::CAltFogParams::CDef &, unsigned short);
    CAltFogParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> padding;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltFogParams &, const ::NRadEngine::CAltFogParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltFogParams) == 120, "sizeof NRadEngine::CAltFogParams");
static_assert(offsetof(::NRadEngine::CAltFogParams, flags) == 112, "offsetof NRadEngine::CAltFogParams::flags");
static_assert(offsetof(::NRadEngine::CAltFogParams, padding) == 116, "offsetof NRadEngine::CAltFogParams::padding");
namespace NRadEngine {
class CScreenTintParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CScreenTintParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("ScreenTintParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CScreenTintParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CScreenTintParams(const ::NRadEngine::CScreenTintParams::CDef &, unsigned short);
    CScreenTintParams();
    ::NRadEngine::CColor3f tint;
    float tintscalar;
    float saturation;
    ::NRadEngine::CColor3f saturationlevels;
    float colorinversion;
    ::NRadEngine::CColor3f offsetlow;
    ::NRadEngine::CColor3f offsetmid;
    ::NRadEngine::CColor3f offsethigh;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float offsetcenter;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CScreenTintParams &, const ::NRadEngine::CScreenTintParams &);
    void Apply() const;
    unsigned int PreserveLuminance() const;
    void SetPreserveLuminance(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CScreenTintParams) == 80, "sizeof NRadEngine::CScreenTintParams");
static_assert(offsetof(::NRadEngine::CScreenTintParams, tint) == 0, "offsetof NRadEngine::CScreenTintParams::tint");
static_assert(offsetof(::NRadEngine::CScreenTintParams, tintscalar) == 12, "offsetof NRadEngine::CScreenTintParams::tintscalar");
static_assert(offsetof(::NRadEngine::CScreenTintParams, saturation) == 16, "offsetof NRadEngine::CScreenTintParams::saturation");
static_assert(offsetof(::NRadEngine::CScreenTintParams, saturationlevels) == 20, "offsetof NRadEngine::CScreenTintParams::saturationlevels");
static_assert(offsetof(::NRadEngine::CScreenTintParams, colorinversion) == 32, "offsetof NRadEngine::CScreenTintParams::colorinversion");
static_assert(offsetof(::NRadEngine::CScreenTintParams, offsetlow) == 36, "offsetof NRadEngine::CScreenTintParams::offsetlow");
static_assert(offsetof(::NRadEngine::CScreenTintParams, offsetmid) == 48, "offsetof NRadEngine::CScreenTintParams::offsetmid");
static_assert(offsetof(::NRadEngine::CScreenTintParams, offsethigh) == 60, "offsetof NRadEngine::CScreenTintParams::offsethigh");
static_assert(offsetof(::NRadEngine::CScreenTintParams, flags) == 72, "offsetof NRadEngine::CScreenTintParams::flags");
static_assert(offsetof(::NRadEngine::CScreenTintParams, offsetcenter) == 76, "offsetof NRadEngine::CScreenTintParams::offsetcenter");
namespace NRadEngine {
class CAltScreenTintParams : public ::NRadEngine::CScreenTintParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltScreenTintParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltScreenTintParams"); }
    class CDef : public ::NRadEngine::CScreenTintParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CScreenTintParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltScreenTintParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltScreenTintParams(const ::NRadEngine::CAltScreenTintParams::CDef &, unsigned short);
    CAltScreenTintParams();
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltScreenTintParams &, const ::NRadEngine::CAltScreenTintParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltScreenTintParams) == 80, "sizeof NRadEngine::CAltScreenTintParams");
namespace NRadEngine {
class CShadowParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CShadowParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("ShadowParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CShadowParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CShadowParams(const ::NRadEngine::CShadowParams::CDef &, unsigned short);
    CShadowParams();
    float cascadedistance;
    float cascadebackupamt;
    ::NRadEngine::C4Vector cascadesplits;
    float fadedistance;
    unsigned int maxshadowcascades;
    unsigned int maxaovolumes;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CFlagsT<unsigned int,1> masking;
    void Initialize();
    void EnableAllMasks();
    void Interpolate(float, const ::NRadEngine::CShadowParams &, const ::NRadEngine::CShadowParams &);
    void Apply() const;
    unsigned int AutoFitCascades() const;
    unsigned int AutoFitCascadesXY() const;
};
}
static_assert(sizeof(::NRadEngine::CShadowParams) == 44, "sizeof NRadEngine::CShadowParams");
static_assert(offsetof(::NRadEngine::CShadowParams, cascadedistance) == 0, "offsetof NRadEngine::CShadowParams::cascadedistance");
static_assert(offsetof(::NRadEngine::CShadowParams, cascadebackupamt) == 4, "offsetof NRadEngine::CShadowParams::cascadebackupamt");
static_assert(offsetof(::NRadEngine::CShadowParams, cascadesplits) == 8, "offsetof NRadEngine::CShadowParams::cascadesplits");
static_assert(offsetof(::NRadEngine::CShadowParams, fadedistance) == 24, "offsetof NRadEngine::CShadowParams::fadedistance");
static_assert(offsetof(::NRadEngine::CShadowParams, maxshadowcascades) == 28, "offsetof NRadEngine::CShadowParams::maxshadowcascades");
static_assert(offsetof(::NRadEngine::CShadowParams, maxaovolumes) == 32, "offsetof NRadEngine::CShadowParams::maxaovolumes");
static_assert(offsetof(::NRadEngine::CShadowParams, flags) == 36, "offsetof NRadEngine::CShadowParams::flags");
static_assert(offsetof(::NRadEngine::CShadowParams, masking) == 40, "offsetof NRadEngine::CShadowParams::masking");
namespace NRadEngine {
class CFXAAParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CFXAAParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("FXAAParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CFXAAParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CFXAAParams(const ::NRadEngine::CFXAAParams::CDef &, unsigned short);
    CFXAAParams();
    unsigned int mode;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CFXAAParams &, const ::NRadEngine::CFXAAParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CFXAAParams) == 4, "sizeof NRadEngine::CFXAAParams");
static_assert(offsetof(::NRadEngine::CFXAAParams, mode) == 0, "offsetof NRadEngine::CFXAAParams::mode");
#ifdef LAYOUTS_W0_ASSERTS
static_assert(sizeof(::NRadEngine::C4Vector) == 16, "sizeof NRadEngine::C4Vector");
#endif
namespace NRadEngine {
class CTesselationParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CTesselationParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("TesselationParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CTesselationParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CTesselationParams(const ::NRadEngine::CTesselationParams::CDef &, unsigned short);
    CTesselationParams();
    float smoothalpha;
    float displacemaxdistance;
    float pixelspertriangle;
    float startfadedist;
    float endfadedist;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CTesselationParams &, const ::NRadEngine::CTesselationParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CTesselationParams) == 20, "sizeof NRadEngine::CTesselationParams");
static_assert(offsetof(::NRadEngine::CTesselationParams, smoothalpha) == 0, "offsetof NRadEngine::CTesselationParams::smoothalpha");
static_assert(offsetof(::NRadEngine::CTesselationParams, displacemaxdistance) == 4, "offsetof NRadEngine::CTesselationParams::displacemaxdistance");
static_assert(offsetof(::NRadEngine::CTesselationParams, pixelspertriangle) == 8, "offsetof NRadEngine::CTesselationParams::pixelspertriangle");
static_assert(offsetof(::NRadEngine::CTesselationParams, startfadedist) == 12, "offsetof NRadEngine::CTesselationParams::startfadedist");
static_assert(offsetof(::NRadEngine::CTesselationParams, endfadedist) == 16, "offsetof NRadEngine::CTesselationParams::endfadedist");
namespace NRadEngine {
class CLensFlareParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CLensFlareParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("LensFlareParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CLensFlareParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CLensFlareParams(const ::NRadEngine::CLensFlareParams::CDef &, unsigned short);
    CLensFlareParams();
    float threshold;
    float magnitude;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CLensFlareParams &, const ::NRadEngine::CLensFlareParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CLensFlareParams) == 8, "sizeof NRadEngine::CLensFlareParams");
static_assert(offsetof(::NRadEngine::CLensFlareParams, threshold) == 0, "offsetof NRadEngine::CLensFlareParams::threshold");
static_assert(offsetof(::NRadEngine::CLensFlareParams, magnitude) == 4, "offsetof NRadEngine::CLensFlareParams::magnitude");
namespace NRadEngine {
class CLensFlareAssetParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CLensFlareAssetParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("LensFlareAssetParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CLensFlareAssetParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CLensFlareAssetParams(const ::NRadEngine::CLensFlareAssetParams::CDef &, unsigned short);
    CLensFlareAssetParams();
    ::NRadEngine::CSymbol64 assetid;
    ::NRadEngine::CArchive * archive;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CLensFlareAssetParams &, const ::NRadEngine::CLensFlareAssetParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CLensFlareAssetParams) == 16, "sizeof NRadEngine::CLensFlareAssetParams");
static_assert(offsetof(::NRadEngine::CLensFlareAssetParams, assetid) == 0, "offsetof NRadEngine::CLensFlareAssetParams::assetid");
static_assert(offsetof(::NRadEngine::CLensFlareAssetParams, archive) == 8, "offsetof NRadEngine::CLensFlareAssetParams::archive");
namespace NRadEngine {
class CAltLensFlareParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltLensFlareParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltLensFlareParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltLensFlareParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltLensFlareParams(const ::NRadEngine::CAltLensFlareParams::CDef &, unsigned short);
    CAltLensFlareParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float threshold;
    float magnitude;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltLensFlareParams &, const ::NRadEngine::CAltLensFlareParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltLensFlareParams) == 12, "sizeof NRadEngine::CAltLensFlareParams");
static_assert(offsetof(::NRadEngine::CAltLensFlareParams, flags) == 0, "offsetof NRadEngine::CAltLensFlareParams::flags");
static_assert(offsetof(::NRadEngine::CAltLensFlareParams, threshold) == 4, "offsetof NRadEngine::CAltLensFlareParams::threshold");
static_assert(offsetof(::NRadEngine::CAltLensFlareParams, magnitude) == 8, "offsetof NRadEngine::CAltLensFlareParams::magnitude");
namespace NRadEngine {
class CLensDirtParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CLensDirtParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("LensDirtParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CLensDirtParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CLensDirtParams(const ::NRadEngine::CLensDirtParams::CDef &, unsigned short);
    CLensDirtParams();
    float magnitude;
    float level;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CLensDirtParams &, const ::NRadEngine::CLensDirtParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CLensDirtParams) == 8, "sizeof NRadEngine::CLensDirtParams");
static_assert(offsetof(::NRadEngine::CLensDirtParams, magnitude) == 0, "offsetof NRadEngine::CLensDirtParams::magnitude");
static_assert(offsetof(::NRadEngine::CLensDirtParams, level) == 4, "offsetof NRadEngine::CLensDirtParams::level");
static_assert(sizeof(::NRadEngine::CRange) == 8, "sizeof NRadEngine::CRange");
static_assert(offsetof(::NRadEngine::CRange, l) == 0, "offsetof NRadEngine::CRange::l");
static_assert(offsetof(::NRadEngine::CRange, h) == 4, "offsetof NRadEngine::CRange::h");
namespace NRadEngine {
class CAltLensDirtParams : public ::NRadEngine::CLensDirtParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltLensDirtParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltLensDirtParams"); }
    class CDef : public ::NRadEngine::CLensDirtParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CLensDirtParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltLensDirtParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltLensDirtParams(const ::NRadEngine::CAltLensDirtParams::CDef &, unsigned short);
    CAltLensDirtParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltLensDirtParams &, const ::NRadEngine::CAltLensDirtParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltLensDirtParams) == 12, "sizeof NRadEngine::CAltLensDirtParams");
static_assert(offsetof(::NRadEngine::CAltLensDirtParams, flags) == 8, "offsetof NRadEngine::CAltLensDirtParams::flags");
namespace NRadEngine {
class CVignetteParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CVignetteParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("VignetteParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CVignetteParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CVignetteParams(const ::NRadEngine::CVignetteParams::CDef &, unsigned short);
    CVignetteParams();
    float curve;
    float exposureoffset;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CVignetteParams &, const ::NRadEngine::CVignetteParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CVignetteParams) == 8, "sizeof NRadEngine::CVignetteParams");
static_assert(offsetof(::NRadEngine::CVignetteParams, curve) == 0, "offsetof NRadEngine::CVignetteParams::curve");
static_assert(offsetof(::NRadEngine::CVignetteParams, exposureoffset) == 4, "offsetof NRadEngine::CVignetteParams::exposureoffset");
namespace NRadEngine {
class CAltVignetteParams : public ::NRadEngine::CVignetteParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltVignetteParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltVignetteParams"); }
    class CDef : public ::NRadEngine::CVignetteParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CVignetteParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltVignetteParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltVignetteParams(const ::NRadEngine::CAltVignetteParams::CDef &, unsigned short);
    CAltVignetteParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltVignetteParams &, const ::NRadEngine::CAltVignetteParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltVignetteParams) == 12, "sizeof NRadEngine::CAltVignetteParams");
static_assert(offsetof(::NRadEngine::CAltVignetteParams, flags) == 8, "offsetof NRadEngine::CAltVignetteParams::flags");
namespace NRadEngine {
class CDistortionParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CDistortionParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("DistortionParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CDistortionParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CDistortionParams(const ::NRadEngine::CDistortionParams::CDef &, unsigned short);
    CDistortionParams();
    float amount;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CDistortionParams &, const ::NRadEngine::CDistortionParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CDistortionParams) == 4, "sizeof NRadEngine::CDistortionParams");
static_assert(offsetof(::NRadEngine::CDistortionParams, amount) == 0, "offsetof NRadEngine::CDistortionParams::amount");
namespace NRadEngine {
class CAltDistortionParams : public ::NRadEngine::CDistortionParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltDistortionParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltDistortionParams"); }
    class CDef : public ::NRadEngine::CDistortionParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDistortionParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltDistortionParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltDistortionParams(const ::NRadEngine::CAltDistortionParams::CDef &, unsigned short);
    CAltDistortionParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltDistortionParams &, const ::NRadEngine::CAltDistortionParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltDistortionParams) == 8, "sizeof NRadEngine::CAltDistortionParams");
static_assert(offsetof(::NRadEngine::CAltDistortionParams, flags) == 4, "offsetof NRadEngine::CAltDistortionParams::flags");
namespace NRadEngine {
class CFilmGrainParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CFilmGrainParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("FilmGrainParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CFilmGrainParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CFilmGrainParams(const ::NRadEngine::CFilmGrainParams::CDef &, unsigned short);
    CFilmGrainParams();
    float colormin;
    float alpha;
    float size;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CFilmGrainParams &, const ::NRadEngine::CFilmGrainParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CFilmGrainParams) == 12, "sizeof NRadEngine::CFilmGrainParams");
static_assert(offsetof(::NRadEngine::CFilmGrainParams, colormin) == 0, "offsetof NRadEngine::CFilmGrainParams::colormin");
static_assert(offsetof(::NRadEngine::CFilmGrainParams, alpha) == 4, "offsetof NRadEngine::CFilmGrainParams::alpha");
static_assert(offsetof(::NRadEngine::CFilmGrainParams, size) == 8, "offsetof NRadEngine::CFilmGrainParams::size");
namespace NRadEngine {
class CAltFilmGrainParams : public ::NRadEngine::CFilmGrainParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltFilmGrainParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltFilmGrainParams"); }
    class CDef : public ::NRadEngine::CFilmGrainParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CFilmGrainParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltFilmGrainParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltFilmGrainParams(const ::NRadEngine::CAltFilmGrainParams::CDef &, unsigned short);
    CAltFilmGrainParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltFilmGrainParams &, const ::NRadEngine::CAltFilmGrainParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltFilmGrainParams) == 16, "sizeof NRadEngine::CAltFilmGrainParams");
static_assert(offsetof(::NRadEngine::CAltFilmGrainParams, flags) == 12, "offsetof NRadEngine::CAltFilmGrainParams::flags");
namespace NRadEngine {
class CAltFXParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltFXParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltFXParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltFXParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltFXParams(const ::NRadEngine::CAltFXParams::CDef &, unsigned short);
    CAltFXParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltFXParams &, const ::NRadEngine::CAltFXParams &);
    void Apply() const;
    unsigned int EnableAltFX() const;
    unsigned int EnableMaterialSwitch() const;
    void SetEnableAltFX(unsigned int);
    void SetEnableMaterialSwitch(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltFXParams) == 4, "sizeof NRadEngine::CAltFXParams");
static_assert(offsetof(::NRadEngine::CAltFXParams, flags) == 0, "offsetof NRadEngine::CAltFXParams::flags");
namespace NRadEngine {
class CChromAberParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CChromAberParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("ChromAberParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CChromAberParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CChromAberParams(const ::NRadEngine::CChromAberParams::CDef &, unsigned short);
    CChromAberParams();
    ::NRadEngine::C3Vector rgbshift;
    float strengthoffset;
    float strengthcurve;
    float radiusscale;
    float dofscale;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> padding;
    void Initialize();
    void EnableAllMasks();
    void Interpolate(float, const ::NRadEngine::CChromAberParams &, const ::NRadEngine::CChromAberParams &);
    void Apply() const;
};
}
static_assert(sizeof(::NRadEngine::CChromAberParams) == 36, "sizeof NRadEngine::CChromAberParams");
static_assert(offsetof(::NRadEngine::CChromAberParams, rgbshift) == 0, "offsetof NRadEngine::CChromAberParams::rgbshift");
static_assert(offsetof(::NRadEngine::CChromAberParams, strengthoffset) == 12, "offsetof NRadEngine::CChromAberParams::strengthoffset");
static_assert(offsetof(::NRadEngine::CChromAberParams, strengthcurve) == 16, "offsetof NRadEngine::CChromAberParams::strengthcurve");
static_assert(offsetof(::NRadEngine::CChromAberParams, radiusscale) == 20, "offsetof NRadEngine::CChromAberParams::radiusscale");
static_assert(offsetof(::NRadEngine::CChromAberParams, dofscale) == 24, "offsetof NRadEngine::CChromAberParams::dofscale");
static_assert(offsetof(::NRadEngine::CChromAberParams, flags) == 28, "offsetof NRadEngine::CChromAberParams::flags");
static_assert(offsetof(::NRadEngine::CChromAberParams, padding) == 32, "offsetof NRadEngine::CChromAberParams::padding");
namespace NRadEngine {
class CAltChromAberParams : public ::NRadEngine::CChromAberParams {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("CAltChromAberParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("AltChromAberParams"); }
    class CDef : public ::NRadEngine::CChromAberParams::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CChromAberParams::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::CAltChromAberParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    CAltChromAberParams(const ::NRadEngine::CAltChromAberParams::CDef &, unsigned short);
    CAltChromAberParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::CAltChromAberParams &, const ::NRadEngine::CAltChromAberParams &);
    void Apply() const;
    unsigned int Enabled() const;
    void SetEnabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CAltChromAberParams) == 40, "sizeof NRadEngine::CAltChromAberParams");
static_assert(offsetof(::NRadEngine::CAltChromAberParams, flags) == 36, "offsetof NRadEngine::CAltChromAberParams::flags");
namespace NRadEngine {
class COutlineParams : public ::NRadEngine::CDynFixed {
public:
    static ::NRadEngine::CSymbol64 ClassName() { return RAD_SYM("COutlineParams"); }
    static ::NRadEngine::CSymbol64 Type() { return RAD_SYM("OutlineParams"); }
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64 classname_, ::NRadEngine::CSymbol64 type_) : ::NRadEngine::CDynFixed::CDef(classname_, type_) {}
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static const ::NRadEngine::COutlineParams::CDef & Definition() { static CDef def(ClassName(), Type()); return def; }
    COutlineParams(const ::NRadEngine::COutlineParams::CDef &, unsigned short);
    COutlineParams();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float intensity;
    ::NRadEngine::CColor4f channel0;
    ::NRadEngine::CColor4f channel1;
    ::NRadEngine::CColor4f channel2;
    ::NRadEngine::CColor4f channel3;
    ::NRadEngine::CRange channel0fade;
    ::NRadEngine::CRange channel1fade;
    ::NRadEngine::CRange channel2fade;
    ::NRadEngine::CRange channel3fade;
    float shadowintensity;
    float shadowangle;
    float shadowdistance;
    ::NRadEngine::SPad<4> padding;
    void Initialize();
    void Interpolate(float, const ::NRadEngine::COutlineParams &, const ::NRadEngine::COutlineParams &);
    void Apply() const;
    unsigned int OutlineEnabled() const;
    unsigned int EnableChannel0Fade() const;
    unsigned int EnableChannel1Fade() const;
    unsigned int EnableChannel2Fade() const;
    unsigned int EnableChannel3Fade() const;
};
}
static_assert(sizeof(::NRadEngine::COutlineParams) == 120, "sizeof NRadEngine::COutlineParams");
static_assert(offsetof(::NRadEngine::COutlineParams, flags) == 0, "offsetof NRadEngine::COutlineParams::flags");
static_assert(offsetof(::NRadEngine::COutlineParams, intensity) == 4, "offsetof NRadEngine::COutlineParams::intensity");
static_assert(offsetof(::NRadEngine::COutlineParams, channel0) == 8, "offsetof NRadEngine::COutlineParams::channel0");
static_assert(offsetof(::NRadEngine::COutlineParams, channel1) == 24, "offsetof NRadEngine::COutlineParams::channel1");
static_assert(offsetof(::NRadEngine::COutlineParams, channel2) == 40, "offsetof NRadEngine::COutlineParams::channel2");
static_assert(offsetof(::NRadEngine::COutlineParams, channel3) == 56, "offsetof NRadEngine::COutlineParams::channel3");
static_assert(offsetof(::NRadEngine::COutlineParams, channel0fade) == 72, "offsetof NRadEngine::COutlineParams::channel0fade");
static_assert(offsetof(::NRadEngine::COutlineParams, channel1fade) == 80, "offsetof NRadEngine::COutlineParams::channel1fade");
static_assert(offsetof(::NRadEngine::COutlineParams, channel2fade) == 88, "offsetof NRadEngine::COutlineParams::channel2fade");
static_assert(offsetof(::NRadEngine::COutlineParams, channel3fade) == 96, "offsetof NRadEngine::COutlineParams::channel3fade");
static_assert(offsetof(::NRadEngine::COutlineParams, shadowintensity) == 104, "offsetof NRadEngine::COutlineParams::shadowintensity");
static_assert(offsetof(::NRadEngine::COutlineParams, shadowangle) == 108, "offsetof NRadEngine::COutlineParams::shadowangle");
static_assert(offsetof(::NRadEngine::COutlineParams, shadowdistance) == 112, "offsetof NRadEngine::COutlineParams::shadowdistance");
static_assert(offsetof(::NRadEngine::COutlineParams, padding) == 116, "offsetof NRadEngine::COutlineParams::padding");
namespace NRadEngine {
class CGFullScreenEffectSettings {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAmbientParams ambient;
    ::NRadEngine::CDOFQualityParams dofquality;
    ::NRadEngine::CBokehParams bokeh;
    ::NRadEngine::CToneMappingParams tonemapping;
    ::NRadEngine::CExposureParams exposure;
    ::NRadEngine::CBloomParams bloom;
    ::NRadEngine::CFogParams fog;
    ::NRadEngine::CMotionBlurParams motionblur;
    ::NRadEngine::CSSAOParams ssao;
    ::NRadEngine::CScreenTintParams screentint;
    ::NRadEngine::CShadowParams shadow;
    ::NRadEngine::CFXAAParams fxaa;
    ::NRadEngine::CTesselationParams tesselation;
    ::NRadEngine::CLensFlareParams lensflare;
    ::NRadEngine::CLensDirtParams lensdirt;
    ::NRadEngine::CFilmGrainParams filmgrain;
    ::NRadEngine::COutlineParams outline;
    ::NRadEngine::CAltDOFParams altdof;
    ::NRadEngine::CAltFogParams altfog;
    ::NRadEngine::CAltExposureParams altexposure;
    ::NRadEngine::CAltBloomParams altbloom;
    ::NRadEngine::CAltScreenTintParams altscreentint;
    ::NRadEngine::CAltLensFlareParams altlensflare;
    ::NRadEngine::CAltLensDirtParams altlensdirt;
    ::NRadEngine::CAltDistortionParams altdistortion;
    ::NRadEngine::CAltVignetteParams altvignette;
    ::NRadEngine::CAltFilmGrainParams altfilmgrain;
    ::NRadEngine::CAltChromAberParams altca;
    ::NRadEngine::CAltFXParams altfx;
    ::NRadEngine::CDOFParams dof;
    ::NRadEngine::CChromAberParams ca;
    ::NRadEngine::CLensBokehParams lensbokeh;
    ::NRadEngine::CDistortionParams distortion;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CLensFlareAssetParams lensflareasset;
    ::NRadEngine::CVignetteParams vignette;
    CGFullScreenEffectSettings();
    void SetDefaults();
    void SetLensDefaults();
    void EnableAllMasks();
    void ApplyPauseEffects();
    void ApplyPrePauseEffects(const ::NRadEngine::CGFullScreenEffectSettings &);
    void Interpolate(float, const ::NRadEngine::CGFullScreenEffectSettings &, const ::NRadEngine::CGFullScreenEffectSettings &);
    void SetArchive(::NRadEngine::CArchive *);
};
}
static_assert(sizeof(::NRadEngine::CGFullScreenEffectSettings) == 1152, "sizeof NRadEngine::CGFullScreenEffectSettings");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, ambient) == 0, "offsetof NRadEngine::CGFullScreenEffectSettings::ambient");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, dofquality) == 108, "offsetof NRadEngine::CGFullScreenEffectSettings::dofquality");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, bokeh) == 116, "offsetof NRadEngine::CGFullScreenEffectSettings::bokeh");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, tonemapping) == 128, "offsetof NRadEngine::CGFullScreenEffectSettings::tonemapping");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, exposure) == 152, "offsetof NRadEngine::CGFullScreenEffectSettings::exposure");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, bloom) == 184, "offsetof NRadEngine::CGFullScreenEffectSettings::bloom");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, fog) == 208, "offsetof NRadEngine::CGFullScreenEffectSettings::fog");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, motionblur) == 320, "offsetof NRadEngine::CGFullScreenEffectSettings::motionblur");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, ssao) == 340, "offsetof NRadEngine::CGFullScreenEffectSettings::ssao");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, screentint) == 372, "offsetof NRadEngine::CGFullScreenEffectSettings::screentint");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, shadow) == 452, "offsetof NRadEngine::CGFullScreenEffectSettings::shadow");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, fxaa) == 496, "offsetof NRadEngine::CGFullScreenEffectSettings::fxaa");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, tesselation) == 500, "offsetof NRadEngine::CGFullScreenEffectSettings::tesselation");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, lensflare) == 520, "offsetof NRadEngine::CGFullScreenEffectSettings::lensflare");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, lensdirt) == 528, "offsetof NRadEngine::CGFullScreenEffectSettings::lensdirt");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, filmgrain) == 536, "offsetof NRadEngine::CGFullScreenEffectSettings::filmgrain");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, outline) == 548, "offsetof NRadEngine::CGFullScreenEffectSettings::outline");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altdof) == 668, "offsetof NRadEngine::CGFullScreenEffectSettings::altdof");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altfog) == 712, "offsetof NRadEngine::CGFullScreenEffectSettings::altfog");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altexposure) == 832, "offsetof NRadEngine::CGFullScreenEffectSettings::altexposure");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altbloom) == 836, "offsetof NRadEngine::CGFullScreenEffectSettings::altbloom");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altscreentint) == 848, "offsetof NRadEngine::CGFullScreenEffectSettings::altscreentint");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altlensflare) == 928, "offsetof NRadEngine::CGFullScreenEffectSettings::altlensflare");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altlensdirt) == 940, "offsetof NRadEngine::CGFullScreenEffectSettings::altlensdirt");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altdistortion) == 952, "offsetof NRadEngine::CGFullScreenEffectSettings::altdistortion");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altvignette) == 960, "offsetof NRadEngine::CGFullScreenEffectSettings::altvignette");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altfilmgrain) == 972, "offsetof NRadEngine::CGFullScreenEffectSettings::altfilmgrain");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altca) == 988, "offsetof NRadEngine::CGFullScreenEffectSettings::altca");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, altfx) == 1028, "offsetof NRadEngine::CGFullScreenEffectSettings::altfx");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, dof) == 1032, "offsetof NRadEngine::CGFullScreenEffectSettings::dof");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, ca) == 1068, "offsetof NRadEngine::CGFullScreenEffectSettings::ca");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, lensbokeh) == 1104, "offsetof NRadEngine::CGFullScreenEffectSettings::lensbokeh");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, distortion) == 1120, "offsetof NRadEngine::CGFullScreenEffectSettings::distortion");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, padding) == 1124, "offsetof NRadEngine::CGFullScreenEffectSettings::padding");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, lensflareasset) == 1128, "offsetof NRadEngine::CGFullScreenEffectSettings::lensflareasset");
static_assert(offsetof(::NRadEngine::CGFullScreenEffectSettings, vignette) == 1144, "offsetof NRadEngine::CGFullScreenEffectSettings::vignette");
static_assert(sizeof(::NRadEngine::CToneMappingParams::CDef) == 32, "sizeof NRadEngine::CToneMappingParams::CDef");
static_assert(sizeof(::NRadEngine::CVignetteParams::CDef) == 32, "sizeof NRadEngine::CVignetteParams::CDef");
static_assert(sizeof(::NRadEngine::CAltVignetteParams::CDef) == 32, "sizeof NRadEngine::CAltVignetteParams::CDef");
static_assert(sizeof(::NRadEngine::CChromAberParams::CDef) == 32, "sizeof NRadEngine::CChromAberParams::CDef");
static_assert(sizeof(::NRadEngine::CFilmGrainParams::CDef) == 32, "sizeof NRadEngine::CFilmGrainParams::CDef");
static_assert(sizeof(::NRadEngine::CAltFilmGrainParams::CDef) == 32, "sizeof NRadEngine::CAltFilmGrainParams::CDef");
static_assert(sizeof(::NRadEngine::CDOFParams::CDef) == 32, "sizeof NRadEngine::CDOFParams::CDef");
static_assert(sizeof(::NRadEngine::CAltDOFParams::CDef) == 32, "sizeof NRadEngine::CAltDOFParams::CDef");
static_assert(sizeof(::NRadEngine::CDistortionParams::CDef) == 32, "sizeof NRadEngine::CDistortionParams::CDef");
static_assert(sizeof(::NRadEngine::CAltDistortionParams::CDef) == 32, "sizeof NRadEngine::CAltDistortionParams::CDef");
static_assert(sizeof(::NRadEngine::CDOFQualityParams::CDef) == 32, "sizeof NRadEngine::CDOFQualityParams::CDef");
static_assert(sizeof(::NRadEngine::CBokehParams::CDef) == 32, "sizeof NRadEngine::CBokehParams::CDef");
static_assert(sizeof(::NRadEngine::CFogParams::CDef) == 32, "sizeof NRadEngine::CFogParams::CDef");
static_assert(sizeof(::NRadEngine::CAltFogParams::CDef) == 32, "sizeof NRadEngine::CAltFogParams::CDef");
static_assert(sizeof(::NRadEngine::CBloomParams::CDef) == 32, "sizeof NRadEngine::CBloomParams::CDef");
static_assert(sizeof(::NRadEngine::CAltBloomParams::CDef) == 32, "sizeof NRadEngine::CAltBloomParams::CDef");
static_assert(sizeof(::NRadEngine::CSSAOParams::CDef) == 32, "sizeof NRadEngine::CSSAOParams::CDef");
static_assert(sizeof(::NRadEngine::CShadowParams::CDef) == 32, "sizeof NRadEngine::CShadowParams::CDef");
static_assert(sizeof(::NRadEngine::CLensFlareAssetParams::CDef) == 32, "sizeof NRadEngine::CLensFlareAssetParams::CDef");
static_assert(sizeof(::NRadEngine::CAltLensFlareParams::CDef) == 32, "sizeof NRadEngine::CAltLensFlareParams::CDef");
static_assert(sizeof(::NRadEngine::CLensDirtParams::CDef) == 32, "sizeof NRadEngine::CLensDirtParams::CDef");
static_assert(sizeof(::NRadEngine::CAltFXParams::CDef) == 32, "sizeof NRadEngine::CAltFXParams::CDef");
static_assert(sizeof(::NRadEngine::CScreenTintParams::CDef) == 32, "sizeof NRadEngine::CScreenTintParams::CDef");
static_assert(sizeof(::NRadEngine::CAltScreenTintParams::CDef) == 32, "sizeof NRadEngine::CAltScreenTintParams::CDef");
static_assert(sizeof(::NRadEngine::COutlineParams::CDef) == 32, "sizeof NRadEngine::COutlineParams::CDef");
static_assert(sizeof(::NRadEngine::CAltLensDirtParams::CDef) == 32, "sizeof NRadEngine::CAltLensDirtParams::CDef");
static_assert(sizeof(::NRadEngine::CMotionBlurParams::CDef) == 32, "sizeof NRadEngine::CMotionBlurParams::CDef");
static_assert(sizeof(::NRadEngine::CTesselationParams::CDef) == 32, "sizeof NRadEngine::CTesselationParams::CDef");
static_assert(sizeof(::NRadEngine::CLensFlareParams::CDef) == 32, "sizeof NRadEngine::CLensFlareParams::CDef");
static_assert(sizeof(::NRadEngine::CAltChromAberParams::CDef) == 32, "sizeof NRadEngine::CAltChromAberParams::CDef");
static_assert(sizeof(::NRadEngine::CAmbientParams::CDef) == 32, "sizeof NRadEngine::CAmbientParams::CDef");
static_assert(sizeof(::NRadEngine::CAltExposureParams::CDef) == 32, "sizeof NRadEngine::CAltExposureParams::CDef");
static_assert(sizeof(::NRadEngine::CExposureParams::CDef) == 32, "sizeof NRadEngine::CExposureParams::CDef");
static_assert(sizeof(::NRadEngine::CLensBokehParams::CDef) == 32, "sizeof NRadEngine::CLensBokehParams::CDef");
static_assert(sizeof(::NRadEngine::CFXAAParams::CDef) == 32, "sizeof NRadEngine::CFXAAParams::CDef");

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CColor4f::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(r);
    RAD_INSPECT(g);
    RAD_INSPECT(b);
    RAD_INSPECT(a);
    return 0;
}
}

inline unsigned int NRadEngine::COutlineParams::OutlineEnabled() const { return ::NRadEngine::CMath::FuzzyCmpGT(intensity, 0.0f, 4.76837158203125e-07f); }

inline unsigned int NRadEngine::CAltScreenTintParams::Enabled() const { return flags.True(2); }

namespace NRadEngine {
inline CColor4f::CColor4f(const C4Vector &v) : r(v.x), g(v.y), b(v.z), a(v.w) {}
}

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
inline void CExposureParams::EnableAllMasks() { flags.Set(8); flags.Set(0x10); flags.Set(0x20); flags.Set(0x40); flags.Set(0x80); flags.Set(0x100); flags.Set(0x200); flags.Set(0x400); flags.Set(0x800); flags.Set(0x1000); }
inline void CDOFParams::Initialize()
{
    masking = CFlagsT<unsigned int, 1>(0xffffffff);
    bluramount = 0.0f;
    bluramountoffset = 0.0f;
    neardepth = 0.25f;
    focusneardepth = 0.5f;
    focusfardepth = 2.0f;
    fardepth = 4.0f;
    referencedepth = 20.0f;
    referencedepthoffset = 0.0f;
}
inline void CFogParams::Initialize()
{
    flags = CFlagsT<unsigned int, 1>(0xffffffff);
    color = CColor4f(1.0f, 1.0f, 1.0f, 0.0f);
    intensity = 1.0f;
    startdepth = 50.0f;
    enddepth = 100.0f;
    startheight = 0.0f;
    endheight = 50.0f;
    startcolor = CColor4f(1.0f);
    startintensity = 1.0f;
    endcolor = CColor4f(1.0f);
    endintensity = 1.0f;
    bluramount = 0.0f;
    density = 0.0f;
    rampassetid = kEmptySymbol;
    heightrampassetid = kEmptySymbol;
    archive = nullptr;
}
inline void CDistortionParams::Initialize()
{
    amount = 0.0f;
}
inline void CVignetteParams::Initialize()
{
    curve = 1.0f;
    exposureoffset = 0.0f;
}
inline void CLensDirtParams::Initialize()
{
    magnitude = 0.0f;
    level = 7.0f;
}
inline void CFilmGrainParams::Initialize()
{
    colormin = 0.0f;
    alpha = 0.0f;
    size = 1.0f;
}
inline void CChromAberParams::Initialize()
{
    flags = CFlagsT<unsigned int, 1>(0xffffffff);
    rgbshift = C3Vector(6.0f, -0.3f, 0.9f);
    strengthcurve = 1.0f;
    strengthoffset = 0.0f;
    radiusscale = 0.0f;
    dofscale = 0.0f;
}
inline void CDOFQualityParams::Initialize()
{
    bluriterations = 2;
}
inline void CBokehParams::Initialize()
{
    flags.Set(1);
    brightnessthreshold = 1.0f;
    blurthreshold = 0.05f;
}
inline void CToneMappingParams::Initialize()
{
    type = 2;
    shoulderstrength = 12.0f;
    linearstrength = 10.0f;
    linearangle = 0.148f;
    toestrength = 6.35f;
    whitepoint = 3.0f;
}
inline void CExposureParams::Initialize()
{
    flags.Set(4);
    EnableAllMasks();
    exposure = 0.0f;
    autoexposurekeyvalue = 0.5f;
    autoexposuremin = -10.0f;
    autoexposuremax = 10.0f;
    adaptationrate = 1.0f;
    exposuredelay = 0;
    exposureoffset = 0.0f;
}
inline void CBloomParams::Initialize()
{
    magnitude = 1.0f;
    exposureoffset = 3.0f;
    bluriterations = 2;
    hiqualityspread = 5.0f;
}
inline void CMotionBlurParams::Initialize()
{
    amount = 0.0f;
    maxvelocity = 32.0f;
    geometrystretchamount = 1.0f;
    velocitybluriterations = 2;
    flags.Set(1);
}
inline void CSSAOParams::Initialize()
{
    radius = 0.003f;
    rejectradius = 0.5f;
    ambientscale = 0.0f;
    diffusescale = 0.0f;
    fadestart = 100.0f;
    fadedistance = 10.0f;
    bluriterations = 4;
}
inline void CShadowParams::Initialize()
{
    masking = CFlagsT<unsigned int, 1>(0xffffffff);
    cascadedistance = 150.0f;
    cascadebackupamt = 20.0f;
    cascadesplits = C4Vector(0.07f, 0.17f, 0.5f, 1.0f);
    fadedistance = 10.0f;
    maxshadowcascades = 4;
    maxaovolumes = 128;
    flags.Set(1);
}
inline void CFXAAParams::Initialize()
{
    mode = 4;
}
inline void CTesselationParams::Initialize()
{
    smoothalpha = 0.3333f;
    displacemaxdistance = 0.1f;
    pixelspertriangle = 12.0f;
    startfadedist = 20.0f;
    endfadedist = 35.0f;
}
inline void CLensFlareParams::Initialize()
{
    threshold = 7.5f;
    magnitude = 0.0f;
}
inline void CAltDOFParams::Initialize()
{
    CDOFParams::Initialize();
}
inline void CAltExposureParams::Initialize()
{
    offset = 0.0f;
}
inline void CAltBloomParams::Initialize()
{
    magnitude = 1.0f;
    exposureoffset = 3.0f;
}
inline void CAltFogParams::Initialize()
{
    CFogParams::Initialize();
    flags = CFlagsT<unsigned int, 1>(0);
    padding = SPad<4>(0);
}
inline void CAltScreenTintParams::Initialize()
{
    CScreenTintParams::Initialize();
}
inline void CAltDistortionParams::Initialize()
{
    CDistortionParams::Initialize();
}
inline void CAltVignetteParams::Initialize()
{
    CVignetteParams::Initialize();
}
inline void CAltLensFlareParams::Initialize()
{
    threshold = 7.5f;
    magnitude = 1.0f;
}
inline void CAltLensDirtParams::Initialize()
{
    CLensDirtParams::Initialize();
}
inline void CAltFilmGrainParams::Initialize()
{
    CFilmGrainParams::Initialize();
}
inline void CAltChromAberParams::Initialize()
{
    CChromAberParams::Initialize();
}
inline void CAltFXParams::Initialize()
{
    flags.Set(3);
}
inline void CLensBokehParams::Initialize()
{
    type = 0;
    maxsize = 25.0f;
    falloff = 0.88f;
    depthcutoff = 1.0f;
}
inline void CLensFlareAssetParams::Initialize()
{
    assetid = kEmptySymbol;
    archive = nullptr;
}
inline void COutlineParams::Initialize()
{
    flags = CFlagsT<unsigned int, 1>(0);
    intensity = 0.0f;
    channel0 = CColor4f(1.0f, 0.0f, 0.0f, 1.0f);
    channel1 = CColor4f(0.0f, 1.0f, 0.0f, 1.0f);
    channel2 = CColor4f(0.0f, 0.0f, 1.0f, 1.0f);
    channel3 = CColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    channel0fade = CRange(50.0f, 100.0f);
    channel1fade = CRange(50.0f, 100.0f);
    channel2fade = CRange(50.0f, 100.0f);
    channel3fade = CRange(50.0f, 100.0f);
    shadowintensity = 0.5f;
    shadowangle = 45.0f;
    shadowdistance = 2.5f;
}
}

#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine {
inline CAltBloomParams::CAltBloomParams() : CDynFixed(Definition(), sizeof(CAltBloomParams)) { Initialize(); }
inline CAltChromAberParams::CAltChromAberParams() : CChromAberParams(Definition(), sizeof(CAltChromAberParams)) { Initialize(); }
inline CAltDistortionParams::CAltDistortionParams() : CDistortionParams(Definition(), sizeof(CAltDistortionParams)) { Initialize(); }
inline CAltExposureParams::CAltExposureParams() : CDynFixed(Definition(), sizeof(CAltExposureParams)) { Initialize(); }
inline CAltFXParams::CAltFXParams() : CDynFixed(Definition(), sizeof(CAltFXParams)) { Initialize(); }
inline CAltFilmGrainParams::CAltFilmGrainParams() : CFilmGrainParams(Definition(), sizeof(CAltFilmGrainParams)) { Initialize(); }
inline CAltFogParams::CAltFogParams() : CFogParams(Definition(), sizeof(CAltFogParams)), padding(0) { Initialize(); }
inline CAltLensDirtParams::CAltLensDirtParams() : CLensDirtParams(Definition(), sizeof(CAltLensDirtParams)) { Initialize(); }
inline CAltLensFlareParams::CAltLensFlareParams() : CDynFixed(Definition(), sizeof(CAltLensFlareParams)) { Initialize(); }
inline CAltScreenTintParams::CAltScreenTintParams() : CScreenTintParams(Definition(), sizeof(CAltScreenTintParams)) { Initialize(); }
inline CAltVignetteParams::CAltVignetteParams() : CVignetteParams(Definition(), sizeof(CAltVignetteParams)) { Initialize(); }
inline CAmbientParams::CAmbientParams() : CDynFixed(Definition(), sizeof(CAmbientParams)), tint(0.0f), speculartint(0.0f), irradiancetint(0.0f), particletint(0.0f) { Initialize(); }
inline CBokehParams::CBokehParams() : CDynFixed(Definition(), sizeof(CBokehParams)) { Initialize(); }
inline CChromAberParams::CChromAberParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size), rgbshift(0.0f), padding(0) { Initialize(); }
inline CChromAberParams::CChromAberParams() : CDynFixed(Definition(), sizeof(CChromAberParams)), rgbshift(0.0f), padding(0) { Initialize(); }
inline CDOFParams::CDOFParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size) { Initialize(); }
inline CDOFParams::CDOFParams() : CDynFixed(Definition(), sizeof(CDOFParams)) { Initialize(); }
inline CDOFQualityParams::CDOFQualityParams() : CDynFixed(Definition(), sizeof(CDOFQualityParams)) { Initialize(); }
inline CDistortionParams::CDistortionParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size) { Initialize(); }
inline CDistortionParams::CDistortionParams() : CDynFixed(Definition(), sizeof(CDistortionParams)) { Initialize(); }
inline CExposureParams::CExposureParams() : CDynFixed(Definition(), sizeof(CExposureParams)) { Initialize(); }
inline CFXAAParams::CFXAAParams() : CDynFixed(Definition(), sizeof(CFXAAParams)) { Initialize(); }
inline CFilmGrainParams::CFilmGrainParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size) { Initialize(); }
inline CFilmGrainParams::CFilmGrainParams() : CDynFixed(Definition(), sizeof(CFilmGrainParams)) { Initialize(); }
inline CFogParams::CFogParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size), color(0.0f), startcolor(0.0f), endcolor(0.0f), rampassetid(), heightrampassetid() { Initialize(); }
inline CFogParams::CFogParams() : CDynFixed(Definition(), sizeof(CFogParams)), color(0.0f), startcolor(0.0f), endcolor(0.0f), rampassetid(), heightrampassetid() { Initialize(); }
inline CLensBokehParams::CLensBokehParams() : CDynFixed(Definition(), sizeof(CLensBokehParams)) { Initialize(); }
inline CLensDirtParams::CLensDirtParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size) { Initialize(); }
inline CLensDirtParams::CLensDirtParams() : CDynFixed(Definition(), sizeof(CLensDirtParams)) { Initialize(); }
inline CLensFlareAssetParams::CLensFlareAssetParams() : CDynFixed(Definition(), sizeof(CLensFlareAssetParams)), assetid() { Initialize(); }
inline CLensFlareParams::CLensFlareParams() : CDynFixed(Definition(), sizeof(CLensFlareParams)) { Initialize(); }
inline COutlineParams::COutlineParams() : CDynFixed(Definition(), sizeof(COutlineParams)), channel0(0.0f), channel1(0.0f), channel2(0.0f), channel3(0.0f), channel0fade(0.0f), channel1fade(0.0f), channel2fade(0.0f), channel3fade(0.0f), padding(0) { Initialize(); }
inline CSSAOParams::CSSAOParams() : CDynFixed(Definition(), sizeof(CSSAOParams)) { Initialize(); }
inline CScreenTintParams::CScreenTintParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size), tint(0.0f), saturationlevels(0.0f), offsetlow(0.0f), offsetmid(0.0f), offsethigh(0.0f) { Initialize(); }
inline CScreenTintParams::CScreenTintParams() : CDynFixed(Definition(), sizeof(CScreenTintParams)), tint(0.0f), saturationlevels(0.0f), offsetlow(0.0f), offsetmid(0.0f), offsethigh(0.0f) { Initialize(); }
inline CTesselationParams::CTesselationParams() : CDynFixed(Definition(), sizeof(CTesselationParams)) { Initialize(); }
inline CToneMappingParams::CToneMappingParams() : CDynFixed(Definition(), sizeof(CToneMappingParams)) { Initialize(); }
inline CVignetteParams::CVignetteParams(const CDef &definition, unsigned short size) : CDynFixed(definition, size) { Initialize(); }
inline CVignetteParams::CVignetteParams() : CDynFixed(Definition(), sizeof(CVignetteParams)) { Initialize(); }
inline CBloomParams::CBloomParams() : CDynFixed(Definition(), sizeof(CBloomParams)), padding(0) { Initialize(); }
inline CMotionBlurParams::CMotionBlurParams() : CDynFixed(Definition(), sizeof(CMotionBlurParams)) { Initialize(); }
inline CShadowParams::CShadowParams() : CDynFixed(Definition(), sizeof(CShadowParams)), cascadesplits(0.0f) { Initialize(); }
inline CAltDOFParams::CAltDOFParams() : CDOFParams(Definition(), sizeof(CAltDOFParams)), padding(0) { Initialize(); }
}

namespace NRadEngine {
inline void CAmbientParams::Initialize()
{
    flags = CFlagsT<unsigned int, 1>(0xffffffff);
    tint = CColor3f(1.0f, 1.0f, 1.0f);
    intensity = 1.0f;
    speculartint = CColor3f(1.0f, 1.0f, 1.0f);
    specularintensity = 1.0f;
    irradiancetint = CColor3f(1.0f, 1.0f, 1.0f);
    irradianceintensity = 1.0f;
    sgroughcutoff = 1.0f;
    cubemapoffset = 0.0f;
    sgsharpness = 0.33000001f;
    sgambientspec = 1.0f;
    ggxirradianceintensity = 1.0f;
    clothirradianceintensity = 1.0f;
    skinirradianceintensity = 1.0f;
    hairirradianceintensity = 1.0f;
    enableparticletint = 0;
    particletint = CColor3f(1.0f, 1.0f, 1.0f);
    particleintensity = 1.0f;
    foliageanimationintensity = 1.0f;
}
}

namespace NRadEngine {
inline void CScreenTintParams::Initialize()
{
    tint = CColor3f(1.0f, 1.0f, 1.0f);
    tintscalar = 1.0f;
    offsetcenter = 0.5f;
    saturation = 1.0f;
    saturationlevels = CColor3f(1.0f, 1.0f, 1.0f);
    colorinversion = 0.0f;
    offsetlow = CColor3f(C3Vector(0.0f));
    offsetmid = CColor3f(C3Vector(0.0f));
    offsethigh = CColor3f(C3Vector(0.0f));
}
}

namespace NRadEngine {
inline const ::NRadEngine::CDynBase::CDef *CAltBloomParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltExposureParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltFXParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltLensFlareParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAmbientParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CBloomParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CBokehParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CChromAberParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CDOFParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CDOFQualityParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CDistortionParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CExposureParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CFXAAParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CFilmGrainParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CFogParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CLensBokehParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CLensDirtParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CLensFlareAssetParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CLensFlareParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CMotionBlurParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *COutlineParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CSSAOParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CScreenTintParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CShadowParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CTesselationParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CToneMappingParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CVignetteParams::CDef::Parent() const { return &CDynBase::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltChromAberParams::CDef::Parent() const { return &CChromAberParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltDOFParams::CDef::Parent() const { return &CDOFParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltDistortionParams::CDef::Parent() const { return &CDistortionParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltFilmGrainParams::CDef::Parent() const { return &CFilmGrainParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltFogParams::CDef::Parent() const { return &CFogParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltLensDirtParams::CDef::Parent() const { return &CLensDirtParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltScreenTintParams::CDef::Parent() const { return &CScreenTintParams::Definition(); }
inline const ::NRadEngine::CDynBase::CDef *CAltVignetteParams::CDef::Parent() const { return &CVignetteParams::Definition(); }
}

inline unsigned int NRadEngine::CAltBloomParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltChromAberParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltDOFParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltDistortionParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltFXParams::EnableAltFX() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltFXParams::EnableMaterialSwitch() const { return flags.True(2); }
inline unsigned int NRadEngine::CAltFilmGrainParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltFogParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltLensDirtParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltLensFlareParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CAltVignetteParams::Enabled() const { return flags.True(1); }
inline unsigned int NRadEngine::CBloomParams::HiQuality() const { return flags.True(1); }
inline unsigned int NRadEngine::CExposureParams::EnableAdaptation() const { return flags.True(4); }
inline unsigned int NRadEngine::CExposureParams::EnableAutoExposure() const { return flags.True(1); }
inline void NRadEngine::CExposureParams::SetEnableAdaptation(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::CExposureParams::SetEnableAutoExposure(unsigned int a0) { flags.SetTo(1, a0); }
inline void NRadEngine::CExposureParams::SetUseAutomaticKeyValue(unsigned int a0) { flags.SetTo(2, a0); }
inline unsigned int NRadEngine::CExposureParams::UseAutomaticKeyValue() const { return flags.True(2); }
inline unsigned int NRadEngine::COutlineParams::EnableChannel0Fade() const { return flags.True(1); }
inline unsigned int NRadEngine::COutlineParams::EnableChannel1Fade() const { return flags.True(2); }
inline unsigned int NRadEngine::COutlineParams::EnableChannel2Fade() const { return flags.True(4); }
inline unsigned int NRadEngine::COutlineParams::EnableChannel3Fade() const { return flags.True(8); }
inline unsigned int NRadEngine::CScreenTintParams::PreserveLuminance() const { return flags.True(1); }
inline unsigned int NRadEngine::CShadowParams::AutoFitCascades() const { return flags.True(1); }
inline unsigned int NRadEngine::CShadowParams::AutoFitCascadesXY() const { return flags.True(2); }
