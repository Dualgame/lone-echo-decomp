#pragma once

#include "game/r14/r14components/cr14powercs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimplekeytable.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ccylinder.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/cquantizer.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RadiationCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { namespace NRadGame {
struct SR14RadiationCD {
public:
    struct SProperties;
    struct SPropertyCylinderCapD;
    struct SPropertyCylinderFuncD;
    struct SPropertyLineCapD;
    struct SPropertyLineFuncD;
    struct SPropertySphereCapD;
    struct SPropertySphereFuncD;
    struct SPropertyFlatCapD;
    struct SPropertyFlatFuncD;
    struct SPropertyRegionCylinderD;
    struct SPropertyRegionBoxD;
    struct SPropertyRegionSphereD;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD) == 1, "sizeof NRadEngine::NRadGame::SR14RadiationCD");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD {
public:
    ::NRadEngine::CSphere sphere;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD) == 16, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD, sphere) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD::sphere");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD {
public:
    ::NRadEngine::COBB box;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD) == 40, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD, box) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD::box");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD {
public:
    ::NRadEngine::COBB boundingbox;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD) == 40, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD, boundingbox) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD::boundingbox");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD {
    static const unsigned __int64 kDataVersion;
    float gyps;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CAssetName powerquantizername;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD) == 16, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD, gyps) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD::gyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD, powerquantizername) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD::powerquantizername");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD {
    static const unsigned __int64 kDataVersion;
    unsigned int global;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 captype;
    ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD flatdata;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD) == 32, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD, global) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD::global");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD, captype) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD::captype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD, flatdata) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD::flatdata");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSphere sphere;
    float centergyps;
    float surfacegyps;
    float centeroffset;
    float surfaceoffset;
    ::NRadEngine::CAssetName radiuspowerquantizername;
    ::NRadEngine::CAssetName centerpowerquantizername;
    ::NRadEngine::CAssetName surfacepowerquantizername;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD) == 56, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, sphere) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::sphere");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, centergyps) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::centergyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, surfacegyps) == 20, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::surfacegyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, centeroffset) == 24, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::centeroffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, surfaceoffset) == 28, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::surfaceoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, radiuspowerquantizername) == 32, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::radiuspowerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, centerpowerquantizername) == 40, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::centerpowerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD, surfacepowerquantizername) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD::surfacepowerquantizername");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD {
    static const unsigned __int64 kDataVersion;
    unsigned int global;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 captype;
    ::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD spheredata;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD) == 72, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD, global) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD::global");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD, captype) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD::captype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD, spheredata) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD::spheredata");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::C3Vector p1;
    ::NRadEngine::C3Vector p2;
    float p1gyps;
    float p2gyps;
    float p1offset;
    float p2offset;
    ::NRadEngine::CAssetName lengthpowerquantizername;
    ::NRadEngine::CAssetName p1powerquantizername;
    ::NRadEngine::CAssetName p2powerquantizername;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD) == 64, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p1) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p2) == 12, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p2");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p1gyps) == 24, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p1gyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p2gyps) == 28, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p2gyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p1offset) == 32, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p1offset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p2offset) == 36, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p2offset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, lengthpowerquantizername) == 40, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::lengthpowerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p1powerquantizername) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p1powerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD, p2powerquantizername) == 56, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD::p2powerquantizername");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD {
    static const unsigned __int64 kDataVersion;
    unsigned int global;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 captype;
    ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD linedata;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD) == 80, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD, global) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD::global");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD, captype) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD::captype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD, linedata) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD::linedata");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::COBB boundingbox;
    float centergyps;
    float surfacegyps;
    float centeroffset;
    float surfaceoffset;
    ::NRadEngine::CAssetName radiuspowerquantizername;
    ::NRadEngine::CAssetName centerpowerquantizername;
    ::NRadEngine::CAssetName surfacepowerquantizername;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD) == 80, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, boundingbox) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::boundingbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, centergyps) == 40, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::centergyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, surfacegyps) == 44, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::surfacegyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, centeroffset) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::centeroffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, surfaceoffset) == 52, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::surfaceoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, radiuspowerquantizername) == 56, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::radiuspowerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, centerpowerquantizername) == 64, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::centerpowerquantizername");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD, surfacepowerquantizername) == 72, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD::surfacepowerquantizername");
