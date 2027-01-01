#include "gs/cguirenderer.h"
#include "gs/cgrendertexture.h"
#include "font/cfont2.h"
#include "font/cfont2resource.h"
#include "gs/cguirenderpool.h"
#include "gs/cgrenderconfig.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#include "gs/cgtexture.h"
#include "gs/cgtextureresource.h"
#include "numerics/cquad.h"
#include "essentials/safecast.h"
#include <float.h>
#include "gs/cgbuffer.h"
#include "gs/cgdrawdata.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgrawinterface.h"
#include "numerics/cmath.h"
#include "os/thread/csysthread.h"
#include "os/thread/csysthread_win_xb1.h"
namespace NRadEngine { unsigned __int64 ActiveLanguage(); }

namespace NRadEngine {
void CGUIRenderer::Render(SGThreadContext &context, const CGEngineUniforms<SGPerPassUniforms> &, const CTable<unsigned int> &order, const CTable<SGUIDrawData> &data, unsigned __int64 viewport, unsigned int orthographic) const
{
    RAD_ASSERT(order.Used() == data.Used());
    SGUIConstants constants;
    CGRawInterface::UnbindIAResources(context);
    const unsigned int stereo = CGRenderConfig::VREnabled() && !orthographic && viewport == 0;
    if (stereo) {
        CGRawInterface::SetVertexShader(context, vshader_stereo.Shader());
        CGRawInterface::SetPixelShader(context, pshader_stereo.Shader());
    } else {
        CGRawInterface::SetVertexShader(context, vshader.Shader());
        CGRawInterface::SetPixelShader(context, pshader.Shader());
    }
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendTransparent);
    CGRawInterface::SetVSInputBuffers(context, vbuffer.BufferInput(), 0, 0, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    const unsigned int numinstances = stereo ? 2 : 1;
    SGRenderTarget rt;
    for (unsigned int idx : order) {
        const SGUIDrawData &drawdata = data[idx];
        if (rt != drawdata.rt && !drawdata.rt.IsNull()) {
            if (!rt.IsNull())
                CGRawInterface::EndRenderTarget(context, rt);
            CGRawInterface::BeginRenderTarget(context, drawdata.rt);
            CGRawInterface::SetRenderTarget(context, drawdata.rt);
            CGRawInterface::ClearRenderTarget(context, drawdata.rt, C4Vector(0.0f, 0.0f, 0.0f, 0.0f));
            unsigned int width;
            unsigned int height;
            CGRawInterface::GetRenderTargetInfo(drawdata.rt, width, height);
            CGRawInterface::SetViewport(context, 0, 0, width, height, 0.0f, 1.0f);
            rt = drawdata.rt;
        }
        constants.world = drawdata.world;
        constants.voffset = drawdata.voffset;
        for (unsigned int i = 0; i < 4; ++i)
            constants.maskrects[i] = drawdata.maskrects[i];
        CGRawInterface::SetPSInputTextures(context, *drawdata.texture, *drawdata.masks[0], *drawdata.masks[1], *drawdata.masks[2], *drawdata.masks[3], 0);
        const_cast<CGBuffer &>(cbuffer).MapAndSetData(constants);
        cbuffer.ConstantBufferBind(context, 0x11);
        const unsigned __int64 ibstride = ibuffer.Stride() == 2 ? eIB_U16 : eIB_U32;
        CGRawInterface::DrawIndexedInstanced(context, drawdata.icount, ibuffer.IndexBuffer(), ibstride, numinstances, drawdata.ioffset);
    }
    if (!rt.IsNull())
        CGRawInterface::EndRenderTarget(context, rt);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    CGDrawDataBase::ResetCachedState();
}
}

