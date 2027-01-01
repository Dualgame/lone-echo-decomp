#include "engine/libs/gs/cgrawinterface.h"
#include "containers/csimplepool.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgdepthstencilstate.h"
#include "gs/cgmaterial.h"
#include "gs/cgrasterizerstate.h"
#include "gs/cgrawinterface.h"
#include "gs/gstypes.h"
#include "gs/gstypes_win7.h"

namespace NRadEngine {
static CSimplePool<SGRenderTargetLayout, unsigned int> *rtlayouts = nullptr;
static CSimplePool<CGDepthStencilState, unsigned int> *depthstencilstates = nullptr;

CGRasterizerState CGRawInterface::rasterizerstates[4][2];

int CGRawInterface::InitCommon()
{
    for (unsigned __int64 i = 0; i < kNumBlendModes; ++i) {
        SGBlendStateDesc desc = CGMaterial::ConvertToBlendState((EBlendMode)i, eWriteC);
        CreateBlendState(desc, blendstates[i]);
    }

    SGRasterizerStateDesc rsdescs[kNumRasterizerStates];
    rsdescs[eRSBackFaceCull] = SGRasterizerStateDesc(SGRasterizerStateDesc::eCW, 0, 0, 1);
    rsdescs[eRSFrontFaceCull] = SGRasterizerStateDesc(SGRasterizerStateDesc::eCCW, 0, 0, 1);
    rsdescs[eRSNoCull] = SGRasterizerStateDesc(SGRasterizerStateDesc::eCullNone, 0, 0, 1);
    rsdescs[eRSBackFaceCullNoZClip] = SGRasterizerStateDesc(SGRasterizerStateDesc::eCW, 0, 0, 0);
    for (unsigned __int64 i = 0; i < kNumRasterizerStates; ++i) {
        SGRasterizerStateDesc desc = rsdescs[i];
        rasterizerstates[i][0].Initialize(desc);
        desc.wireframe = 1;
        rasterizerstates[i][1].Initialize(desc);
    }

    typedef CSimplePool<CGDepthStencilState, unsigned int> DepthStencilStatePool;
    depthstencilstates = RAD_NEW_IN_(CMemoryContext::System(), DepthStencilStatePool);
    depthstencilstates->Initialize(71, &CMemoryContext::System());
    for (unsigned int i = 0; i < 7; ++i)
        depthstencilstates->Alloc(i);

    SGDepthStencilStateDesc dsdesc;
    dsdesc.depthtest = 0;
    dsdesc.depthwrite = 0;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eAlways;
    (*depthstencilstates)[0].Initialize(dsdesc);
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 0;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eLessEqual;
    (*depthstencilstates)[1].Initialize(dsdesc);
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 1;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eLess;
    (*depthstencilstates)[2].Initialize(dsdesc);
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 0;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eGreater;
    (*depthstencilstates)[3].Initialize(dsdesc);
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 0;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eGreaterEqual;
    (*depthstencilstates)[4].Initialize(dsdesc);
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 0;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eEqual;
    (*depthstencilstates)[5].Initialize(dsdesc);
    dsdesc.depthtest = 0;
    dsdesc.depthwrite = 1;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eAlways;
    (*depthstencilstates)[6].Initialize(dsdesc);

    typedef CSimplePool<SGRenderTargetLayout, unsigned int> RenderTargetLayoutPool;
    CAllocator &alloc = CMemoryContext::System();
    rtlayouts = RAD_NEW_IN_(alloc, RenderTargetLayoutPool);
    rtlayouts->Initialize(256, &alloc);
    return 0;
}
}

