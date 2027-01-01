#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphgeo.h"
#include <stddef.h>
namespace NRadEngine { struct SPhBodyData; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { enum EPhPartsMode : int; }
namespace NRadEngine { struct SPhJointData; }
namespace NRadEngine { struct SPhClusterData; }
namespace NRadEngine { struct SPhBodyPackage; }
namespace NRadEngine { struct SPhEventData; }
namespace NRadEngine { struct SPhScriptData; }
namespace NRadEngine { class CAssetID; }
namespace NRadEngine { struct SPhEventShapeData; }
namespace NRadEngine { struct SPhSkeletonData; }
namespace NRadEngine { struct SPhPinConstraintData; }
namespace NRadEngine { struct SPhCompoundData; }
namespace NRadEngine { struct SPhForceFieldData; }
namespace NRadEngine { class CPhData; }
namespace NRadEngine { struct SPhZoneData; }
namespace NRadEngine {
enum EPhPartsMode : int { ePhPartsAbsolute = 0, ePhPartsPosFrameRelative = 1, ePhPartsCOMFrameRelative = 2, ePhPartsDeformation = 3, ePhPartsInvalid = 4 };
}
namespace NRadEngine {
struct SPhBodyData {
    enum EInterfereMode : int { ePosition = 0, eBoundingBox = 1, eBoundingSphere = 2, eParticles = 3, eInterfereShift = 0, eInterfereMask = 3 };
    enum EDistMode : int { eDistModeDefault = 0, eDistModePushOnly = 1, eDistModePullOnly = 2, eDistModeShift = 30, eDistModeMask = 3 };
    ::NRadEngine::CPhGeo geo;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 fx;
    ::NRadEngine::C33Matrix it;
    ::NRadEngine::C33Matrix iit;
    float thickness;
    unsigned int residx;
    unsigned int bodyxformidx;
    unsigned int partxformidx;
    unsigned int bonecount;
    ::NRadEngine::CSoundSymbol physicsmaterial;
    ::NRadEngine::CFlagsT<unsigned int,1> flags0;
    ::NRadEngine::CFlagsT<unsigned int,1> flags1;
    ::NRadEngine::CFlagsT<unsigned int,1> flags2;
    float priority;
    float timescale;
    float ksubstep;
    ::NRadEngine::CFlagsT<unsigned int,1> bodytype;
    ::NRadEngine::CFlagsT<unsigned int,1> collmask;
    ::NRadEngine::CFlagsT<unsigned int,1> fricmask;
    ::NRadEngine::CFlagsT<unsigned int,1> eventmask;
    unsigned int bodyset;
    ::NRadEngine::CFlagsT<unsigned int,1> bsettype;
    ::NRadEngine::CFlagsT<unsigned int,1> bsetmask;
    float mass;
    float imass;
    float bounciness;
    float density;
    float kforcefield;
    float kmomentum;
    float rigidcol;
    float rigidimp;
    float compimp;
    float impk;
    float fork;
    unsigned int rigiditers;
    float ldamp;
    float rdamp;
    float ddamp;
    float scdamp;
    float dcdamp;
    float sfric;
    float dfric;
    float ffric;
    float motiont;
    unsigned int motiond;
    float sleept;
    unsigned int sleepd;
    unsigned int maxvisdelay;
    float airresist;
    float airfrict;
    float accmul;
    float avrecov;
    float avrecovmax;
    float maxsweptdist;
    float maxexpfactor;
    float impactvel;
    unsigned int impactdel;
    float visiblerange;
    float weakstrain;
    float earlystrain;
    float tetraradedge;
    float tetramaxvol;
    float compoundloadp;
    float compoundthreshold;
    float compoundmin;
    float compoundlim;
    float deformlow;
    float deformhigh;
    float deformmax;
    float deformsmooth;
    unsigned int deformiters;
    float warprecovery;
    unsigned int itershape;
    unsigned int iterdist;
    unsigned int iterlongrange;
    unsigned int iterpin;
    unsigned int iterskin;
    unsigned int iterselfcoll;
    unsigned int iterselfcollsub;
    unsigned int iterpress;
    unsigned int itertetras;
    unsigned int iterfields;
    unsigned int subiterfields;
    float kextrigid;
    float kintrigid;
    float kpolarize;
    float kselfcoll;
    float selfcollradius;
    float selfcollfric;
    unsigned int selfcollmax;
    float kpressure;
    float pressvol;
    float presscvg;
    float kshape;
    float kbend;
    float kextern;
    float kfem;
    float kjoint;
    float kpin;
    float kskin;
    float kfieldcoll;
    float kfieldedge;
    float stretchpct;
    float compresspct;
    float kdistlongrange;
    unsigned int longrangepp;
    float skindist;
    float skindamp;
    float lodnear;
    float lodfar;
    ::NRadEngine::CSymbol64 skinradcl;
    ::NRadEngine::CSymbol64 skindampcl;
    ::NRadEngine::CSymbol64 skinbackcl;
    ::NRadEngine::CSymbol64 skinfrontcl;
    unsigned int iters;
    ::NRadEngine::SPad<4> pad_;
    enum EVisColors : int { eDynamicFillColor = 0, eStaticFillColor = 1, eDynamicPartsColor = 2, eStaticPartsColor = 3, eDynamicEdgesColor = 4, eStaticEdgesColor = 5, eDynamicConvEdgesColor = 6, eStaticConvEdgesColor = 7, eDynamicTextColor = 8, eStaticTextColor = 9, eCOMPartsColor = 10, ePositionPartsColor = 11, eBoundsColor = 12, eVelocitiesColor = 13, eEffectMovingFillColor = 14, eEffectStillFillColor = 15, eVisColorsCount = 16 };
    ::NRadEngine::C4Vector vcols[16];
    SPhBodyData();
    void CloneFrom(const ::NRadEngine::SPhBodyData &);
    void Reset();
    unsigned int Touched() const;
    void Touch();
    void ClearTouched();
    ::NRadEngine::SPhBodyData::EInterfereMode InterfereMode() const;
    void SetInterfereMode(::NRadEngine::SPhBodyData::EInterfereMode);
    ::NRadEngine::SPhBodyData::EDistMode DistMode() const;
    void SetDistMode(::NRadEngine::SPhBodyData::EDistMode);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    ::NRadEngine::CSymbol64 MatFXName(::NRadEngine::CPhSamplePoint, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> *) const;
    unsigned __int64 MemoryUsage() const;
    void ComputeSkinningTransforms(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &, const ::NRadEngine::C34Matrix *, const ::NRadEngine::C3Vector *, ::NRadEngine::EPhPartsMode, float) const;
};
}
static_assert(sizeof(::NRadEngine::SPhBodyData) == 832, "sizeof NRadEngine::SPhBodyData");
static_assert(offsetof(::NRadEngine::SPhBodyData, geo) == 0, "offsetof NRadEngine::SPhBodyData::geo");
static_assert(offsetof(::NRadEngine::SPhBodyData, name) == 24, "offsetof NRadEngine::SPhBodyData::name");
static_assert(offsetof(::NRadEngine::SPhBodyData, fx) == 32, "offsetof NRadEngine::SPhBodyData::fx");
static_assert(offsetof(::NRadEngine::SPhBodyData, it) == 40, "offsetof NRadEngine::SPhBodyData::it");
static_assert(offsetof(::NRadEngine::SPhBodyData, iit) == 76, "offsetof NRadEngine::SPhBodyData::iit");
static_assert(offsetof(::NRadEngine::SPhBodyData, thickness) == 112, "offsetof NRadEngine::SPhBodyData::thickness");
static_assert(offsetof(::NRadEngine::SPhBodyData, residx) == 116, "offsetof NRadEngine::SPhBodyData::residx");
static_assert(offsetof(::NRadEngine::SPhBodyData, bodyxformidx) == 120, "offsetof NRadEngine::SPhBodyData::bodyxformidx");
static_assert(offsetof(::NRadEngine::SPhBodyData, partxformidx) == 124, "offsetof NRadEngine::SPhBodyData::partxformidx");
static_assert(offsetof(::NRadEngine::SPhBodyData, bonecount) == 128, "offsetof NRadEngine::SPhBodyData::bonecount");
static_assert(offsetof(::NRadEngine::SPhBodyData, physicsmaterial) == 132, "offsetof NRadEngine::SPhBodyData::physicsmaterial");
static_assert(offsetof(::NRadEngine::SPhBodyData, flags0) == 136, "offsetof NRadEngine::SPhBodyData::flags0");
static_assert(offsetof(::NRadEngine::SPhBodyData, flags1) == 140, "offsetof NRadEngine::SPhBodyData::flags1");
static_assert(offsetof(::NRadEngine::SPhBodyData, flags2) == 144, "offsetof NRadEngine::SPhBodyData::flags2");
static_assert(offsetof(::NRadEngine::SPhBodyData, priority) == 148, "offsetof NRadEngine::SPhBodyData::priority");
static_assert(offsetof(::NRadEngine::SPhBodyData, timescale) == 152, "offsetof NRadEngine::SPhBodyData::timescale");
static_assert(offsetof(::NRadEngine::SPhBodyData, ksubstep) == 156, "offsetof NRadEngine::SPhBodyData::ksubstep");
static_assert(offsetof(::NRadEngine::SPhBodyData, bodytype) == 160, "offsetof NRadEngine::SPhBodyData::bodytype");
static_assert(offsetof(::NRadEngine::SPhBodyData, collmask) == 164, "offsetof NRadEngine::SPhBodyData::collmask");
static_assert(offsetof(::NRadEngine::SPhBodyData, fricmask) == 168, "offsetof NRadEngine::SPhBodyData::fricmask");
static_assert(offsetof(::NRadEngine::SPhBodyData, eventmask) == 172, "offsetof NRadEngine::SPhBodyData::eventmask");
static_assert(offsetof(::NRadEngine::SPhBodyData, bodyset) == 176, "offsetof NRadEngine::SPhBodyData::bodyset");
static_assert(offsetof(::NRadEngine::SPhBodyData, bsettype) == 180, "offsetof NRadEngine::SPhBodyData::bsettype");
static_assert(offsetof(::NRadEngine::SPhBodyData, bsetmask) == 184, "offsetof NRadEngine::SPhBodyData::bsetmask");
static_assert(offsetof(::NRadEngine::SPhBodyData, mass) == 188, "offsetof NRadEngine::SPhBodyData::mass");
static_assert(offsetof(::NRadEngine::SPhBodyData, imass) == 192, "offsetof NRadEngine::SPhBodyData::imass");
static_assert(offsetof(::NRadEngine::SPhBodyData, bounciness) == 196, "offsetof NRadEngine::SPhBodyData::bounciness");
static_assert(offsetof(::NRadEngine::SPhBodyData, density) == 200, "offsetof NRadEngine::SPhBodyData::density");
static_assert(offsetof(::NRadEngine::SPhBodyData, kforcefield) == 204, "offsetof NRadEngine::SPhBodyData::kforcefield");
static_assert(offsetof(::NRadEngine::SPhBodyData, kmomentum) == 208, "offsetof NRadEngine::SPhBodyData::kmomentum");
static_assert(offsetof(::NRadEngine::SPhBodyData, rigidcol) == 212, "offsetof NRadEngine::SPhBodyData::rigidcol");
static_assert(offsetof(::NRadEngine::SPhBodyData, rigidimp) == 216, "offsetof NRadEngine::SPhBodyData::rigidimp");
static_assert(offsetof(::NRadEngine::SPhBodyData, compimp) == 220, "offsetof NRadEngine::SPhBodyData::compimp");
static_assert(offsetof(::NRadEngine::SPhBodyData, impk) == 224, "offsetof NRadEngine::SPhBodyData::impk");
static_assert(offsetof(::NRadEngine::SPhBodyData, fork) == 228, "offsetof NRadEngine::SPhBodyData::fork");
static_assert(offsetof(::NRadEngine::SPhBodyData, rigiditers) == 232, "offsetof NRadEngine::SPhBodyData::rigiditers");
static_assert(offsetof(::NRadEngine::SPhBodyData, ldamp) == 236, "offsetof NRadEngine::SPhBodyData::ldamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, rdamp) == 240, "offsetof NRadEngine::SPhBodyData::rdamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, ddamp) == 244, "offsetof NRadEngine::SPhBodyData::ddamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, scdamp) == 248, "offsetof NRadEngine::SPhBodyData::scdamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, dcdamp) == 252, "offsetof NRadEngine::SPhBodyData::dcdamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, sfric) == 256, "offsetof NRadEngine::SPhBodyData::sfric");
static_assert(offsetof(::NRadEngine::SPhBodyData, dfric) == 260, "offsetof NRadEngine::SPhBodyData::dfric");
static_assert(offsetof(::NRadEngine::SPhBodyData, ffric) == 264, "offsetof NRadEngine::SPhBodyData::ffric");
static_assert(offsetof(::NRadEngine::SPhBodyData, motiont) == 268, "offsetof NRadEngine::SPhBodyData::motiont");
static_assert(offsetof(::NRadEngine::SPhBodyData, motiond) == 272, "offsetof NRadEngine::SPhBodyData::motiond");
static_assert(offsetof(::NRadEngine::SPhBodyData, sleept) == 276, "offsetof NRadEngine::SPhBodyData::sleept");
static_assert(offsetof(::NRadEngine::SPhBodyData, sleepd) == 280, "offsetof NRadEngine::SPhBodyData::sleepd");
static_assert(offsetof(::NRadEngine::SPhBodyData, maxvisdelay) == 284, "offsetof NRadEngine::SPhBodyData::maxvisdelay");
static_assert(offsetof(::NRadEngine::SPhBodyData, airresist) == 288, "offsetof NRadEngine::SPhBodyData::airresist");
static_assert(offsetof(::NRadEngine::SPhBodyData, airfrict) == 292, "offsetof NRadEngine::SPhBodyData::airfrict");
static_assert(offsetof(::NRadEngine::SPhBodyData, accmul) == 296, "offsetof NRadEngine::SPhBodyData::accmul");
static_assert(offsetof(::NRadEngine::SPhBodyData, avrecov) == 300, "offsetof NRadEngine::SPhBodyData::avrecov");
static_assert(offsetof(::NRadEngine::SPhBodyData, avrecovmax) == 304, "offsetof NRadEngine::SPhBodyData::avrecovmax");
static_assert(offsetof(::NRadEngine::SPhBodyData, maxsweptdist) == 308, "offsetof NRadEngine::SPhBodyData::maxsweptdist");
static_assert(offsetof(::NRadEngine::SPhBodyData, maxexpfactor) == 312, "offsetof NRadEngine::SPhBodyData::maxexpfactor");
static_assert(offsetof(::NRadEngine::SPhBodyData, impactvel) == 316, "offsetof NRadEngine::SPhBodyData::impactvel");
static_assert(offsetof(::NRadEngine::SPhBodyData, impactdel) == 320, "offsetof NRadEngine::SPhBodyData::impactdel");
static_assert(offsetof(::NRadEngine::SPhBodyData, visiblerange) == 324, "offsetof NRadEngine::SPhBodyData::visiblerange");
static_assert(offsetof(::NRadEngine::SPhBodyData, weakstrain) == 328, "offsetof NRadEngine::SPhBodyData::weakstrain");
static_assert(offsetof(::NRadEngine::SPhBodyData, earlystrain) == 332, "offsetof NRadEngine::SPhBodyData::earlystrain");
static_assert(offsetof(::NRadEngine::SPhBodyData, tetraradedge) == 336, "offsetof NRadEngine::SPhBodyData::tetraradedge");
static_assert(offsetof(::NRadEngine::SPhBodyData, tetramaxvol) == 340, "offsetof NRadEngine::SPhBodyData::tetramaxvol");
static_assert(offsetof(::NRadEngine::SPhBodyData, compoundloadp) == 344, "offsetof NRadEngine::SPhBodyData::compoundloadp");
static_assert(offsetof(::NRadEngine::SPhBodyData, compoundthreshold) == 348, "offsetof NRadEngine::SPhBodyData::compoundthreshold");
static_assert(offsetof(::NRadEngine::SPhBodyData, compoundmin) == 352, "offsetof NRadEngine::SPhBodyData::compoundmin");
static_assert(offsetof(::NRadEngine::SPhBodyData, compoundlim) == 356, "offsetof NRadEngine::SPhBodyData::compoundlim");
static_assert(offsetof(::NRadEngine::SPhBodyData, deformlow) == 360, "offsetof NRadEngine::SPhBodyData::deformlow");
static_assert(offsetof(::NRadEngine::SPhBodyData, deformhigh) == 364, "offsetof NRadEngine::SPhBodyData::deformhigh");
static_assert(offsetof(::NRadEngine::SPhBodyData, deformmax) == 368, "offsetof NRadEngine::SPhBodyData::deformmax");
static_assert(offsetof(::NRadEngine::SPhBodyData, deformsmooth) == 372, "offsetof NRadEngine::SPhBodyData::deformsmooth");
static_assert(offsetof(::NRadEngine::SPhBodyData, deformiters) == 376, "offsetof NRadEngine::SPhBodyData::deformiters");
static_assert(offsetof(::NRadEngine::SPhBodyData, warprecovery) == 380, "offsetof NRadEngine::SPhBodyData::warprecovery");
static_assert(offsetof(::NRadEngine::SPhBodyData, itershape) == 384, "offsetof NRadEngine::SPhBodyData::itershape");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterdist) == 388, "offsetof NRadEngine::SPhBodyData::iterdist");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterlongrange) == 392, "offsetof NRadEngine::SPhBodyData::iterlongrange");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterpin) == 396, "offsetof NRadEngine::SPhBodyData::iterpin");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterskin) == 400, "offsetof NRadEngine::SPhBodyData::iterskin");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterselfcoll) == 404, "offsetof NRadEngine::SPhBodyData::iterselfcoll");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterselfcollsub) == 408, "offsetof NRadEngine::SPhBodyData::iterselfcollsub");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterpress) == 412, "offsetof NRadEngine::SPhBodyData::iterpress");
static_assert(offsetof(::NRadEngine::SPhBodyData, itertetras) == 416, "offsetof NRadEngine::SPhBodyData::itertetras");
static_assert(offsetof(::NRadEngine::SPhBodyData, iterfields) == 420, "offsetof NRadEngine::SPhBodyData::iterfields");
static_assert(offsetof(::NRadEngine::SPhBodyData, subiterfields) == 424, "offsetof NRadEngine::SPhBodyData::subiterfields");
static_assert(offsetof(::NRadEngine::SPhBodyData, kextrigid) == 428, "offsetof NRadEngine::SPhBodyData::kextrigid");
static_assert(offsetof(::NRadEngine::SPhBodyData, kintrigid) == 432, "offsetof NRadEngine::SPhBodyData::kintrigid");
static_assert(offsetof(::NRadEngine::SPhBodyData, kpolarize) == 436, "offsetof NRadEngine::SPhBodyData::kpolarize");
static_assert(offsetof(::NRadEngine::SPhBodyData, kselfcoll) == 440, "offsetof NRadEngine::SPhBodyData::kselfcoll");
static_assert(offsetof(::NRadEngine::SPhBodyData, selfcollradius) == 444, "offsetof NRadEngine::SPhBodyData::selfcollradius");
static_assert(offsetof(::NRadEngine::SPhBodyData, selfcollfric) == 448, "offsetof NRadEngine::SPhBodyData::selfcollfric");
static_assert(offsetof(::NRadEngine::SPhBodyData, selfcollmax) == 452, "offsetof NRadEngine::SPhBodyData::selfcollmax");
static_assert(offsetof(::NRadEngine::SPhBodyData, kpressure) == 456, "offsetof NRadEngine::SPhBodyData::kpressure");
static_assert(offsetof(::NRadEngine::SPhBodyData, pressvol) == 460, "offsetof NRadEngine::SPhBodyData::pressvol");
static_assert(offsetof(::NRadEngine::SPhBodyData, presscvg) == 464, "offsetof NRadEngine::SPhBodyData::presscvg");
static_assert(offsetof(::NRadEngine::SPhBodyData, kshape) == 468, "offsetof NRadEngine::SPhBodyData::kshape");
static_assert(offsetof(::NRadEngine::SPhBodyData, kbend) == 472, "offsetof NRadEngine::SPhBodyData::kbend");
static_assert(offsetof(::NRadEngine::SPhBodyData, kextern) == 476, "offsetof NRadEngine::SPhBodyData::kextern");
static_assert(offsetof(::NRadEngine::SPhBodyData, kfem) == 480, "offsetof NRadEngine::SPhBodyData::kfem");
static_assert(offsetof(::NRadEngine::SPhBodyData, kjoint) == 484, "offsetof NRadEngine::SPhBodyData::kjoint");
static_assert(offsetof(::NRadEngine::SPhBodyData, kpin) == 488, "offsetof NRadEngine::SPhBodyData::kpin");
static_assert(offsetof(::NRadEngine::SPhBodyData, kskin) == 492, "offsetof NRadEngine::SPhBodyData::kskin");
static_assert(offsetof(::NRadEngine::SPhBodyData, kfieldcoll) == 496, "offsetof NRadEngine::SPhBodyData::kfieldcoll");
static_assert(offsetof(::NRadEngine::SPhBodyData, kfieldedge) == 500, "offsetof NRadEngine::SPhBodyData::kfieldedge");
static_assert(offsetof(::NRadEngine::SPhBodyData, stretchpct) == 504, "offsetof NRadEngine::SPhBodyData::stretchpct");
static_assert(offsetof(::NRadEngine::SPhBodyData, compresspct) == 508, "offsetof NRadEngine::SPhBodyData::compresspct");
static_assert(offsetof(::NRadEngine::SPhBodyData, kdistlongrange) == 512, "offsetof NRadEngine::SPhBodyData::kdistlongrange");
static_assert(offsetof(::NRadEngine::SPhBodyData, longrangepp) == 516, "offsetof NRadEngine::SPhBodyData::longrangepp");
static_assert(offsetof(::NRadEngine::SPhBodyData, skindist) == 520, "offsetof NRadEngine::SPhBodyData::skindist");
static_assert(offsetof(::NRadEngine::SPhBodyData, skindamp) == 524, "offsetof NRadEngine::SPhBodyData::skindamp");
static_assert(offsetof(::NRadEngine::SPhBodyData, lodnear) == 528, "offsetof NRadEngine::SPhBodyData::lodnear");
static_assert(offsetof(::NRadEngine::SPhBodyData, lodfar) == 532, "offsetof NRadEngine::SPhBodyData::lodfar");
static_assert(offsetof(::NRadEngine::SPhBodyData, skinradcl) == 536, "offsetof NRadEngine::SPhBodyData::skinradcl");
static_assert(offsetof(::NRadEngine::SPhBodyData, skindampcl) == 544, "offsetof NRadEngine::SPhBodyData::skindampcl");
static_assert(offsetof(::NRadEngine::SPhBodyData, skinbackcl) == 552, "offsetof NRadEngine::SPhBodyData::skinbackcl");
static_assert(offsetof(::NRadEngine::SPhBodyData, skinfrontcl) == 560, "offsetof NRadEngine::SPhBodyData::skinfrontcl");
static_assert(offsetof(::NRadEngine::SPhBodyData, iters) == 568, "offsetof NRadEngine::SPhBodyData::iters");
static_assert(offsetof(::NRadEngine::SPhBodyData, pad_) == 572, "offsetof NRadEngine::SPhBodyData::pad_");
static_assert(offsetof(::NRadEngine::SPhBodyData, vcols) == 576, "offsetof NRadEngine::SPhBodyData::vcols");
namespace NRadEngine {
struct SPhBodyInstData {
public:
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::C3Vector velocity;
    ::NRadEngine::C3Vector axis;
    float angularvelocity;
    SPhBodyInstData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyInstData) == 60, "sizeof NRadEngine::SPhBodyInstData");