namespace NRadEngine {
void CGUIRenderer::Flush(SGUIRenderContext &context) const
{
    if (context.drawdata.icount == 0)
        return;
    const unsigned int depthsort = context.pool == eGeometry || context.pool == eGeometryDepth || context.pool == eGeometryDepthFail;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 viewport = 0; viewport < numviewports; ++viewport) {
        if ((context.vpmask & (unsigned short)(1u << viewport)) == 0)
            continue;
        realuint32 key;
        if (depthsort)
            key = context.sortkey[viewport];
        else
            key.f = 0.0f;
        const unsigned __int64 poolidx = viewport * eNumPools + context.pool;
        RAD_ASSERT((unsigned int)context.pool < (unsigned int)eNumPools);
        CGUIRenderPool &renderpool = const_cast<CGUIRenderPool &>(renderpools[poolidx]);
        renderpool.AddRenderData(context.drawdata, key);
    }
    context.drawdata.icount = 0;
    context.drawdata.ioffset = context.ioffset;
    ++context.dcount;
}
}

namespace NRadEngine {

}

namespace NRadEngine {
void CGUIRenderer::BuildTextVertices(SGUIRenderContext &context, const CFont2 *font, const unsigned char *text, float xorigin, float y, float s) const
{
    const SFontDisplayInfo &displayinfo = font->Resource()->DisplayInfo();
    unsigned __int64 vidx = 0;
    const unsigned char *scan = text;
    unsigned int index = 0;
    float x = xorigin;
    while (*scan) {
        while (*scan && *scan != '\n') {
            unsigned short chardecimal = *scan;
            const unsigned int bytes = font->Resource()->CharDecimal(text, index, chardecimal);
            index += bytes;
            scan += bytes;
            const SFontCharInfo *ch = font->Resource()->CharInfo(chardecimal);
            if (!ch)
                continue;
            float u = (float)ch->x / (float)displayinfo.scalew;
            float v = (float)ch->y / (float)displayinfo.scaleh;
            float u2 = u + (float)ch->width / (float)displayinfo.scalew;
            float v2 = v + (float)ch->height / (float)displayinfo.scaleh;
            float a = (float)ch->advancex;
            float w = (float)ch->width;
            float h = (float)ch->height * s;
            float offsetx = (float)ch->offsetx;
            float offsety = (float)ch->offsety * s;
            C2Vector tl(x + offsetx, y + offsety);
            C2Vector br(x + w + offsetx, y + h + offsety);
            context.vertices[vidx].position = C2Vector(tl.x, tl.y);
            context.vertices[vidx + 1].position = C2Vector(tl.x, br.y);
            context.vertices[vidx + 2].position = C2Vector(br.x, br.y);
            context.vertices[vidx + 3].position = C2Vector(br.x, tl.y);
            context.vertices[vidx].uv = C2Vector(u, v);
            context.vertices[vidx + 1].uv = C2Vector(u, v2);
            context.vertices[vidx + 2].uv = C2Vector(u2, v2);
            context.vertices[vidx + 3].uv = C2Vector(u2, v);
            vidx += 4;
            x += a;
        }
        if (*scan == '\n') {
            ++scan;
            ++index;
            x = xorigin;
            y += (float)displayinfo.lineheight;
        }
    }
}
}

namespace NRadEngine {
void CGUIRenderer::BuildTextVerticesWrapped(SGUIRenderContext &context, const CFont2 *font, const CQuad &q, const unsigned char *text, float xorigin, float y, float s, const C2Vector &) const
{
    const SFontDisplayInfo &displayinfo = font->Resource()->DisplayInfo();
    const unsigned __int64 currentlanguageid = ActiveLanguage();
    unsigned __int64 vidx = 0;
    const unsigned char *scan = text;
    float x = xorigin;
    unsigned int index = 0;
    C2Vector worddimensions(0.0f);
    while (*scan) {
        while (*scan && *scan != '\n') {
            unsigned short chardecimal = *scan;
            const unsigned int bytes = font->Resource()->CharDecimal(text, index, chardecimal);
            index += bytes;
            scan += bytes;
            const SFontCharInfo *ch = font->Resource()->CharInfo(chardecimal);
            if (!ch)
                continue;
            if (currentlanguageid != 0x12 && currentlanguageid != 0x14) {
                if (chardecimal == ' ') {
                const unsigned char *wordend = scan;
                ++wordend;
                while (*wordend != ' ' && *wordend != 0 && *wordend != '\n')
                    ++wordend;
                const CFont2Resource::STextInfo textinfo = font->Resource()->TextInfo(scan, wordend, 1);
                worddimensions = textinfo.dimensions;
                if (worddimensions.x + x > q.h.x) {
                    x = xorigin - (float)ch->advancex;
                    y += (float)displayinfo.lineheight;
                }
                }
            } else {
                unsigned short nextchardecimal = *scan;
                font->Resource()->CharDecimal(text, index, nextchardecimal);
                const SFontCharInfo *nextch = font->Resource()->CharInfo(nextchardecimal);
                if (!nextch)
                    continue;
                float widthtocheck = worddimensions.x + xorigin + (float)ch->advancex;
                if (nextch->id == 0x3002)
                    widthtocheck += (float)ch->advancex;
                if (widthtocheck > q.h.x) {
                    x = xorigin;
                    y += (float)displayinfo.lineheight;
                    worddimensions.x = (float)ch->advancex;
                } else {
                    worddimensions.x += (float)ch->advancex;
                }
            }
            float u = (float)ch->x / (float)displayinfo.scalew;
            float v = (float)ch->y / (float)displayinfo.scaleh;
            float u2 = u + (float)ch->width / (float)displayinfo.scalew;
            float v2 = v + (float)ch->height / (float)displayinfo.scaleh;
            float a = (float)ch->advancex;
            float w = (float)ch->width;
            float h = (float)ch->height * s;
            float offsetx = (float)ch->offsetx;
            float offsety = (float)ch->offsety * s;
            C2Vector tl(x + offsetx, y + offsety);
            C2Vector br(x + w + offsetx, y + h + offsety);
            context.vertices[vidx].position = C2Vector(tl.x, tl.y);
            context.vertices[vidx + 1].position = C2Vector(tl.x, br.y);
            context.vertices[vidx + 2].position = C2Vector(br.x, br.y);
            context.vertices[vidx + 3].position = C2Vector(br.x, tl.y);
            context.vertices[vidx].uv = C2Vector(u, v);
            context.vertices[vidx + 1].uv = C2Vector(u, v2);
            context.vertices[vidx + 2].uv = C2Vector(u2, v2);
            context.vertices[vidx + 3].uv = C2Vector(u2, v);
            vidx += 4;
            x += a;
        }
        if (*scan == '\n') {
            ++scan;
            ++index;
            x = xorigin;
            worddimensions.x = 0.0f;
            y += (float)displayinfo.lineheight;
        }
    }
}
}

namespace NRadEngine {
void CGUIRenderer::Initialize()
{
    CAllocator &allocator = CMemoryContext::GpuStack();
    maxverts = kUIMaxVertices;
    maxindices = kUIMaxIndices;
    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGUIConstants);
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 3;
    cbinit.name = "UI Constant Buffer";
    cbuffer.Initialize(cbinit, allocator);
    SGStructuredBufferInit sbinit;
    sbinit.name = "UI Vertex Buffer";
    sbinit.stride = sizeof(SGUIVertex);
    sbinit.numelements = maxverts;
    sbinit.dynamic = 1;
    sbinit.data = nullptr;
    sbinit.lifetime = (EBufferLifetime)0;
    vbuffer.Initialize(sbinit, allocator);
    SGIndexBufferInit ibinit;
    ibinit.name = "UI Index Buffer";
    ibinit.numelements = maxindices;
    ibinit.ibtype = eIB_U16;
    ibinit.dynamic = 1;
    ibinit.data = nullptr;
    ibinit.lifetime = (EBufferLifetime)0;
    ibuffer.Initialize(ibinit, allocator);
    renderpools.InitConstruct(CGRenderConfig::MaxViewports() * eNumPools, 0, CMemoryContext::CurrentPtr());
}
}