namespace NRadEngine {
int CGRawInterface::ShutdownCommon()
{
    if (rtlayouts) {
        RAD_ASSERT(rtlayouts->Used() == 0);
        RAD_DELETE_IN_(CMemoryContext::System(), rtlayouts);
        rtlayouts = nullptr;
    }
    if (depthstencilstates) {
        for (int i = 6; i >= 0; --i) {
            (*depthstencilstates)[i].Shutdown();
            depthstencilstates->Free(i);
        }
        RAD_ASSERT(depthstencilstates->Used() == 0);
        RAD_DELETE_IN_(CMemoryContext::System(), depthstencilstates);
        depthstencilstates = nullptr;
    }
    for (unsigned __int64 i = 0; i < kNumBlendModes; ++i)
        DestroyBlendState(blendstates[i]);
    for (unsigned __int64 i = 0; i < kNumRasterizerStates; ++i) {
        rasterizerstates[i][0].Shutdown();
        rasterizerstates[i][1].Shutdown();
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CGRawInterface::DispatchSize(unsigned int tgsize, unsigned int numelements)
{
    return numelements / tgsize + (numelements % tgsize != 0);
}
}

namespace NRadEngine {
void CGRawInterface::SetBlendState(SGThreadContext &context, SGBlendState &blendstate)
{
    SetBlendState(context, blendstate, C4Vector(1.0f, 1.0f, 1.0f, 1.0f));
}
}

namespace NRadEngine {
void CGRawInterface::SetBlendMode(SGThreadContext &context, EBlendMode mode)
{
    SetBlendState(context, blendstates[mode]);
}
}

namespace NRadEngine {
void CGRawInterface::SetRasterizerState(SGThreadContext &context, ERasterizerState rsstate, unsigned int wireframe)
{
    rasterizerstates[rsstate][wireframe ? 1 : 0].Apply(context);
}
}

namespace NRadEngine {
const SGDepthStencilStateDesc &CGRawInterface::GetDepthStencilStateDesc(unsigned int dsstateidx)
{
    return (*depthstencilstates)[dsstateidx].StateDesc();
}
}

namespace NRadEngine {
::NRadEngine::SGSamplerState CGRawInterface::linearborder;
::NRadEngine::SGSamplerState CGRawInterface::pointwrap;
::NRadEngine::SGSamplerState CGRawInterface::shadowcompare;
::NRadEngine::SGBlendState CGRawInterface::blendstates[18];
::NRadEngine::SGSamplerState CGRawInterface::pointclamp;
::NRadEngine::SGSamplerState CGRawInterface::linearclamp;
::NRadEngine::SGSamplerState CGRawInterface::linearwrap;
}

namespace NRadEngine {
unsigned int CGRawInterface::AddDepthStencilState(const SGDepthStencilStateDesc &desc)
{
    const unsigned int idx = depthstencilstates->Grow();
    (*depthstencilstates)[idx].Initialize(desc);
    return idx;
}
}

namespace NRadEngine {
void CGRawInterface::RemoveDepthStencilState(unsigned int dsstateidx)
{
    if (dsstateidx == 0xffffffff || dsstateidx < 7)
        return;
    (*depthstencilstates)[dsstateidx].Shutdown();
    depthstencilstates->Free(dsstateidx);
}
}

namespace NRadEngine {
void CGRawInterface::SetDepthStencilState(SGThreadContext &context, unsigned int dsstateidx)
{
    (*depthstencilstates)[dsstateidx].Apply(context);
}
}

namespace NRadEngine {
static inline unsigned int operator!=(const SGRenderTargetLayout &lhs, const SGRenderTargetLayout &rhs)
{
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (lhs.rtformats[i] != rhs.rtformats[i])
            return 1;
    }
    return lhs.depthformat != rhs.depthformat || lhs.msaamode != rhs.msaamode;
}
void CGRawInterface::BeginRenderTarget(SGThreadContext &context, const SGRenderTarget &target)
{
    BeginRenderTargets(context, &target, 1);
}
}

namespace NRadEngine {
void CGRawInterface::EndRenderTarget(SGThreadContext &context, const SGRenderTarget &target) { EndRenderTargets(context, &target, 1); }
}
namespace NRadEngine {
unsigned int CGRawInterface::RegisterRTLayout()
{
    return rtlayouts->Grow();
}
}

namespace NRadEngine {
void CGRawInterface::SetRTLayout(unsigned int idx, const SGRenderTargetLayout &layout)
{
    if (layout != (*rtlayouts)[idx])
        (*rtlayouts)[idx] = layout;
}
}

namespace NRadEngine {
void CGRawInterface::UnregisterRTLayout(unsigned int idx)
{
    rtlayouts->Free(idx);
}
}
