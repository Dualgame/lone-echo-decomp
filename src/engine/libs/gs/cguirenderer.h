#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/cguirenderpool.h"
#include "engine/libs/gs/guitypes.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cquad.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct SGUIVertex; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGUIRenderPool; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGPerPassUniforms; }
namespace NRadEngine { struct SGUIDrawData; }
namespace NRadEngine { enum EUIRenderPool : unsigned int; }
namespace NRadEngine { struct SGUIRenderContext; }
namespace NRadEngine { class CFont2; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine { union realuint32; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine {
struct SGUIVertex {
public:
    ::NRadEngine::C2Vector position;
    ::NRadEngine::C2Vector uv;
    unsigned int color;
    SGUIVertex();
    SGUIVertex(const ::NRadEngine::C2Vector &, const ::NRadEngine::C2Vector &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SGUIVertex) == 20, "sizeof NRadEngine::SGUIVertex");
static_assert(offsetof(::NRadEngine::SGUIVertex, position) == 0, "offsetof NRadEngine::SGUIVertex::position");
static_assert(offsetof(::NRadEngine::SGUIVertex, uv) == 8, "offsetof NRadEngine::SGUIVertex::uv");
static_assert(offsetof(::NRadEngine::SGUIVertex, color) == 16, "offsetof NRadEngine::SGUIVertex::color");
namespace NRadEngine {
struct SGUIConstants {
public:
    unsigned int voffset;
    unsigned int padding1_;
    unsigned int padding2_;
    unsigned int padding3_;
    ::NRadEngine::CQuad maskrects[4];
    ::NRadEngine::CQuad maskuvs[4];
    ::NRadEngine::C44Matrix world;
};
}
static_assert(sizeof(::NRadEngine::SGUIConstants) == 208, "sizeof NRadEngine::SGUIConstants");
static_assert(offsetof(::NRadEngine::SGUIConstants, voffset) == 0, "offsetof NRadEngine::SGUIConstants::voffset");
static_assert(offsetof(::NRadEngine::SGUIConstants, padding1_) == 4, "offsetof NRadEngine::SGUIConstants::padding1_");
static_assert(offsetof(::NRadEngine::SGUIConstants, padding2_) == 8, "offsetof NRadEngine::SGUIConstants::padding2_");
static_assert(offsetof(::NRadEngine::SGUIConstants, padding3_) == 12, "offsetof NRadEngine::SGUIConstants::padding3_");
static_assert(offsetof(::NRadEngine::SGUIConstants, maskrects) == 16, "offsetof NRadEngine::SGUIConstants::maskrects");
static_assert(offsetof(::NRadEngine::SGUIConstants, maskuvs) == 80, "offsetof NRadEngine::SGUIConstants::maskuvs");
static_assert(offsetof(::NRadEngine::SGUIConstants, world) == 144, "offsetof NRadEngine::SGUIConstants::world");
namespace NRadEngine {
struct SGUIRenderContext {
public:
    ::NRadEngine::SGUIDrawData drawdata;
    ::NRadEngine::realuint32 sortkey[4];
    ::NRadEngine::EUIRenderPool pool;
    unsigned int vpmask = 0xffffffff;
    ::NRadEngine::SGUIVertex *vertices = nullptr;
    unsigned short *indices = nullptr;
    unsigned int vcount = 0;
    unsigned int icount = 0;
    unsigned int ioffset = 0;
    unsigned int voffset = 0;
    unsigned int dcount = 0;
    unsigned int pad_ = 0;
};
}
static_assert(sizeof(::NRadEngine::SGUIRenderContext) == 320, "sizeof NRadEngine::SGUIRenderContext");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, drawdata) == 0, "offsetof NRadEngine::SGUIRenderContext::drawdata");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, sortkey) == 256, "offsetof NRadEngine::SGUIRenderContext::sortkey");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, pool) == 272, "offsetof NRadEngine::SGUIRenderContext::pool");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, vpmask) == 276, "offsetof NRadEngine::SGUIRenderContext::vpmask");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, vertices) == 280, "offsetof NRadEngine::SGUIRenderContext::vertices");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, indices) == 288, "offsetof NRadEngine::SGUIRenderContext::indices");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, vcount) == 296, "offsetof NRadEngine::SGUIRenderContext::vcount");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, icount) == 300, "offsetof NRadEngine::SGUIRenderContext::icount");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, ioffset) == 304, "offsetof NRadEngine::SGUIRenderContext::ioffset");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, voffset) == 308, "offsetof NRadEngine::SGUIRenderContext::voffset");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, dcount) == 312, "offsetof NRadEngine::SGUIRenderContext::dcount");
static_assert(offsetof(::NRadEngine::SGUIRenderContext, pad_) == 316, "offsetof NRadEngine::SGUIRenderContext::pad_");
namespace NRadEngine {
class CGUIRenderer {
public:
    ::NRadEngine::CGBuffer cbuffer;
    unsigned __int64 maxverts = 0;
    unsigned __int64 maxindices = 0;
    ::NRadEngine::CGBuffer vbuffer;
    ::NRadEngine::CGBuffer ibuffer;
    ::NRadEngine::SGUIVertex *vertices = nullptr;
    unsigned short *indices = nullptr;
    __int64 voffset = 0;
    __int64 ioffset = 0;
    ::NRadEngine::CGTexture white;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vshader_stereo;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pshader_stereo;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vshader;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pshader;
    ::NRadEngine::CSpinLockPtr miplock;
    ::NRadEngine::CTable<::NRadEngine::CGRenderTexture *> miptextures;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGUIRenderPool> renderpools;
protected:
    void Render(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> &, const ::NRadEngine::CTable<unsigned int> &, const ::NRadEngine::CTable<::NRadEngine::SGUIDrawData> &, unsigned __int64, unsigned int) const;
public:
    void Render(::NRadEngine::SGThreadContext &, const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> &, ::NRadEngine::EUIRenderPool, unsigned __int64) const;
protected:
    void Flush(::NRadEngine::SGUIRenderContext &) const;
    void BuildTextVertices(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::CFont2 *, const unsigned char *, float, float, float) const;
    void BuildTextVerticesWrapped(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::CFont2 *, const ::NRadEngine::CQuad &, const unsigned char *, float, float, float, const ::NRadEngine::C2Vector &) const;
public:
    void Initialize();
    void Shutdown();
    int LoadShaders();
    void Reset();
    void Clear();
    void BeginFrame();
    void EndFrame();
    void RenderMipmaps(::NRadEngine::SGThreadContext &) const;
    void UpdateMipMap(::NRadEngine::CGRenderTexture *);
    ::NRadEngine::SGUIRenderContext Begin(::NRadEngine::realuint32 * const, ::NRadEngine::EUIRenderPool, unsigned int, unsigned int);
    void End(::NRadEngine::SGUIRenderContext &);
    void ResetMasks(::NRadEngine::SGUIRenderContext &) const;
    void ResetMask(::NRadEngine::SGUIRenderContext &, unsigned int) const;
    void SetMaskRect(::NRadEngine::SGUIRenderContext &, unsigned int, ::NRadEngine::CQuad) const;
    void SetMask(::NRadEngine::SGUIRenderContext &, unsigned int, ::NRadEngine::CQuad, const ::NRadEngine::SGTexture *) const;
    void SetRenderPool(::NRadEngine::SGUIRenderContext &, ::NRadEngine::EUIRenderPool) const;
    void SetWorldTransform(::NRadEngine::SGUIRenderContext &, ::NRadEngine::C44Matrix &) const;
    void SetRenderTarget(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::SGRenderTarget &) const;
    void DrawImage(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::SGTexture *, const ::NRadEngine::CQuad &, const ::NRadEngine::CQuad &, unsigned int) const;
    void DrawRect(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::CQuad &, unsigned int) const;
    void DrawText(::NRadEngine::SGUIRenderContext &, const ::NRadEngine::CFont2 *, const ::NRadEngine::CQuad &, const char *, unsigned int, const ::NRadEngine::C2Vector &, unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::CGUIRenderer) == 480, "sizeof NRadEngine::CGUIRenderer");
static_assert(offsetof(::NRadEngine::CGUIRenderer, cbuffer) == 0, "offsetof NRadEngine::CGUIRenderer::cbuffer");
static_assert(offsetof(::NRadEngine::CGUIRenderer, maxverts) == 48, "offsetof NRadEngine::CGUIRenderer::maxverts");
static_assert(offsetof(::NRadEngine::CGUIRenderer, maxindices) == 56, "offsetof NRadEngine::CGUIRenderer::maxindices");
static_assert(offsetof(::NRadEngine::CGUIRenderer, vbuffer) == 64, "offsetof NRadEngine::CGUIRenderer::vbuffer");
static_assert(offsetof(::NRadEngine::CGUIRenderer, ibuffer) == 112, "offsetof NRadEngine::CGUIRenderer::ibuffer");
static_assert(offsetof(::NRadEngine::CGUIRenderer, vertices) == 160, "offsetof NRadEngine::CGUIRenderer::vertices");
static_assert(offsetof(::NRadEngine::CGUIRenderer, indices) == 168, "offsetof NRadEngine::CGUIRenderer::indices");
static_assert(offsetof(::NRadEngine::CGUIRenderer, voffset) == 176, "offsetof NRadEngine::CGUIRenderer::voffset");
static_assert(offsetof(::NRadEngine::CGUIRenderer, ioffset) == 184, "offsetof NRadEngine::CGUIRenderer::ioffset");
static_assert(offsetof(::NRadEngine::CGUIRenderer, white) == 192, "offsetof NRadEngine::CGUIRenderer::white");
static_assert(offsetof(::NRadEngine::CGUIRenderer, vshader_stereo) == 216, "offsetof NRadEngine::CGUIRenderer::vshader_stereo");
static_assert(offsetof(::NRadEngine::CGUIRenderer, pshader_stereo) == 264, "offsetof NRadEngine::CGUIRenderer::pshader_stereo");
static_assert(offsetof(::NRadEngine::CGUIRenderer, vshader) == 296, "offsetof NRadEngine::CGUIRenderer::vshader");
static_assert(offsetof(::NRadEngine::CGUIRenderer, pshader) == 344, "offsetof NRadEngine::CGUIRenderer::pshader");
static_assert(offsetof(::NRadEngine::CGUIRenderer, miplock) == 376, "offsetof NRadEngine::CGUIRenderer::miplock");
static_assert(offsetof(::NRadEngine::CGUIRenderer, miptextures) == 392, "offsetof NRadEngine::CGUIRenderer::miptextures");
static_assert(offsetof(::NRadEngine::CGUIRenderer, renderpools) == 448, "offsetof NRadEngine::CGUIRenderer::renderpools");

namespace NRadEngine {
extern const unsigned __int64 kUIMaxVertices;
extern const unsigned __int64 kUIMaxIndices;
}