struct NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD {
    static const unsigned __int64 kDataVersion;
    unsigned int global;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 captype;
    ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD cylinderdata;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD) == 96, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD, global) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD::global");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD, pad_) == 4, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD, captype) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD::captype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD, cylinderdata) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD::cylinderdata");
struct NRadEngine::NRadGame::SR14RadiationCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionSphereD> regionspheres;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionBoxD> regionboxes;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyRegionCylinderD> regioncylinders;
    ::NRadEngine::CncaConnection targetactor;
    ::NRadEngine::CSymbol64 targetcomponent;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD> flatfuncs;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD> spherefuncs;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD> linefuncs;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD> cylinderfuncs;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD> flatcaps;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD> spherecaps;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD> linecaps;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD> cylindercaps;
    SProperties() : targetcomponent(::NRadEngine::CSymbol64((__int64)-1)) {}
    unsigned int DefaultActive() const;
    unsigned int TreatRegionBoxAsCylinder() const;
    unsigned int MovesWithActor() const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties) == 672, "sizeof NRadEngine::NRadGame::SR14RadiationCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, regionspheres) == 32, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::regionspheres");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, regionboxes) == 88, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::regionboxes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, regioncylinders) == 144, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::regioncylinders");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, targetactor) == 200, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::targetactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, targetcomponent) == 216, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::targetcomponent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, flatfuncs) == 224, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::flatfuncs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, spherefuncs) == 280, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::spherefuncs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, linefuncs) == 336, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::linefuncs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, cylinderfuncs) == 392, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::cylinderfuncs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, flatcaps) == 448, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::flatcaps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, spherecaps) == 504, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::spherecaps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, linecaps) == 560, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::linecaps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationCD::SProperties, cylindercaps) == 616, "offsetof NRadEngine::NRadGame::SR14RadiationCD::SProperties::cylindercaps");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationCS : public ::NRadEngine::CComponentSystem {
