#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgrendertargetstate.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/presence/cpresence.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { class CGRenderTargetState; }
namespace NRadEngine {
class CGRenderPass : public ::NRadEngine::CPresence {
public:
    enum EPriority : int { ePreViewport = 0, eViewport = 1, ePostViewport = 2, kNumRenderPriorities = 3 };
    ::NRadEngine::CFixedStringT<256> name;
    ::NRadEngine::CGRenderTargetState rendertargets;
    ::NRadEngine::CGRenderTargetState::SGRTState rtstate;
    ::NRadEngine::CFlagsT<unsigned int,1> options;
    ::NRadEngine::CGS::EComputePipe asyncpipe;
    ::NRadEngine::CGRenderPass::EPriority priority;
    ::NRadEngine::SPad<4> padding;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const {
        return (cat == RAD_SYM("CGRenderPass") && id == RAD_SYM("CGRenderPass")) || cat == RAD_SYM("CPresence") && id == RAD_SYM("CPresence");
    }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    CGRenderPass(const ::NRadEngine::CPresenceInit &);
    virtual ~CGRenderPass();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void Begin(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void End(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, unsigned __int64);
    virtual void Render(const ::NRadEngine::CGRenderer &, ::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext *, unsigned __int64) = 0;
    virtual int BeforeResize();
    virtual int OnResize();
    void SetRenderTarget(unsigned __int64, ::NRadEngine::CSymbol64);
    void SetDepthTarget(::NRadEngine::CSymbol64);
    unsigned int Initialized() const;
    const char * Name() const;
    const ::NRadEngine::CGRenderTargetState & RenderTargetState() const;
    ::NRadEngine::CGRenderPass::EPriority RenderPriority() const;
    unsigned int MultiThreaded() const;
    unsigned int UsesAliasedTargets() const;
    unsigned int ApplyRTState() const;
    unsigned int AsyncComputeEnabled() const;
    ::NRadEngine::CGS::EComputePipe AsyncComputePipe() const;
    void SetRenderPriority(::NRadEngine::CGRenderPass::EPriority);
    void SetMultiThreaded(unsigned int);
    void SetUsesAliasedTargets(unsigned int);
    void SetApplyRTState(unsigned int);
    void EnableAsyncCompute(unsigned int, ::NRadEngine::CGS::EComputePipe);
    void SetCommandBufferSize(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPass) == 1192, "sizeof NRadEngine::CGRenderPass");
static_assert(offsetof(::NRadEngine::CGRenderPass, name) == 56, "offsetof NRadEngine::CGRenderPass::name");
static_assert(offsetof(::NRadEngine::CGRenderPass, rendertargets) == 312, "offsetof NRadEngine::CGRenderPass::rendertargets");
static_assert(offsetof(::NRadEngine::CGRenderPass, rtstate) == 944, "offsetof NRadEngine::CGRenderPass::rtstate");
static_assert(offsetof(::NRadEngine::CGRenderPass, options) == 1176, "offsetof NRadEngine::CGRenderPass::options");
static_assert(offsetof(::NRadEngine::CGRenderPass, asyncpipe) == 1180, "offsetof NRadEngine::CGRenderPass::asyncpipe");
static_assert(offsetof(::NRadEngine::CGRenderPass, priority) == 1184, "offsetof NRadEngine::CGRenderPass::priority");
static_assert(offsetof(::NRadEngine::CGRenderPass, padding) == 1188, "offsetof NRadEngine::CGRenderPass::padding");

inline void NRadEngine::CGRenderPass::EnableAsyncCompute(unsigned int enable, ::NRadEngine::CGS::EComputePipe pipe) { options.SetTo(4, enable); asyncpipe = pipe; }

inline void NRadEngine::CGRenderPass::SetRenderPriority(::NRadEngine::CGRenderPass::EPriority priority_) { RAD_ASSERT(Initialized() == false); priority = priority_; }
inline ::NRadEngine::CGRenderPass::EPriority NRadEngine::CGRenderPass::RenderPriority() const { return priority; }
inline void NRadEngine::CGRenderPass::SetApplyRTState(unsigned int apply) { options.SetTo(2, apply); }
inline void NRadEngine::CGRenderPass::SetUsesAliasedTargets(unsigned int aliased) { options.SetTo(8, aliased); }

namespace NRadEngine {
inline void CGRenderPass::SetMultiThreaded(unsigned int) {}
}

inline unsigned int NRadEngine::CGRenderPass::AsyncComputeEnabled() const { return options.True(4); }

namespace NRadEngine {
}

namespace NRadEngine {
inline void CGRenderPass::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline CGRenderPass::~CGRenderPass() { RAD_ASSERT(options.False(eInitialized));
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPass::Category_() { return RAD_SYM("CGRenderPass"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CGRenderPass::Identity_() { return RAD_SYM("CGRenderPass"); }
inline const char * NRadEngine::CGRenderPass::Name() const { return name.Ascii(); }
inline const ::NRadEngine::CGRenderTargetState & NRadEngine::CGRenderPass::RenderTargetState() const { return rendertargets; }
inline void NRadEngine::CGRenderPass::SetCommandBufferSize(unsigned int) {}
inline unsigned int NRadEngine::CGRenderPass::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CGRenderPass::Category_() && a1 == ::NRadEngine::CGRenderPass::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }
inline void NRadEngine::CGRenderPass::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }
