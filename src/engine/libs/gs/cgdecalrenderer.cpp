#include "gs/cgdecalrenderer.h"
#include "gs/data/decaltypes.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgbuffer.h"
#include "gs/gstypes_win7.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgdrawdata.h"
#include "gs/gstypes.h"
#include "gs/cgmaterial.h"
#include "gs/cgrendertargetstate.h"
#include "gs/cgvertexbuffer.h"
#include "gs/cgindexbuffer.h"
#include "gs/data/cgshape.h"
#include "gs/data/cgvertexformat.h"
#include "essentials/cmemorycontext.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"

namespace NRadEngine {
void SetDecalData(SGDecalData &data, const SGDamageDecal &decal)
{
    data.transform = decal.transform;
    data.viewproj = decal.viewproj;
    data.textureidx = decal.idx;
    data.focus = decal.focus;
    data.intensity = decal.intensity;
    data.padding = 0u;
}
}

namespace NRadEngine {
void SetDecalData(SGDecalData &data, const SGBloodDecal &decal) {
    data.transform = decal.transform;
    data.viewproj = decal.viewproj;
    data.textureidx = decal.idx;
    data.focus = 1.0f;
    data.intensity = decal.intensity;
    data.padding = 0;
}

void SetDecalData(SGDecalData &data, const SGScorchDecal &decal) {
    data.transform = decal.transform;
    data.viewproj = decal.viewproj;
    data.textureidx = decal.idx;
    data.focus = 1.0f;
    data.intensity = decal.intensity;
    data.padding = 0;
}

void SetDecalData(SGDecalData &data, const SGEmissiveDecal &decal) {
    data.transform = decal.transform;
    data.viewproj = decal.viewproj;
    data.textureidx = 0;
    data.focus = decal.alphascale;
    data.intensity = decal.intensity;
    data.padding = 0;
}
}
namespace NRadEngine {
template <typename T>
void FlushBatch(SGThreadContext &context, unsigned __int64 vpidx, const CTable<T> &decals, CGBuffer &decalbuffer, SGDecalDraw &drawdata, unsigned __int64 batchstart, unsigned __int64 batchend, const SGTexture *tex0, const SGTexture *tex1)
{
    RAD_ASSERT(batchend - batchstart > 0);
    unsigned __int64 drawcount = 0;
    const unsigned short viewportmask = (unsigned short)(1 << vpidx);
    SGDecalData *mapped = decalbuffer.Map<SGDecalData>();
    for (unsigned __int64 i = batchstart; i < batchend; i++) {
        const T &decal = decals[i];
        if (decal.viewportmask & viewportmask) {
            SetDecalData(mapped[drawcount], decal);
            drawcount++;
        }
    }
    decalbuffer.Unmap();
    RAD_ASSERT(drawcount > 0);
    RAD_ASSERT(drawcount <= kMaxBatchSize);
    drawdata.draw.SetInstanceCount((unsigned int)drawcount);
    if (drawdata.texslot0 != (unsigned __int64)-1)
        drawdata.draw.OverrideTexture(tex0, drawdata.texslot0, ePixelShader);
    if (drawdata.texslot1 != (unsigned __int64)-1)
        drawdata.draw.OverrideTexture(tex1, drawdata.texslot1, ePixelShader);
    drawdata.draw.Render(context, 0, 0xffffffff);
}

}