public:
    struct SCylinderCap;
    struct SRadiationFuncOwner;
    struct SCylinderFunc;
    struct SFlatCap;
    struct SFlatFunc;
    struct SLineCap;
    struct SLineFunc;
    struct SSphereCap;
    struct SSphereFunc;
    struct SRadiationRegion {
    public:
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::SCompactPoolHandle transformhandle;
        unsigned __int64 dataidx;
        ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> powertarget;
        float scalingfactor;
        ::NRadEngine::SPad<4> pad_;
        unsigned int Active() const;
        void SetActive(unsigned int);
        unsigned int DefaultActive() const;
        void SetDefaultActive(unsigned int);
        unsigned int MovesWithActor() const;
        void SetMovesWithActor(unsigned int);
    };
    struct SRadiationFuncOwner {
    public:
        ::NRadEngine::SCompactPoolHandle regionhandle;
        ::NRadEngine::SPad<4> pad_;
        unsigned __int64 id;
        SRadiationFuncOwner();
        SRadiationFuncOwner(::NRadEngine::SCompactPoolHandle, unsigned __int64);
        static __int64 Compare(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &);
        unsigned int operator==(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
        unsigned int operator!=(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
        unsigned int operator>(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
        unsigned int operator>=(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
        unsigned int operator<(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
        unsigned int operator<=(const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner &) const;
    };
    struct SFlatFunc {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD * data;
        ::NRadEngine::CQuantizer powerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatFuncD &);
    };
    struct SSphereFunc {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD * data;
        ::NRadEngine::CQuantizer radiuspowerquantizer;
        ::NRadEngine::CQuantizer centerpowerquantizer;
        ::NRadEngine::CQuantizer surfacepowerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereFuncD &);
    };
    struct SLineFunc {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD * data;
        ::NRadEngine::CQuantizer lengthpowerquantizer;
        ::NRadEngine::CQuantizer p1powerquantizer;
        ::NRadEngine::CQuantizer p2powerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineFuncD &);
    };
    struct SCylinderFunc {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD * data;
        ::NRadEngine::CCylinder cylinder;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CQuantizer radiuspowerquantizer;
        ::NRadEngine::CQuantizer centerpowerquantizer;
        ::NRadEngine::CQuantizer surfacepowerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderFuncD &);
    };
    struct SFlatCap {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD * data;
        ::NRadEngine::CQuantizer powerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyFlatCapD &);
    };
    struct SSphereCap {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD * data;
        ::NRadEngine::CQuantizer radiuspowerquantizer;
        ::NRadEngine::CQuantizer centerpowerquantizer;
        ::NRadEngine::CQuantizer surfacepowerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertySphereCapD &);
    };
    struct SLineCap {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD * data;
        ::NRadEngine::CQuantizer lengthpowerquantizer;
        ::NRadEngine::CQuantizer p1powerquantizer;
        ::NRadEngine::CQuantizer p2powerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyLineCapD &);
    };
    struct SCylinderCap {
    public:
        const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD * data;
        ::NRadEngine::CCylinder cylinder;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CQuantizer radiuspowerquantizer;
        ::NRadEngine::CQuantizer centerpowerquantizer;
        ::NRadEngine::CQuantizer surfacepowerquantizer;
        static int InitFromData(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap &, const ::NRadEngine::NRadGame::SR14RadiationCD::SPropertyCylinderCapD &);
    };
    template <class T> class CRadiationPool : public CCompactPool<T, SRadiationFuncOwner> {
    public:
    };
    struct SRegionSphere {
    public:
        ::NRadEngine::CSphere sphere;
        ::NRadEngine::SCompactPoolHandle region;
    };
    struct SRegionBox {
    public:
        ::NRadEngine::COBB box;
        ::NRadEngine::SCompactPoolHandle region;
    };
    struct SRegionCylinder {
    public:
        ::NRadEngine::CCylinder cylinder;
        ::NRadEngine::SCompactPoolHandle region;
    };
    struct SGyPsAtPointResult;
    struct MT;
    struct SCap;
    struct SRegionCylinder;
    struct SRegionBox;
    struct SRegionSphere;
    struct SCylinderCap;
    struct SLineCap;
    struct SSphereCap;
    struct SFlatCap;
    struct SCylinderFunc;
    struct SLineFunc;
    struct SSphereFunc;
    struct SFlatFunc;
    struct SRadiationFuncOwner;
    struct SRadiationRegion;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion,::NRadEngine::SComponentID> regions;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere> regionspheres;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationCS::SRegionBox> regionboxes;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder> regioncylinders;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc> flats;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc> spheres;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc> lines;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc> cylinders;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap> flatcaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap> spherecaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineCap> linecaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap> cylindercaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap> globalflatcaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap> globalspherecaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineCap> globallinecaps;
    ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap> globalcylindercaps;
