#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SR14CreepResources; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
struct SR14CreepResources {
public:
    ::NRadEngine::SGBufferInput creepstates;
};
}
static_assert(sizeof(::NRadEngine::SR14CreepResources) == 8, "sizeof NRadEngine::SR14CreepResources");
static_assert(offsetof(::NRadEngine::SR14CreepResources, creepstates) == 0, "offsetof NRadEngine::SR14CreepResources::creepstates");
namespace NRadEngine {
class CR14CreepStates {
public:
    static const ::NRadEngine::CSymbol64 kCreepStatesName;
    unsigned int initialized;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::SR14CreepResources creepdata;
    ::NRadEngine::CGBuffer creepbuff;
    CR14CreepStates();
    const ::NRadEngine::SR14CreepResources & GetCreepData();
    void Initialize(const ::NRadEngine::CGScene *, const ::NRadEngine::CTable<::NRadEngine::C4Vector> &);
    void Shutdown();
    void UpdateCreepStates(const ::NRadEngine::CTable<::NRadEngine::C4Vector> &);
};
}
static_assert(sizeof(::NRadEngine::CR14CreepStates) == 64, "sizeof NRadEngine::CR14CreepStates");
static_assert(offsetof(::NRadEngine::CR14CreepStates, initialized) == 0, "offsetof NRadEngine::CR14CreepStates::initialized");
static_assert(offsetof(::NRadEngine::CR14CreepStates, _pad) == 4, "offsetof NRadEngine::CR14CreepStates::_pad");
static_assert(offsetof(::NRadEngine::CR14CreepStates, creepdata) == 8, "offsetof NRadEngine::CR14CreepStates::creepdata");
static_assert(offsetof(::NRadEngine::CR14CreepStates, creepbuff) == 16, "offsetof NRadEngine::CR14CreepStates::creepbuff");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CR14CreepStates::CR14CreepStates() : initialized(0) {}