static_assert(offsetof(::NRadEngine::SPhBodyInstData, transform) == 0, "offsetof NRadEngine::SPhBodyInstData::transform");
static_assert(offsetof(::NRadEngine::SPhBodyInstData, velocity) == 32, "offsetof NRadEngine::SPhBodyInstData::velocity");
static_assert(offsetof(::NRadEngine::SPhBodyInstData, axis) == 44, "offsetof NRadEngine::SPhBodyInstData::axis");
static_assert(offsetof(::NRadEngine::SPhBodyInstData, angularvelocity) == 56, "offsetof NRadEngine::SPhBodyInstData::angularvelocity");
namespace NRadEngine {
struct SPhBodyPackage {
public:
    ::NRadEngine::SPhBodyData data;
    ::NRadEngine::SPhBodyInstData inst;
    unsigned int pad;
    SPhBodyPackage() : pad(0) {}
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyPackage) == 896, "sizeof NRadEngine::SPhBodyPackage");
static_assert(offsetof(::NRadEngine::SPhBodyPackage, data) == 0, "offsetof NRadEngine::SPhBodyPackage::data");
static_assert(offsetof(::NRadEngine::SPhBodyPackage, inst) == 832, "offsetof NRadEngine::SPhBodyPackage::inst");
static_assert(offsetof(::NRadEngine::SPhBodyPackage, pad) == 892, "offsetof NRadEngine::SPhBodyPackage::pad");
namespace NRadEngine {
struct SPhEventShapeData {
public:
    ::NRadEngine::CQuaternion orientation;
    ::NRadEngine::C3Vector position;
    ::NRadEngine::C3Vector scale;
    unsigned int shape;
    unsigned int pad_;
    SPhEventShapeData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhEventShapeData) == 48, "sizeof NRadEngine::SPhEventShapeData");
