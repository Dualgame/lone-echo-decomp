#pragma once

#include "engine/libs/animation/clinearblend.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SManualBlender; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SSimpleBlender {
public:
    ::NRadEngine::CLinearBlend blender;
    float cur;
    ::NRadEngine::SPad<4> pad_;
    SSimpleBlender();
};
}
static_assert(sizeof(::NRadEngine::SSimpleBlender) == 24, "sizeof NRadEngine::SSimpleBlender");
static_assert(offsetof(::NRadEngine::SSimpleBlender, blender) == 0, "offsetof NRadEngine::SSimpleBlender::blender");
static_assert(offsetof(::NRadEngine::SSimpleBlender, cur) == 16, "offsetof NRadEngine::SSimpleBlender::cur");
static_assert(offsetof(::NRadEngine::SSimpleBlender, pad_) == 20, "offsetof NRadEngine::SSimpleBlender::pad_");
namespace NRadEngine {
struct SManualBlender : public ::NRadEngine::SSimpleBlender {
public:
    ::NRadEngine::CSymbol64 name;
    SManualBlender();
    static __int64 Compare(const ::NRadEngine::SManualBlender &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SManualBlender) == 32, "sizeof NRadEngine::SManualBlender");
static_assert(offsetof(::NRadEngine::SManualBlender, name) == 24, "offsetof NRadEngine::SManualBlender::name");

namespace NRadEngine {
inline SSimpleBlender::SSimpleBlender() : blender(&cur), cur(0.0f), pad_(0) {}
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline __int64 SManualBlender::Compare(const SManualBlender &a, const CSymbol64 & b) { return CSymbol64::Compare(a.name, b); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SManualBlender::SManualBlender() : name(::NRadEngine::kEmptySymbol) {}
