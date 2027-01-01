#include "gs/cgdrawdata.h"
#include "gs/cgdynamicvb.h"
#include "gs/cgrenderer.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderpool.h"
#include "gs/cgsprite.h"
#include "gs/svertextypes.h"
#include "numerics/c44matrix.h"
#include "numerics/ccolortransform.h"
#include "numerics/cimvector.h"
#include "numerics/cirange.h"
#include "numerics/cmath.h"
#include "gs/cgspriterenderer.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cglobal.h"
#include "essentials/csymbol64.h"
#include "error/errormacros.h"
#include "error/cerrmsg.h"

namespace NRadEngine {
CGDynamicDrawData *CGSpriteRenderer::CreateDrawData(CGMaterial &material, const CGVertexFormat &fmt, unsigned int renderpool)
{
    CGDynamicDrawData *drawdata = RAD_NEW_IN_(CMemoryContext::System(), CGDynamicDrawData)();
    RAD_ASSERT(drawdata);
    SGDrawDataInit init;
    init.material = &material;
    init.permutation = 8;
    init.vb.SetFormat(fmt);
    init.shaderset = init.material->GetShaderSet(init.permutation);
    if (init.shaderset == nullptr)
        OutputError(CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgspriterenderer.cpp", 0x29, RAD_SYM("RAD:CODE ERROR"), "Sprite material %s doesn't have main permutation", material.AssetID().String()), NWriteLog::eError);
    init.renderstate = CGRenderer::RenderPoolState((CGRenderPool::ERenderPool)renderpool);
    OutputError(drawdata->Initialize(init), NWriteLog::eError);
    return drawdata;
}
}

namespace NRadEngine {
void CGSpriteRenderer::DestroyMaterialDrawData(CGSpriteRenderer::SGMaterialDrawData &materialdata)
{
    CTable<CGDynamicDrawData *> &drawdata = materialdata.drawdata;
    for (unsigned __int64 drawidx = 0; drawidx < drawdata.Used(); ++drawidx) {
        CGDynamicDrawData *srtdraw = drawdata[drawidx];
        OutputError(srtdraw->Shutdown(CMemoryContext::Gpu()), NWriteLog::eError);
        RAD_DELETE_IN_(CMemoryContext::System(), srtdraw);
    }
    drawdata.RemoveAll();
    CGMaterial &material = materialdata.material;
    OutputError(material.Shutdown(), NWriteLog::eError);
    OutputError(material.Unload(1), NWriteLog::eError);
    CMemory::Destruct(&materialdata);
    materialdata.references = 0;
    materialdata.materialname = kEmptySymbol;
}
}

namespace NRadEngine {
void CGSpriteRenderer::Initialize()
{
    format = CGVertexFormat(1);
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    format.AppendElement(CGVertexFormat::eTexCoord, CGVertexFormat::eF32, 2, 0, 0, 0);
    format.AppendElement(CGVertexFormat::eColor, CGVertexFormat::eU8n, 4, 0, 0, 0);
    unsigned short indices[0x5000];
    for (unsigned short i = 0; i < 0x5000; ++i)
        indices[i] = i;
    rawib.Initialize(CGRawIndexBuffer::eU16, 0x5000, 0, RAD_SYM("Procedural_Sprite"), indices, 0, CMemoryContext::GpuStack());
    ib.Bind(&rawib, 0, 0x5000, 0);
}
}

namespace NRadEngine {
void CGSpriteRenderer::Shutdown()
{
    CAllocator &gpuallocator = CMemoryContext::Gpu();
    for (unsigned __int64 matidx = 0; matidx < materials.Used(); ++matidx) {
        RAD_ASSERT(materials[matidx].references == 0);
        if (materials[matidx].references == 0)
            continue;
        CTable<CGDynamicDrawData *> &drawdata = materials[matidx].drawdata;
        for (unsigned __int64 drawidx = 0; drawidx < drawdata.Used(); ++drawidx) {
            OutputError(drawdata[drawidx]->Shutdown(gpuallocator), NWriteLog::eError);
            RAD_DELETE_IN_(CMemoryContext::System(), drawdata[drawidx]);
        }
        drawdata.RemoveAll();
        CGMaterial &material = materials[matidx].material;
        OutputError(material.Shutdown(), NWriteLog::eError);
        OutputError(material.Unload(1), NWriteLog::eError);
        CMemory::Destruct(&materials[matidx]);
    }
    materials.RemoveAll();
    ib.Unbind();
    rawib.Shutdown(RAD_SYM("Procedural_Sprite"));
}
}

namespace NRadEngine {
void CGSpriteRenderer::Render(CGRenderer &, CGRenderCollector &rendercollector, const CGSprite &sprite, int priority, const C44Matrix &transform, const CColorTransform &coltransform, unsigned int istext)
{
    RAD_ASSERT(sprite.ranges.Used() == sprite.matindices.Used());
    RAD_ASSERT(sprite.matindices.Used() == sprite.primtypes.Used());
    float npriority = (float)priority / 5000.0f;
    npriority = CMath::Clamp(npriority, -1.0f, 1.0f);
    npriority *= -CMath::Sign(npriority);
    C44Matrix transf(transform);
    transf.Row3AsVec3().z = npriority;
    unsigned __int64 used = sprite.ranges.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const CiRange &range = sprite.ranges[i];
        unsigned __int64 vcount = range.Magnitude();
        if (vcount == 0)
            continue;
        CGVertexBuffer vertexbuffer(1);
        CGlobal<CGDynamicVBManager> vbmanager(nullptr);
        void *vbmem = vbmanager->RequestVB(format, vcount, vertexbuffer, 1);
        SPosTexColor *dstvertices = (SPosTexColor *)vbmem;
        unsigned __int64 dstidx = 0;
        for (__int64 srcidx = range.Low(); srcidx < range.High(); ++srcidx) {
            const SPosTexColor &srcvertex = sprite.vertices[srcidx];
            dstvertices[dstidx].pos = srcvertex.pos * transf;
            dstvertices[dstidx].uv = srcvertex.uv;
            dstvertices[dstidx].color = coltransform.Apply(CImVector(srcvertex.color));
            ++dstidx;
        }
        SGMaterialDrawData &matdata = materials[sprite.matindices[i]];
        if (matdata.used == matdata.drawdata.Used()) {
            CGDynamicDrawData *drawdata = CreateDrawData(matdata.material, format, matdata.renderpool);
            matdata.drawdata.Grow(drawdata);
        }
        CGIndexBuffer idxbuffer = ib;
        idxbuffer.SetCount(vcount);
        CGDynamicDrawData &drawdata = *matdata.drawdata[matdata.used];
        drawdata.UpdateDrawParams(vertexbuffer, idxbuffer, sprite.primtypes[i]);
        if (istext)
            rendercollector.AddDrawData(CGRenderPool::eText, &drawdata, 0xffff, 0, 0xffffffff);
        else if (drawdata.BlendMode() == 0)
            rendercollector.AddDrawData(CGRenderPool::eOpaques2d, &drawdata, 0xffff, 0, 0xffffffff);
        else
            rendercollector.AddDrawData(CGRenderPool::eTransparents2d, &drawdata, 0xffff, 0, 0xffffffff);
        ++matdata.used;
    }
}
}

