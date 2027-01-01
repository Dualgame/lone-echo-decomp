#pragma once

#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/cgrenderpass.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { class CGRenderTargetAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
class CR14ScanRenderer : public ::NRadEngine::CGRenderPass {
public:
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> scanrendervs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> scanrenderps;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> scancapturecs;
    unsigned int capture;
    unsigned int renderscandata;
    float scanpointsize;
    unsigned int invsamplerate;
    ::NRadEngine::CTransfQ scantransform;
    ::NRadEngine::CGRenderTexture colorcapture;
    ::NRadEngine::CGRenderTexture depthcapture;
    ::NRadEngine::C44Matrix captureinvproj;
    unsigned int capturewidth;
    unsigned int captureheight;
    ::NRadEngine::CGBuffer meshvertices;
    ::NRadEngine::CGRawIndexBuffer meshindices;
    ::NRadEngine::CGBuffer cbuffer;
    ::NRadEngine::CGBuffer capturecbuffer;
    ::NRadEngine::CGRenderTexture * displayrt;
    ::NRadEngine::CGDepthBuffer * nonmsaadepth;
    ::NRadEngine::CGRenderTargetAllocator * rtallocator;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CR14ScanRenderer::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CR14ScanRenderer(const ::NRadEngine::CPresenceInit &);
    virtual ~CR14ScanRenderer();
    virtual int Initialize();
    virtual int Shutdown();
    int InitShaders();
    void ShutdownShaders();
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64);
    const ::NRadEngine::CTransfQ & RenderingTransform() const;
    ::NRadEngine::CTransfQ & RenderingTransform();
    float PointSize() const;
    void SetPointSize(float);
    void TriggerCapture();
    unsigned int RenderingEnabled() const;
    void EnableRendering(unsigned int);
    unsigned int HasCapture() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ScanRenderer) == 2440, "sizeof NRadEngine::NRadGame::CR14ScanRenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, scanrendervs) == 1192, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::scanrendervs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, scanrenderps) == 1240, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::scanrenderps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, scancapturecs) == 1272, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::scancapturecs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, capture) == 1304, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::capture");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, renderscandata) == 1308, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::renderscandata");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, scanpointsize) == 1312, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::scanpointsize");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, invsamplerate) == 1316, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::invsamplerate");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, scantransform) == 1320, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::scantransform");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, colorcapture) == 1352, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::colorcapture");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, depthcapture) == 1752, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::depthcapture");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, captureinvproj) == 2152, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::captureinvproj");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, capturewidth) == 2216, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::capturewidth");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, captureheight) == 2220, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::captureheight");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, meshvertices) == 2224, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::meshvertices");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, meshindices) == 2272, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::meshindices");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, cbuffer) == 2320, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::cbuffer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, capturecbuffer) == 2368, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::capturecbuffer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, displayrt) == 2416, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::displayrt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, nonmsaadepth) == 2424, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::nonmsaadepth");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ScanRenderer, rtallocator) == 2432, "offsetof NRadEngine::NRadGame::CR14ScanRenderer::rtallocator");
namespace NRadEngine { namespace NRadGame {
inline void CR14ScanRenderer::EnableRendering(unsigned int enable) { renderscandata = enable; }
}}
inline void NRadEngine::NRadGame::CR14ScanRenderer::TriggerCapture() { capture = 1; }

inline unsigned int NRadEngine::NRadGame::CR14ScanRenderer::HasCapture() const { return captureheight && capturewidth; }

inline unsigned int NRadEngine::NRadGame::CR14ScanRenderer::RenderingEnabled() const { return renderscandata; }
inline ::NRadEngine::CTransfQ &NRadEngine::NRadGame::CR14ScanRenderer::RenderingTransform() { return scantransform; }

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanRenderer::Category_() { return ::NRadEngine::CGRenderPass::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14ScanRenderer::Identity_() { return RAD_SYM("CR14ScanRenderer"); }
inline unsigned int NRadEngine::NRadGame::CR14ScanRenderer::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14ScanRenderer::Category_() && a1 == ::NRadEngine::NRadGame::CR14ScanRenderer::Identity_()) return 1; return ::NRadEngine::CGRenderPass::StaticIsA(a0, a1); }
inline void NRadEngine::NRadGame::CR14ScanRenderer::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CGRenderPass::Category_(); a1 = ::NRadEngine::CGRenderPass::Identity_(); } else ::NRadEngine::CGRenderPass::StaticParentInfo(a0, a1, a2 - 1); }
