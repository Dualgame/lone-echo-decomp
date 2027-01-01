#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderTarget; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGDepthTarget; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGRenderStateDesc; }
namespace NRadEngine { struct SGPerPassUniforms; }
namespace NRadEngine { class C2iVector; }
namespace NRadEngine {
enum ERTSyncFlags : int { eBeginRT0Sync = 1, eBeginRT1Sync = 2, eBeginRT2Sync = 4, eBeginRT3Sync = 8, eBeginRT4Sync = 16, eBeginRT5Sync = 32, eBeginRT6Sync = 64, eBeginRT7Sync = 128, eEndRT0Sync = 256, eEndRT1Sync = 512, eEndRT2Sync = 1024, eEndRT3Sync = 2048, eEndRT4Sync = 4096, eEndRT5Sync = 8192, eEndRT6Sync = 16384, eEndRT7Sync = 32768, eBeginDepthSync = 65536, eEndDepthSync = 131072, eEndDepthSyncNoDecompress = 262144 };
}
namespace NRadEngine {
enum EResolveRTFlags : int { eResolveRT0 = 1, eResolveRT1 = 2, eResolveRT2 = 4, eResolveRT3 = 8, eResolveRT4 = 16, eResolveRT5 = 32, eResolveRT6 = 64, eResolveRT7 = 128 };
}
namespace NRadEngine {
class CGRenderTargetState {
public:
    enum ERTStateFlags : int { eReadOnlyDepth = 1, eReadOnlyStencil = 2, eUseResolvedTargets = 4, eInvalidateDBCache = 8, ePreserveHTILE = 16, eDontSyncOnDecompress = 32, eUsePersistentCB = 64, eApplyPerPassCB = 128, eApplyVPScale = 256, eEliminateClearOnRTSync = 512, eUseSRGBTargets = 1024 };
    struct SGRTState;
    struct SGRTState {
    public:
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
        ::NRadEngine::CFlagsT<unsigned int,1> clearflags;
        ::NRadEngine::CSymbol64 rendertargets[8];
        ::NRadEngine::CSymbol64 depthtarget;
        ::NRadEngine::C4Vector clearcolor[8];
        float cleardepth;
        unsigned int clearstencil;
        unsigned int arrayidx;
        ::NRadEngine::CFlagsT<unsigned int,1> rtclearenable;
        ::NRadEngine::CFlagsT<unsigned int,1> syncflags;
        ::NRadEngine::CFlagsT<unsigned int,1> resolveflags;
        SGRTState();
        unsigned int ReadOnlyDepth() const;
        unsigned int ReadOnlyStencil() const;
        unsigned int BeginSyncRT(unsigned __int64) const;
        unsigned int EndSyncRT(unsigned __int64) const;
        unsigned int ResolveRT(unsigned __int64) const;
    };
    ::NRadEngine::CGRenderTargetState::SGRTState state;
    const ::NRadEngine::CGRenderTarget * rendertargets[8];
    const ::NRadEngine::CGDepthBuffer * depthtarget;
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> perpassuniforms;
    unsigned __int64 rtwidth;
    unsigned __int64 rtheight;
    ::NRadEngine::CFixedStringT<64> name;
    unsigned short applied;
    unsigned short initialized;
    unsigned int rtlayoutidx;
protected:
    int InitializePS();
    int ShutdownPS();
    void BeginPS(::NRadEngine::SGThreadContext &, ::NRadEngine::SGRenderTarget[], unsigned __int64, const ::NRadEngine::SGDepthTarget &);
    void EndPS(::NRadEngine::SGThreadContext &, ::NRadEngine::SGRenderTarget[], unsigned __int64, const ::NRadEngine::SGDepthTarget &);
    void PrepareTargets(::NRadEngine::SGRenderTarget *, unsigned __int64 &, ::NRadEngine::SGDepthTarget &, ::NRadEngine::EMSAAMode &);
    unsigned int ShouldResolve(unsigned __int64) const;
public:
    CGRenderTargetState();
    ~CGRenderTargetState();
    int Initialize(const ::NRadEngine::CGRenderTargetState::SGRTState &);
    int Shutdown();
    void Begin(::NRadEngine::SGThreadContext &, unsigned __int64);
    void End(::NRadEngine::SGThreadContext &);
    void SetClearColor(const ::NRadEngine::C4Vector &, unsigned __int64);
    void SetClearFlags(unsigned int);
    void RebindRenderTarget(::NRadEngine::CSymbol64, unsigned __int64);
    void RebindDepthTarget(::NRadEngine::CSymbol64);
    void SetRenderTarget(const ::NRadEngine::CGRenderTarget *, unsigned __int64);
    void SetDepthTarget(const ::NRadEngine::CGDepthBuffer *);
    void EnableResolveForTarget(unsigned __int64, unsigned int);
    void SetTextureArrayIndex(unsigned int);
    void SetName(const char *);
    void SetPreserveHTILE(unsigned int);
    void FillOutRenderState(::NRadEngine::SGRenderStateDesc &) const;
    void OnResize();
    const ::NRadEngine::CGRenderTargetState::SGRTState & State() const;
    const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> & Uniforms() const;
    ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> & Uniforms();
    unsigned __int64 RTWidth() const;
    unsigned __int64 RTHeight() const;
    ::NRadEngine::C2iVector RTSize() const;
    const ::NRadEngine::CGRenderTarget * RenderTarget(unsigned __int64) const;
    const ::NRadEngine::CGDepthBuffer * DepthTarget() const;
};
}
static_assert(sizeof(::NRadEngine::CGRenderTargetState) == 632, "sizeof NRadEngine::CGRenderTargetState");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, state) == 0, "offsetof NRadEngine::CGRenderTargetState::state");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, rendertargets) == 232, "offsetof NRadEngine::CGRenderTargetState::rendertargets");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, depthtarget) == 296, "offsetof NRadEngine::CGRenderTargetState::depthtarget");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, perpassuniforms) == 304, "offsetof NRadEngine::CGRenderTargetState::perpassuniforms");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, rtwidth) == 544, "offsetof NRadEngine::CGRenderTargetState::rtwidth");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, rtheight) == 552, "offsetof NRadEngine::CGRenderTargetState::rtheight");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, name) == 560, "offsetof NRadEngine::CGRenderTargetState::name");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, applied) == 624, "offsetof NRadEngine::CGRenderTargetState::applied");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, initialized) == 626, "offsetof NRadEngine::CGRenderTargetState::initialized");
static_assert(offsetof(::NRadEngine::CGRenderTargetState, rtlayoutidx) == 628, "offsetof NRadEngine::CGRenderTargetState::rtlayoutidx");
static_assert(sizeof(::NRadEngine::CGRenderTargetState::SGRTState) == 232, "sizeof NRadEngine::CGRenderTargetState::SGRTState");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, flags) == 0, "offsetof NRadEngine::CGRenderTargetState::SGRTState::flags");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, clearflags) == 4, "offsetof NRadEngine::CGRenderTargetState::SGRTState::clearflags");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, rendertargets) == 8, "offsetof NRadEngine::CGRenderTargetState::SGRTState::rendertargets");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, depthtarget) == 72, "offsetof NRadEngine::CGRenderTargetState::SGRTState::depthtarget");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, clearcolor) == 80, "offsetof NRadEngine::CGRenderTargetState::SGRTState::clearcolor");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, cleardepth) == 208, "offsetof NRadEngine::CGRenderTargetState::SGRTState::cleardepth");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, clearstencil) == 212, "offsetof NRadEngine::CGRenderTargetState::SGRTState::clearstencil");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, arrayidx) == 216, "offsetof NRadEngine::CGRenderTargetState::SGRTState::arrayidx");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, rtclearenable) == 220, "offsetof NRadEngine::CGRenderTargetState::SGRTState::rtclearenable");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, syncflags) == 224, "offsetof NRadEngine::CGRenderTargetState::SGRTState::syncflags");
static_assert(offsetof(::NRadEngine::CGRenderTargetState::SGRTState, resolveflags) == 228, "offsetof NRadEngine::CGRenderTargetState::SGRTState::resolveflags");

namespace NRadEngine {
inline CGRenderTargetState::SGRTState::SGRTState() : clearflags(0), depthtarget(kEmptySymbol), cleardepth(1.0f), clearstencil(0), arrayidx(0xffffffff)
{
    for (unsigned __int64 i = 0; i < 8; ++i) {
        rendertargets[i] = kEmptySymbol;
        clearcolor[i] = C4Vector::zero;
    }
    flags.Set(1);
    flags.Set(2);
    flags.Set(0x80);
    flags.Set(0x200);
    rtclearenable = CFlagsT<unsigned int, 1>(0xffffffff);
    for (unsigned int i = 0; i < 8; ++i) {
        syncflags.Set(eBeginRT0Sync << i);
        syncflags.Set(eEndRT0Sync << i);
    }
}
}

inline const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGPerPassUniforms> & NRadEngine::CGRenderTargetState::Uniforms() const { return perpassuniforms; }
inline unsigned int NRadEngine::CGRenderTargetState::SGRTState::ReadOnlyDepth() const { return flags.True(1); }
inline unsigned int NRadEngine::CGRenderTargetState::SGRTState::ReadOnlyStencil() const { return flags.True(2); }
