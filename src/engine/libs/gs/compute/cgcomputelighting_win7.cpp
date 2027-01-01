#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/essentials/cglobal.h"
#include <d3d11.h>
namespace NRadEngine {
int CGComputeLighting::InitializePS() { return 0; }
}

namespace NRadEngine {
int CGComputeLighting::ShutdownPS() { return 0; }
}
namespace NRadEngine {
void CGComputeLighting::GenerateLightClusters(SGThreadContext &context, unsigned __int64 viewportidx)
{
    if (!CGRenderConfig::EnableDynamicLighting())
        return;

    SGMarker marker(context, "Light Cluster Generation");
    CGRawInterface::ClearBufferOutput(context, lightclusterbuffer.BufferOutput(), 0);

    unsigned __int64 totalnumlights = 0;
    for (unsigned __int64 i = 0; i < 2; ++i)
        totalnumlights += viewports[viewportidx].lights[i].Used();
    if (totalnumlights == 0)
        return;

    CGRawInterface::UnbindIAResources(context);
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    const C2iVector vpsize = CGRenderConfig::ViewportSize(viewportidx, rtmgr->DisplaySize());
    const unsigned int width = (vpsize.x + 15) / 16;
    const unsigned int height = (vpsize.y + 15) / 16;
    CGRawInterface::SetViewport(context, 0, 0, width, height, 0.0f, 1.0f);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetDepthStencilState(context, 0);
    CGRawInterface::SetBlendMode(context, (EBlendMode)0);

    ID3D11UnorderedAccessView *uav = lightclusterbuffer.BufferOutput().data;
    ID3D11DepthStencilView *dsv = clusterdepth.DepthTarget().data;
    context.data->OMSetRenderTargetsAndUnorderedAccessViews(0, nullptr, dsv, 0, 1, &uav, nullptr);

    const unsigned int stereo = CGRenderConfig::VREnabled() && viewportidx == 0;
    const unsigned int numinstances = stereo ? 2 : 1;
    const SGViewportData &viewport = viewports[viewportidx];
    SGClusterConstants constants;
    constants.instanceoffset = (unsigned int)viewportidx * 64;

    for (unsigned __int64 i = 0; i < 2; ++i) {
        const unsigned int numlights = (unsigned int)viewport.lights[i].Used();
        clustercbuffer.MapAndSetData(constants);
        clustercbuffer.ConstantBufferBind(context, 0x11);

        const SGVertexShader &vs = stereo ? clustervs_stereo.Shader() : clustervs.Shader();
        CGRawInterface::SetVertexShader(context, vs);
        CGRawInterface::SetPixelShader(context, clusterps_intersect.Shader());

        const CGBuffer &vb = lightmeshvb[i];
        const CGBuffer &ib = lightmeshib[i];
        CGRawInterface::SetVSInputBuffers(context, lightboundsbuffer.BufferInput(), lightindexbuffer.BufferInput(), vb.BufferInput(), 0, 0, 0);

        const unsigned int numintersecting = viewport.intersectscount[i];
        CGRawInterface::SetRasterizerState(context, eRSFrontFaceCull, 0);
        const unsigned int intersectinginstances = numintersecting * numinstances;
        CGRawInterface::DrawIndexedInstanced(context, (unsigned int)ib.NumElements(), ib.IndexBuffer(), ib.IndexBufferType(), intersectinginstances, 0);

        constants.instanceoffset += numintersecting;
        clustercbuffer.MapAndSetData(constants);
        clustercbuffer.ConstantBufferBind(context, 0x11);
        CGRawInterface::SetPixelShader(context, clusterps_back.Shader());
        const unsigned int numoutside = numlights - numintersecting;
        const unsigned int backinstances = numoutside * numinstances;
        CGRawInterface::DrawIndexedInstanced(context, (unsigned int)ib.NumElements(), ib.IndexBuffer(), ib.IndexBufferType(), backinstances, 0);

        CGRawInterface::SetPixelShader(context, clusterps_front.Shader());
        CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
        const unsigned int frontinstances = numoutside * numinstances;
        CGRawInterface::DrawIndexedInstanced(context, (unsigned int)ib.NumElements(), ib.IndexBuffer(), ib.IndexBufferType(), frontinstances, 0);

        constants.instanceoffset += 32 - numintersecting;
    }

    CGRawInterface::UnbindVSInputs(context, 3, 0, 0);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
}
}
