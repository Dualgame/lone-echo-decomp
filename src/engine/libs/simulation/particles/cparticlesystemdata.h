#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/csignaltransform.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CRange; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EBlendMode : int; }
namespace NRadEngine { struct SParticleSignalTransform; }
namespace NRadEngine {
struct SParticleSignalTransform {
public:
    ::NRadEngine::CSignalTransform t;
    unsigned int funcof;
    unsigned int padding;
    SParticleSignalTransform();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SParticleSignalTransform) == 48, "sizeof NRadEngine::SParticleSignalTransform");
static_assert(offsetof(::NRadEngine::SParticleSignalTransform, t) == 0, "offsetof NRadEngine::SParticleSignalTransform::t");
static_assert(offsetof(::NRadEngine::SParticleSignalTransform, funcof) == 40, "offsetof NRadEngine::SParticleSignalTransform::funcof");
static_assert(offsetof(::NRadEngine::SParticleSignalTransform, padding) == 44, "offsetof NRadEngine::SParticleSignalTransform::padding");
namespace NRadEngine {
class CParticleSystemData {
public:
    enum EParm : int { eForcesX = 0, eForcesY = 1, eForcesZ = 2, eSysScale = 3, eUser0 = 4, eUser1 = 5, eERate = 6, eEOuter = 7, eEInner = 8, eESpread = 9, eEOffset = 10, eELife = 11, eESpeed = 12, eEInvMass = 13, eEScale = 14, eERed = 15, eEGreen = 16, eEBlue = 17, eEAlpha = 18, eEUVMinU = 19, eEUVMinV = 20, eEUVMaxU = 21, eEUVMaxV = 22, eEUVScale = 23, eEUVAngle = 24, ePForcesX = 25, ePForcesY = 26, ePForcesZ = 27, ePInvMassD = 28, ePScale = 29, ePRedD = 30, ePGreenD = 31, ePBlueD = 32, ePAlphaD = 33, ePUVMinU = 34, ePUVMinV = 35, ePUVMaxU = 36, ePUVMaxV = 37, ePUVScale = 38, ePUVAngle = 39, eUnused0 = 40, eUnused1 = 41, ePSpeedScale = 42, eEOrientX = 43, eEOrientY = 44, eEOrientZ = 45, eEAngVelX = 46, eEAngVelY = 47, eEAngVelZ = 48, ePAngVelX = 49, ePAngVelY = 50, ePAngVelZ = 51, ePConservePos = 52, ePConserveRot = 53, eParmsCount = 54 };
    enum EParmFuncOf : int { eFSystemAge = 0, eFSilenceAge = 1, eFSystemPosX = 2, eFSystemPosY = 3, eFSystemPosZ = 4, eFSceneSystemPosX = 5, eFSceneSystemPosY = 6, eFSceneSystemPosZ = 7, eFForcesX = 8, eFForcesY = 9, eFForcesZ = 10, eFUser0 = 11, eFUser1 = 12, eFRandomPerStep = 13, eFRandom = 14, eFUnused0 = 15, eFUnused1 = 16, eFUnused2 = 17, eFUVMinU = 18, eFUVMinV = 19, eFUVMaxU = 20, eFUVMaxV = 21, eFParticleAge = 22, eFParticlePosX = 23, eFParticlePosY = 24, eFParticlePosZ = 25, eFParticleForcesX = 26, eFParticleForcesY = 27, eFParticleForcesZ = 28, eFParticleSpeedSq = 29, eFParticleInvMass = 30, eFParticleScale = 31, eFParticleUVMinU = 32, eFParticleUVMinV = 33, eFParticleUVMaxU = 34, eFParticleUVMaxV = 35, eFParticleUVScale = 36, eFParticleUVAngle = 37, eFParticleSpeedScale = 38, eFCustomSignal0 = 39, eFCustomSignal1 = 40, eFCustomSignal2 = 41, eFCustomSignal3 = 42, eFCustomSignal4 = 43, eParmFuncOfCount = 44 };
    enum EParmOp : int { eIgnore = 0, eAdd = 1, eSubtract = 2, eMultiply = 3, eReplace = 4, eRandomizedAdd = 5, eRandomizedSubtract = 6, eRandomizedMultiply = 7, eRandomizedReplace = 8, eParmOpCount = 9 };
    enum ERenderMode : int { eQuads = 7, eRibbonQuads = 43 };
    enum EBillboardMode : int { eBillboardCameraFacing = 0, eBillboardLocalXZ = 1, eBillboardLocalXY = 2, eBillboardAlignVelocity = 3, eBillboardAlignLocalY = 4, eBillboardNone = 5 };
    struct SQRef {
    public:
        unsigned int qindex;
        unsigned int qop;
        unsigned int qfunc;
        unsigned int qopder;
        int Serialize(::NRadEngine::CSerializer &);
    };
    enum EEmitterType : int { eEmitterTypeBox = 0, eEmitterTypeSphere = 1, eEmitterTypeCylinder = 2 };
    ::NRadEngine::CParticleSystemData::EEmitterType EmitterType() const;
    enum EOptions : int { eQuadEmitter = 0x1, eUniformColor = 0x2, eInertialFrame = 0x4, eSphereEmitter = 0x8, eOneCycle = 0x10, eInertialVelocity = 0x20, eSceneCoord = 0x100, eBurstEmit = 0x200, eTangentEmit = 0x400, eBBAlignLocalViewer = 0x800, eDeleteSpawned = 0x1000, eClampTexture = 0x2000, eScaleWithSystem = 0x4000, eNoDepthTest = 0x8000, eFastMode = 0x10000, eCollision = 0x20000, eDeathOnCollision = 0x40000, eSpawnOnCollision = 0x80000, eSpawnOrientation = 0x100000, eSpawnScale = 0x200000, eSpawnColor = 0x400000, eNoBehindTest = 0x800000, eRenderOffset = 0x1000000, eDoubleFacing = 0x2000000, eBlur = 0x4000000, eBloom = 0x8000000, eWaveDistortion = 0x10000000, eHeatDistortion = 0x20000000, eAmbientLighting = 0x40000000, eRotateBillboards = (int)0x80000000 };
    enum ENormalMode : int { eFlat = 0, eAuto = 0, eRounded25 = 1, eRounded50 = 2, eRounded75 = 3, eRounded100 = 4 };
    struct SQRef;
    ::NRadEngine::CFlagsT<unsigned __int64,1> opts;
    ::NRadEngine::CSymbol64 qfncs[16];
    ::NRadEngine::CParticleSystemData::SQRef qrefs[54];
    ::NRadEngine::CSymbol64 material;
    ::NRadEngine::CSymbol64 shaderset;
    ::NRadEngine::CSymbol64 spawnd;
    float intro;
    ::NRadEngine::CRange cycle;
    ::NRadEngine::CRange silence;
    ::NRadEngine::C3Vector forces;
    float sscale;
    float user0;
    float user1;
    float erate;
    float eouter;
    float einner;
    float espread;
    ::NRadEngine::CRange eoffset;
    ::NRadEngine::CRange elife;
    ::NRadEngine::CRange espeed;
    ::NRadEngine::CRange eimass;
    ::NRadEngine::CRange escale;
    ::NRadEngine::CRange ered;
    ::NRadEngine::CRange egreen;
    ::NRadEngine::CRange eblue;
    ::NRadEngine::CRange ealpha;
    ::NRadEngine::C2Vector euvmin;
    ::NRadEngine::C2Vector euvmax;
    ::NRadEngine::CRange euvscale;
    ::NRadEngine::CRange euvangle;
    ::NRadEngine::CRange orientx;
    ::NRadEngine::CRange orienty;
    ::NRadEngine::CRange orientz;
    ::NRadEngine::CRange angvelx;
    ::NRadEngine::CRange angvely;
    ::NRadEngine::CRange angvelz;
    ::NRadEngine::CRange conservepos;
    ::NRadEngine::CRange conserverot;
    float ivscale;
    float velstretch;
    float scalex;
    float scaley;
    int rmode;
    int bbmode;
    float boundsize;
    int blendmode;
    ::NRadEngine::CRange rfade;
    int sortgroup;
    float coffset;
    float crestit;
    float spawnage;
    float spawnodds;
    int nmlmode;
    ::NRadEngine::CRange initialflipbook;
    int maxparticles;
    ::NRadEngine::SParticleSignalTransform pst[5];
    ::NRadEngine::C3Vector visboxoffset;
    ::NRadEngine::C3Vector visboxsize;
    CParticleSystemData();
    ~CParticleSystemData();
    void Initialize();
    float IntroLength() const;
    const ::NRadEngine::CRange & CycleLength() const;
    const ::NRadEngine::CRange & SilenceLength() const;
    unsigned int OnlyOneCycle() const;
    unsigned int UseSceneCoordinates() const;
    unsigned int BurstEmission() const;
    unsigned int TangentEmission() const;
    ::NRadEngine::CParticleSystemData::EBillboardMode BillboardMode() const;
    unsigned int ClampTexture() const;
    unsigned int ScaleWithSystem() const;
    unsigned int DisableDepthTesting() const;
    unsigned int DisableBehindCameraTest() const;
    unsigned int UseRenderOffset() const;
    unsigned int DoubleFacing() const;
    unsigned int EnableCollision() const;
    unsigned int DeathOnCollision() const;
    float CollisionPlaneOffset() const;
    float RestitutionFactor() const;
    const ::NRadEngine::C3Vector & Forces() const;
    float SystemScale() const;
    float User0() const;
    float User1() const;
    float EmitRate() const;
    unsigned int CircleEmitter() const;
    unsigned int QuadEmitter() const;
    unsigned int SphereEmitter() const;
    float EmitRadius() const;
    float EmitInnerRadius() const;
    float EmitQuadWidth() const;
    float EmitQuadDepth() const;
    float EmitSpread() const;
    const ::NRadEngine::CRange & EmitOffset() const;
    const ::NRadEngine::CRange & LifeTime() const;
    const ::NRadEngine::CRange & InitialSpeed() const;
    const ::NRadEngine::CRange & InitialInverseMass() const;
    const ::NRadEngine::CRange & InitialScale() const;
    const ::NRadEngine::CRange & InitialRed() const;
    const ::NRadEngine::CRange & InitialGreen() const;
    const ::NRadEngine::CRange & InitialBlue() const;
    const ::NRadEngine::CRange & InitialAlpha() const;
    const ::NRadEngine::C2Vector & InitialUVMin() const;
    const ::NRadEngine::C2Vector & InitialUVMax() const;
    const ::NRadEngine::CRange & InitialUVScale() const;
    const ::NRadEngine::CRange & InitialUVAngle() const;
    const ::NRadEngine::CRange & InitialOrientX() const;
    const ::NRadEngine::CRange & InitialOrientY() const;
    const ::NRadEngine::CRange & InitialOrientZ() const;
    const ::NRadEngine::CRange & InitialAngVelX() const;
    const ::NRadEngine::CRange & InitialAngVelY() const;
    const ::NRadEngine::CRange & InitialAngVelZ() const;
    const ::NRadEngine::CRange & ConservePos() const;
    const ::NRadEngine::CRange & ConserveRot() const;
    const ::NRadEngine::CRange & InitialFlipbook() const;
    int MaxParticles() const;
    unsigned int EmitUniformColor() const;
    unsigned int AutoInertialFrame() const;
    unsigned int AutoInertialVelocity() const;
    float InertialVelocityScale() const;
    ::NRadEngine::CSymbol64 Material() const;
    ::NRadEngine::CSymbol64 ShaderSet() const;
    const ::NRadEngine::CSymbol64 Quantizer(unsigned __int64) const;
    unsigned int ParameterQ(::NRadEngine::CParticleSystemData::EParm) const;
    ::NRadEngine::CParticleSystemData::EParmOp ParameterOp(::NRadEngine::CParticleSystemData::EParm) const;
    unsigned int ParameterOpDerivativeMode(::NRadEngine::CParticleSystemData::EParm) const;
    ::NRadEngine::CParticleSystemData::EParmFuncOf ParameterFuncOf(::NRadEngine::CParticleSystemData::EParm) const;
    ::NRadEngine::CSymbol64 SpawnSystem() const;
    float SpawnAge() const;
    float SpawnOdds() const;
    unsigned int SpawnOnCollision() const;
    unsigned int SpawnInheritsOrientation() const;
    unsigned int SpawnInheritsScale() const;
    unsigned int SpawnInheritsColor() const;
    unsigned int FastMode() const;
    unsigned int Blur() const;
    unsigned int Bloom() const;
    unsigned int WaveDistort() const;
    unsigned int HeatDistort() const;
    unsigned int UseAmbientLighting() const;
    unsigned int BBLocalViewer() const;
    unsigned int RotateBillboards() const;
    ::NRadEngine::CParticleSystemData::ERenderMode RenderMode() const;
    float BoundSize() const;
    ::NRadEngine::EBlendMode BlendMode() const;
    const ::NRadEngine::CRange & FadingRange() const;
    ::NRadEngine::CParticleSystemData::ENormalMode NormalMode() const;
    int SortingGroup() const;
    float ScaleX() const;
    float ScaleY() const;
    float VelStretch() const;
    const ::NRadEngine::SParticleSignalTransform & SignalTransform(unsigned int) const;
    void SetIntroLength(float);
    ::NRadEngine::CRange & CycleLength_();
    ::NRadEngine::CRange & SilenceLength_();
    const ::NRadEngine::C3Vector & VisibilityBoxOffset() const;
    const ::NRadEngine::C3Vector & VisibilityBoxSize() const;
    void SetOptions(::NRadEngine::CFlagsT<unsigned __int64,1>);
    void SetOnlyOneCycle(unsigned int);
    void SetUseSceneCoordinates(unsigned int);
    void SetBurstEmission(unsigned int);
    void SetTangentEmission(unsigned int);
    void SetBillboardMode(::NRadEngine::CParticleSystemData::EBillboardMode);
    void SetClampTexture(unsigned int);
    void SetScaleWithSystem(unsigned int);
    void SetDisableDepthTesting(unsigned int);
    void SetDisableBehindCameraTest(unsigned int);
    void SetUseRenderOffset(unsigned int);
    void SetDoubleFacing(unsigned int);
    ::NRadEngine::C3Vector & Forces_();
    void SetSystemScale(float);
    void SetUser0(float);
    void SetUser1(float);
    void SetEnableCollision(unsigned int);
    void SetDeathOnCollision(unsigned int);
    void SetCollisionPlaneOffset(float);
    void SetRestitutionFactor(float);
    void SetCircleEmitter();
    void SetQuadEmitter();
    void SetSphereEmitter();
    void SetEmitRadius(float);
    void SetEmitInnerRadius(float);
    void SetEmitQuadWidth(float);
    void SetEmitQuadDepth(float);
    void SetEmitSpread(float);
    ::NRadEngine::CRange & EmitOffset_();
    void SetEmitRate(float);
    ::NRadEngine::CRange & LifeTime_();
    ::NRadEngine::CRange & InitialSpeed_();
    ::NRadEngine::CRange & InitialInverseMass_();
    ::NRadEngine::CRange & InitialScale_();
    ::NRadEngine::CRange & InitialRed_();
    ::NRadEngine::CRange & InitialGreen_();
    ::NRadEngine::CRange & InitialBlue_();
    ::NRadEngine::CRange & InitialAlpha_();
    ::NRadEngine::C2Vector & InitialUVMin_();
    ::NRadEngine::C2Vector & InitialUVMax_();
    ::NRadEngine::CRange & InitialUVScale_();
    ::NRadEngine::CRange & InitialUVAngle_();
    ::NRadEngine::CRange & InitialOrientX_();
    ::NRadEngine::CRange & InitialOrientY_();
    ::NRadEngine::CRange & InitialOrientZ_();
    ::NRadEngine::CRange & InitialAngVelX_();
    ::NRadEngine::CRange & InitialAngVelY_();
    ::NRadEngine::CRange & InitialAngVelZ_();
    ::NRadEngine::CRange & FadingRange_();
    void SetEmitUniformColor(unsigned int);
    void SetAutoInertialFrame(unsigned int);
    void SetAutoInertialVelocity(unsigned int);
    void SetInertialVelocityScale(float);
    void SetQuantizer(unsigned __int64, ::NRadEngine::CSymbol64);
    void SetSQRef(unsigned __int64, const ::NRadEngine::CParticleSystemData::SQRef &);
    void SetMaterial(::NRadEngine::CSymbol64);
    void SetShaderSet(::NRadEngine::CSymbol64);
    void SetParameterQ(::NRadEngine::CParticleSystemData::EParm, unsigned int);
    void SetParameterOp(::NRadEngine::CParticleSystemData::EParm, ::NRadEngine::CParticleSystemData::EParmOp);
    void SetParameterOpDerivativeMode(::NRadEngine::CParticleSystemData::EParm, unsigned int);
    void SetParameterFuncOf(::NRadEngine::CParticleSystemData::EParm, ::NRadEngine::CParticleSystemData::EParmFuncOf);
    void SetSpawnSystem(::NRadEngine::CSymbol64);
    void SetSpawnAge(float);
    void SetSpawnOdds(float);
    void SetSpawnOnCollision(unsigned int);
    void SetSpawnInheritsOrientation(unsigned int);
    void SetSpawnInheritsScale(unsigned int);
    void SetSpawnInheritsColor(unsigned int);
    void SetFastMode(unsigned int);
    void SetBlur(unsigned int);
    void SetBloom(unsigned int);
    void SetWaveDistort(unsigned int);
    void SetHeatDistort(unsigned int);
    void SetUseAmbientLighting(unsigned int);
    void SetRenderMode(::NRadEngine::CParticleSystemData::ERenderMode);
    void SetBoundSize(float);
    void SetBlendMode(::NRadEngine::EBlendMode);
    void SetFadingRange(const ::NRadEngine::CRange &);
    void SetNormalMode(::NRadEngine::CParticleSystemData::ENormalMode);
    void SetSortingGroup(int);
    void SetVelocityStretch(float);
    void SetConservePos(const ::NRadEngine::CRange &);
    void SetConserveRot(const ::NRadEngine::CRange &);
    void SetInitialFlipbookRange(const ::NRadEngine::CRange &);
    void SetMaxParticles(const int);
    void SetSignalTransform(const ::NRadEngine::SParticleSignalTransform &, unsigned int);
    void SetVisibilityBoxOffset(const ::NRadEngine::C3Vector &);
    void SetVisibilityBoxSize(const ::NRadEngine::C3Vector &);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CParticleSystemData) == 1592, "sizeof NRadEngine::CParticleSystemData");