static_assert(offsetof(::NRadEngine::SPhEventShapeData, orientation) == 0, "offsetof NRadEngine::SPhEventShapeData::orientation");
static_assert(offsetof(::NRadEngine::SPhEventShapeData, position) == 16, "offsetof NRadEngine::SPhEventShapeData::position");
static_assert(offsetof(::NRadEngine::SPhEventShapeData, scale) == 28, "offsetof NRadEngine::SPhEventShapeData::scale");
static_assert(offsetof(::NRadEngine::SPhEventShapeData, shape) == 40, "offsetof NRadEngine::SPhEventShapeData::shape");
static_assert(offsetof(::NRadEngine::SPhEventShapeData, pad_) == 44, "offsetof NRadEngine::SPhEventShapeData::pad_");
namespace NRadEngine {
struct SPhEventData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 eventid;
    ::NRadEngine::CFlagsT<unsigned int,1> eventtypeflags;
    unsigned int numshapes;
    unsigned int firstshapeidx;
    unsigned int propidx;
    unsigned int pad0_;
    unsigned int pad1_;
    SPhEventData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhEventData) == 40, "sizeof NRadEngine::SPhEventData");
static_assert(offsetof(::NRadEngine::SPhEventData, name) == 0, "offsetof NRadEngine::SPhEventData::name");
static_assert(offsetof(::NRadEngine::SPhEventData, eventid) == 8, "offsetof NRadEngine::SPhEventData::eventid");
static_assert(offsetof(::NRadEngine::SPhEventData, eventtypeflags) == 16, "offsetof NRadEngine::SPhEventData::eventtypeflags");
static_assert(offsetof(::NRadEngine::SPhEventData, numshapes) == 20, "offsetof NRadEngine::SPhEventData::numshapes");
static_assert(offsetof(::NRadEngine::SPhEventData, firstshapeidx) == 24, "offsetof NRadEngine::SPhEventData::firstshapeidx");
static_assert(offsetof(::NRadEngine::SPhEventData, propidx) == 28, "offsetof NRadEngine::SPhEventData::propidx");
static_assert(offsetof(::NRadEngine::SPhEventData, pad0_) == 32, "offsetof NRadEngine::SPhEventData::pad0_");
static_assert(offsetof(::NRadEngine::SPhEventData, pad1_) == 36, "offsetof NRadEngine::SPhEventData::pad1_");
namespace NRadEngine {
struct SPhScriptData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 nodeid;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int atmevent;
    float atmpri;
    unsigned int atmfirstvol;
    unsigned int atmvolcount;
    float airdensity;
    ::NRadEngine::CRange airturb;
    float windspeed;
    ::NRadEngine::C3Vector winddir;
    ::NRadEngine::CRange windhdev;
    ::NRadEngine::CRange windvdev;
    ::NRadEngine::CRange windstr;
    float windagt;
    float waterlevel;
    float waterdensity;
    ::NRadEngine::CRange waterturb;
    unsigned int shevent;
    float shactv;
    ::NRadEngine::C3Vector shrng;
    ::NRadEngine::CRange shstr;
    float shagitate;
    unsigned int spawnevent;
    unsigned int firstasset;
    unsigned int assetcount;
    unsigned int firstspawnvol;
    unsigned int spawnvolcount;
    float spawnrate;
    unsigned int maxalive;
    ::NRadEngine::CRange duration;
    ::NRadEngine::C3Vector velmin;
    ::NRadEngine::C3Vector velmax;
    ::NRadEngine::C3Vector angmin;
    ::NRadEngine::C3Vector angmax;
    SPhScriptData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhScriptData) == 224, "sizeof NRadEngine::SPhScriptData");
