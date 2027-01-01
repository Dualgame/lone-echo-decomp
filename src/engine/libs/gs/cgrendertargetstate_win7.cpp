#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/cgrendertargetstate.h"
#include "gs/cgdrawdata.h"
#include "gs/gstypes_win7.h"
#include <d3d11.h>
namespace NRadEngine {
int CGRenderTargetState::ShutdownPS() { return 0; }
}

namespace NRadEngine {
int CGRenderTargetState::InitializePS() { return 0; }
}
namespace NRadEngine {
void CGRenderTargetState::BeginPS(SGThreadContext &threadcontext, SGRenderTarget rt[], unsigned __int64 numtargets, const SGDepthTarget &dt)
{
    ID3D11DeviceContext *context = threadcontext.data;
    ID3D11DepthStencilView *dsview = dt.data;
    CGPixelState::ClearPixelShaderInputs(threadcontext);
    context->OMSetRenderTargets(8, (ID3D11RenderTargetView *const *)rt, dsview);
    if (state.clearflags.True(1)) {
        for (unsigned __int64 i = 0; i < numtargets; ++i) {
            float clearcolor[4];
            clearcolor[0] = state.clearcolor[i].x;
            clearcolor[1] = state.clearcolor[i].y;
            clearcolor[2] = state.clearcolor[i].z;
            clearcolor[3] = state.clearcolor[i].w;
            if (state.rtclearenable.True_(i))
                context->ClearRenderTargetView(rt[i].data, clearcolor);
        }
    }
    if (state.clearflags.True(6) && dsview) {
        unsigned int flags = 0;
        if (state.clearflags.True(2))
            flags |= D3D11_CLEAR_DEPTH;
        if (state.clearflags.True(4))
            flags |= D3D11_CLEAR_STENCIL;
        unsigned char stencil = (unsigned char)state.clearstencil;
        context->ClearDepthStencilView(dsview, flags, state.cleardepth, stencil);
    }
}
}

void NRadEngine::CGRenderTargetState::EndPS(::NRadEngine::SGThreadContext &, ::NRadEngine::SGRenderTarget *, unsigned __int64, const ::NRadEngine::SGDepthTarget &) {}
