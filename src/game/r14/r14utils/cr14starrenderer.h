#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/cgtexture.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderPassMain; }
namespace NRadEngine { namespace NRadGame { struct SStarRenderingContext; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { namespace NRadGame {
struct SStarInstanceData {
public:
    float x;
    float y;
    float z;
    float r;
    float g;
    float b;
    float scale;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SStarInstanceData) == 28, "sizeof NRadEngine::NRadGame::SStarInstanceData");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, x) == 0, "offsetof NRadEngine::NRadGame::SStarInstanceData::x");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, y) == 4, "offsetof NRadEngine::NRadGame::SStarInstanceData::y");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, z) == 8, "offsetof NRadEngine::NRadGame::SStarInstanceData::z");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, r) == 12, "offsetof NRadEngine::NRadGame::SStarInstanceData::r");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, g) == 16, "offsetof NRadEngine::NRadGame::SStarInstanceData::g");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, b) == 20, "offsetof NRadEngine::NRadGame::SStarInstanceData::b");
static_assert(offsetof(::NRadEngine::NRadGame::SStarInstanceData, scale) == 24, "offsetof NRadEngine::NRadGame::SStarInstanceData::scale");
namespace NRadEngine { namespace NRadGame {
struct SStarConstants {
public:
    float sizefalloff;
    float sizemin;
    float sizemax;
    float intensityfalloff;
    float intensitymax;
    float intensity;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SStarConstants) == 24, "sizeof NRadEngine::NRadGame::SStarConstants");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, sizefalloff) == 0, "offsetof NRadEngine::NRadGame::SStarConstants::sizefalloff");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, sizemin) == 4, "offsetof NRadEngine::NRadGame::SStarConstants::sizemin");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, sizemax) == 8, "offsetof NRadEngine::NRadGame::SStarConstants::sizemax");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, intensityfalloff) == 12, "offsetof NRadEngine::NRadGame::SStarConstants::intensityfalloff");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, intensitymax) == 16, "offsetof NRadEngine::NRadGame::SStarConstants::intensitymax");
static_assert(offsetof(::NRadEngine::NRadGame::SStarConstants, intensity) == 20, "offsetof NRadEngine::NRadGame::SStarConstants::intensity");
namespace NRadEngine { namespace NRadGame {
struct SStarRenderingContext {
public:
    ::NRadEngine::NRadGame::SStarConstants constants;
    ::NRadEngine::CGBuffer starcb;
    ::NRadEngine::CGBuffer instancebuffer;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SStarRenderingContext) == 120, "sizeof NRadEngine::NRadGame::SStarRenderingContext");
static_assert(offsetof(::NRadEngine::NRadGame::SStarRenderingContext, constants) == 0, "offsetof NRadEngine::NRadGame::SStarRenderingContext::constants");
static_assert(offsetof(::NRadEngine::NRadGame::SStarRenderingContext, starcb) == 24, "offsetof NRadEngine::NRadGame::SStarRenderingContext::starcb");
static_assert(offsetof(::NRadEngine::NRadGame::SStarRenderingContext, instancebuffer) == 72, "offsetof NRadEngine::NRadGame::SStarRenderingContext::instancebuffer");
namespace NRadEngine { namespace NRadGame {
class CR14StarRenderer : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::NRadGame::SStarRenderingContext rendercontext;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vshader;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pshader;
    ::NRadEngine::CGBuffer ibuffer;
    ::NRadEngine::CGTexture texture;
    const ::NRadEngine::CGRenderPassMain * mainpass;
protected:
    int CreateContext(::NRadEngine::NRadGame::SStarRenderingContext &);
    int DestroyContext(::NRadEngine::NRadGame::SStarRenderingContext &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CR14StarRenderer(const ::NRadEngine::CPresenceInit &);
    virtual ~CR14StarRenderer();
    virtual int Initialize();
    int InitShaders();
    virtual int Shutdown();
    int ShutdownShaders();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    void SetIntensity(float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StarRenderer) == 1472, "sizeof NRadEngine::NRadGame::CR14StarRenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, rendercontext) == 1192, "offsetof NRadEngine::NRadGame::CR14StarRenderer::rendercontext");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, vshader) == 1312, "offsetof NRadEngine::NRadGame::CR14StarRenderer::vshader");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, pshader) == 1360, "offsetof NRadEngine::NRadGame::CR14StarRenderer::pshader");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, ibuffer) == 1392, "offsetof NRadEngine::NRadGame::CR14StarRenderer::ibuffer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, texture) == 1440, "offsetof NRadEngine::NRadGame::CR14StarRenderer::texture");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StarRenderer, mainpass) == 1464, "offsetof NRadEngine::NRadGame::CR14StarRenderer::mainpass");

namespace NRadEngine { namespace NRadGame { inline void CR14StarRenderer::SetIntensity(float value) { rendercontext.constants.intensity = value; } }}

namespace NRadEngine { namespace NRadGame {
inline void CR14StarRenderer::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StarRenderer::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14StarRenderer::Identity_() { return RAD_SYM("CR14StarRenderer"); }
inline unsigned int NRadEngine::NRadGame::CR14StarRenderer::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14StarRenderer::Category_() && a1 == ::NRadEngine::NRadGame::CR14StarRenderer::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14StarRenderer::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