namespace NRadEngine {
static inline void GetTextures(const SGDamageDecal &decal, const SGTexture *&tex0, const SGTexture *&tex1)
{
    tex0 = decal.heightmap;
    tex1 = decal.layerblendmap;
}

static inline void GetTextures(const SGBloodDecal &decal, const SGTexture *&tex0, const SGTexture *&)
{
    tex0 = decal.heightmap;
}

static inline void GetTextures(const SGScorchDecal &decal, const SGTexture *&tex0, const SGTexture *&)
{
    tex0 = decal.scorchmap;
}

static inline void GetTextures(const SGEmissiveDecal &decal, const SGTexture *&tex0, const SGTexture *&)
{
    tex0 = decal.emissivemap;
}

template <typename T>
void RenderDecalType(SGThreadContext &context, unsigned __int64 vpidx, const CTable<T> &decals, CGBuffer &decalbuffer, SGDecalDraw &drawdata)
{
    const SGTexture *currtex0 = nullptr;
    const SGTexture *currtex1 = nullptr;
    unsigned __int64 batchstart = 0;
    unsigned __int64 batchend = 0;
    unsigned __int64 drawcount = 0;
    const unsigned short viewportmask = (unsigned short)(1 << vpidx);
    const unsigned __int64 numdecals = decals.Used();
    for (unsigned __int64 i = 0; i < numdecals; ++i) {
        const T &decal = decals[i];
        if ((decal.viewportmask & viewportmask) == 0) {
            ++batchend;
            continue;
        }
        const SGTexture *tex0 = nullptr;
        const SGTexture *tex1 = nullptr;
        GetTextures(decal, tex0, tex1);
        const unsigned int texchanged = tex0 != currtex0 || tex1 != currtex1;
        if ((texchanged && drawcount > 0) || drawcount == 64) {
            FlushBatch(context, vpidx, decals, decalbuffer, drawdata, batchstart, batchend, currtex0, currtex1);
            batchstart = i;
            drawcount = 0;
        }
        currtex0 = tex0;
        currtex1 = tex1;
        ++batchend;
        ++drawcount;
    }
    if (drawcount > 0)
        FlushBatch(context, vpidx, decals, decalbuffer, drawdata, batchstart, batchend, currtex0, currtex1);
}

}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
static int InitDecalDraw(SGDecalDraw &decaldraw, const SGDrawDataInit &baseinit, unsigned int permutation, CSymbol64 texname0, CSymbol64 texname1, const CGBuffer &decalbuffer)
{
    SGDrawDataInit init = baseinit;
    init.permutation = permutation;
    if (CGRenderConfig::VREnabled()) {
        init.permutation |= 0x100000;
        init.stereoinstancing = 1;
    }
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (!init.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdecalrenderer.cpp", 0xc2, RAD_SYM("RAD:CODE ERROR"), "Decal material doesn't have the required permutation");

    CGDrawData &draw = decaldraw.draw;
    RAD_CHECK_RETURN(draw.Initialize(init));
    if (texname0 != kEmptySymbol) {
        decaldraw.texslot0 = draw.FindOverrideSlot(texname0, ePixelShader);
        if (decaldraw.texslot0 == (unsigned __int64)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdecalrenderer.cpp", 0xcc, RAD_SYM("RAD:CODE ERROR"), "Couldn't find texture slot to override on decal material");
    }
    if (texname1 != kEmptySymbol) {
        decaldraw.texslot1 = draw.FindOverrideSlot(texname1, ePixelShader);
        if (decaldraw.texslot1 == (unsigned __int64)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdecalrenderer.cpp", 0xd3, RAD_SYM("RAD:CODE ERROR"), "Couldn't find texture slot to override on decal material");
    }
    decaldraw.bufferslotvs = draw.FindOverrideSlot(RAD_SYM("decalbuffer"), eVertexShader);
    if (decaldraw.bufferslotvs == (unsigned __int64)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdecalrenderer.cpp", 0xd9, RAD_SYM("RAD:CODE ERROR"), "Couldn't find VS decal buffer slot to override on decal material");
    decaldraw.bufferslotps = draw.FindOverrideSlot(RAD_SYM("decalbuffer"), ePixelShader);
    if (decaldraw.bufferslotps == (unsigned __int64)-1)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdecalrenderer.cpp", 0xde, RAD_SYM("RAD:CODE ERROR"), "Couldn't find PS decal buffer slot to override on decal material");
    draw.OverrideBuffer(&decalbuffer.BufferInput(), decaldraw.bufferslotvs, eVertexShader);
    draw.OverrideBuffer(&decalbuffer.BufferInput(), decaldraw.bufferslotps, ePixelShader);
    return 0;
}
}

namespace NRadEngine {
int CGDecalRenderer::Initialize(const CGRenderTargetState &decalrtstate, const CGRenderTargetState &transparentrtstate)
{
    CAllocator &gpustack = CMemoryContext::GpuStack();
    RAD_CHECK_RETURN(material.LoadAndInit(RAD_SYM("decal"), 1));
    material.SetBlendMode(eBlendAdditive);

    CGVertexFormat fmt;
    fmt.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    C3Vector verts[8];
    unsigned short indices[36];
    unsigned short vbidx = 0;
    unsigned short ibidx = 0;
    CGShape::SetupIndexedSolidBox(vbidx, ibidx, verts, indices);
    for (unsigned __int64 i = 0; i < 8; ++i)
        verts[i] -= C3Vector(0.5f, 0.5f, 0.0f);
    vb.Initialize(sizeof(verts), 0, 0, RAD_SYM("Procedural_Decal"), verts, 0, gpustack);
    ib.Initialize(CGRawIndexBuffer::eU16, 36, 0, RAD_SYM("Procedural_Decal"), indices, 0, gpustack);

    SGStructuredBufferInit bufferinit;
    bufferinit.stride = sizeof(SGDecalData);
    bufferinit.numelements = 64;
    bufferinit.dynamic = 1;
    bufferinit.lifetime = eTemporary;
    decalbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    transparentbuffer.Initialize(bufferinit, CMemoryContext::Gpu());

    SGDrawDataInit init;
    init.vb.Bind(fmt, &vb, 0, 8, 0);
    init.ib.Bind(&ib, 0, 36, 0);
    init.material = &material;
    init.applyblendstate = 0;
    decalrtstate.FillOutRenderState(init.renderstate);
    init.renderstate.rsstate = eRSFrontFaceCull;
    init.renderstate.dsstate = 4;
    init.renderstate.blendmode = eBlendAdditive;
    RAD_CHECK_RETURN(InitDecalDraw(damagedraw, init, 0x208, RAD_SYM("heightmap"), RAD_SYM("blendmap"), decalbuffer));
    RAD_CHECK_RETURN(InitDecalDraw(blooddraw, init, 0x408, RAD_SYM("heightmap"), kEmptySymbol, decalbuffer));
    RAD_CHECK_RETURN(InitDecalDraw(scorchdraw, init, 0x808, RAD_SYM("scorchmap"), kEmptySymbol, decalbuffer));
    transparentrtstate.FillOutRenderState(init.renderstate);
    init.renderstate.rsstate = eRSFrontFaceCull;
    init.renderstate.dsstate = 4;
    init.renderstate.blendmode = eBlendTransparent;
    RAD_CHECK_RETURN(InitDecalDraw(emissivedraw, init, 0x1008, RAD_SYM("emissivemap"), kEmptySymbol, transparentbuffer));

    SGBlendStateDesc blenddesc;
    blenddesc = CGMaterial::ConvertToBlendState(eBlendAdditive, eWriteC);
    CGRawInterface::CreateBlendState(blenddesc, bulletblendstate);
    blenddesc = CGMaterial::ConvertToBlendState(eBlendAdditive, eWriteC);
    CGRawInterface::CreateBlendState(blenddesc, bloodblendstate);
    blenddesc = CGMaterial::ConvertToBlendState(eBlendAdditive, eWriteC);
    CGRawInterface::CreateBlendState(blenddesc, scorchblendstate);
    blenddesc = CGMaterial::ConvertToBlendState(eBlendTransparent, eWriteC);
    CGRawInterface::CreateBlendState(blenddesc, emissiveblendstate);
    return 0;
}
}

namespace NRadEngine {
int CGDecalRenderer::Shutdown() {
    CAllocator &allocator = CMemoryContext::Gpu();
    int erval = damagedraw.draw.Shutdown(allocator);
    if (erval != 0)
        return erval;
    erval = blooddraw.draw.Shutdown(allocator);
    if (erval != 0)
        return erval;
    erval = scorchdraw.draw.Shutdown(allocator);
    if (erval != 0)
        return erval;
    erval = emissivedraw.draw.Shutdown(allocator);
    if (erval != 0)
        return erval;
    erval = material.UnloadAndShutdown();
    if (erval != 0)
        return erval;
    vb.Shutdown(RAD_SYM("Procedural_Decal"));
    ib.Shutdown(RAD_SYM("Procedural_Decal"));
    CGRawInterface::DestroyBlendState(bulletblendstate);
    CGRawInterface::DestroyBlendState(bloodblendstate);
    CGRawInterface::DestroyBlendState(scorchblendstate);
    CGRawInterface::DestroyBlendState(emissiveblendstate);
    decalbuffer.Shutdown();
    transparentbuffer.Shutdown();
    return 0;
}
}

namespace NRadEngine {
template <class T>
void RenderDecalType(SGThreadContext &, unsigned __int64, const CTable<T> &, CGBuffer &, SGDecalDraw &);

void CGDecalRenderer::Render(SGThreadContext &context, unsigned __int64 viewportidx)
{
    CGRawInterface::SetRasterizerState(context, eRSFrontFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, 4);
    CGRawInterface::SetBlendState(context, bulletblendstate);
    context.InvalidateCachedState();
    RenderDecalType(context, viewportidx, damage, decalbuffer, damagedraw);
    CGRawInterface::SetBlendState(context, bloodblendstate);
    RenderDecalType(context, viewportidx, blood, decalbuffer, blooddraw);
    CGRawInterface::SetBlendState(context, scorchblendstate);
    RenderDecalType(context, viewportidx, scorches, decalbuffer, scorchdraw);
    if (viewportidx == CGRenderConfig::NumActiveViewports() - 1)
    {
        damage.RemoveAll();
        blood.RemoveAll();
        scorches.RemoveAll();
    }
}
}

namespace NRadEngine {
void CGDecalRenderer::RenderTransparents(SGThreadContext &context, unsigned __int64 viewportidx) {
    CGRawInterface::SetRasterizerState(context, eRSFrontFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, 4);
    CGRawInterface::SetBlendState(context, emissiveblendstate);
    context.InvalidateCachedState();
    RenderDecalType(context, viewportidx, emissive, transparentbuffer, emissivedraw);
    if (viewportidx == CGRenderConfig::NumActiveViewports() - 1)
        emissive.RemoveAll();
}
}

namespace NRadEngine {
void CGDecalRenderer::AddDamage(const SGDamageDecal &decal)
{
    damage.Grow(decal);
}
}

namespace NRadEngine {
void CGDecalRenderer::AddBlood(const SGBloodDecal &blooddmg)
{
    blood.Grow(blooddmg);
}
}

namespace NRadEngine {
void CGDecalRenderer::AddScorch(const SGScorchDecal &scorchdmg)
{
    scorches.Grow(scorchdmg);
}
}