static_assert(offsetof(::NRadEngine::SPhScriptData, name) == 0, "offsetof NRadEngine::SPhScriptData::name");
static_assert(offsetof(::NRadEngine::SPhScriptData, nodeid) == 8, "offsetof NRadEngine::SPhScriptData::nodeid");
static_assert(offsetof(::NRadEngine::SPhScriptData, flags) == 16, "offsetof NRadEngine::SPhScriptData::flags");
static_assert(offsetof(::NRadEngine::SPhScriptData, atmevent) == 20, "offsetof NRadEngine::SPhScriptData::atmevent");
static_assert(offsetof(::NRadEngine::SPhScriptData, atmpri) == 24, "offsetof NRadEngine::SPhScriptData::atmpri");
static_assert(offsetof(::NRadEngine::SPhScriptData, atmfirstvol) == 28, "offsetof NRadEngine::SPhScriptData::atmfirstvol");
static_assert(offsetof(::NRadEngine::SPhScriptData, atmvolcount) == 32, "offsetof NRadEngine::SPhScriptData::atmvolcount");
static_assert(offsetof(::NRadEngine::SPhScriptData, airdensity) == 36, "offsetof NRadEngine::SPhScriptData::airdensity");
static_assert(offsetof(::NRadEngine::SPhScriptData, airturb) == 40, "offsetof NRadEngine::SPhScriptData::airturb");
static_assert(offsetof(::NRadEngine::SPhScriptData, windspeed) == 48, "offsetof NRadEngine::SPhScriptData::windspeed");
static_assert(offsetof(::NRadEngine::SPhScriptData, winddir) == 52, "offsetof NRadEngine::SPhScriptData::winddir");
static_assert(offsetof(::NRadEngine::SPhScriptData, windhdev) == 64, "offsetof NRadEngine::SPhScriptData::windhdev");
static_assert(offsetof(::NRadEngine::SPhScriptData, windvdev) == 72, "offsetof NRadEngine::SPhScriptData::windvdev");
static_assert(offsetof(::NRadEngine::SPhScriptData, windstr) == 80, "offsetof NRadEngine::SPhScriptData::windstr");
static_assert(offsetof(::NRadEngine::SPhScriptData, windagt) == 88, "offsetof NRadEngine::SPhScriptData::windagt");
static_assert(offsetof(::NRadEngine::SPhScriptData, waterlevel) == 92, "offsetof NRadEngine::SPhScriptData::waterlevel");
static_assert(offsetof(::NRadEngine::SPhScriptData, waterdensity) == 96, "offsetof NRadEngine::SPhScriptData::waterdensity");
static_assert(offsetof(::NRadEngine::SPhScriptData, waterturb) == 100, "offsetof NRadEngine::SPhScriptData::waterturb");
static_assert(offsetof(::NRadEngine::SPhScriptData, shevent) == 108, "offsetof NRadEngine::SPhScriptData::shevent");
static_assert(offsetof(::NRadEngine::SPhScriptData, shactv) == 112, "offsetof NRadEngine::SPhScriptData::shactv");
static_assert(offsetof(::NRadEngine::SPhScriptData, shrng) == 116, "offsetof NRadEngine::SPhScriptData::shrng");
static_assert(offsetof(::NRadEngine::SPhScriptData, shstr) == 128, "offsetof NRadEngine::SPhScriptData::shstr");
static_assert(offsetof(::NRadEngine::SPhScriptData, shagitate) == 136, "offsetof NRadEngine::SPhScriptData::shagitate");
static_assert(offsetof(::NRadEngine::SPhScriptData, spawnevent) == 140, "offsetof NRadEngine::SPhScriptData::spawnevent");
static_assert(offsetof(::NRadEngine::SPhScriptData, firstasset) == 144, "offsetof NRadEngine::SPhScriptData::firstasset");
static_assert(offsetof(::NRadEngine::SPhScriptData, assetcount) == 148, "offsetof NRadEngine::SPhScriptData::assetcount");
static_assert(offsetof(::NRadEngine::SPhScriptData, firstspawnvol) == 152, "offsetof NRadEngine::SPhScriptData::firstspawnvol");
static_assert(offsetof(::NRadEngine::SPhScriptData, spawnvolcount) == 156, "offsetof NRadEngine::SPhScriptData::spawnvolcount");
static_assert(offsetof(::NRadEngine::SPhScriptData, spawnrate) == 160, "offsetof NRadEngine::SPhScriptData::spawnrate");
static_assert(offsetof(::NRadEngine::SPhScriptData, maxalive) == 164, "offsetof NRadEngine::SPhScriptData::maxalive");
static_assert(offsetof(::NRadEngine::SPhScriptData, duration) == 168, "offsetof NRadEngine::SPhScriptData::duration");
static_assert(offsetof(::NRadEngine::SPhScriptData, velmin) == 176, "offsetof NRadEngine::SPhScriptData::velmin");
static_assert(offsetof(::NRadEngine::SPhScriptData, velmax) == 188, "offsetof NRadEngine::SPhScriptData::velmax");
static_assert(offsetof(::NRadEngine::SPhScriptData, angmin) == 200, "offsetof NRadEngine::SPhScriptData::angmin");
static_assert(offsetof(::NRadEngine::SPhScriptData, angmax) == 212, "offsetof NRadEngine::SPhScriptData::angmax");
namespace NRadEngine {
struct SPhClusterData {
public:
    unsigned int bodyidx;
    unsigned int firstbind;
    unsigned int bindcount;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::CTransfQ offset;
    SPhClusterData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhClusterData) == 56, "sizeof NRadEngine::SPhClusterData");
