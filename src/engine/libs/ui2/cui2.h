#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/ui2/cfontcache.h"
#include <stddef.h>
namespace NRadEngine { class CUICanvasInstance; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CDeferredMethodQueue; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CFontCache; }
namespace NRadEngine {
class CUI2 {
public:
    ::NRadEngine::CDeferredMethodQueue methodqueue;
    ::NRadEngine::CFontCache fontcache;
    ::NRadEngine::CTable<::NRadEngine::CUICanvasInstance *> instances;
    CUI2();
    ~CUI2();
    void Initialize();
    void Shutdown();
    void Update();
    void Render();
    void AddInstance(::NRadEngine::CUICanvasInstance *);
    void RemoveInstance(::NRadEngine::CUICanvasInstance *);
    ::NRadEngine::CSymbol64 GetUIIDName(::NRadEngine::CSymbol64);
    int LoadFonts(const char *);
    int AddFont(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    ::NRadEngine::CDeferredMethodQueue & MethodQueue();
    const ::NRadEngine::CDeferredMethodQueue & MethodQueue() const;
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    unsigned int Initialized() const;
    ::NRadEngine::CFontCache * FontCache();
};
}
static_assert(sizeof(::NRadEngine::CUI2) == 672, "sizeof NRadEngine::CUI2");
static_assert(offsetof(::NRadEngine::CUI2, methodqueue) == 0, "offsetof NRadEngine::CUI2::methodqueue");
static_assert(offsetof(::NRadEngine::CUI2, fontcache) == 504, "offsetof NRadEngine::CUI2::fontcache");
static_assert(offsetof(::NRadEngine::CUI2, instances) == 616, "offsetof NRadEngine::CUI2::instances");

inline NRadEngine::CFontCache *NRadEngine::CUI2::FontCache() { return &fontcache; }

inline unsigned int NRadEngine::CUI2::Initialized() const { return methodqueue.Initialized(); }