namespace NRadEngine {

void CGUIRenderer::Shutdown()
{
    for (size_t i = 0; i < renderpools.Used(); ++i)
        CMemory::Destruct(renderpools.GetEntry(i));
    renderpools.SetUsed(0);
    cbuffer.Shutdown();
    vbuffer.Shutdown();
    ibuffer.Shutdown();
    if (CGRenderConfig::VREnabled())
    {
        vshader_stereo.Shutdown();
        pshader_stereo.Shutdown();
    }
    vshader.Shutdown();
    pshader.Shutdown();
    OutputError(white.UnloadAndShutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
int CGUIRenderer::LoadShaders()
{
    CAllocator& allocator = CMemoryContext::System();
    CArchive* archive = CGlobal<CArchive>::Instance();
    if (CGRenderConfig::VREnabled()) {
        RAD_RETURN_ON_ERROR(vshader_stereo.Initialize(RAD_SYM("gui_stereo_vs"), archive, allocator, 0));
        RAD_RETURN_ON_ERROR(pshader_stereo.Initialize(RAD_SYM("gui_stereo_ps"), archive, allocator, &vshader_stereo.resource->shaderdata->semantics));
    }
    RAD_RETURN_ON_ERROR(vshader.Initialize(RAD_SYM("gui_vs"), archive, allocator, 0));
    RAD_RETURN_ON_ERROR(pshader.Initialize(RAD_SYM("gui_ps"), archive, allocator, &vshader.resource->shaderdata->semantics));
    return white.LoadAndInit(RAD_SYM("common_white"), 0);
}
}

namespace NRadEngine {
void CGUIRenderer::Reset() {
    miptextures.RemoveAll();
    for (CGUIRenderPool &pool : renderpools)
        pool.Reset();
}
}

namespace NRadEngine {
void CGUIRenderer::BeginFrame()
{
    vertices = static_cast<SGUIVertex *>(vbuffer.Map());
    indices = static_cast<unsigned short *>(ibuffer.Map());
}
}

namespace NRadEngine {
void CGUIRenderer::EndFrame()
{
    vbuffer.Unmap();
    ibuffer.Unmap();

    vertices = nullptr;
    indices = nullptr;
    voffset = 0;
    ioffset = 0;

    for (CGUIRenderPool & pool : renderpools) {
        pool.EndRendering();
    }

    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();

    for (unsigned __int64 i = 0; i < numviewports; ++i) {
        for (unsigned __int64 j = 0; j < 3; ++j) {
            renderpools[i * eNumPools + j].SortDescendingReal();
        }
    }
}
}

namespace NRadEngine {
void CGUIRenderer::Render(SGThreadContext &context, const CGEngineUniforms<SGPerPassUniforms> &uniforms, EUIRenderPool pool, unsigned __int64 viewport) const {
    const unsigned __int64 idx = viewport * 5 + pool;
    const unsigned int orthographic = pool == 3 || pool == 4;
    if (renderpools[idx].RenderCount()) Render(context, uniforms, renderpools[idx].RenderOrder(), renderpools[idx].RenderPoolData(), viewport, orthographic);
}
}

namespace NRadEngine {
void CGUIRenderer::RenderMipmaps(SGThreadContext &context) const
{
    for (CGRenderTexture *texture : miptextures)
        texture->GenerateMipMaps(context);
}
}

namespace NRadEngine {
void CGUIRenderer::UpdateMipMap(CGRenderTexture *texture)
{
    miplock->Lock();
    miptextures.Grow(texture);
    miplock->Unlock();
}
}

namespace NRadEngine {
SGUIRenderContext CGUIRenderer::Begin(realuint32 *const sortkey, EUIRenderPool pool, unsigned int vertexcount, unsigned int indexcount)
{
    RAD_ASSERT((unsigned int)pool < renderpools.Used());
    RAD_ASSERT(vertices != nullptr);
    RAD_ASSERT(indexcount < (unsigned int)((unsigned short)-1));
    const unsigned int startvertex = (unsigned int)CSysThread::AtomicAddVariable64(&voffset, int64_(vertexcount));
    const unsigned int startindex = (unsigned int)CSysThread::AtomicAddVariable64(&ioffset, int64_(indexcount));
    if (startvertex + vertexcount > vbuffer.NumElements() || startindex + indexcount > ibuffer.NumElements()) {
        RAD_ASSERT(0);
        SGUIRenderContext context;
        return context;
    }
    SGUIRenderContext context;
    for (unsigned __int64 i = 0; i < 4; ++i)
        context.sortkey[i] = sortkey[i];
    context.drawdata.texture = white.Texture();
    context.drawdata.icount = 0;
    context.drawdata.ioffset = startindex;
    context.drawdata.voffset = startvertex;
    context.pool = pool;
    context.vertices = vertices + startvertex;
    context.indices = indices + startindex;
    context.vcount = vertexcount;
    context.icount = indexcount;
    context.ioffset = startindex;
    context.voffset = 0;
    ResetMasks(context);
    return context;
}
}

namespace NRadEngine {
void CGUIRenderer::End(SGUIRenderContext &context)
{
    Flush(context);
}
}

namespace NRadEngine {
void CGUIRenderer::ResetMasks(SGUIRenderContext &context) const
{
    Flush(context);
    for (unsigned int i = 0; i < 4; ++i) {
        context.drawdata.maskrects[i] = CQuad(-FLT_MIN, -FLT_MIN, FLT_MAX, FLT_MAX);
        context.drawdata.maskuvs[i] = CQuad(0.0f, 0.0f, 1.0f, 1.0f);
        context.drawdata.masks[i] = white.Texture();
    }
}
}

namespace NRadEngine {
void CGUIRenderer::ResetMask(SGUIRenderContext &context, unsigned int i) const
{
    context.drawdata.maskrects[i] = CQuad(-FLT_MIN, -FLT_MIN, FLT_MAX, FLT_MAX);
    context.drawdata.maskuvs[i] = CQuad(0.0f, 0.0f, 1.0f, 1.0f);
    context.drawdata.masks[i] = white.Texture();
}
}

namespace NRadEngine {
void CGUIRenderer::SetMaskRect(SGUIRenderContext &context, unsigned int i, CQuad rect) const
{
    SetMask(context, i, rect, white.Texture());
}
}

namespace NRadEngine {
void CGUIRenderer::SetMask(SGUIRenderContext &context, unsigned int i, CQuad rect, const SGTexture *t) const
{
    RAD_ASSERT(i < SGUIDrawData::kNumMasks);
    Flush(context);
    context.drawdata.maskrects[i] = rect;
    context.drawdata.masks[i] = t;
}
}

namespace NRadEngine {
void CGUIRenderer::SetRenderPool(SGUIRenderContext &context, EUIRenderPool pool) const
{
    Flush(context);
    context.pool = pool;
}
}

namespace NRadEngine {
void CGUIRenderer::SetWorldTransform(SGUIRenderContext &context, C44Matrix &world) const {
    Flush(context);
    context.drawdata.world = world;
}
}

namespace NRadEngine {
void CGUIRenderer::SetRenderTarget(SGUIRenderContext &context, const SGRenderTarget &rt) const
{
    Flush(context);
    if (rt.IsNull() || context.pool == 4)
        context.drawdata.rt = rt;
}
}

namespace NRadEngine {
void CGUIRenderer::DrawImage(SGUIRenderContext &context, const SGTexture *texture, const CQuad &quad, const CQuad &uv, unsigned int color) const
{
    if (context.vcount < 4 || context.icount < 6)
        return;
    if (!texture)
        texture = white.Texture();
    if (context.drawdata.texture != texture)
        Flush(context);
    context.drawdata.icount += 6;
    context.drawdata.texture = texture;

    context.vertices[0].position = C2Vector(quad.l.x, quad.l.y);
    context.vertices[1].position = C2Vector(quad.l.x, quad.h.y);
    context.vertices[2].position = C2Vector(quad.h.x, quad.h.y);
    context.vertices[3].position = C2Vector(quad.h.x, quad.l.y);
    context.vertices[0].uv = C2Vector(uv.l.x, uv.l.y);
    context.vertices[1].uv = C2Vector(uv.l.x, uv.h.y);
    context.vertices[2].uv = C2Vector(uv.h.x, uv.h.y);
    context.vertices[3].uv = C2Vector(uv.h.x, uv.l.y);
    context.vertices[0].color = color;
    context.vertices[1].color = color;
    context.vertices[2].color = color;
    context.vertices[3].color = color;

    context.indices[0] = uint16_(context.voffset);
    context.indices[1] = uint16_(context.voffset + 1);
    context.indices[2] = uint16_(context.voffset + 2);
    context.indices[3] = uint16_(context.voffset + 3);
    context.indices[4] = uint16_(context.voffset);
    context.indices[5] = uint16_(context.voffset + 2);

    context.vertices += 4;
    context.voffset += 4;
    context.vcount -= 4;
    context.indices += 6;
    context.ioffset += 6;
    context.icount -= 6;
}
}

namespace NRadEngine {
void CGUIRenderer::DrawRect(SGUIRenderContext &context, const CQuad &quad, unsigned int c) const
{
    DrawImage(context, white.Texture(), quad, CQuad(0.0f, 0.0f, 1.0f, 1.0f), c);
}
}

namespace NRadEngine {
void CGUIRenderer::DrawText(SGUIRenderContext &context, const CFont2 *font, const CQuad &q, const char *text, unsigned int color, const C2Vector &align, unsigned int wordwrap) const
{
    const unsigned char *utext = (const unsigned char *)text;
    const CFont2Resource::STextInfo textinfo = font->Resource()->TextInfo(utext, 0, 0);
    C2Vector dimensions = textinfo.dimensions;
    const unsigned int vertexcount = textinfo.glyphs * 4;
    const unsigned int indexcount = textinfo.glyphs * 6;
    RAD_ASSERT(context.vcount >= vertexcount);
    if (context.vcount < vertexcount)
        return;
    RAD_ASSERT(context.icount >= indexcount);
    if (context.icount < indexcount)
        return;
    Flush(context);
    float lineheight = (float)font->Resource()->DisplayInfo().lineheight;
    float x = q.l.x + (q.h.x - q.l.x) * align.x - align.x * dimensions.x;
    float y = q.l.y + (q.h.y - q.l.y) * align.y - align.y * lineheight;
    float s = CMath::Sign(q.h.y - q.l.y);
    unsigned int wraptext = 0;
    if (wordwrap) {
        const SFontCharInfo *spaceinfo = font->Resource()->CharInfo(' ');
        float spacewidth = spaceinfo ? (float)spaceinfo->advancex : 30.0f;
        wraptext = dimensions.x + spacewidth > q.h.x;
    }
    if (wraptext)
        BuildTextVerticesWrapped(context, font, q, utext, x, y, s, dimensions);
    else
        BuildTextVertices(context, font, utext, x, y, s);
    context.drawdata.texture = font->Texture().Texture();
    context.drawdata.icount = indexcount;
    for (unsigned __int64 i = 0; i < vertexcount; ++i)
        context.vertices[i].color = color;
    for (unsigned short i = 0, j = 0, k = 0; i < textinfo.glyphs; ++i, j += 6, k += 4) {
        context.indices[j] = uint16_(k + context.voffset);
        context.indices[j + 1] = uint16_(k + context.voffset + 1);
        context.indices[j + 2] = uint16_(k + context.voffset + 2);
        context.indices[j + 3] = uint16_(k + context.voffset + 3);
        context.indices[j + 4] = uint16_(k + context.voffset);
        context.indices[j + 5] = uint16_(k + context.voffset + 2);
    }
    context.vertices += vertexcount;
    context.voffset += vertexcount;
    context.vcount -= vertexcount;
    context.indices += indexcount;
    context.ioffset += indexcount;
    context.icount -= indexcount;
}
}
