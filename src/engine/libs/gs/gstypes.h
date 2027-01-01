#pragma once

#include <stddef.h>
namespace NRadEngine { struct SGRenderStateDesc; }
namespace NRadEngine {
enum EPrimType : int { ePoints = 0, eLines = 1, eLineLoop = 2, eLineStrip = 3, eTriangles = 4, eTriStrip = 5, eTriFan = 6, eQuads = 7, eQuadStrip = 8, ePolygon = 9, eRectangles = 10, ePatchList1 = 11, ePatchList2 = 12, ePatchList3 = 13, ePatchList4 = 14, ePatchList5 = 15, ePatchList6 = 16, ePatchList7 = 17, ePatchList8 = 18, ePatchList9 = 19, ePatchList10 = 20, ePatchList11 = 21, ePatchList12 = 22, ePatchList13 = 23, ePatchList14 = 24, ePatchList15 = 25, ePatchList16 = 26, ePatchList17 = 27, ePatchList18 = 28, ePatchList19 = 29, ePatchList20 = 30, ePatchList21 = 31, ePatchList22 = 32, ePatchList23 = 33, ePatchList24 = 34, ePatchList25 = 35, ePatchList26 = 36, ePatchList27 = 37, ePatchList28 = 38, ePatchList29 = 39, ePatchList30 = 40, ePatchList31 = 41, ePatchList32 = 42, eNumPrimType = 43 };
}
namespace NRadEngine {
enum EMSAAMode : unsigned int { eMSAANone = 0, eMSAA2x = 1, eMSAA4x = 2, kNumMSAAModes = 3 };
}
namespace NRadEngine {
enum EEQAASamples : int { eEQAASamples1x = 0, eEQAASamples2x = 1, eEQAASamples4x = 2, eEQAASamples8x = 3, eEQAASamples16x = 4, kNumEQAASamples = 5, eEQAASamplesDefault = 5 };
}
namespace NRadEngine {
enum EShaderType : int { eVertexShader = 0, eHullShader = 1, eDomainShader = 2, eGeometryShader = 3, ePixelShader = 4, kNumMaterialShaderTypes = 5, eComputeShader = 5, kNumShaderTypes = 6, eInvalidShader = 6 };
}
namespace NRadEngine {
enum EIndexBufferType : int { eIB_U16 = 2, eIB_U32 = 4 };
}
namespace NRadEngine {
enum ETextureFormat : int { eR8eUNORM = 0, eR8eSNORM = 1, eR8eUINT = 2, eR8eSINT = 3, eA8eUNORM = 4, eR8G8eUNORM = 5, eR8G8eSNORM = 6, eR8G8eUINT = 7, eR8G8eSINT = 8, eR8G8B8A8eUNORM = 9, eR8G8B8A8eSNORM = 10, eR8G8B8A8eUINT = 11, eR8G8B8A8eSINT = 12, eR8G8B8A8eSRGB = 13, eB8G8R8A8eUNORM = 14, eB8G8R8A8eSRGB = 15, eB8G8R8X8eUNORM = 16, eB8G8R8X8eSRGB = 17, eR16eUNORM = 18, eR16eSNORM = 19, eR16eUINT = 20, eR16eSINT = 21, eR16eFLOAT = 22, eR16G16eUNORM = 23, eR16G16eSNORM = 24, eR16G16eUINT = 25, eR16G16eSINT = 26, eR16G16eFLOAT = 27, eR16G16B16A16eUNORM = 28, eR16G16B16A16eSNORM = 29, eR16G16B16A16eUINT = 30, eR16G16B16A16eSINT = 31, eR16G16B16A16eFLOAT = 32, eR32eUINT = 33, eR32eSINT = 34, eR32eFLOAT = 35, eR32G32eUINT = 36, eR32G32eSINT = 37, eR32G32eFLOAT = 38, eR32G32B32eUINT = 39, eR32G32B32eSINT = 40, eR32G32B32eFLOAT = 41, eR32G32B32A32eUINT = 42, eR32G32B32A32eSINT = 43, eR32G32B32A32eFLOAT = 44, eR10G10B10A2eUNORM = 45, eR10G10B10A2eUINT = 46, eR11G11B10eFLOAT = 47, eR9G9B9E5eFLOAT = 48, eBC1eUNORM = 49, eBC1eSRGB = 50, eBC2eUNORM = 51, eBC2eSRGB = 52, eBC3eUNORM = 53, eBC3eSRGB = 54, eBC4eUNORM = 55, eBC4eSNORM = 56, eBC5eUNORM = 57, eBC5eSNORM = 58, eBC6UeFLOAT = 59, eBC6SeFLOAT = 60, eBC7eUNORM = 61, eBC7eSRGB = 62, eD16eUNORM = 63, eD24eS8eUNORM = 64, eD32eFLOAT = 65, eD32eS8x24eFLOAT = 66, kNumTextureFormats = 67, kDepthFormatStart = 63, kNumDepthFormats = 4, kBCFormatStart = 49, kNumBCFormats = 14, kInvalidTextureFormat = 67 };
}
namespace NRadEngine {
enum ETileMode : int { eTileDefault = 0, eTileLinear = 1, eTileInvalid = 2, kNumTileModeFormats = 2 };
}
namespace NRadEngine {
enum EMeshOutlineMode : unsigned int { eOutlineDisabled = 0, eOutlineChannel0 = 1, eOutlineChannel1 = 2, eOutlineChannel2 = 3, eOutlineChannel3 = 4, eOutlineDepthFailChannel0 = 5, eOutlineDepthFailChannel1 = 6, eOutlineDepthFailChannel2 = 7, eOutlineDepthFailChannel3 = 8, kNumOutlineModes = 9, kNumOutlineChannels = 4 };
}
namespace NRadEngine {
enum EIndirectOffset : int { eDrawIndirectVertexCount = 0, eDrawIndirectInstanceCount = 4, eDrawIndirectStartVertex = 8, eDrawIndirectStartInstance = 12, eDrawIndexedIndirectIndexCount = 0, eDrawIndexedIndirectInstanceCount = 4, eDrawIndexedIndirectStartIndex = 8, eDrawIndexedIndirectBaseVertex = 12, eDrawIndexedIndirectStartInstance = 16, eDispatchIndirectTGCountX = 0, eDispatchIndirectTGCountY = 4, eDispatchIndirectTGCountZ = 8 };
}
namespace NRadEngine {
enum EAppendConsumeOffset : int { eAppendConsumeOffsetPS = 0, eAppendConsumeOffsetCS0 = 32, eAppendConsumeOffsetCS1 = 64, eAppendConsumeOffsetCS2 = 96, eAppendConsumeOffsetCS3 = 128, eAppendConsumeOffsetAsyncCS0 = 48736, eAppendConsumeOffsetAsyncCS1 = 48768, eAppendConsumeOffsetAsyncCS2 = 48800, eAppendConsumeOffsetAsyncCS3 = 48832, eAppendConsumeOffsetAsyncCS4 = 48864 };
}
namespace NRadEngine {
struct SGDrawIndirectInit {
    SGDrawIndirectInit();
    unsigned int vertexcount;
    unsigned int instancecount;
    unsigned int startvertex;
    unsigned int startinstance;
};
}
static_assert(sizeof(::NRadEngine::SGDrawIndirectInit) == 16, "sizeof NRadEngine::SGDrawIndirectInit");
static_assert(offsetof(::NRadEngine::SGDrawIndirectInit, vertexcount) == 0, "offsetof NRadEngine::SGDrawIndirectInit::vertexcount");
static_assert(offsetof(::NRadEngine::SGDrawIndirectInit, instancecount) == 4, "offsetof NRadEngine::SGDrawIndirectInit::instancecount");
static_assert(offsetof(::NRadEngine::SGDrawIndirectInit, startvertex) == 8, "offsetof NRadEngine::SGDrawIndirectInit::startvertex");
static_assert(offsetof(::NRadEngine::SGDrawIndirectInit, startinstance) == 12, "offsetof NRadEngine::SGDrawIndirectInit::startinstance");
namespace NRadEngine {
struct SGDrawIndexedIndirectInit {
    SGDrawIndexedIndirectInit();
    unsigned int indexcount;
    unsigned int instancecount;
    unsigned int startindex;
    unsigned int basevertex;
    unsigned int startinstance;
};
}
static_assert(sizeof(::NRadEngine::SGDrawIndexedIndirectInit) == 20, "sizeof NRadEngine::SGDrawIndexedIndirectInit");
static_assert(offsetof(::NRadEngine::SGDrawIndexedIndirectInit, indexcount) == 0, "offsetof NRadEngine::SGDrawIndexedIndirectInit::indexcount");
static_assert(offsetof(::NRadEngine::SGDrawIndexedIndirectInit, instancecount) == 4, "offsetof NRadEngine::SGDrawIndexedIndirectInit::instancecount");
static_assert(offsetof(::NRadEngine::SGDrawIndexedIndirectInit, startindex) == 8, "offsetof NRadEngine::SGDrawIndexedIndirectInit::startindex");
static_assert(offsetof(::NRadEngine::SGDrawIndexedIndirectInit, basevertex) == 12, "offsetof NRadEngine::SGDrawIndexedIndirectInit::basevertex");
static_assert(offsetof(::NRadEngine::SGDrawIndexedIndirectInit, startinstance) == 16, "offsetof NRadEngine::SGDrawIndexedIndirectInit::startinstance");
namespace NRadEngine {
struct SGDispatchIndirectInit {
    SGDispatchIndirectInit();
    unsigned int tgcountx;
    unsigned int tgcounty;
    unsigned int tgcountz;
};
}
static_assert(sizeof(::NRadEngine::SGDispatchIndirectInit) == 12, "sizeof NRadEngine::SGDispatchIndirectInit");
static_assert(offsetof(::NRadEngine::SGDispatchIndirectInit, tgcountx) == 0, "offsetof NRadEngine::SGDispatchIndirectInit::tgcountx");
static_assert(offsetof(::NRadEngine::SGDispatchIndirectInit, tgcounty) == 4, "offsetof NRadEngine::SGDispatchIndirectInit::tgcounty");
static_assert(offsetof(::NRadEngine::SGDispatchIndirectInit, tgcountz) == 8, "offsetof NRadEngine::SGDispatchIndirectInit::tgcountz");
namespace NRadEngine {
enum EBlendEq : int { eEqAdd = 0, eEqMin = 1, eEqMax = 2, eEqSub = 3, eEqRevSub = 4, eEqRevSubSigned = 5, eEqAddSigned = 6, eEqRevAddSigned = 7, eEqNone = 8, kNumBlendEq = 9 };
}
namespace NRadEngine {
enum EBlendFunc : int { eBlendZero = 0, eBlendOne = 1, eSrcColor = 2, eInvSrcColor = 3, eSrcAlpha = 4, eInvSrcAlpha = 5, eDstAlpha = 6, eInvDstAlpha = 7, eDstColor = 8, eInvDstColor = 9, eSrcASaturate = 10, eConstantColor = 11, eInvConstantColor = 12, eConstantAlpha = 13, eInvConstantAlpha = 14, eSrc1Color = 15, eInvSrc1Color = 16, eSrc1Alpha = 17, eInvSrc1Alpha = 18, kNumBlendFunc = 19 };
}
namespace NRadEngine {
enum EColorWrite : int { eWriteR = 1, eWriteG = 2, eWriteB = 4, eWriteA = 8, eWriteC = 15 };
}
namespace NRadEngine {
enum EBlendMode : int { eBlendOpaque = 0, eBlendAdditive = 1, eBlendSubtractive = 2, eBlendMultiply = 3, eBlendDarken = 4, eBlendLighten = 5, eBlendScreen = 6, eBlendTransparent = 7, eBlendLinearDodge = 8, eBlendLinearBurn = 9, eBlendSkirt = 10, eBlendPremultipledAlpha = 11, eBlendTranslucent = 12, eBlendMin = 13, eBlendMax = 14, eBlendAlphaToCoverage = 15, eBlendNoColorWrites = 16, eBlendReverseSubtractive = 17, kNumBlendModes = 18 };
}
namespace NRadEngine {
struct SGRTBlendStateDesc {
public:
    unsigned int enable;
    ::NRadEngine::EBlendEq coloreq;
    ::NRadEngine::EBlendEq alphaeq;
    ::NRadEngine::EBlendFunc colorsrcop;
    ::NRadEngine::EBlendFunc colordestop;
    ::NRadEngine::EBlendFunc alphasrcop;
    ::NRadEngine::EBlendFunc alphadestop;
    unsigned int colorwritemask;
    SGRTBlendStateDesc();
};
}
static_assert(sizeof(::NRadEngine::SGRTBlendStateDesc) == 32, "sizeof NRadEngine::SGRTBlendStateDesc");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, enable) == 0, "offsetof NRadEngine::SGRTBlendStateDesc::enable");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, coloreq) == 4, "offsetof NRadEngine::SGRTBlendStateDesc::coloreq");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, alphaeq) == 8, "offsetof NRadEngine::SGRTBlendStateDesc::alphaeq");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, colorsrcop) == 12, "offsetof NRadEngine::SGRTBlendStateDesc::colorsrcop");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, colordestop) == 16, "offsetof NRadEngine::SGRTBlendStateDesc::colordestop");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, alphasrcop) == 20, "offsetof NRadEngine::SGRTBlendStateDesc::alphasrcop");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, alphadestop) == 24, "offsetof NRadEngine::SGRTBlendStateDesc::alphadestop");
static_assert(offsetof(::NRadEngine::SGRTBlendStateDesc, colorwritemask) == 28, "offsetof NRadEngine::SGRTBlendStateDesc::colorwritemask");
namespace NRadEngine {
struct SGBlendStateDesc {
public:
    unsigned int alphatocoverage;
    unsigned int seperateblend;
    ::NRadEngine::SGRTBlendStateDesc rtblends[8];
    SGBlendStateDesc();
};
}
static_assert(sizeof(::NRadEngine::SGBlendStateDesc) == 264, "sizeof NRadEngine::SGBlendStateDesc");
static_assert(offsetof(::NRadEngine::SGBlendStateDesc, alphatocoverage) == 0, "offsetof NRadEngine::SGBlendStateDesc::alphatocoverage");
static_assert(offsetof(::NRadEngine::SGBlendStateDesc, seperateblend) == 4, "offsetof NRadEngine::SGBlendStateDesc::seperateblend");
static_assert(offsetof(::NRadEngine::SGBlendStateDesc, rtblends) == 8, "offsetof NRadEngine::SGBlendStateDesc::rtblends");
namespace NRadEngine {
enum ERasterizerState : int { eRSBackFaceCull = 0, eRSFrontFaceCull = 1, eRSNoCull = 2, eRSBackFaceCullNoZClip = 3, kNumRasterizerStates = 4 };
}
namespace NRadEngine {
enum EStandardDepthStencilStates : unsigned int { eDSNoDepthTest = 0, eDSDepthTest = 1, eDSDepthWrite = 2, eDSDepthFail = 3, eDSDepthFailOrEqual = 4, eDSDepthEqual = 5, eDSDepthFill = 6, kNumStandardDepthStencilStates = 7 };
}
namespace NRadEngine {
enum EWindowMode : int { eWindowed = 0, eFullScreen = 1, eBorderless = 2 };
}
namespace NRadEngine {
enum EParticleQualityLevel : unsigned int { eParticleQualityLow = 1, eParticleQualityMedium = 2, eParticleQualityHi = 4, kNumParticleQualityLevels = 3, eParticleQualityAll = 7 };
}
namespace NRadEngine {
struct SGRenderTargetLayout {
public:
    ::NRadEngine::ETextureFormat rtformats[8];
    ::NRadEngine::ETextureFormat depthformat;
    ::NRadEngine::EMSAAMode msaamode;
    SGRenderTargetLayout();
    unsigned int IsValid() const;
};
}
static_assert(sizeof(::NRadEngine::SGRenderTargetLayout) == 40, "sizeof NRadEngine::SGRenderTargetLayout");
static_assert(offsetof(::NRadEngine::SGRenderTargetLayout, rtformats) == 0, "offsetof NRadEngine::SGRenderTargetLayout::rtformats");
static_assert(offsetof(::NRadEngine::SGRenderTargetLayout, depthformat) == 32, "offsetof NRadEngine::SGRenderTargetLayout::depthformat");
static_assert(offsetof(::NRadEngine::SGRenderTargetLayout, msaamode) == 36, "offsetof NRadEngine::SGRenderTargetLayout::msaamode");
namespace NRadEngine {
struct SGRenderStateDesc {
public:
    ::NRadEngine::ERasterizerState rsstate = ::NRadEngine::kNumRasterizerStates;
    unsigned int dsstate = 0xffffffff;
    ::NRadEngine::EBlendMode blendmode = ::NRadEngine::kNumBlendModes;
    unsigned int rtlayoutidx = 0xffffffff;
    unsigned int IsValid() const;
    static ::NRadEngine::SGRenderStateDesc DummyState();
};
}
static_assert(sizeof(::NRadEngine::SGRenderStateDesc) == 16, "sizeof NRadEngine::SGRenderStateDesc");
static_assert(offsetof(::NRadEngine::SGRenderStateDesc, rsstate) == 0, "offsetof NRadEngine::SGRenderStateDesc::rsstate");
static_assert(offsetof(::NRadEngine::SGRenderStateDesc, dsstate) == 4, "offsetof NRadEngine::SGRenderStateDesc::dsstate");
static_assert(offsetof(::NRadEngine::SGRenderStateDesc, blendmode) == 8, "offsetof NRadEngine::SGRenderStateDesc::blendmode");
static_assert(offsetof(::NRadEngine::SGRenderStateDesc, rtlayoutidx) == 12, "offsetof NRadEngine::SGRenderStateDesc::rtlayoutidx");
namespace NRadEngine {
struct SGDisplayMode {
public:
    unsigned int width = 0;
    unsigned int height = 0;
    unsigned int refreshnumerator = 0;
    unsigned int refreshdenominator = 0;
};
}
static_assert(sizeof(::NRadEngine::SGDisplayMode) == 16, "sizeof NRadEngine::SGDisplayMode");
static_assert(offsetof(::NRadEngine::SGDisplayMode, width) == 0, "offsetof NRadEngine::SGDisplayMode::width");
static_assert(offsetof(::NRadEngine::SGDisplayMode, height) == 4, "offsetof NRadEngine::SGDisplayMode::height");
static_assert(offsetof(::NRadEngine::SGDisplayMode, refreshnumerator) == 8, "offsetof NRadEngine::SGDisplayMode::refreshnumerator");
static_assert(offsetof(::NRadEngine::SGDisplayMode, refreshdenominator) == 12, "offsetof NRadEngine::SGDisplayMode::refreshdenominator");
namespace NRadEngine {
struct SGDisplayModeRange {
public:
    unsigned int first = 0;
    unsigned int count = 0;
};
}
static_assert(sizeof(::NRadEngine::SGDisplayModeRange) == 8, "sizeof NRadEngine::SGDisplayModeRange");
static_assert(offsetof(::NRadEngine::SGDisplayModeRange, first) == 0, "offsetof NRadEngine::SGDisplayModeRange::first");
static_assert(offsetof(::NRadEngine::SGDisplayModeRange, count) == 4, "offsetof NRadEngine::SGDisplayModeRange::count");
namespace NRadEngine {
enum EDescriptorType : unsigned int { eDTShaderResource = 0, eDTRenderTarget = 1, eDTDepthStencil = 2, eDTSampler = 3, kNumDescriptorTypes = 4, eUnknownDescriptorType = 4 };
}