static_assert(offsetof(::NRadEngine::SPhClusterData, bodyidx) == 0, "offsetof NRadEngine::SPhClusterData::bodyidx");
static_assert(offsetof(::NRadEngine::SPhClusterData, firstbind) == 4, "offsetof NRadEngine::SPhClusterData::firstbind");
static_assert(offsetof(::NRadEngine::SPhClusterData, bindcount) == 8, "offsetof NRadEngine::SPhClusterData::bindcount");
static_assert(offsetof(::NRadEngine::SPhClusterData, com) == 12, "offsetof NRadEngine::SPhClusterData::com");
static_assert(offsetof(::NRadEngine::SPhClusterData, offset) == 24, "offsetof NRadEngine::SPhClusterData::offset");
namespace NRadEngine {
struct SPhJointData {
    static const unsigned int kNone;
    static const unsigned int kWorld;
    static const char * kParentSuffix;
    static const char * kChildSuffix;
    ::NRadEngine::CSymbol64 name;
    unsigned int parentidx;
    unsigned int overrideidx;
    unsigned int driveridx;
    unsigned int proxyidx;
    unsigned int firstcluster;
    unsigned int clustercount;
    ::NRadEngine::CTransfQ world;
    ::NRadEngine::CTransfQ local;
    ::NRadEngine::CQuaternion circles;
    ::NRadEngine::CQuaternion pegs;
    ::NRadEngine::C3Vector angles;
    float sfric;
    float dfric;
    float kbind;
    float kt;
    float kr;
    float ks;
    ::NRadEngine::C3Vector breakingvel;
    unsigned int iterations;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    SPhJointData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhJointData) == 184, "sizeof NRadEngine::SPhJointData");