static_assert(offsetof(::NRadEngine::CParticleSystemData, opts) == 0, "offsetof NRadEngine::CParticleSystemData::opts");
static_assert(offsetof(::NRadEngine::CParticleSystemData, qfncs) == 8, "offsetof NRadEngine::CParticleSystemData::qfncs");
static_assert(offsetof(::NRadEngine::CParticleSystemData, qrefs) == 136, "offsetof NRadEngine::CParticleSystemData::qrefs");
static_assert(offsetof(::NRadEngine::CParticleSystemData, material) == 1000, "offsetof NRadEngine::CParticleSystemData::material");
static_assert(offsetof(::NRadEngine::CParticleSystemData, shaderset) == 1008, "offsetof NRadEngine::CParticleSystemData::shaderset");
static_assert(offsetof(::NRadEngine::CParticleSystemData, spawnd) == 1016, "offsetof NRadEngine::CParticleSystemData::spawnd");
static_assert(offsetof(::NRadEngine::CParticleSystemData, intro) == 1024, "offsetof NRadEngine::CParticleSystemData::intro");
static_assert(offsetof(::NRadEngine::CParticleSystemData, cycle) == 1028, "offsetof NRadEngine::CParticleSystemData::cycle");
static_assert(offsetof(::NRadEngine::CParticleSystemData, silence) == 1036, "offsetof NRadEngine::CParticleSystemData::silence");
static_assert(offsetof(::NRadEngine::CParticleSystemData, forces) == 1044, "offsetof NRadEngine::CParticleSystemData::forces");
static_assert(offsetof(::NRadEngine::CParticleSystemData, sscale) == 1056, "offsetof NRadEngine::CParticleSystemData::sscale");
static_assert(offsetof(::NRadEngine::CParticleSystemData, user0) == 1060, "offsetof NRadEngine::CParticleSystemData::user0");
static_assert(offsetof(::NRadEngine::CParticleSystemData, user1) == 1064, "offsetof NRadEngine::CParticleSystemData::user1");
static_assert(offsetof(::NRadEngine::CParticleSystemData, erate) == 1068, "offsetof NRadEngine::CParticleSystemData::erate");
static_assert(offsetof(::NRadEngine::CParticleSystemData, eouter) == 1072, "offsetof NRadEngine::CParticleSystemData::eouter");
static_assert(offsetof(::NRadEngine::CParticleSystemData, einner) == 1076, "offsetof NRadEngine::CParticleSystemData::einner");
static_assert(offsetof(::NRadEngine::CParticleSystemData, espread) == 1080, "offsetof NRadEngine::CParticleSystemData::espread");
static_assert(offsetof(::NRadEngine::CParticleSystemData, eoffset) == 1084, "offsetof NRadEngine::CParticleSystemData::eoffset");
static_assert(offsetof(::NRadEngine::CParticleSystemData, elife) == 1092, "offsetof NRadEngine::CParticleSystemData::elife");
static_assert(offsetof(::NRadEngine::CParticleSystemData, espeed) == 1100, "offsetof NRadEngine::CParticleSystemData::espeed");
static_assert(offsetof(::NRadEngine::CParticleSystemData, eimass) == 1108, "offsetof NRadEngine::CParticleSystemData::eimass");
static_assert(offsetof(::NRadEngine::CParticleSystemData, escale) == 1116, "offsetof NRadEngine::CParticleSystemData::escale");
static_assert(offsetof(::NRadEngine::CParticleSystemData, ered) == 1124, "offsetof NRadEngine::CParticleSystemData::ered");
static_assert(offsetof(::NRadEngine::CParticleSystemData, egreen) == 1132, "offsetof NRadEngine::CParticleSystemData::egreen");
static_assert(offsetof(::NRadEngine::CParticleSystemData, eblue) == 1140, "offsetof NRadEngine::CParticleSystemData::eblue");
static_assert(offsetof(::NRadEngine::CParticleSystemData, ealpha) == 1148, "offsetof NRadEngine::CParticleSystemData::ealpha");
static_assert(offsetof(::NRadEngine::CParticleSystemData, euvmin) == 1156, "offsetof NRadEngine::CParticleSystemData::euvmin");
static_assert(offsetof(::NRadEngine::CParticleSystemData, euvmax) == 1164, "offsetof NRadEngine::CParticleSystemData::euvmax");
static_assert(offsetof(::NRadEngine::CParticleSystemData, euvscale) == 1172, "offsetof NRadEngine::CParticleSystemData::euvscale");
static_assert(offsetof(::NRadEngine::CParticleSystemData, euvangle) == 1180, "offsetof NRadEngine::CParticleSystemData::euvangle");
static_assert(offsetof(::NRadEngine::CParticleSystemData, orientx) == 1188, "offsetof NRadEngine::CParticleSystemData::orientx");
static_assert(offsetof(::NRadEngine::CParticleSystemData, orienty) == 1196, "offsetof NRadEngine::CParticleSystemData::orienty");
static_assert(offsetof(::NRadEngine::CParticleSystemData, orientz) == 1204, "offsetof NRadEngine::CParticleSystemData::orientz");
static_assert(offsetof(::NRadEngine::CParticleSystemData, angvelx) == 1212, "offsetof NRadEngine::CParticleSystemData::angvelx");
static_assert(offsetof(::NRadEngine::CParticleSystemData, angvely) == 1220, "offsetof NRadEngine::CParticleSystemData::angvely");
static_assert(offsetof(::NRadEngine::CParticleSystemData, angvelz) == 1228, "offsetof NRadEngine::CParticleSystemData::angvelz");
static_assert(offsetof(::NRadEngine::CParticleSystemData, conservepos) == 1236, "offsetof NRadEngine::CParticleSystemData::conservepos");
static_assert(offsetof(::NRadEngine::CParticleSystemData, conserverot) == 1244, "offsetof NRadEngine::CParticleSystemData::conserverot");
static_assert(offsetof(::NRadEngine::CParticleSystemData, ivscale) == 1252, "offsetof NRadEngine::CParticleSystemData::ivscale");
static_assert(offsetof(::NRadEngine::CParticleSystemData, velstretch) == 1256, "offsetof NRadEngine::CParticleSystemData::velstretch");
static_assert(offsetof(::NRadEngine::CParticleSystemData, scalex) == 1260, "offsetof NRadEngine::CParticleSystemData::scalex");
static_assert(offsetof(::NRadEngine::CParticleSystemData, scaley) == 1264, "offsetof NRadEngine::CParticleSystemData::scaley");
static_assert(offsetof(::NRadEngine::CParticleSystemData, rmode) == 1268, "offsetof NRadEngine::CParticleSystemData::rmode");
static_assert(offsetof(::NRadEngine::CParticleSystemData, bbmode) == 1272, "offsetof NRadEngine::CParticleSystemData::bbmode");
static_assert(offsetof(::NRadEngine::CParticleSystemData, boundsize) == 1276, "offsetof NRadEngine::CParticleSystemData::boundsize");
static_assert(offsetof(::NRadEngine::CParticleSystemData, blendmode) == 1280, "offsetof NRadEngine::CParticleSystemData::blendmode");
static_assert(offsetof(::NRadEngine::CParticleSystemData, rfade) == 1284, "offsetof NRadEngine::CParticleSystemData::rfade");
static_assert(offsetof(::NRadEngine::CParticleSystemData, sortgroup) == 1292, "offsetof NRadEngine::CParticleSystemData::sortgroup");
static_assert(offsetof(::NRadEngine::CParticleSystemData, coffset) == 1296, "offsetof NRadEngine::CParticleSystemData::coffset");
static_assert(offsetof(::NRadEngine::CParticleSystemData, crestit) == 1300, "offsetof NRadEngine::CParticleSystemData::crestit");
static_assert(offsetof(::NRadEngine::CParticleSystemData, spawnage) == 1304, "offsetof NRadEngine::CParticleSystemData::spawnage");
static_assert(offsetof(::NRadEngine::CParticleSystemData, spawnodds) == 1308, "offsetof NRadEngine::CParticleSystemData::spawnodds");
static_assert(offsetof(::NRadEngine::CParticleSystemData, nmlmode) == 1312, "offsetof NRadEngine::CParticleSystemData::nmlmode");
static_assert(offsetof(::NRadEngine::CParticleSystemData, initialflipbook) == 1316, "offsetof NRadEngine::CParticleSystemData::initialflipbook");
static_assert(offsetof(::NRadEngine::CParticleSystemData, maxparticles) == 1324, "offsetof NRadEngine::CParticleSystemData::maxparticles");
static_assert(offsetof(::NRadEngine::CParticleSystemData, pst) == 1328, "offsetof NRadEngine::CParticleSystemData::pst");
static_assert(offsetof(::NRadEngine::CParticleSystemData, visboxoffset) == 1568, "offsetof NRadEngine::CParticleSystemData::visboxoffset");
static_assert(offsetof(::NRadEngine::CParticleSystemData, visboxsize) == 1580, "offsetof NRadEngine::CParticleSystemData::visboxsize");
static_assert(sizeof(::NRadEngine::CParticleSystemData::SQRef) == 16, "sizeof NRadEngine::CParticleSystemData::SQRef");
static_assert(offsetof(::NRadEngine::CParticleSystemData::SQRef, qindex) == 0, "offsetof NRadEngine::CParticleSystemData::SQRef::qindex");
static_assert(offsetof(::NRadEngine::CParticleSystemData::SQRef, qop) == 4, "offsetof NRadEngine::CParticleSystemData::SQRef::qop");
static_assert(offsetof(::NRadEngine::CParticleSystemData::SQRef, qfunc) == 8, "offsetof NRadEngine::CParticleSystemData::SQRef::qfunc");
static_assert(offsetof(::NRadEngine::CParticleSystemData::SQRef, qopder) == 12, "offsetof NRadEngine::CParticleSystemData::SQRef::qopder");
#include "engine/libs/containers/cmemblock.h"
namespace NRadEngine {
inline unsigned int CParticleSystemData::ParameterQ(EParm p) const { RAD_ASSERT(p < eParmsCount); RAD_ASSERT(qrefs[p].qindex == 31 || qrefs[p].qindex < 16); return qrefs[p].qindex; }
inline unsigned int CParticleSystemData::ParameterOpDerivativeMode(EParm p) const { RAD_ASSERT(p < eParmsCount); return qrefs[p].qopder; }
inline CParticleSystemData::EParmFuncOf CParticleSystemData::ParameterFuncOf(EParm p) const { RAD_ASSERT(p < eParmsCount); return (EParmFuncOf)qrefs[p].qfunc; }
inline const SParticleSignalTransform &CParticleSystemData::SignalTransform(unsigned int i) const { RAD_ASSERT(i >= 0 && i < 5); return pst[i]; }
}

