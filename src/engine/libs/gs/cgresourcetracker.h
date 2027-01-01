#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CResource; }
namespace NRadEngine { enum EResourceCategory : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
enum EResourceCategory : int { eRCNone = 0, eRCTexture = 1, eRCEngineTexture = 2, eRCSpecularProbes = 3, eRCVertexBuffer = 4, eRCIndexBuffer = 5, eRCRenderTarget = 6, eRCDepthBuffer = 7, eRCShadowMap = 8, eRCShader = 9, eRCConstantBuffer = 10, eRCStructuredBuffer = 11, eRCRawBuffer = 12, eRCIrradianceVolumes = 13, kNumResourceCategories = 14, eInvalidResourceCategory = 15 };
}
namespace NRadEngine {
class CGResourceTracker {
public:
    struct SGResourceContext;
    struct SGResourceContext {
    public:
        ::NRadEngine::CSymbol64 name;
        __int64 totalmem;
        __int64 categories[14];
        __int64 refcount;
        SGResourceContext();
        ~SGResourceContext();
        void AddResource(::NRadEngine::CResource *, ::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
        void AddResource(::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
        void RemoveResource(::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
    };
    ::NRadEngine::CTableXT<::NRadEngine::CGResourceTracker::SGResourceContext> contexts;
    ::NRadEngine::CGResourceTracker::SGResourceContext globalcontext;
    unsigned __int64 currcontext;
protected:
    unsigned __int64 GetContextIndex(::NRadEngine::CSymbol64) const;
    unsigned __int64 SetCurrentContext(::NRadEngine::CSymbol64);
    void SetCurrentContext(unsigned __int64);
public:
    CGResourceTracker();
    ~CGResourceTracker();
    void AddContext(::NRadEngine::CSymbol64);
    void RemoveContext(::NRadEngine::CSymbol64);
    void AddResource(::NRadEngine::CResource *, ::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
    void AddResource(::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
    void RemoveResource(::NRadEngine::EResourceCategory, unsigned __int64, ::NRadEngine::CSymbol64);
    unsigned __int64 TotalMemoryUsed() const;
    unsigned __int64 TotalMemoryUsed(::NRadEngine::EResourceCategory) const;
    unsigned __int64 TotalMemoryUsed(::NRadEngine::CSymbol64) const;
    unsigned __int64 TotalMemoryUsed(::NRadEngine::CSymbol64, ::NRadEngine::EResourceCategory) const;
    unsigned __int64 NumContexts() const;
    ::NRadEngine::CSymbol64 ContextName(unsigned __int64) const;
    static const char * ResourceCategoryName(::NRadEngine::EResourceCategory);
};
}
static_assert(sizeof(::NRadEngine::CGResourceTracker) == 200, "sizeof NRadEngine::CGResourceTracker");
static_assert(offsetof(::NRadEngine::CGResourceTracker, contexts) == 0, "offsetof NRadEngine::CGResourceTracker::contexts");
static_assert(offsetof(::NRadEngine::CGResourceTracker, globalcontext) == 56, "offsetof NRadEngine::CGResourceTracker::globalcontext");
static_assert(offsetof(::NRadEngine::CGResourceTracker, currcontext) == 192, "offsetof NRadEngine::CGResourceTracker::currcontext");
static_assert(sizeof(::NRadEngine::CGResourceTracker::SGResourceContext) == 136, "sizeof NRadEngine::CGResourceTracker::SGResourceContext");
static_assert(offsetof(::NRadEngine::CGResourceTracker::SGResourceContext, name) == 0, "offsetof NRadEngine::CGResourceTracker::SGResourceContext::name");
static_assert(offsetof(::NRadEngine::CGResourceTracker::SGResourceContext, totalmem) == 8, "offsetof NRadEngine::CGResourceTracker::SGResourceContext::totalmem");
static_assert(offsetof(::NRadEngine::CGResourceTracker::SGResourceContext, categories) == 16, "offsetof NRadEngine::CGResourceTracker::SGResourceContext::categories");
static_assert(offsetof(::NRadEngine::CGResourceTracker::SGResourceContext, refcount) == 128, "offsetof NRadEngine::CGResourceTracker::SGResourceContext::refcount");
namespace NRadEngine {
class CGResourceContextSelect {
public:
    unsigned __int64 prevcontext;
    CGResourceContextSelect(::NRadEngine::CSymbol64, unsigned int);
    ~CGResourceContextSelect();
};
}
static_assert(sizeof(::NRadEngine::CGResourceContextSelect) == 8, "sizeof NRadEngine::CGResourceContextSelect");
static_assert(offsetof(::NRadEngine::CGResourceContextSelect, prevcontext) == 0, "offsetof NRadEngine::CGResourceContextSelect::prevcontext");

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kEngineContext = RAD_SYM("Engine");
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CGResourceTracker::AddContext(::NRadEngine::CSymbol64) {}
inline unsigned __int64 NRadEngine::CGResourceTracker::GetContextIndex(::NRadEngine::CSymbol64) const { return 18446744073709551615; }
inline unsigned __int64 NRadEngine::CGResourceTracker::NumContexts() const { return contexts.Used(); }
inline void NRadEngine::CGResourceTracker::RemoveContext(::NRadEngine::CSymbol64) {}
