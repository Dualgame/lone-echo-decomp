#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGStateCache; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { struct SGGeometryShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine {
enum EShaderPermutations : int { eEngineMask = -268435456, eShaderDebug = 16777216, eShaderMain = 8, eShaderDeferred = 8, eShaderShadowMap = 16, eShaderDepthOnly = 16, eShaderPrepass = 32, eShaderSkinning = 64, eShaderMaya = 128, eShaderInstancing = 256, eShaderSkinning8 = 512, eShaderDLShadowBake = 1024, eShaderUseLMUV = 2048, eShaderDynamicInstancing = 4096, eShaderDynamicSHLighting = 8192, eShaderMorphing = 16384, eShaderSH4Bake = 524288, eShaderSG5Bake = 1048576, eShaderSG6Bake = 2097152, eShaderSG9Bake = 4194304, eShaderSG12Bake = 8388608, eShaderDitherFade = 33554432, eShaderSGPermutations = 16252928, eShaderVertexPermutations = 16960, eShaderClear2 = 1024, eShaderClear3 = 2048, eShaderClear4 = 4096, eShaderDebugVis = 1024, eShaderDebugSimpleComposite = 2048, eShaderTMHable = 16, eShaderTMDuiker = 32, eShaderTMHejl2015 = 1024, eShaderTMACES_RRT = 2048, eShaderTMDisabled = 4096, eShaderTMSimplified = 8192, eShaderFXAALvl0 = 16, eShaderFXAALvl1 = 32, eShaderFXAALvl2 = 1024, eShaderFXAALvl3 = 2048, eShaderFXAALvl4 = 4096, eShaderFXAALvl5 = 8192, eShaderFXAASharpen = 16384, eShaderLightShaftMain = 8, eShaderLightShaftShadowed = 16, eShaderLightShaftGobo = 32, eShaderLightShaftBackFace = 128, eShaderLightShaftPartial = 256, eShaderLightShaftOverdraw = 131072, eShaderLightAtten1 = 4096, eShaderLightAtten2 = 8192, eShaderLightAtten3 = 32768, eShaderAirLightMain = 8, eShaderAirLightPoint = 16, eShaderAirLightDir = 32, eShaderVolumeLightMain = 8, eShaderVolumeLightBackFace = 16, eShaderVolumeLightPartial = 32, eShaderBlurHorizontal = 8, eShaderBlurVertical = 16, eShaderHiQuality = 16, eShaderDisabled = 1048576, eShaderLines = 512, eShaderTriangles = 1024, eShaderMSAA = 2097152, eShaderMSAAPerSample = 4194304, eShaderMSAA2x = 2097152, eShaderMSAA4x = 4194304, eShaderPBFog = 8388608, eShaderEnableAltFX = 8388608, eShaderVREnabled = 33554432, eShaderVelocityTileFirstPass = 16, eShaderShadowsDirLight = 512, eShaderShadowsSpotLight = 1024, eShaderDecalDamage = 512, eShaderDecalBlood = 1024, eShaderDecalScorch = 2048, eShaderDecalEmissive = 4096, eShaderDecalSpherical = 8192, eShaderDownscaleBSpline = 32768, eShaderSkydome = 524288, eShaderStereoInstancing = 1048576, eShaderEdgeDetectCh0 = 1024, eShaderEdgeDetectCh1 = 2048, eShaderEdgeDetectCh2 = 4096, eShaderEdgeDetectCh3 = 8192, eShaderOutlineCh0 = 65536, eShaderOutlineCh1 = 131072, eShaderOutlineCh2 = 262144, eShaderOutlineCh3 = 524288 };
}
namespace NRadEngine {
class CGShaderProgram {
public:
    struct SGShaderData;
    struct SGShaderData {
    public:
        ::NRadEngine::SGVertexShader vs;
        ::NRadEngine::SGHullShader hs;
        ::NRadEngine::SGDomainShader ds;
        ::NRadEngine::SGGeometryShader gs;
        ::NRadEngine::SGPixelShader ps;
    };
    ::NRadEngine::CGShaderProgram::SGShaderData shaderdata;
    ::NRadEngine::EShaderType shadertype;
    unsigned int permutation;
    unsigned int initialized;
    unsigned int memsize;
    unsigned int shaderhash;
    ::NRadEngine::SPad<4> padding;
    CGShaderProgram() : shadertype(eInvalidShader), permutation(0xffffffff), initialized(0), memsize(0), shaderhash(0xffffffff), padding(0) {}
    ~CGShaderProgram();
    int Initialize(::NRadEngine::CGStateCache *, ::NRadEngine::EShaderType, void *, unsigned int, void *, unsigned int, unsigned int, unsigned int, ::NRadEngine::CSymbol64, unsigned int, const ::NRadEngine::CGVertexFormat &, unsigned int, const ::NRadEngine::CTable<unsigned int> &);
    void Shutdown(::NRadEngine::CGStateCache *, ::NRadEngine::CSymbol64);
    unsigned int Initialized() const;
    ::NRadEngine::EShaderType Type() const;
    unsigned int Permutation() const;
    unsigned int Hash() const;
    const ::NRadEngine::SGVertexShader & VS() const;
    const ::NRadEngine::SGHullShader & HS() const;
    const ::NRadEngine::SGDomainShader & DS() const;
    const ::NRadEngine::SGGeometryShader & GS() const;
    const ::NRadEngine::SGPixelShader & PS() const;
};
}
static_assert(sizeof(::NRadEngine::CGShaderProgram) == 80, "sizeof NRadEngine::CGShaderProgram");
static_assert(offsetof(::NRadEngine::CGShaderProgram, shaderdata) == 0, "offsetof NRadEngine::CGShaderProgram::shaderdata");
static_assert(offsetof(::NRadEngine::CGShaderProgram, shadertype) == 56, "offsetof NRadEngine::CGShaderProgram::shadertype");
static_assert(offsetof(::NRadEngine::CGShaderProgram, permutation) == 60, "offsetof NRadEngine::CGShaderProgram::permutation");
static_assert(offsetof(::NRadEngine::CGShaderProgram, initialized) == 64, "offsetof NRadEngine::CGShaderProgram::initialized");
static_assert(offsetof(::NRadEngine::CGShaderProgram, memsize) == 68, "offsetof NRadEngine::CGShaderProgram::memsize");
static_assert(offsetof(::NRadEngine::CGShaderProgram, shaderhash) == 72, "offsetof NRadEngine::CGShaderProgram::shaderhash");
static_assert(offsetof(::NRadEngine::CGShaderProgram, padding) == 76, "offsetof NRadEngine::CGShaderProgram::padding");
static_assert(sizeof(::NRadEngine::CGShaderProgram::SGShaderData) == 56, "sizeof NRadEngine::CGShaderProgram::SGShaderData");
static_assert(offsetof(::NRadEngine::CGShaderProgram::SGShaderData, vs) == 0, "offsetof NRadEngine::CGShaderProgram::SGShaderData::vs");
static_assert(offsetof(::NRadEngine::CGShaderProgram::SGShaderData, hs) == 24, "offsetof NRadEngine::CGShaderProgram::SGShaderData::hs");
static_assert(offsetof(::NRadEngine::CGShaderProgram::SGShaderData, ds) == 32, "offsetof NRadEngine::CGShaderProgram::SGShaderData::ds");
static_assert(offsetof(::NRadEngine::CGShaderProgram::SGShaderData, gs) == 40, "offsetof NRadEngine::CGShaderProgram::SGShaderData::gs");
static_assert(offsetof(::NRadEngine::CGShaderProgram::SGShaderData, ps) == 48, "offsetof NRadEngine::CGShaderProgram::SGShaderData::ps");

inline const ::NRadEngine::SGVertexShader & NRadEngine::CGShaderProgram::VS() const { return shaderdata.vs; }
inline const ::NRadEngine::SGHullShader & NRadEngine::CGShaderProgram::HS() const { return shaderdata.hs; }
inline const ::NRadEngine::SGDomainShader & NRadEngine::CGShaderProgram::DS() const { return shaderdata.ds; }
inline const ::NRadEngine::SGGeometryShader & NRadEngine::CGShaderProgram::GS() const { return shaderdata.gs; }
inline const ::NRadEngine::SGPixelShader & NRadEngine::CGShaderProgram::PS() const { return shaderdata.ps; }

namespace NRadEngine {
}

namespace NRadEngine {
inline CGShaderProgram::~CGShaderProgram() {}
}

inline unsigned int NRadEngine::CGShaderProgram::Hash() const { return shaderhash; }
inline unsigned int NRadEngine::CGShaderProgram::Initialized() const { return initialized; }
inline unsigned int NRadEngine::CGShaderProgram::Permutation() const { return permutation; }
