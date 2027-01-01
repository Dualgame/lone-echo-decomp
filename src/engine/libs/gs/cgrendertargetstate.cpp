#include "engine/libs/gs/cgrendertargetstate.h"
#include "gs/cgrendertargetstate.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrendertarget.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgdepthbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
inline void CGRenderTargetState::PrepareTargets(SGRenderTarget *rt, unsigned __int64 &numtargets, SGDepthTarget &dt, EMSAAMode &msaamode)
{
    RAD_ASSERT(initialized);
    const unsigned int useresolve = state.flags.True(4);
    const unsigned int usesrgb = state.flags.True(eUseSRGBTargets);
    const unsigned int arrayidx = state.arrayidx;
    msaamode = eMSAANone;
    for (unsigned int i = 0; i < 8; ++i) {
        if (rendertargets[i] == nullptr)
            break;
        RAD_ASSERT(useresolve == false || state.resolveflags.False(eResolveRT0 << i));
        if (useresolve && rendertargets[i]->MSAAMode() != eMSAANone) {
            rt[i] = rendertargets[i]->ResolveTarget();
            RAD_ASSERT(rt[i].IsNull() == false);
        } else if (usesrgb) {
            rt[i] = rendertargets[i]->SRGBTarget();
            RAD_ASSERT(rt[i].IsNull() == false);
        } else if (arrayidx != 0xffffffff) {
            rt[i] = rendertargets[i]->RTArraySlices(arrayidx);
        } else {
            rt[i] = rendertargets[i]->RenderTarget();
        }
        if (rt[i].IsNull())
            break;
        msaamode = (EMSAAMode)CMath::Max((unsigned int)msaamode, (unsigned int)rendertargets[i]->MSAAMode());
        ++numtargets;
    }
    if (depthtarget != nullptr) {
        if (state.ReadOnlyDepth() || state.ReadOnlyStencil())
            dt = depthtarget->ReadOnlyDepth(state.ReadOnlyDepth(), state.ReadOnlyStencil());
        else if (arrayidx != 0xffffffff)
            dt = depthtarget->DepthArraySlices(arrayidx);
        else
            dt = depthtarget->DepthTarget();
        msaamode = (EMSAAMode)CMath::Max((unsigned int)msaamode, (unsigned int)depthtarget->MSAAMode());
    }
}
}

namespace NRadEngine {
inline unsigned int CGRenderTargetState::SGRTState::EndSyncRT(unsigned __int64 idx) const { return syncflags.True(0x100 << idx); }
inline unsigned int CGRenderTargetState::SGRTState::ResolveRT(unsigned __int64 idx) const { return resolveflags.True(1 << idx); }
inline unsigned int CGRenderTargetState::ShouldResolve(unsigned __int64 idx) const
{
    RAD_ASSERT(initialized);
    RAD_ASSERT(idx < kNumRenderTargets);
    const CGRenderTarget *rt = rendertargets[idx];
    if (rt == nullptr)
        return 0;
    if (state.ResolveRT(idx) && rt->MSAAMode() != eMSAANone && rt->Resolvable())
        return 1;
    return 0;
}
}

namespace NRadEngine {
CGRenderTargetState::CGRenderTargetState() : rtwidth(0), rtheight(0), applied(0), initialized(0), rtlayoutidx((unsigned int)-1) {
    depthtarget = 0;
    for (unsigned __int64 i = 0; i < 8; ++i)
        rendertargets[i] = 0;
}
}

namespace NRadEngine {
CGRenderTargetState::~CGRenderTargetState() {}
}

namespace NRadEngine {

int CGRenderTargetState::Initialize(const SGRTState &state_)
{
    state = state_;
    for (unsigned __int64 i = 0; i < 8; ++i)
        RebindRenderTarget(state.rendertargets[i], i);
    RebindDepthTarget(state.depthtarget);
    do { } while (0);
    rtwidth = rendertargets[0] ? rendertargets[0]->Width() : 1;
    rtheight = rendertargets[0] ? rendertargets[0]->Height() : 1;
    EBufferLifetime lifetime = state.flags.True(0x40) ? ePersistent : eTemporary;
    perpassuniforms.Initialize(CMemoryContext::GpuStack(), lifetime);
    RAD_CHECK_RETURN(InitializePS());
    initialized = 1;
    rtlayoutidx = CGRawInterface::RegisterRTLayout();
    OnResize();
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetState::Shutdown()
{
    int erval = ShutdownPS();
    if (erval)
        return erval;
    perpassuniforms.buffer.Shutdown();
    depthtarget = 0;
    for (unsigned int i = 0; i < 8; ++i)
        rendertargets[i] = 0;
    if (rtlayoutidx != 0xFFFFFFFFu)
        CGRawInterface::UnregisterRTLayout(rtlayoutidx);
    initialized = 0;
    return 0;
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64);
static const unsigned int kMSAASampleCounts[] = {1, 2, 4};

void CGRenderTargetState::Begin(SGThreadContext &context, unsigned __int64 viewportidx)
{
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    RAD_ASSERT(initialized);
    RAD_ASSERT(context.currentrtstate == nullptr);

    rtwidth = rendertargets[0] ? rendertargets[0]->Width() : 1;
    rtheight = rendertargets[0] ? rendertargets[0]->Height() : 1;
    const float w = (float)rtwidth;
    const float h = (float)rtheight;

    SGRenderTarget rt[8];
    SGDepthTarget dt;
    unsigned __int64 numtargets = 0;
    EMSAAMode msaamode = eMSAANone;
    PrepareTargets(rt, numtargets, dt, msaamode);
    const unsigned int numsamples = kMSAASampleCounts[msaamode];

    C2iVector passvpsize((int)rtwidth, (int)rtheight);
    if (state.flags.True(0x100)) {
        const C2iVector displaysize = rtmgr->DisplaySize();
        C2iVector vpsize(0);
        const C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize, vpsize);
        passvpsize = CGRenderConfig::ComputeFractionalViewportSize(passvpsize, vpsize, displaysize, vpfraction);
    }

    SGPerPassUniforms &perpassdata = perpassuniforms.Uniforms();
    perpassdata.k_rt_size = C2Vector(w, h);
    perpassdata.k_inverse_rt_size = C2Vector(1.0f / w, 1.0f / h);
    perpassdata.k_clear_color = state.clearcolor[0];
    perpassdata.k_instance_vis_idx = GetInstanceVisIndexMain(viewportidx);
    perpassdata.k_rt_num_samples = numsamples;
    perpassdata.k_rt_num_fragments = numsamples;
    perpassdata.k_pass_vp_size = C2Vector(passvpsize);

    BeginPS(context, rt, numtargets, dt);
    if (state.flags.True(0x80)) {
        perpassuniforms.SetData();
        perpassuniforms.Bind(context, 0x17);
    }
    CGRawInterface::SetViewport(context, 0, 0, passvpsize.x, passvpsize.y, 0.0f, 1.0f);
    context.currentrtstate = this;
    applied = 1;
}
}

