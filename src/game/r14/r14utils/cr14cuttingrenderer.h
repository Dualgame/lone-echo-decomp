#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SCuttingDecal; }}
namespace NRadEngine { namespace NRadGame { struct SCuttingRenderContext; }}
namespace NRadEngine { class CGRenderTargetAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { namespace NRadGame {
struct SCuttingDecal {
public:
    ::NRadEngine::C2Vector position;
    float rotation = 0.0f;
    unsigned int textureidx = 0;
    float fadetime = 0.0f;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SCuttingDecal) == 20, "sizeof NRadEngine::NRadGame::SCuttingDecal");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingDecal, position) == 0, "offsetof NRadEngine::NRadGame::SCuttingDecal::position");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingDecal, rotation) == 8, "offsetof NRadEngine::NRadGame::SCuttingDecal::rotation");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingDecal, textureidx) == 12, "offsetof NRadEngine::NRadGame::SCuttingDecal::textureidx");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingDecal, fadetime) == 16, "offsetof NRadEngine::NRadGame::SCuttingDecal::fadetime");
namespace NRadEngine { namespace NRadGame {
struct SCuttingScorchDecal {
public:
    ::NRadEngine::C2Vector position;
    float rotation = 0.0f;
    unsigned int textureidx = 0;
    float scorchintensity = 0.0f;
    float glowintensity = 0.0f;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SCuttingScorchDecal) == 24, "sizeof NRadEngine::NRadGame::SCuttingScorchDecal");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingScorchDecal, position) == 0, "offsetof NRadEngine::NRadGame::SCuttingScorchDecal::position");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingScorchDecal, rotation) == 8, "offsetof NRadEngine::NRadGame::SCuttingScorchDecal::rotation");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingScorchDecal, textureidx) == 12, "offsetof NRadEngine::NRadGame::SCuttingScorchDecal::textureidx");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingScorchDecal, scorchintensity) == 16, "offsetof NRadEngine::NRadGame::SCuttingScorchDecal::scorchintensity");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingScorchDecal, glowintensity) == 20, "offsetof NRadEngine::NRadGame::SCuttingScorchDecal::glowintensity");
namespace NRadEngine { namespace NRadGame {
struct SCuttingRenderContext {
public:
    unsigned int gridsizex = 0;
    unsigned int gridsizey = 0;
    ::NRadEngine::CGBuffer instancebuffer;
    ::NRadEngine::CGRenderTexture cutmap;
    ::NRadEngine::CGRenderTexture cutnormalsmap;
    ::NRadEngine::CGRenderTexture scorchmap;
    ::NRadEngine::CGTexture cutdecaltexture;
    ::NRadEngine::CGTexture scorchdecaltexture;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SCuttingDecal> cutdecals;
    ::NRadEngine::NRadGame::SCuttingScorchDecal scorchdecal;
    unsigned int enabled = 1;
    unsigned int clear = 1;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SCuttingRenderContext) == 1392, "sizeof NRadEngine::NRadGame::SCuttingRenderContext");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, gridsizex) == 0, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::gridsizex");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, gridsizey) == 4, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::gridsizey");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, instancebuffer) == 8, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::instancebuffer");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, cutmap) == 56, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::cutmap");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, cutnormalsmap) == 456, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::cutnormalsmap");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, scorchmap) == 856, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::scorchmap");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, cutdecaltexture) == 1256, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::cutdecaltexture");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, scorchdecaltexture) == 1280, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::scorchdecaltexture");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, cutdecals) == 1304, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::cutdecals");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, scorchdecal) == 1360, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::scorchdecal");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, enabled) == 1384, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::enabled");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingRenderContext, clear) == 1388, "offsetof NRadEngine::NRadGame::SCuttingRenderContext::clear");
namespace NRadEngine { namespace NRadGame {
struct SCuttingInstanceData {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector halfdims;
    ::NRadEngine::CQuaternion orientation;
    ::NRadEngine::C2Vector texuvstart;
    ::NRadEngine::C2Vector texuvsize;
    ::NRadEngine::C2Vector cutuvstart;
    ::NRadEngine::C2Vector cutuvsize;
    float arlayerblend;
    unsigned int padding;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SCuttingInstanceData) == 80, "sizeof NRadEngine::NRadGame::SCuttingInstanceData");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, pos) == 0, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::pos");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, halfdims) == 12, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::halfdims");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, orientation) == 24, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::orientation");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, texuvstart) == 40, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::texuvstart");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, texuvsize) == 48, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::texuvsize");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, cutuvstart) == 56, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::cutuvstart");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, cutuvsize) == 64, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::cutuvsize");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, arlayerblend) == 72, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::arlayerblend");
static_assert(offsetof(::NRadEngine::NRadGame::SCuttingInstanceData, padding) == 76, "offsetof NRadEngine::NRadGame::SCuttingInstanceData::padding");
namespace NRadEngine { namespace NRadGame {
class CR14CuttingRenderer : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SCuttingRenderContext *> rendercontexts;
    ::NRadEngine::CGRenderTargetAllocator * rtallocator;
    ::NRadEngine::CGBuffer cutdecalcb;
    ::NRadEngine::CGBuffer cutdecalib;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> cutdecalvs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> cutdecalps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> scorchdecalps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> glowfadeps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> cutnormalsvs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> cutnormalsps;
    float timedelta;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::SGBlendState glowfadeblendstate;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CR14CuttingRenderer(const ::NRadEngine::CPresenceInit &);
    virtual ~CR14CuttingRenderer();
    virtual int Initialize();
    virtual int Shutdown();
    int InitShaders();
    void ShutdownShaders();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    unsigned int HasCapture() const;
    ::NRadEngine::NRadGame::SCuttingRenderContext * CreateContext(::NRadEngine::CModel *, unsigned __int64, unsigned __int64, float);
    void DestroyContext(::NRadEngine::NRadGame::SCuttingRenderContext *);
    void Update(float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CuttingRenderer) == 1592, "sizeof NRadEngine::NRadGame::CR14CuttingRenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, rendercontexts) == 1192, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::rendercontexts");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, rtallocator) == 1248, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::rtallocator");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutdecalcb) == 1256, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutdecalcb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutdecalib) == 1304, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutdecalib");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutdecalvs) == 1352, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutdecalvs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutdecalps) == 1400, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutdecalps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, scorchdecalps) == 1432, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::scorchdecalps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, glowfadeps) == 1464, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::glowfadeps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutnormalsvs) == 1496, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutnormalsvs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, cutnormalsps) == 1544, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::cutnormalsps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, timedelta) == 1576, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::timedelta");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, padding) == 1580, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::padding");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CuttingRenderer, glowfadeblendstate) == 1584, "offsetof NRadEngine::NRadGame::CR14CuttingRenderer::glowfadeblendstate");

namespace NRadEngine { namespace NRadGame {
inline void CR14CuttingRenderer::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CuttingRenderer::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14CuttingRenderer::Identity_() { return RAD_SYM("CR14CuttingRenderer"); }
inline unsigned int NRadEngine::NRadGame::CR14CuttingRenderer::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CuttingRenderer::Category_() && a1 == ::NRadEngine::NRadGame::CR14CuttingRenderer::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14CuttingRenderer::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