static_assert(offsetof(::NRadEngine::SPhJointData, name) == 0, "offsetof NRadEngine::SPhJointData::name");
static_assert(offsetof(::NRadEngine::SPhJointData, parentidx) == 8, "offsetof NRadEngine::SPhJointData::parentidx");
static_assert(offsetof(::NRadEngine::SPhJointData, overrideidx) == 12, "offsetof NRadEngine::SPhJointData::overrideidx");
static_assert(offsetof(::NRadEngine::SPhJointData, driveridx) == 16, "offsetof NRadEngine::SPhJointData::driveridx");
static_assert(offsetof(::NRadEngine::SPhJointData, proxyidx) == 20, "offsetof NRadEngine::SPhJointData::proxyidx");
static_assert(offsetof(::NRadEngine::SPhJointData, firstcluster) == 24, "offsetof NRadEngine::SPhJointData::firstcluster");
static_assert(offsetof(::NRadEngine::SPhJointData, clustercount) == 28, "offsetof NRadEngine::SPhJointData::clustercount");
static_assert(offsetof(::NRadEngine::SPhJointData, world) == 32, "offsetof NRadEngine::SPhJointData::world");
static_assert(offsetof(::NRadEngine::SPhJointData, local) == 64, "offsetof NRadEngine::SPhJointData::local");
static_assert(offsetof(::NRadEngine::SPhJointData, circles) == 96, "offsetof NRadEngine::SPhJointData::circles");
static_assert(offsetof(::NRadEngine::SPhJointData, pegs) == 112, "offsetof NRadEngine::SPhJointData::pegs");
static_assert(offsetof(::NRadEngine::SPhJointData, angles) == 128, "offsetof NRadEngine::SPhJointData::angles");
static_assert(offsetof(::NRadEngine::SPhJointData, sfric) == 140, "offsetof NRadEngine::SPhJointData::sfric");
static_assert(offsetof(::NRadEngine::SPhJointData, dfric) == 144, "offsetof NRadEngine::SPhJointData::dfric");
static_assert(offsetof(::NRadEngine::SPhJointData, kbind) == 148, "offsetof NRadEngine::SPhJointData::kbind");
static_assert(offsetof(::NRadEngine::SPhJointData, kt) == 152, "offsetof NRadEngine::SPhJointData::kt");
static_assert(offsetof(::NRadEngine::SPhJointData, kr) == 156, "offsetof NRadEngine::SPhJointData::kr");
static_assert(offsetof(::NRadEngine::SPhJointData, ks) == 160, "offsetof NRadEngine::SPhJointData::ks");
static_assert(offsetof(::NRadEngine::SPhJointData, breakingvel) == 164, "offsetof NRadEngine::SPhJointData::breakingvel");
static_assert(offsetof(::NRadEngine::SPhJointData, iterations) == 176, "offsetof NRadEngine::SPhJointData::iterations");
static_assert(offsetof(::NRadEngine::SPhJointData, flags) == 180, "offsetof NRadEngine::SPhJointData::flags");
namespace NRadEngine {
struct SPhSkeletonData {
public:
    ::NRadEngine::CTable<::NRadEngine::SPhJointData> joints;
    ::NRadEngine::CTable<::NRadEngine::SPhClusterData> clusters;
    ::NRadEngine::CTable<unsigned int> updateorder;
    unsigned int type;
    unsigned int pad;
    SPhSkeletonData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    ::NRadEngine::SPhJointData * FindJoint(::NRadEngine::CSymbol64);
    unsigned __int64 FindJointIdx(::NRadEngine::CSymbol64) const;
    unsigned __int64 MemoryUsage() const;
};
}
static_assert(sizeof(::NRadEngine::SPhSkeletonData) == 176, "sizeof NRadEngine::SPhSkeletonData");
static_assert(offsetof(::NRadEngine::SPhSkeletonData, joints) == 0, "offsetof NRadEngine::SPhSkeletonData::joints");
static_assert(offsetof(::NRadEngine::SPhSkeletonData, clusters) == 56, "offsetof NRadEngine::SPhSkeletonData::clusters");
static_assert(offsetof(::NRadEngine::SPhSkeletonData, updateorder) == 112, "offsetof NRadEngine::SPhSkeletonData::updateorder");
static_assert(offsetof(::NRadEngine::SPhSkeletonData, type) == 168, "offsetof NRadEngine::SPhSkeletonData::type");
static_assert(offsetof(::NRadEngine::SPhSkeletonData, pad) == 172, "offsetof NRadEngine::SPhSkeletonData::pad");
namespace NRadEngine {
struct SPhPinConstraintData {
    struct SAttachment;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float k;
    ::NRadEngine::CSymbol64 name;
    struct SAttachment {
    public:
        unsigned int idx;
        unsigned int first;
        unsigned int count;
        unsigned int pad;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> offsets;
        ::NRadEngine::CTable<::NRadEngine::C3Vector> stoffsets;
        SAttachment();
        void Reset();
        int Serialize(::NRadEngine::CSerializer &);
        int AttachToStream(::NRadEngine::CStream &);
    };
    ::NRadEngine::SPhPinConstraintData::SAttachment child;
    ::NRadEngine::SPhPinConstraintData::SAttachment parent;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::C3Vector breakingvel;
    float strainstart;
    float strainthreshold;
    SPhPinConstraintData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned __int64 MemoryUsage() const;
};
}
static_assert(sizeof(::NRadEngine::SPhPinConstraintData) == 304, "sizeof NRadEngine::SPhPinConstraintData");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, flags) == 0, "offsetof NRadEngine::SPhPinConstraintData::flags");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, k) == 4, "offsetof NRadEngine::SPhPinConstraintData::k");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, name) == 8, "offsetof NRadEngine::SPhPinConstraintData::name");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, child) == 16, "offsetof NRadEngine::SPhPinConstraintData::child");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, parent) == 144, "offsetof NRadEngine::SPhPinConstraintData::parent");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, com) == 272, "offsetof NRadEngine::SPhPinConstraintData::com");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, breakingvel) == 284, "offsetof NRadEngine::SPhPinConstraintData::breakingvel");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, strainstart) == 296, "offsetof NRadEngine::SPhPinConstraintData::strainstart");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData, strainthreshold) == 300, "offsetof NRadEngine::SPhPinConstraintData::strainthreshold");
static_assert(sizeof(::NRadEngine::SPhPinConstraintData::SAttachment) == 128, "sizeof NRadEngine::SPhPinConstraintData::SAttachment");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, idx) == 0, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::idx");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, first) == 4, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::first");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, count) == 8, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::count");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, pad) == 12, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::pad");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, offsets) == 16, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::offsets");
static_assert(offsetof(::NRadEngine::SPhPinConstraintData::SAttachment, stoffsets) == 72, "offsetof NRadEngine::SPhPinConstraintData::SAttachment::stoffsets");
namespace NRadEngine {
struct SPhCompoundData {
public:
    struct SPartRange;
    struct SPartRef;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 fx;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float detallp;
    float connradius;
    float connthreshold;
    float shapek;
    float loadp;
    float threshold;
    float strainmin;
    float strainlim;
    unsigned int contidx;
    unsigned int proxidx;
    unsigned int residx;
    ::NRadEngine::CTable<unsigned short> bodies;
    ::NRadEngine::CTable<unsigned short> compounds;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRef> parts;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData::SPartRange> ranges;
    SPhCompoundData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhCompoundData) == 288, "sizeof NRadEngine::SPhCompoundData");