namespace NRadEngine {
void CGRenderTargetState::End(SGThreadContext &context)
{
    RAD_ASSERT(initialized);
    if (!applied)
        return;
    SGRenderTarget rt[8];
    SGDepthTarget dt;
    unsigned __int64 numtargets = 0;
    EMSAAMode msaamode = eMSAANone;
    PrepareTargets(rt, numtargets, dt, msaamode);
    EndPS(context, rt, numtargets, dt);
    for (unsigned __int64 i = 0; i < numtargets; ++i) {
        if (ShouldResolve(i)) {
            const CGRenderTarget *target = rendertargets[i];
            CGRawInterface::ResolveRenderTarget(context, target->RenderTarget(), target->ResolveTarget(), target->Format(), 1, state.EndSyncRT(i));
        }
    }
    RAD_ASSERT(context.currentrtstate == this);
    context.currentrtstate = nullptr;
    applied = 0;
}
}

namespace NRadEngine {
void CGRenderTargetState::SetClearColor(const C4Vector &color, unsigned __int64 idx)
{
    state.clearcolor[idx] = color;
}
}

namespace NRadEngine {
void CGRenderTargetState::RebindRenderTarget(CSymbol64 name, unsigned __int64 idx)
{
    RAD_ASSERT(rendertargets[idx] != 0);
    if (name != kEmptySymbol)
        rendertargets[idx] = CGlobal<CGRenderTargetManager>::Instance()->FindRenderTarget(name);
    else
        rendertargets[idx] = 0;
}
}

namespace NRadEngine {
void CGRenderTargetState::RebindDepthTarget(CSymbol64 name)
{
    if (name != kEmptySymbol)
        depthtarget = CGlobal<CGRenderTargetManager>::Instance()->FindDepthBuffer(name);
    else
        depthtarget = 0;
    RAD_ASSERT(depthtarget != 0);
}
}

void NRadEngine::CGRenderTargetState::SetRenderTarget(const CGRenderTarget *rendertarget, unsigned __int64 index) { rendertargets[index] = rendertarget; }

void NRadEngine::CGRenderTargetState::SetDepthTarget(const ::NRadEngine::CGDepthBuffer *a0) { depthtarget = a0; }
::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> & NRadEngine::CGRenderTargetState::Uniforms() { return perpassuniforms; }

namespace NRadEngine {
unsigned __int64 CGRenderTargetState::RTWidth() const
{
    return rtwidth;
}
}

namespace NRadEngine {
unsigned __int64 CGRenderTargetState::RTHeight() const
{
    return rtheight;
}
}

namespace NRadEngine {
void CGRenderTargetState::SetClearFlags(unsigned int flags)
{
    state.clearflags = flags;
}
}

namespace NRadEngine {
const CGRenderTarget *CGRenderTargetState::RenderTarget(unsigned __int64 idx) const
{
    return rendertargets[idx];
}
}

namespace NRadEngine {
const CGDepthBuffer *CGRenderTargetState::DepthTarget() const
{
    return depthtarget;
}
}

namespace NRadEngine {
void CGRenderTargetState::SetName(const char *name_)
{
    name = name_;
}
}

namespace NRadEngine {
void CGRenderTargetState::FillOutRenderState(SGRenderStateDesc &desc) const
{
    desc.rtlayoutidx = rtlayoutidx;
}
}

namespace NRadEngine {
void CGRenderTargetState::OnResize()
{
    if (!initialized)
        return;
    RAD_ASSERT(rtlayoutidx != (unsigned int)-1);
    SGRenderTargetLayout layout;
    layout.msaamode = eMSAANone;
    if (depthtarget != nullptr) {
        layout.depthformat = depthtarget->Format();
        layout.msaamode = (EMSAAMode)CMath::Max((unsigned int)layout.msaamode, (unsigned int)depthtarget->MSAAMode());
    }
    for (unsigned __int64 i = 0; i < 8; ++i) {
        const CGRenderTarget *rt = rendertargets[i];
        if (rt == nullptr)
            break;
        layout.rtformats[i] = rt->Format();
        if (state.flags.False(4))
            layout.msaamode = (EMSAAMode)CMath::Max((unsigned int)layout.msaamode, (unsigned int)rt->MSAAMode());
    }
    CGRawInterface::SetRTLayout(rtlayoutidx, layout);
}
}
