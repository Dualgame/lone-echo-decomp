#include "gs/cgrenderpass.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderer.h"
#include "gs/cgs.h"
#include "gs/gstypes_win7.h"

namespace NRadEngine {
CGRenderPass::CGRenderPass(const CPresenceInit &init) : CPresence(init), name("NAMEME!"), rendertargets(), rtstate(), options(0), asyncpipe(CGS::eGfxComputePipe), priority(eViewport), padding(0) {
    options.Set(2);
}
}

namespace NRadEngine {
int CGRenderPass::Initialize()
{
    options.Set(1);
    RAD_RETURN_ON_ERROR(rendertargets.Initialize(rtstate));
    rendertargets.SetName(name.Ascii());
    return 0;
}
}

namespace NRadEngine {
int CGRenderPass::Shutdown()
{
    options.Clear(1);
    RAD_RETURN_ON_ERROR(rendertargets.Shutdown());
    return 0;
}
}

namespace NRadEngine {
void NRadEngine::CGRenderPass::Begin(const NRadEngine::CGRenderer &renderer, NRadEngine::SGThreadContext &context, unsigned __int64 viewportidx) {
    NRadEngine::CFixedStringT<64> str;
    str.SPrintF("Render Pass - %s", name.Ascii());
    NRadEngine::CGS::PushMarker(context, name.Ascii());
    if (options.True(8))
        NRadEngine::CGRawInterface::AliasBarrier(context);
    if (options.True(2))
        rendertargets.Begin(context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPass::End(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx) {
    rendertargets.End(context);
    CGS::PopMarker(context);
}
}

namespace NRadEngine {
void CGRenderPass::SetRenderTarget(unsigned __int64 ix, CSymbol64 name_)
{
    rtstate.rendertargets[ix] = name_;
}
}

namespace NRadEngine {
void CGRenderPass::SetDepthTarget(CSymbol64 name_)
{
    rtstate.depthtarget = name_;
}
}

namespace NRadEngine {
int CGRenderPass::BeforeResize() { return 0; }
}
namespace NRadEngine {
int CGRenderPass::OnResize()
{
    rendertargets.OnResize();
    return 0;
}
}
