#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "game/r14/r14components/r14playershareddata.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
struct SR14GrabOffset {
public:
    enum EGrabOffsetPriority : unsigned int { eBase = 0, eTouchInteract = 10, eHandAnimator = 20, eHoloInteract = 30, eSyncGrab = 40, eSocket = 50, eTwoWayImpulse = 100, eRestoreFromPause = 200 };
    unsigned int id;
    ::NRadEngine::NRadGame::SR14GrabOffset::EGrabOffsetPriority priority;
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::C4Vector lerpinfo;
    ::NRadEngine::NRadGame::EArm arm;
    ::NRadEngine::SPad<4> pad_;
    SR14GrabOffset();
    unsigned int Valid();
    void Invalidate();
    const char * PriorityName();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GrabOffset) == 64, "sizeof NRadEngine::NRadGame::SR14GrabOffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, id) == 0, "offsetof NRadEngine::NRadGame::SR14GrabOffset::id");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, priority) == 4, "offsetof NRadEngine::NRadGame::SR14GrabOffset::priority");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, transform) == 8, "offsetof NRadEngine::NRadGame::SR14GrabOffset::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, lerpinfo) == 40, "offsetof NRadEngine::NRadGame::SR14GrabOffset::lerpinfo");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, arm) == 56, "offsetof NRadEngine::NRadGame::SR14GrabOffset::arm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GrabOffset, pad_) == 60, "offsetof NRadEngine::NRadGame::SR14GrabOffset::pad_");
namespace NRadEngine { namespace NRadGame {
inline SR14GrabOffset::SR14GrabOffset()
    : id(0xffffffff), priority(eBase), transform(C3Vector(0.0f), CQuaternion(), 1.0f), lerpinfo(0.5f, 0.1f, 0.1f, 0.0f), arm(static_cast<EArm>(-1)), pad_(0) {}
}}

#include "game/r14/r14components/r14playershareddata.h"
namespace NRadEngine {
namespace NRadGame {
inline unsigned int SR14GrabOffset::Valid() { return id != (unsigned int)-1 && arm < eInvalidArm; }
inline void SR14GrabOffset::Invalidate() {
    id = (unsigned int)-1;
    arm = static_cast<EArm>(-1);
}
}
}