namespace NRadEngine {
void CGSpriteRenderer::RenderFinished() {
    for (unsigned __int64 i = 0; i < materials.Used(); ++i) materials[i].used = 0;
}
}

namespace NRadEngine {
unsigned __int64 CGSpriteRenderer::AddMaterial(CSymbol64 matid, unsigned int istext)
{
    unsigned __int64 idx = GetMaterialIndex(matid);
    if (idx != (unsigned __int64)-1) {
        ++materials[idx].references;
        return idx;
    }
    unsigned __int64 used = materials.Used();
    unsigned __int64 newidx = 0;
    for (newidx = 0; newidx < used; ++newidx) {
        if (materials[newidx].references == 0)
            break;
    }
    if (newidx == used)
        materials.Grow();
    SGMaterialDrawData &materialdata = materials[newidx];
    CMemory::Construct<SGMaterialDrawData>(&materialdata);
    materialdata.materialname = matid;
    materialdata.used = 0;
    materialdata.references = 1;
    CGMaterial &material = materialdata.material;
    OutputError(material.Load(matid, 1), NWriteLog::eError);
    OutputError(material.Initialize(), NWriteLog::eError);
    CFlagsT<unsigned int, 1> flags(0x80);
    OutputError(CGMaterial::CheckMaterialType(material, flags), NWriteLog::eError);
    if (istext)
        materialdata.renderpool = CGRenderPool::eText;
    else if (material.BlendMode() == eBlendOpaque)
        materialdata.renderpool = CGRenderPool::eOpaques2d;
    else
        materialdata.renderpool = CGRenderPool::eTransparents2d;
    materialdata.drawdata.Grow((CGDynamicDrawData *)nullptr, 0x20);
    for (unsigned __int64 i = 0; i < 0x20; ++i)
        materialdata.drawdata[i] = CreateDrawData(material, format, materialdata.renderpool);
    return newidx;
}
}

namespace NRadEngine {
void CGSpriteRenderer::DerefMaterial(unsigned __int64 idx) {
    SGMaterialDrawData &materialdata = materials[idx];
    materialdata.references--;
    if (materialdata.references == 0) DestroyMaterialDrawData(materialdata);
}
}

namespace NRadEngine {
unsigned __int64 CGSpriteRenderer::GetMaterialIndex(CSymbol64 name)
{
    for (unsigned __int64 i = 0; i < materials.Used(); ++i) {
        const SGMaterialDrawData &matdata = materials[i];
        if (matdata.references == 0)
            continue;
        if (matdata.materialname == name)
            return i;
    }
    return (unsigned __int64)-1;
}
}