inline ::NRadEngine::SGRenderStateDesc NRadEngine::SGRenderStateDesc::DummyState() { ::NRadEngine::SGRenderStateDesc desc; desc.rsstate = ::NRadEngine::eRSNoCull; desc.dsstate = 0; desc.blendmode = ::NRadEngine::eBlendOpaque; desc.rtlayoutidx = 0; return desc; }

namespace NRadEngine {
inline unsigned int operator==(const SGDisplayMode &a, const SGDisplayMode &b)
{
    return a.width == b.width && a.height == b.height && a.refreshnumerator == b.refreshnumerator && a.refreshdenominator == b.refreshdenominator;
}
}

inline NRadEngine::SGRTBlendStateDesc::SGRTBlendStateDesc()
    : enable(0), coloreq(eEqAdd), alphaeq(eEqAdd), colorsrcop(eBlendOne), colordestop(eBlendZero), alphasrcop(eBlendOne), alphadestop(eBlendZero), colorwritemask(0xf) {}

inline NRadEngine::SGRenderTargetLayout::SGRenderTargetLayout() : depthformat((::NRadEngine::ETextureFormat)0x43), msaamode((::NRadEngine::EMSAAMode)3)
{
    for (unsigned __int64 i = 0; i < 8; ++i)
        rtformats[i] = (::NRadEngine::ETextureFormat)0x43;
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGBlendStateDesc::SGBlendStateDesc() : alphatocoverage(0), seperateblend(0) {}
inline NRadEngine::SGDispatchIndirectInit::SGDispatchIndirectInit() : tgcountx(1), tgcounty(1), tgcountz(1) {}
inline NRadEngine::SGDrawIndirectInit::SGDrawIndirectInit() : vertexcount(0), instancecount(1), startvertex(0), startinstance(0) {}