protected:
    float PowerQuantizerInterp(float, float, float, const ::NRadEngine::CQuantizer &, const ::NRadEngine::CQuantizer &, const ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> &) const;
    unsigned int Eval(const ::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int Eval(const ::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int Eval(const ::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int Eval(const ::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int EvalCap(const ::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int EvalCap(const ::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int EvalCap(const ::NRadEngine::NRadGame::CR14RadiationCS::SLineCap &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
    unsigned int EvalCap(const ::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap &, const ::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, const ::NRadEngine::C3Vector &, float &) const;
public:
    ::NRadEngine::CTransformCS::MT * transformcs;
    unsigned __int64 falloffdisabledcount;
protected:
    void ComputePointToRegionMap(const ::NRadEngine::C3Vector &, ::NRadEngine::CSimpleTable<unsigned int> &) const;
    void EnableRadiation(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion &, unsigned int);
public:
    void EnableRadiation(::NRadEngine::SCompactPoolHandle, unsigned int);
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14RadiationCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RadiationCS * GetST();
    const ::NRadEngine::NRadGame::CR14RadiationCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationCS *> &);
    ::NRadEngine::NRadGame::CR14RadiationCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RadiationCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RadiationCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RadiationCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RadiationCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RadiationCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RadiationCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RadiationCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RadiationCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RadiationCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RadiationCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14RadiationCD>(*(CTableXT<SR14RadiationCD::SProperties> *)dest, destactor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RadiationCD>(*(CTableXT<SR14RadiationCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationCD::SProperties> * p) { datatable = p; }
    CR14RadiationCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RadiationCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    void Render();
    static unsigned __int64 GlobalMaxRegionCount(const ::NRadEngine::CncaGameSpace::MT *);
    unsigned __int64 RegionCount() const;
    static float GlobalGyPsAtPoint(const ::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::C3Vector, ::NRadEngine::CSimpleTable<unsigned int> *, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> *, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> *, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> *);
    ::NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult GyPsAtPoint(::NRadEngine::C3Vector, ::NRadEngine::CSimpleTable<unsigned int> &, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &) const;
    unsigned int HasRadiation(::NRadEngine::SActor, ::NRadEngine::CSymbol64) const;
    unsigned int RegionEnabled(::NRadEngine::SCompactPoolHandle) const;
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return RegionEnabled(hcomp); }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return regions.IsValidHandle(h); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const {
        if (name == kEmptySymbol)
            name = Identity();
        return regions.HandleFromOwner(SComponentID(actor, name));
    }
    void SetScalingFactor(::NRadEngine::SCompactPoolHandle, float);
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory) { EnableRadiation(hcomp, 1); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory) { EnableRadiation(hcomp, 0); }
    void DeferredEnableComponent(SCompactPoolHandle h, EComponentEnableCategory category) {
        CDeferredMethodQueue::SFunctor2<void, CR14RadiationCS, SCompactPoolHandle, EComponentEnableCategory>::QueueMethod(__MethodQueue(), this, static_cast<void (CR14RadiationCS::*)(SCompactPoolHandle, EComponentEnableCategory)>(&CComponentSystem::EnableComponent), h, category);
    }
    void DeferredDisableComponent(SCompactPoolHandle h, EComponentEnableCategory category) {
        CDeferredMethodQueue::SFunctor2<void, CR14RadiationCS, SCompactPoolHandle, EComponentEnableCategory>::QueueMethod(__MethodQueue(), this, static_cast<void (CR14RadiationCS::*)(SCompactPoolHandle, EComponentEnableCategory)>(&CComponentSystem::DisableComponent), h, category);
    }
    void DeferredSetScalingFactor(::NRadEngine::SCompactPoolHandle, float);
protected:
    template <class T0> void EvalPerActor(::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &, const ::NRadEngine::CSimpleTable<unsigned int> &, const ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<T0> &, ::NRadEngine::C3Vector) const;
    template <class T0> void EvalCapsPerActor(::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &, ::NRadEngine::CSimpleKeyTable<float,::NRadEngine::CSimpleTable,::NRadEngine::SActor> &, const ::NRadEngine::CSimpleTable<unsigned int> &, const ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<T0> &, ::NRadEngine::C3Vector) const;
    template <class T0> ::NRadEngine::NRadGame::CR14RadiationCS::SCap EvalCapsGlobal(const ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<T0> &, const ::NRadEngine::CSimpleTable<unsigned int> &, ::NRadEngine::C3Vector, ::NRadEngine::NRadGame::CR14RadiationCS::SCap) const;
    template <class T0, class T1> int InitializeFuncs(const ::NRadEngine::SCompactPoolHandle &, ::NRadEngine::CCompactPool<T1,::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner> &, const ::NRadEngine::CTable<T0> &);
    template <class T0, class T1> int InitializeCaps(const ::NRadEngine::SCompactPoolHandle &, ::NRadEngine::CCompactPool<T1,::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner> &, ::NRadEngine::CCompactPool<T1,::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner> &, const ::NRadEngine::CTable<T0> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineCap>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineCap>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc>) == 112, "sizeof ::NRadEngine::NRadGame::CR14RadiationCS::CRadiationPool<::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc>");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS) == 1816, "sizeof NRadEngine::NRadGame::CR14RadiationCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14RadiationCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, regions) == 176, "offsetof NRadEngine::NRadGame::CR14RadiationCS::regions");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, regionspheres) == 288, "offsetof NRadEngine::NRadGame::CR14RadiationCS::regionspheres");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, regionboxes) == 344, "offsetof NRadEngine::NRadGame::CR14RadiationCS::regionboxes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, regioncylinders) == 400, "offsetof NRadEngine::NRadGame::CR14RadiationCS::regioncylinders");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, flats) == 456, "offsetof NRadEngine::NRadGame::CR14RadiationCS::flats");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, spheres) == 568, "offsetof NRadEngine::NRadGame::CR14RadiationCS::spheres");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, lines) == 680, "offsetof NRadEngine::NRadGame::CR14RadiationCS::lines");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, cylinders) == 792, "offsetof NRadEngine::NRadGame::CR14RadiationCS::cylinders");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, flatcaps) == 904, "offsetof NRadEngine::NRadGame::CR14RadiationCS::flatcaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, spherecaps) == 1016, "offsetof NRadEngine::NRadGame::CR14RadiationCS::spherecaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, linecaps) == 1128, "offsetof NRadEngine::NRadGame::CR14RadiationCS::linecaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, cylindercaps) == 1240, "offsetof NRadEngine::NRadGame::CR14RadiationCS::cylindercaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, globalflatcaps) == 1352, "offsetof NRadEngine::NRadGame::CR14RadiationCS::globalflatcaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, globalspherecaps) == 1464, "offsetof NRadEngine::NRadGame::CR14RadiationCS::globalspherecaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, globallinecaps) == 1576, "offsetof NRadEngine::NRadGame::CR14RadiationCS::globallinecaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, globalcylindercaps) == 1688, "offsetof NRadEngine::NRadGame::CR14RadiationCS::globalcylindercaps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, transformcs) == 1800, "offsetof NRadEngine::NRadGame::CR14RadiationCS::transformcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS, falloffdisabledcount) == 1808, "offsetof NRadEngine::NRadGame::CR14RadiationCS::falloffdisabledcount");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion) == 72, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, flags) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, transformhandle) == 4, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::transformhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, dataidx) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, powertarget) == 16, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::powertarget");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, scalingfactor) == 64, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::scalingfactor");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion, pad_) == 68, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::pad_");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner) == 16, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner, regionhandle) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner::regionhandle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner, id) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRadiationFuncOwner::id");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc) == 80, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc, powerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SFlatFunc::powerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc) == 224, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc, radiuspowerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc::radiuspowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc, centerpowerquantizer) == 80, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc::centerpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc, surfacepowerquantizer) == 152, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereFunc::surfacepowerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc) == 224, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SLineFunc");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineFunc::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc, lengthpowerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineFunc::lengthpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc, p1powerquantizer) == 80, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineFunc::p1powerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineFunc, p2powerquantizer) == 152, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineFunc::p2powerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc) == 256, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, cylinder) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::cylinder");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, pad_) == 36, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, radiuspowerquantizer) == 40, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::radiuspowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, centerpowerquantizer) == 112, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::centerpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc, surfacepowerquantizer) == 184, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderFunc::surfacepowerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap) == 80, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SFlatCap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SFlatCap::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SFlatCap, powerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SFlatCap::powerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap) == 224, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SSphereCap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereCap::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap, radiuspowerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereCap::radiuspowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap, centerpowerquantizer) == 80, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereCap::centerpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SSphereCap, surfacepowerquantizer) == 152, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SSphereCap::surfacepowerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap) == 224, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SLineCap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineCap::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap, lengthpowerquantizer) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineCap::lengthpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap, p1powerquantizer) == 80, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineCap::p1powerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SLineCap, p2powerquantizer) == 152, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SLineCap::p2powerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap) == 256, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, data) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, cylinder) == 8, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::cylinder");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, pad_) == 36, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, radiuspowerquantizer) == 40, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::radiuspowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, centerpowerquantizer) == 112, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::centerpowerquantizer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap, surfacepowerquantizer) == 184, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCylinderCap::surfacepowerquantizer");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere) == 20, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere, sphere) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere::sphere");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere, region) == 16, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionSphere::region");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionBox) == 44, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SRegionBox");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionBox, box) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionBox::box");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionBox, region) == 40, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionBox::region");
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder) == 32, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder, cylinder) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder::cylinder");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder, region) == 28, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SRegionCylinder::region");
struct NRadEngine::NRadGame::CR14RadiationCS::SCap {
public:
    float absolutecap;
    float multiplicationfactor;
    SCap();
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SCap) == 8, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SCap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCap, absolutecap) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCap::absolutecap");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SCap, multiplicationfactor) == 4, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SCap::multiplicationfactor");
struct NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult {
public:
    float gyps;
    ::NRadEngine::NRadGame::CR14RadiationCS::SCap globalcap;
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult) == 12, "sizeof NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult, gyps) == 0, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult::gyps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult, globalcap) == 4, "offsetof NRadEngine::NRadGame::CR14RadiationCS::SGyPsAtPointResult::globalcap");
struct NRadEngine::NRadGame::CR14RadiationCS::MT : public ::NRadEngine::NRadGame::CR14RadiationCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationCS::MT) == 1816, "sizeof NRadEngine::NRadGame::CR14RadiationCS::MT");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyFlatFuncD::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(gyps);
    RAD_INSPECT(pad_);
    RAD_INSPECT_AS(powerquantizername, "PowerQuantizer");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertySphereFuncD::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(sphere);
    RAD_INSPECT(centergyps);
    RAD_INSPECT_AS(surfacegyps, "EdgeGyPs");
    RAD_INSPECT(centeroffset);
    RAD_INSPECT_AS(surfaceoffset, "EdgeOffset");
    RAD_INSPECT_AS(radiuspowerquantizername, "RadiusPowerQuantizer");
    RAD_INSPECT_AS(centerpowerquantizername, "CenterPowerQuantizer");
    RAD_INSPECT_AS(surfacepowerquantizername, "EdgePowerQuantizer");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyLineFuncD::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(p1);
    RAD_INSPECT(p2);
    RAD_INSPECT(p1gyps);
    RAD_INSPECT(p2gyps);
    RAD_INSPECT(p1offset);
    RAD_INSPECT(p2offset);
    RAD_INSPECT_AS(lengthpowerquantizername, "LengthPowerQuantizer");
    RAD_INSPECT_AS(p1powerquantizername, "P1PowerQuantizer");
    RAD_INSPECT_AS(p2powerquantizername, "P2PowerQuantizer");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyCylinderFuncD::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(boundingbox);
    RAD_INSPECT(centergyps);
    RAD_INSPECT_AS(surfacegyps, "EdgeGyPs");
    RAD_INSPECT(centeroffset);
    RAD_INSPECT(surfaceoffset);
    RAD_INSPECT_AS(radiuspowerquantizername, "RadiusPowerQuantizer");
    RAD_INSPECT_AS(centerpowerquantizername, "CenterPowerQuantizer");
    RAD_INSPECT_AS(surfacepowerquantizername, "EdgePowerQuantizer");
    return 0;
}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyRegionSphereD::Inspect(I &inspector) {
    RAD_INSPECT(sphere);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyRegionBoxD::Inspect(I &inspector) {
    RAD_INSPECT(box);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyRegionCylinderD::Inspect(I &inspector) {
    RAD_INSPECT(boundingbox);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyFlatCapD::Inspect(I &inspector) {
    RAD_INSPECT(global);
    RAD_INSPECT(pad_);
    RAD_INSPECT(captype);
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, flatdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertySphereCapD::Inspect(I &inspector) {
    RAD_INSPECT(global);
    RAD_INSPECT(pad_);
    RAD_INSPECT(captype);
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, spheredata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyLineCapD::Inspect(I &inspector) {
    RAD_INSPECT(global);
    RAD_INSPECT(pad_);
    RAD_INSPECT(captype);
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, linedata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SPropertyCylinderCapD::Inspect(I &inspector) {
    RAD_INSPECT(global);
    RAD_INSPECT(pad_);
    RAD_INSPECT(captype);
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, cylinderdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_TABLE(regionspheres, "regionspheres");
    RAD_INSPECT_TABLE(regionboxes, "regionboxes");
    RAD_INSPECT_TABLE(regioncylinders, "regioncylinders");
    RAD_INSPECT(targetactor);
    RAD_INSPECT(targetcomponent);
    RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "MovesWithActor");
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "DefaultActive");
    RAD_INSPECT_TABLE(flatfuncs, "flatfuncs");
    RAD_INSPECT_TABLE(spherefuncs, "spherefuncs");
    RAD_INSPECT_TABLE(linefuncs, "linefuncs");
    RAD_INSPECT_TABLE(cylinderfuncs, "cylinderfuncs");
    RAD_INSPECT_TABLE(flatcaps, "flatcaps");
    RAD_INSPECT_TABLE(spherecaps, "spherecaps");
    RAD_INSPECT_TABLE(linecaps, "linecaps");
    RAD_INSPECT_TABLE(cylindercaps, "cylindercaps");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "essentials/utils.h"
namespace NRadEngine { namespace NRadGame {
inline CR14RadiationCS::SRadiationFuncOwner::SRadiationFuncOwner() { regionhandle = SCompactPoolHandle(); }
inline CR14RadiationCS::SRadiationFuncOwner::SRadiationFuncOwner(SCompactPoolHandle regionhandle_, unsigned __int64 id_) { regionhandle = regionhandle_; id = id_; }
inline __int64 CR14RadiationCS::SRadiationFuncOwner::Compare(const SRadiationFuncOwner &a, const SRadiationFuncOwner &b) {
    __int64 ret = CompareSimpleTypes<SCompactPoolHandle, SCompactPoolHandle>::Compare(a.regionhandle, b.regionhandle);
    if (ret == 0)
        ret = CompareSimpleTypes<unsigned __int64, unsigned __int64>::Compare(a.id, b.id);
    return ret;
}
inline unsigned int CR14RadiationCS::SRadiationFuncOwner::operator>(const SRadiationFuncOwner &o) const { return Compare(*this, o) > 0; }
inline unsigned int CR14RadiationCS::SRadiationFuncOwner::operator>=(const SRadiationFuncOwner &o) const { return Compare(*this, o) >= 0; }
inline unsigned int CR14RadiationCS::SRadiationFuncOwner::operator<(const SRadiationFuncOwner &o) const { return Compare(*this, o) < 0; }
inline unsigned int CR14RadiationCS::SRadiationFuncOwner::operator<=(const SRadiationFuncOwner &o) const { return Compare(*this, o) <= 0; }
}}

#include "engine/libs/error/errormacros.h"
#include <float.h>
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14RadiationCD::SProperties::DefaultActive() const { return flags.True(2); }
inline unsigned int SR14RadiationCD::SProperties::MovesWithActor() const { return flags.True(8); }

static void StorePerActorGyps(CSimpleKeyTable<float, CSimpleTable, SActor> &table, SActor actor, float value, float (*combine)(float, float))
{
    unsigned __int64 idx;
    if (!table.FindKey(actor, idx)) {
        table.AddKeySorted(actor, value);
    } else {
        float oldvalue = table[idx].Value();
        float newvalue = combine(value, oldvalue);
        table[idx].SetValue(newvalue);
    }
}

template <class T0, class T1> int CR14RadiationCS::InitializeFuncs(const SCompactPoolHandle &regionhandle, CCompactPool<T1, SRadiationFuncOwner> &funcs, const CTable<T0> &data)
{
    for (unsigned __int64 i = 0, used = data.Used(); i < used; ++i) {
        const T0 &funcdata = data[i];
        SRadiationFuncOwner owner(regionhandle, i);
        T1 func;
        if (OutputError(T1::InitFromData(func, funcdata), NWriteLog::eError) == 0)
            funcs.Get(funcs.Create(owner)) = func;
    }
    return 0;
}

template <class T0, class T1> int CR14RadiationCS::InitializeCaps(const SCompactPoolHandle &regionhandle, CCompactPool<T1, SRadiationFuncOwner> &caps, CCompactPool<T1, SRadiationFuncOwner> &globalcaps, const CTable<T0> &data)
{
    for (unsigned __int64 i = 0, used = data.Used(); i < used; ++i) {
        const T0 &capdata = data[i];
        SRadiationFuncOwner owner(regionhandle, i);
        T1 cap;
        if (OutputError(T1::InitFromData(cap, capdata), NWriteLog::eError) == 0) {
            if (capdata.global)
                globalcaps.Get(globalcaps.Create(owner)) = cap;
            else
                caps.Get(caps.Create(owner)) = cap;
        }
    }
    return 0;
}

template <class T0> void CR14RadiationCS::EvalPerActor(CSimpleKeyTable<float, CSimpleTable, SActor> &actorgyps, const CSimpleTable<unsigned int> &regionaffectspoint, const CRadiationPool<T0> &funcs, C3Vector pos) const
{
    for (unsigned __int64 idx = 0; idx < funcs.numitems; ++idx) {
        const T0 &func = funcs.entries[idx];
        const SRadiationFuncOwner &owner = funcs.owners[idx];
        const unsigned short regionidx = owner.regionhandle.index;
        if (!regions.IsValidHandle(owner.regionhandle) || !regionaffectspoint[regionidx])
            continue;
        const SRadiationRegion &region = regions.entries[regionidx];
        float gyps = 0.0f;
        if (Eval(func, region, pos, gyps)) {
            const SActor actor = regions.owners[regionidx].actor;
            StorePerActorGyps(actorgyps, actor, gyps, &CMath::Max);
        }
    }
}

template <class T0> void CR14RadiationCS::EvalCapsPerActor(CSimpleKeyTable<float, CSimpleTable, SActor> &actorgypscap, CSimpleKeyTable<float, CSimpleTable, SActor> &actorgypsmult, const CSimpleTable<unsigned int> &regionaffectspoint, const CRadiationPool<T0> &funcs, C3Vector pos) const
{
    for (unsigned __int64 idx = 0; idx < funcs.numitems; ++idx) {
        const T0 &func = funcs.entries[idx];
        const SRadiationFuncOwner &owner = funcs.owners[idx];
        const unsigned short regionidx = owner.regionhandle.index;
        if (!regions.IsValidHandle(owner.regionhandle) || !regionaffectspoint[regionidx])
            continue;
        const SRadiationRegion &region = regions.entries[regionidx];
        float cap = FLT_MAX;
        if (EvalCap(func, region, pos, cap)) {
            const SActor actor = regions.owners[regionidx].actor;
            if (func.data->captype == 0)
                StorePerActorGyps(actorgypscap, actor, cap, &CMath::Min);
            else if (func.data->captype == 1)
                StorePerActorGyps(actorgypsmult, actor, cap, &CMath::Min);
        }
    }
}

template <class T0> CR14RadiationCS::SCap CR14RadiationCS::EvalCapsGlobal(const CRadiationPool<T0> &funcs, const CSimpleTable<unsigned int> &regionaffectspoint, C3Vector pos, SCap initialval) const
{
    SCap result = initialval;
    for (unsigned __int64 idx = 0; idx < funcs.numitems; ++idx) {
        const T0 &func = funcs.entries[idx];
        const SRadiationFuncOwner &owner = funcs.owners[idx];
        const unsigned short regionidx = owner.regionhandle.index;
        if (!regions.IsValidHandle(owner.regionhandle) || !regionaffectspoint[regionidx])
            continue;
        const SRadiationRegion &region = regions.entries[regionidx];
        float cap = FLT_MAX;
        if (EvalCap(func, region, pos, cap)) {
            if (func.data->captype == 0)
                result.absolutecap = CMath::Min(result.absolutecap, cap);
            else if (func.data->captype == 1)
                result.multiplicationfactor = CMath::Min(result.multiplicationfactor, cap);
        }
    }
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14RadiationCS::RegionEnabled(SCompactPoolHandle hcomp) const { return regions.Get(hcomp).Active(); }
inline void CR14RadiationCS::EnableRadiation(SCompactPoolHandle hcomp, unsigned int enable) {
    if (regions.IsValidHandle(hcomp)) {
        SRadiationRegion &region = regions.Get(hcomp);
        EnableRadiation(region, enable);
    }
}
inline void CR14RadiationCS::SetScalingFactor(SCompactPoolHandle hcomp, float scalingfactor) { regions.Get(hcomp).scalingfactor = scalingfactor; }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14RadiationCS::SCap::SCap() : absolutecap(3.402823466e+38f), multiplicationfactor(1.0f) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::Active() const { return flags.True(1); }
inline unsigned int NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::MovesWithActor() const { return flags.True(4); }
inline void NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::SetActive(unsigned int a0) { flags.SetTo(1, a0); }
inline void NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::SetDefaultActive(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::NRadGame::CR14RadiationCS::SRadiationRegion::SetMovesWithActor(unsigned int a0) { flags.SetTo(4, a0); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RadiationCD::SProperties::ComponentType() { return RAD_SYM("R14Radiation"); }
