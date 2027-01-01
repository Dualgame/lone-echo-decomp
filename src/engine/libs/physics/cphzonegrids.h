#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include <stddef.h>
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CPhZoneGrids {
public:
    ::NRadEngine::CSparseGrid * stabounds;
    ::NRadEngine::CSparseGrid * slebounds;
    ::NRadEngine::CSparseGrid * dynbounds;
    ::NRadEngine::CSparseGrid * effbounds;
    ::NRadEngine::CSparseGrid * evtbounds;
    ::NRadEngine::CSparseGrid * scrbounds;
    CPhZoneGrids();
    ~CPhZoneGrids() {
        Reset();
    }
    unsigned int IsReady() const;
    void Setup(float);
    void Reset();
    void Translate(const ::NRadEngine::C3Vector &);
    ::NRadEngine::CSparseGrid & BoundsStatic();
    ::NRadEngine::CSparseGrid & BoundsSleeping();
    ::NRadEngine::CSparseGrid & BoundsDynamic();
    ::NRadEngine::CSparseGrid & BoundsEffect();
    ::NRadEngine::CSparseGrid & BoundsEvent();
    ::NRadEngine::CSparseGrid & BoundsScript();
};
}
static_assert(sizeof(::NRadEngine::CPhZoneGrids) == 48, "sizeof NRadEngine::CPhZoneGrids");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, stabounds) == 0, "offsetof NRadEngine::CPhZoneGrids::stabounds");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, slebounds) == 8, "offsetof NRadEngine::CPhZoneGrids::slebounds");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, dynbounds) == 16, "offsetof NRadEngine::CPhZoneGrids::dynbounds");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, effbounds) == 24, "offsetof NRadEngine::CPhZoneGrids::effbounds");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, evtbounds) == 32, "offsetof NRadEngine::CPhZoneGrids::evtbounds");
static_assert(offsetof(::NRadEngine::CPhZoneGrids, scrbounds) == 40, "offsetof NRadEngine::CPhZoneGrids::scrbounds");
namespace NRadEngine {
inline unsigned int CPhZoneGrids::IsReady() const {
    return stabounds != 0;
}
}
namespace NRadEngine {
inline CSparseGrid &CPhZoneGrids::BoundsDynamic() { RAD_ASSERT(IsReady()); return *dynbounds; }
inline CSparseGrid &CPhZoneGrids::BoundsEvent() { RAD_ASSERT(IsReady()); return *evtbounds; }
}

namespace NRadEngine {
inline CSparseGrid &CPhZoneGrids::BoundsEffect() { RAD_ASSERT(IsReady()); return *effbounds; }
}

namespace NRadEngine {
inline CSparseGrid &CPhZoneGrids::BoundsSleeping() { RAD_ASSERT(IsReady()); return *slebounds; }
inline CSparseGrid &CPhZoneGrids::BoundsStatic() { RAD_ASSERT(IsReady()); return *stabounds; }
inline CSparseGrid &CPhZoneGrids::BoundsScript() { RAD_ASSERT(IsReady()); return *scrbounds; }
}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPhZoneGrids::CPhZoneGrids() : stabounds(nullptr), slebounds(nullptr), dynbounds(nullptr), effbounds(nullptr), evtbounds(nullptr), scrbounds(nullptr) {}
