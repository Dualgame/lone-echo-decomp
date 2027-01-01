#pragma once

#include "engine/libs/animation/data/canimtreedata.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine {
struct SAnimSetData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> animlookup;
    ::NRadEngine::CAnimTreeData trees;
    ::NRadEngine::CMemBlock triggers;
    ::NRadEngine::CTableXT<::NRadEngine::CAnimData> animdata;
    ::NRadEngine::CTableXT<::NRadEngine::CAnimData> debuganimdata;
    void Detach();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SAnimSetData) == 424, "sizeof NRadEngine::SAnimSetData");
static_assert(offsetof(::NRadEngine::SAnimSetData, animlookup) == 0, "offsetof NRadEngine::SAnimSetData::animlookup");
static_assert(offsetof(::NRadEngine::SAnimSetData, trees) == 64, "offsetof NRadEngine::SAnimSetData::trees");
static_assert(offsetof(::NRadEngine::SAnimSetData, triggers) == 288, "offsetof NRadEngine::SAnimSetData::triggers");
static_assert(offsetof(::NRadEngine::SAnimSetData, animdata) == 312, "offsetof NRadEngine::SAnimSetData::animdata");
static_assert(offsetof(::NRadEngine::SAnimSetData, debuganimdata) == 368, "offsetof NRadEngine::SAnimSetData::debuganimdata");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SAnimSetData::Inspect(I &inspector) {
    RAD_INSPECT(animlookup);
    RAD_INSPECT(trees);
    RAD_INSPECT(triggers);
    RAD_INSPECT_TABLE(animdata, "animdata");
    RAD_INSPECT_TABLE(debuganimdata, "debuganimdata");
    return 0;
}
}

#include "engine/libs/animation/data/cquantizedanimchannels.h"
#include "engine/libs/animation/data/cuncompressedanimchannels.h"

inline void NRadEngine::SAnimSetData::Detach() { triggers.Detach(); }