inline unsigned int NRadEngine::CParticleSystemData::RotateBillboards() const { return opts.True(eRotateBillboards); }

inline const ::NRadEngine::CSymbol64 NRadEngine::CParticleSystemData::Quantizer(unsigned __int64 i) const { return i < 16 ? qfncs[i] : CSymbol64(kEmptySymbol); }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SParticleSignalTransform::SParticleSignalTransform() : funcof(0xffffffff), padding(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CParticleSystemData::AutoInertialFrame() const { return opts.True(4); }
inline unsigned int NRadEngine::CParticleSystemData::AutoInertialVelocity() const { return opts.True(32); }
inline unsigned int NRadEngine::CParticleSystemData::BBLocalViewer() const { return opts.True(2048); }
inline ::NRadEngine::CParticleSystemData::EBillboardMode NRadEngine::CParticleSystemData::BillboardMode() const { return (::NRadEngine::CParticleSystemData::EBillboardMode)bbmode; }
inline unsigned int NRadEngine::CParticleSystemData::BurstEmission() const { return opts.True(512); }
inline float NRadEngine::CParticleSystemData::CollisionPlaneOffset() const { return coffset; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::ConservePos() const { return conservepos; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::ConserveRot() const { return conserverot; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::CycleLength() const { return cycle; }
inline unsigned int NRadEngine::CParticleSystemData::DeathOnCollision() const { return opts.True(262144); }
inline float NRadEngine::CParticleSystemData::EmitInnerRadius() const { return einner; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::EmitOffset() const { return eoffset; }
inline float NRadEngine::CParticleSystemData::EmitRadius() const { return eouter; }
inline float NRadEngine::CParticleSystemData::EmitRate() const { return erate; }
inline float NRadEngine::CParticleSystemData::EmitSpread() const { return espread; }
inline unsigned int NRadEngine::CParticleSystemData::EmitUniformColor() const { return opts.True(2); }
inline unsigned int NRadEngine::CParticleSystemData::EnableCollision() const { return opts.True(131072); }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::FadingRange() const { return rfade; }
inline const ::NRadEngine::C3Vector & NRadEngine::CParticleSystemData::Forces() const { return forces; }
inline float NRadEngine::CParticleSystemData::InertialVelocityScale() const { return ivscale; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialAlpha() const { return ealpha; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialAngVelX() const { return angvelx; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialAngVelY() const { return angvely; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialAngVelZ() const { return angvelz; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialBlue() const { return eblue; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialFlipbook() const { return initialflipbook; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialGreen() const { return egreen; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialInverseMass() const { return eimass; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialOrientX() const { return orientx; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialOrientY() const { return orienty; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialOrientZ() const { return orientz; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialRed() const { return ered; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialScale() const { return escale; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialSpeed() const { return espeed; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialUVAngle() const { return euvangle; }
inline const ::NRadEngine::C2Vector & NRadEngine::CParticleSystemData::InitialUVMax() const { return euvmax; }
inline const ::NRadEngine::C2Vector & NRadEngine::CParticleSystemData::InitialUVMin() const { return euvmin; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::InitialUVScale() const { return euvscale; }
inline float NRadEngine::CParticleSystemData::IntroLength() const { return intro; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::LifeTime() const { return elife; }
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystemData::Material() const { return material; }
inline int NRadEngine::CParticleSystemData::MaxParticles() const { return maxparticles; }
inline ::NRadEngine::CParticleSystemData::ENormalMode NRadEngine::CParticleSystemData::NormalMode() const { return (::NRadEngine::CParticleSystemData::ENormalMode)nmlmode; }
inline unsigned int NRadEngine::CParticleSystemData::OnlyOneCycle() const { return opts.True(16); }
inline unsigned int NRadEngine::CParticleSystemData::QuadEmitter() const { return opts.True(1); }
inline float NRadEngine::CParticleSystemData::RestitutionFactor() const { return crestit; }
inline unsigned int NRadEngine::CParticleSystemData::ScaleWithSystem() const { return opts.True(16384); }
inline float NRadEngine::CParticleSystemData::ScaleX() const { return scalex; }
inline float NRadEngine::CParticleSystemData::ScaleY() const { return scaley; }
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystemData::ShaderSet() const { return shaderset; }
inline const ::NRadEngine::CRange & NRadEngine::CParticleSystemData::SilenceLength() const { return silence; }
inline float NRadEngine::CParticleSystemData::SpawnAge() const { return spawnage; }
inline unsigned int NRadEngine::CParticleSystemData::SpawnInheritsColor() const { return opts.True(4194304); }
inline unsigned int NRadEngine::CParticleSystemData::SpawnInheritsOrientation() const { return opts.True(1048576); }
inline unsigned int NRadEngine::CParticleSystemData::SpawnInheritsScale() const { return opts.True(2097152); }
inline float NRadEngine::CParticleSystemData::SpawnOdds() const { return spawnodds; }
inline unsigned int NRadEngine::CParticleSystemData::SpawnOnCollision() const { return opts.True(524288); }
inline ::NRadEngine::CSymbol64 NRadEngine::CParticleSystemData::SpawnSystem() const { return spawnd; }
inline unsigned int NRadEngine::CParticleSystemData::SphereEmitter() const { return opts.True(8); }
inline float NRadEngine::CParticleSystemData::SystemScale() const { return sscale; }
inline unsigned int NRadEngine::CParticleSystemData::TangentEmission() const { return opts.True(1024); }
inline unsigned int NRadEngine::CParticleSystemData::UseAmbientLighting() const { return opts.True(1073741824); }
inline unsigned int NRadEngine::CParticleSystemData::UseSceneCoordinates() const { return opts.True(256); }
inline float NRadEngine::CParticleSystemData::User0() const { return user0; }
inline float NRadEngine::CParticleSystemData::User1() const { return user1; }
inline float NRadEngine::CParticleSystemData::VelStretch() const { return velstretch; }
