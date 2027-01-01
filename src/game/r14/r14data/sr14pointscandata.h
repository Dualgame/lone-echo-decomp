#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14PointScanData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 thumbnailanimset;
    ::NRadEngine::CSymbol64 thumbnailanim;
    ::NRadEngine::CSymbol64 thumbnailmodel;
    ::NRadEngine::CFixedStringT<64> label;
    ::NRadEngine::CFixedStringT<1024> description;
    SR14PointScanData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(thumbnailanimset);
        RAD_INSPECT(thumbnailanim);
        RAD_INSPECT(thumbnailmodel);
        RAD_INSPECT(label);
        RAD_INSPECT(description);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PointScanData) == 1112, "sizeof NRadEngine::NRadGame::SR14PointScanData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanData, thumbnailanimset) == 0, "offsetof NRadEngine::NRadGame::SR14PointScanData::thumbnailanimset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanData, thumbnailanim) == 8, "offsetof NRadEngine::NRadGame::SR14PointScanData::thumbnailanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanData, thumbnailmodel) == 16, "offsetof NRadEngine::NRadGame::SR14PointScanData::thumbnailmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanData, label) == 24, "offsetof NRadEngine::NRadGame::SR14PointScanData::label");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PointScanData, description) == 88, "offsetof NRadEngine::NRadGame::SR14PointScanData::description");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14PointScanData::SR14PointScanData() {}
}}
namespace NRadEngine { namespace NRadGame {
}}