static_assert(offsetof(::NRadEngine::SPhCompoundData, name) == 0, "offsetof NRadEngine::SPhCompoundData::name");
static_assert(offsetof(::NRadEngine::SPhCompoundData, fx) == 8, "offsetof NRadEngine::SPhCompoundData::fx");
static_assert(offsetof(::NRadEngine::SPhCompoundData, flags) == 16, "offsetof NRadEngine::SPhCompoundData::flags");
static_assert(offsetof(::NRadEngine::SPhCompoundData, detallp) == 20, "offsetof NRadEngine::SPhCompoundData::detallp");
static_assert(offsetof(::NRadEngine::SPhCompoundData, connradius) == 24, "offsetof NRadEngine::SPhCompoundData::connradius");
static_assert(offsetof(::NRadEngine::SPhCompoundData, connthreshold) == 28, "offsetof NRadEngine::SPhCompoundData::connthreshold");
static_assert(offsetof(::NRadEngine::SPhCompoundData, shapek) == 32, "offsetof NRadEngine::SPhCompoundData::shapek");
static_assert(offsetof(::NRadEngine::SPhCompoundData, loadp) == 36, "offsetof NRadEngine::SPhCompoundData::loadp");
static_assert(offsetof(::NRadEngine::SPhCompoundData, threshold) == 40, "offsetof NRadEngine::SPhCompoundData::threshold");
static_assert(offsetof(::NRadEngine::SPhCompoundData, strainmin) == 44, "offsetof NRadEngine::SPhCompoundData::strainmin");
static_assert(offsetof(::NRadEngine::SPhCompoundData, strainlim) == 48, "offsetof NRadEngine::SPhCompoundData::strainlim");
static_assert(offsetof(::NRadEngine::SPhCompoundData, contidx) == 52, "offsetof NRadEngine::SPhCompoundData::contidx");
static_assert(offsetof(::NRadEngine::SPhCompoundData, proxidx) == 56, "offsetof NRadEngine::SPhCompoundData::proxidx");
static_assert(offsetof(::NRadEngine::SPhCompoundData, residx) == 60, "offsetof NRadEngine::SPhCompoundData::residx");
static_assert(offsetof(::NRadEngine::SPhCompoundData, bodies) == 64, "offsetof NRadEngine::SPhCompoundData::bodies");
static_assert(offsetof(::NRadEngine::SPhCompoundData, compounds) == 120, "offsetof NRadEngine::SPhCompoundData::compounds");
static_assert(offsetof(::NRadEngine::SPhCompoundData, parts) == 176, "offsetof NRadEngine::SPhCompoundData::parts");
static_assert(offsetof(::NRadEngine::SPhCompoundData, ranges) == 232, "offsetof NRadEngine::SPhCompoundData::ranges");
struct NRadEngine::SPhCompoundData::SPartRef {
public:
    unsigned short body;
    unsigned short part;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
static_assert(sizeof(::NRadEngine::SPhCompoundData::SPartRef) == 4, "sizeof NRadEngine::SPhCompoundData::SPartRef");
static_assert(offsetof(::NRadEngine::SPhCompoundData::SPartRef, body) == 0, "offsetof NRadEngine::SPhCompoundData::SPartRef::body");
static_assert(offsetof(::NRadEngine::SPhCompoundData::SPartRef, part) == 2, "offsetof NRadEngine::SPhCompoundData::SPartRef::part");
struct NRadEngine::SPhCompoundData::SPartRange {
public:
    unsigned short start;
    unsigned short count;
    ::NRadEngine::C34Matrix qqinv;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
static_assert(sizeof(::NRadEngine::SPhCompoundData::SPartRange) == 52, "sizeof NRadEngine::SPhCompoundData::SPartRange");
static_assert(offsetof(::NRadEngine::SPhCompoundData::SPartRange, start) == 0, "offsetof NRadEngine::SPhCompoundData::SPartRange::start");
static_assert(offsetof(::NRadEngine::SPhCompoundData::SPartRange, count) == 2, "offsetof NRadEngine::SPhCompoundData::SPartRange::count");
static_assert(offsetof(::NRadEngine::SPhCompoundData::SPartRange, qqinv) == 4, "offsetof NRadEngine::SPhCompoundData::SPartRange::qqinv");
namespace NRadEngine {
struct SPhApplyForceData {
public:
    ::NRadEngine::CSphere from;
    ::NRadEngine::CSphere to;
    float fstrength;
    float fdecay;
    float felapseds;
    float fpertang;
    ::NRadEngine::C3Vector lin;
    ::NRadEngine::CRange lstrength;
    float lpertang;
    ::NRadEngine::CFlagsT<unsigned int,1> fieldtype;
    ::NRadEngine::CFlagsT<unsigned int,1> fieldmask;
    ::NRadEngine::CFlagsT<unsigned int,1> setfieldtype;
    ::NRadEngine::CFlagsT<unsigned int,1> setfieldmask;
    unsigned int fieldset;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector cellc_;
    unsigned int pad_;
    SPhApplyForceData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhApplyForceData) == 112, "sizeof NRadEngine::SPhApplyForceData");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, from) == 0, "offsetof NRadEngine::SPhApplyForceData::from");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, to) == 16, "offsetof NRadEngine::SPhApplyForceData::to");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fstrength) == 32, "offsetof NRadEngine::SPhApplyForceData::fstrength");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fdecay) == 36, "offsetof NRadEngine::SPhApplyForceData::fdecay");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, felapseds) == 40, "offsetof NRadEngine::SPhApplyForceData::felapseds");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fpertang) == 44, "offsetof NRadEngine::SPhApplyForceData::fpertang");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, lin) == 48, "offsetof NRadEngine::SPhApplyForceData::lin");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, lstrength) == 60, "offsetof NRadEngine::SPhApplyForceData::lstrength");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, lpertang) == 68, "offsetof NRadEngine::SPhApplyForceData::lpertang");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fieldtype) == 72, "offsetof NRadEngine::SPhApplyForceData::fieldtype");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fieldmask) == 76, "offsetof NRadEngine::SPhApplyForceData::fieldmask");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, setfieldtype) == 80, "offsetof NRadEngine::SPhApplyForceData::setfieldtype");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, setfieldmask) == 84, "offsetof NRadEngine::SPhApplyForceData::setfieldmask");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, fieldset) == 88, "offsetof NRadEngine::SPhApplyForceData::fieldset");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, flags) == 92, "offsetof NRadEngine::SPhApplyForceData::flags");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, cellc_) == 96, "offsetof NRadEngine::SPhApplyForceData::cellc_");
static_assert(offsetof(::NRadEngine::SPhApplyForceData, pad_) == 108, "offsetof NRadEngine::SPhApplyForceData::pad_");
namespace NRadEngine {
struct SPhForceFieldData {
public:
    ::NRadEngine::SPhApplyForceData data;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTransfQ localfrom;
    ::NRadEngine::CTransfQ localto;
    unsigned int owneridxfrom;
    unsigned int owneridxto;
    SPhForceFieldData();
    void Reset();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhForceFieldData) == 192, "sizeof NRadEngine::SPhForceFieldData");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, data) == 0, "offsetof NRadEngine::SPhForceFieldData::data");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, name) == 112, "offsetof NRadEngine::SPhForceFieldData::name");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, localfrom) == 120, "offsetof NRadEngine::SPhForceFieldData::localfrom");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, localto) == 152, "offsetof NRadEngine::SPhForceFieldData::localto");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, owneridxfrom) == 184, "offsetof NRadEngine::SPhForceFieldData::owneridxfrom");
static_assert(offsetof(::NRadEngine::SPhForceFieldData, owneridxto) == 188, "offsetof NRadEngine::SPhForceFieldData::owneridxto");
namespace NRadEngine {
struct SPhZoneData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::C3Vector size;
    float boundscellsize;
    float featurescellsize;
    float pad_;
    SPhZoneData();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SPhZoneData) == 24, "sizeof NRadEngine::SPhZoneData");
static_assert(offsetof(::NRadEngine::SPhZoneData, size) == 0, "offsetof NRadEngine::SPhZoneData::size");
static_assert(offsetof(::NRadEngine::SPhZoneData, boundscellsize) == 12, "offsetof NRadEngine::SPhZoneData::boundscellsize");
static_assert(offsetof(::NRadEngine::SPhZoneData, featurescellsize) == 16, "offsetof NRadEngine::SPhZoneData::featurescellsize");
static_assert(offsetof(::NRadEngine::SPhZoneData, pad_) == 20, "offsetof NRadEngine::SPhZoneData::pad_");
namespace NRadEngine {
class CPhData {
public:
    unsigned int bonecount;
    unsigned int fromlevel;
    ::NRadEngine::CSymbol64 luascript;
    ::NRadEngine::SPhZoneData zone;
    ::NRadEngine::CTable<::NRadEngine::SPhBodyPackage> bodies;
    ::NRadEngine::CTable<::NRadEngine::SPhEventData> events;
    ::NRadEngine::CTable<::NRadEngine::SPhScriptData> scripts;
    ::NRadEngine::CTable<::NRadEngine::CAssetID> assets;
    ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> eventshapes;
    ::NRadEngine::CTable<::NRadEngine::SPhSkeletonData> skeletons;
    ::NRadEngine::CTable<::NRadEngine::SPhPinConstraintData> pinconstraints;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData> compounds;
    ::NRadEngine::CTable<::NRadEngine::SPhForceFieldData> fields;
    CPhData();
    CPhData(const ::NRadEngine::CPhData &);
    ~CPhData();
    void Reset();
    ::NRadEngine::CPhData & operator=(const ::NRadEngine::CPhData &);
    unsigned int BoneCount() const;
    unsigned int & BoneCount();
    unsigned int FromLevel() const;
    unsigned int & FromLevel();
    const ::NRadEngine::CSymbol64 & LuaScript() const;
    ::NRadEngine::CSymbol64 & LuaScript();
    const ::NRadEngine::SPhZoneData & ZoneData() const;
    ::NRadEngine::SPhZoneData & ZoneData();
    const ::NRadEngine::CTable<::NRadEngine::SPhBodyPackage> & Bodies() const;
    ::NRadEngine::CTable<::NRadEngine::SPhBodyPackage> & Bodies();
    const ::NRadEngine::CTable<::NRadEngine::SPhEventData> & Events() const;
    ::NRadEngine::CTable<::NRadEngine::SPhEventData> & Events();
    const ::NRadEngine::CTable<::NRadEngine::SPhScriptData> & Scripts() const;
    ::NRadEngine::CTable<::NRadEngine::SPhScriptData> & Scripts();
    const ::NRadEngine::CTable<::NRadEngine::CAssetID> & Assets() const;
    ::NRadEngine::CTable<::NRadEngine::CAssetID> & Assets();
    const ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> & EventShapes() const;
    ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> & EventShapes();
    const ::NRadEngine::CTable<::NRadEngine::SPhSkeletonData> & Skeletons() const;
    ::NRadEngine::CTable<::NRadEngine::SPhSkeletonData> & Skeletons();
    const ::NRadEngine::SPhSkeletonData * PrimarySkeleton() const;
    ::NRadEngine::SPhSkeletonData * PrimarySkeleton();
    const ::NRadEngine::CTable<::NRadEngine::SPhPinConstraintData> & PinConstraints() const;
    ::NRadEngine::CTable<::NRadEngine::SPhPinConstraintData> & PinConstraints();
    const ::NRadEngine::CTable<::NRadEngine::SPhCompoundData> & Compounds() const;
    ::NRadEngine::CTable<::NRadEngine::SPhCompoundData> & Compounds();
    const ::NRadEngine::CTable<::NRadEngine::SPhForceFieldData> & Fields() const;
    ::NRadEngine::CTable<::NRadEngine::SPhForceFieldData> & Fields();
    ::NRadEngine::SPhBodyPackage & AddBody();
    ::NRadEngine::SPhEventData & AddEvent();
    ::NRadEngine::SPhEventShapeData & AddEventShape();
    ::NRadEngine::SPhSkeletonData & AddSkeleton();
    ::NRadEngine::SPhPinConstraintData & AddPinConstraint();
    ::NRadEngine::SPhCompoundData & AddCompound();
    ::NRadEngine::SPhForceFieldData & AddField();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CPhData) == 544, "sizeof NRadEngine::CPhData");
