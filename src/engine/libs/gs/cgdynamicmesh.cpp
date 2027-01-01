#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/gs/cgdynamicmesh.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgindexbuffer.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/cgrawvertexbuffer.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/gs/cgvertexbuffer.h"
#include "engine/libs/gs/gstypes.h"
namespace NRadEngine {
void CGDynamicMesh::Render(CGRenderCollector &rendercollector, unsigned __int64 numvertices, unsigned __int64 numindices, const C44Matrix &transform)
{
    RAD_ASSERT(numvertices <= maxverts);
    RAD_ASSERT(numindices <= ib.Count());

    void *vmem = vb.Map(0);
    CMemory::Copy(vmem, vtxmem, numvertices * vtxsize);
    vb.Unmap();
    void *imem = ib.Map(0);
    CMemory::Copy(imem, idxmem, numindices * ib.ElemSize());
    ib.Unmap();

    CGVertexBuffer vbuffer(1);
    CGIndexBuffer ibuffer;
    vbuffer.Bind(vformat, &vb, 0, numvertices, 0);
    ibuffer.Bind(&ib, 0, numindices, 0);

    drawdata.UpdateDrawParams(vbuffer, ibuffer, eTriangles);
    if (shadowdraw.Initialized())
        shadowdraw.UpdateDrawParams(vbuffer, ibuffer, eTriangles);
    if (cascadedraw.Initialized())
        cascadedraw.UpdateDrawParams(vbuffer, ibuffer, eTriangles);
    if (prepassdraw.Initialized())
        prepassdraw.UpdateDrawParams(vbuffer, ibuffer, eTriangles);

    SGTransfUniforms uniforms;
    uniforms.k_transform = transform;
    uniforms.k_prev_transform = transform;
    drawdata.SetConstants(uniforms, 0);
    if (shadowdraw.Initialized())
        shadowdraw.SetConstants(uniforms, 0);
    if (cascadedraw.Initialized())
        cascadedraw.SetConstants(uniforms, 0);
    if (prepassdraw.Initialized())
        prepassdraw.SetConstants(uniforms, 0);

    if (prepasspool != 0xffffffff)
        rendercollector.AddDrawData((CGRenderPool::ERenderPool)prepasspool, &prepassdraw, 0xffff, 0, 0xffffffff);
    rendercollector.AddDrawData((CGRenderPool::ERenderPool)mainpool, &drawdata, 0xffff, 0, 0xffffffff);
}
}

namespace NRadEngine {
void CGDynamicMesh::RenderShadows(CGRenderCollector &rendercollector, unsigned __int64 numvertices, unsigned __int64 numindices, const C44Matrix &transform, unsigned int shadowmapidx) {
    if (!enableshadows)
        return;
    rendercollector.AddShadowDrawData(shadowmapidx, &shadowdraw, (CGRenderPool::ERenderPool)shadowpool);
}
void CGDynamicMesh::RenderCascade(CGRenderCollector &rendercollector, unsigned __int64 numvertices, unsigned __int64 numindices, const C44Matrix &transform) {
    if (!enableshadows)
        return;
    rendercollector.AddCascadeDrawData(0xffffffff, &cascadedraw, (CGRenderPool::ERenderPool)cascadepool, 0xffff, 0);
}
}
