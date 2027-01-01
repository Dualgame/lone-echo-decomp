#include "engine/libs/gs/cginstancedmesh.h"
#include "gs/cginstancedmesh.h"
#include "gs/cgdrawdata.h"
#include "gs/cgdrawdataset.h"
#include "gs/cgrenderpool.h"
#include "gs/cgmesh.h"
#include "gs/cgrendercollector.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cgirradiancevolumes.h"
#include "engine/libs/gs/cglightmaps.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgmeshlistresource.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
static const CSymbol64 kVisibleIndicesName = RAD_SYM("k_visibleindices");
static const CSymbol64 kInstanceDataName = RAD_SYM("k_instancedata");
static const CSymbol64 kInstanceTypeDataName = RAD_SYM("k_instancetype_data");
static const CSymbol64 kInstanceLODFadeAmtName = RAD_SYM("k_instlodfadeamounts");
static const CSymbol64 kInstanceLODFadeOffsName = RAD_SYM("k_instlodfadeoffsets");
}

namespace NRadEngine {
int CGInstancedMesh::Initialize(const SGInstancedMeshInit &init)
{
    RAD_ASSERT(init.irrvols);
    SGMeshRuntimeData runtimedata;
    if (init.instancelist)
        init.instancelist->GetMeshRuntimeData(init.meshidx, runtimedata);
    const unsigned int numparams = runtimedata.meshdata->numrenderparams;
    unsigned int useirr = 0;
    for (unsigned __int64 parmidx = 0; parmidx < numparams; ++parmidx) {
        const CGRenderParams &params = runtimedata.renderparams[parmidx];
        if (params.permutation & 0x2000) {
            useirr = 1;
            break;
        }
    }
    SGMeshInit meshinit = init;
    SGIrradianceQuery query;
    if (useirr) {
        query.Reset();
        init.irrvols->Query(*init.cavg, query);
        SGIrradianceUniforms irrdata;
        irrdata.Set(query);
        SGConstantBufferInit cbinit;
        cbinit.size = sizeof(SGIrradianceUniforms);
        cbinit.dynamic = 0;
        cbinit.slot = SGIrradianceUniforms::frequency;
        cbinit.data = &irrdata;
        irrcbuffer.Initialize(cbinit, CMemoryContext::Gpu());
        meshinit.irrcbuffer = &irrcbuffer;
    }
    RAD_RETURN_ON_ERROR(mesh.Initialize(meshinit));
    instancecount = init.instancecount;
    globaldatabuffer = init.globaldatabuffer;
    visbuffer = init.visbuffers;
    lodfadeamtbuffer = init.lodfadeamtbuffer;
    lodfadeoffsbuffer = init.lodfadeoffsbuffer;
    offsetsbuffer = init.offsetbuffer;
    mesh.OverrideInputBuffer(kVisibleIndicesName, (EShaderType)0, &visbuffer->BufferInputUnsafe());
    mesh.OverrideInputBuffer(kInstanceDataName, (EShaderType)0, &globaldatabuffer->BufferInputUnsafe());
    mesh.OverrideInputBuffer(kInstanceTypeDataName, (EShaderType)0, offsetsbuffer);
    mesh.OverrideInputBuffer(kInstanceLODFadeAmtName, (EShaderType)0, &lodfadeamtbuffer->BufferInputUnsafe());
    mesh.OverrideInputBuffer(kInstanceLODFadeOffsName, (EShaderType)0, &lodfadeoffsbuffer->BufferInputUnsafe());
    const unsigned int lightmapidx = mesh.LightMapIndex();
    if (lightmapidx < init.numlightmaptextures)
        mesh.SetLightMap(&init.lightmaptextures[lightmapidx]);
    else
        mesh.SetLightMap(CGLightMaps::GetDefaultLightMaps());
    if (useirr) {
        CTableXT<CGDrawDataSet> &drawdatasets = mesh.DrawDataSets();
        const unsigned __int64 count = drawdatasets.Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            CGDrawDataSet &drawset = drawdatasets[i];
            drawset.SetIrradiance(query, 0);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CGInstancedMesh::Shutdown()
{
    offsetsbuffer = 0;
    RAD_RETURN_ON_ERROR(mesh.Shutdown());
    irrcbuffer.Shutdown();
    return 0;
}
}

void NRadEngine::CGInstancedMesh::SetInstanceCounts(const unsigned int *a0, const unsigned int *a1) { mesh.SetInstanceCounts(a0, a1); }

namespace NRadEngine {
void CGInstancedMesh::Render(SGMeshRenderContext &rendercontext, unsigned short vpmask, unsigned short dithervpmask)
{
    mesh.RenderInstanced(rendercontext, vpmask, dithervpmask, C3Vector::zero);
}
}

namespace NRadEngine {
static const CGDrawData *GetPassDrawData(const CGDrawDataSet &drawset, unsigned int idx)
{
    if (idx < drawset.passdraws.Used())
        return &drawset.passdraws[idx];
    return 0;
}

void CGInstancedMesh::RenderShadowCascade(SGMeshCascadeRenderContext &rendercontext, unsigned short vpmask)
{
    const unsigned __int64 used = mesh.drawdatasets.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const CGDrawDataSet &drawset = mesh.drawdatasets[i];
        const CGDrawData *cascadedraw = GetPassDrawData(drawset, drawset.cascadeidx);
        CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)drawset.cascadepool;
        if (drawset.flags.True(0x40) && cascadedraw)
            rendercontext.rendercollector.AddCascadeInstancedDrawData(cascadedraw, pool, vpmask, rendercontext.shadowmapidx);
    }
}
}

namespace NRadEngine {
void CGInstancedMesh::RenderShadow(SGMeshShadowRenderContext &rendercontext)
{
    const unsigned __int64 used = mesh.drawdatasets.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const CGDrawDataSet &drawset = mesh.drawdatasets[i];
        const CGDrawData *shadowdraw = GetPassDrawData(drawset, drawset.depthonlyidx);
        CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)drawset.shadowpool;
        if ((drawset.shadowdrawmask & rendercontext.shadowdrawmask) && shadowdraw)
            rendercontext.rendercollector.AddShadowDrawData(rendercontext.shadowmapidx, shadowdraw, pool);
    }
}
}