static_assert(offsetof(::NRadEngine::CPhData, bonecount) == 0, "offsetof NRadEngine::CPhData::bonecount");
static_assert(offsetof(::NRadEngine::CPhData, fromlevel) == 4, "offsetof NRadEngine::CPhData::fromlevel");
static_assert(offsetof(::NRadEngine::CPhData, luascript) == 8, "offsetof NRadEngine::CPhData::luascript");
static_assert(offsetof(::NRadEngine::CPhData, zone) == 16, "offsetof NRadEngine::CPhData::zone");
static_assert(offsetof(::NRadEngine::CPhData, bodies) == 40, "offsetof NRadEngine::CPhData::bodies");
static_assert(offsetof(::NRadEngine::CPhData, events) == 96, "offsetof NRadEngine::CPhData::events");
static_assert(offsetof(::NRadEngine::CPhData, scripts) == 152, "offsetof NRadEngine::CPhData::scripts");
static_assert(offsetof(::NRadEngine::CPhData, assets) == 208, "offsetof NRadEngine::CPhData::assets");
static_assert(offsetof(::NRadEngine::CPhData, eventshapes) == 264, "offsetof NRadEngine::CPhData::eventshapes");
static_assert(offsetof(::NRadEngine::CPhData, skeletons) == 320, "offsetof NRadEngine::CPhData::skeletons");
static_assert(offsetof(::NRadEngine::CPhData, pinconstraints) == 376, "offsetof NRadEngine::CPhData::pinconstraints");
static_assert(offsetof(::NRadEngine::CPhData, compounds) == 432, "offsetof NRadEngine::CPhData::compounds");
static_assert(offsetof(::NRadEngine::CPhData, fields) == 488, "offsetof NRadEngine::CPhData::fields");
namespace NRadEngine {
inline void SPhBodyData::Touch() { flags0.Set(0x1000000); }
}
namespace NRadEngine {
inline unsigned int SPhBodyData::Touched() const { return flags0.True(0x1000000); }
inline void SPhBodyData::ClearTouched() { flags0.Clear(0x1000000); }
}

namespace NRadEngine {
inline SPhZoneData::SPhZoneData() : size(300.0f, 300.0f, 300.0f), boundscellsize(3.0f), featurescellsize(0.5f), pad_(0.0f) {}
}

namespace NRadEngine {
inline void SPhBodyInstData::Reset() {
    transform = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    velocity = C3Vector(0.0f);
    axis = C3Vector(0.0f, 1.0f, 0.0f);
    angularvelocity = 0.0f;
}
}

#include "engine/libs/io/serializers.h"
namespace NRadEngine {
template <> inline int AttachToStream<SPhZoneData>(CStream &s, SPhZoneData &item, unsigned __int64) { return s.Read(sizeof(item), (char *)&item, 1); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SPhClusterData::SPhClusterData() : bodyidx(0xffffffff), firstbind(0xffffffff), bindcount(0), com(0.0f) {}
inline NRadEngine::SPhEventData::SPhEventData() : name(::NRadEngine::CSymbol64((__int64)-1)), eventid(::NRadEngine::CSymbol64((__int64)-1)), eventtypeflags(0), pad0_(0), pad1_(0) {}
inline NRadEngine::SPhEventShapeData::SPhEventShapeData() : position(0.0f), scale(0.0f), pad_(0) {}
inline NRadEngine::SPhJointData::SPhJointData() : name(::NRadEngine::CSymbol64((__int64)-1)), parentidx(0xffffffff), overrideidx(0xffffffff), driveridx(0xffffffff), proxyidx(0xffffffff), firstcluster(0xffffffff), clustercount(0), angles(3.14159274f), sfric(0.0f), dfric(0.0f), kbind(1.0f), kt(0.0f), kr(0.0f), ks(0.0f), breakingvel(0.0f), iterations(1), flags(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CTable<::NRadEngine::CAssetID> & NRadEngine::CPhData::Assets() { return assets; }
inline ::NRadEngine::CTable<::NRadEngine::SPhBodyPackage> & NRadEngine::CPhData::Bodies() { return bodies; }
inline ::NRadEngine::CTable<::NRadEngine::SPhCompoundData> & NRadEngine::CPhData::Compounds() { return compounds; }
inline ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> & NRadEngine::CPhData::EventShapes() { return eventshapes; }
inline ::NRadEngine::CTable<::NRadEngine::SPhEventData> & NRadEngine::CPhData::Events() { return events; }
inline ::NRadEngine::CTable<::NRadEngine::SPhForceFieldData> & NRadEngine::CPhData::Fields() { return fields; }
inline unsigned int & NRadEngine::CPhData::FromLevel() { return fromlevel; }
inline unsigned int NRadEngine::CPhData::FromLevel() const { return fromlevel; }
inline ::NRadEngine::CSymbol64 & NRadEngine::CPhData::LuaScript() { return luascript; }
inline const ::NRadEngine::CSymbol64 & NRadEngine::CPhData::LuaScript() const { return luascript; }
inline ::NRadEngine::CTable<::NRadEngine::SPhPinConstraintData> & NRadEngine::CPhData::PinConstraints() { return pinconstraints; }
inline ::NRadEngine::CTable<::NRadEngine::SPhScriptData> & NRadEngine::CPhData::Scripts() { return scripts; }
inline ::NRadEngine::CTable<::NRadEngine::SPhSkeletonData> & NRadEngine::CPhData::Skeletons() { return skeletons; }
inline ::NRadEngine::SPhZoneData & NRadEngine::CPhData::ZoneData() { return zone; }
inline const ::NRadEngine::SPhZoneData & NRadEngine::CPhData::ZoneData() const { return zone; }
inline unsigned __int64 NRadEngine::SPhBodyData::MemoryUsage() const { return geo.MemoryUsage(); }
