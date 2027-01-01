#pragma once

#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CFont2; }
namespace NRadEngine { struct SUI2TextStyle; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
class CFontCache {
public:
    ::NRadEngine::CTableXT<::NRadEngine::CFont2> fonts;
    ::NRadEngine::CTableXT<::NRadEngine::SUI2TextStyle> textstyles;
    CFontCache();
    ~CFontCache();
    int Shutdown();
    void AddTextStyle(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::C4Vector);
    ::NRadEngine::SUI2TextStyle * GetTextStyle(::NRadEngine::CSymbol64);
    int AddFont(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    const ::NRadEngine::CFont2 * Font(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CFontCache) == 112, "sizeof NRadEngine::CFontCache");
static_assert(offsetof(::NRadEngine::CFontCache, fonts) == 0, "offsetof NRadEngine::CFontCache::fonts");
static_assert(offsetof(::NRadEngine::CFontCache, textstyles) == 56, "offsetof NRadEngine::CFontCache::textstyles");
