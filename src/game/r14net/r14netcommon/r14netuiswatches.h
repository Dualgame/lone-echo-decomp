#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14NetUISwatch; }}
namespace NRadEngine { namespace NRadGame { struct SR14NetUISwatchCategory; }}
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CJsonInspectorRead; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetUISwatch {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 texture;
    unsigned __int64 idx;
    SR14NetUISwatch();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUISwatch) == 24, "sizeof NRadEngine::NRadGame::SR14NetUISwatch");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatch, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetUISwatch::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatch, texture) == 8, "offsetof NRadEngine::NRadGame::SR14NetUISwatch::texture");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatch, idx) == 16, "offsetof NRadEngine::NRadGame::SR14NetUISwatch::idx");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUISwatchCategory {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetUISwatch> swatches;
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 unhiddencnt;
    SR14NetUISwatchCategory();
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUISwatchCategory &, const ::NRadEngine::NRadGame::SR14NetUISwatchCategory &);
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14NetUISwatchCategory &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CJsonInspectorRead &);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUISwatchCategory) == 72, "sizeof NRadEngine::NRadGame::SR14NetUISwatchCategory");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatchCategory, swatches) == 0, "offsetof NRadEngine::NRadGame::SR14NetUISwatchCategory::swatches");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatchCategory, name) == 56, "offsetof NRadEngine::NRadGame::SR14NetUISwatchCategory::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatchCategory, unhiddencnt) == 64, "offsetof NRadEngine::NRadGame::SR14NetUISwatchCategory::unhiddencnt");
namespace NRadEngine { namespace NRadGame {
struct SR14NetUISwatches {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetUISwatchCategory> categories;
    SR14NetUISwatches() : categories() {}
    int Load();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetUISwatches) == 56, "sizeof NRadEngine::NRadGame::SR14NetUISwatches");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetUISwatches, categories) == 0, "offsetof NRadEngine::NRadGame::SR14NetUISwatches::categories");
namespace NRadEngine { namespace NRadGame {
inline SR14NetUISwatch::SR14NetUISwatch() : name(kEmptySymbol), texture(kEmptySymbol) {}
}}

namespace NRadEngine {
inline NRadGame::SR14NetUISwatchCategory::SR14NetUISwatchCategory() : swatches(), name(kEmptySymbol) {}
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14NetUISwatch::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(texture);
    return 0;
}
template <class I> int SR14NetUISwatchCategory::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(swatches);
    RAD_INSPECT(name);
    return 0;
}
template <class I> int SR14NetUISwatches::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(categories);
    return 0;
}
}}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
inline __int64 SR14NetUISwatchCategory::Compare(const SR14NetUISwatchCategory &a, CSymbol64 b) { return CSymbol64::Compare(a.name, b); }
inline __int64 SR14NetUISwatchCategory::Compare(const SR14NetUISwatchCategory &a, const SR14NetUISwatchCategory &b) { return CSymbol64::Compare(a.name, b.name); }
}}
