#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhBroadPhase; }
namespace NRadEngine { class CPhIntersectingPair; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine {
class CPhDebugTrianglePair {
public:
    ::NRadEngine::CPhTarget b0;
    ::NRadEngine::CPhTarget b1;
    unsigned short t0;
    unsigned short t1;
    unsigned short next;
    unsigned short pad;
    CPhDebugTrianglePair(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short, unsigned short);
    void Set(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::CPhDebugTrianglePair) == 56, "sizeof NRadEngine::CPhDebugTrianglePair");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, b0) == 0, "offsetof NRadEngine::CPhDebugTrianglePair::b0");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, b1) == 24, "offsetof NRadEngine::CPhDebugTrianglePair::b1");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, t0) == 48, "offsetof NRadEngine::CPhDebugTrianglePair::t0");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, t1) == 50, "offsetof NRadEngine::CPhDebugTrianglePair::t1");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, next) == 52, "offsetof NRadEngine::CPhDebugTrianglePair::next");
static_assert(offsetof(::NRadEngine::CPhDebugTrianglePair, pad) == 54, "offsetof NRadEngine::CPhDebugTrianglePair::pad");
namespace NRadEngine {
class CPhMidPhase {
public:
    ::NRadEngine::CPhZone & zone;
    ::NRadEngine::CPhBroadPhase * broad;
    unsigned int inquery;
    unsigned int pad0;
    unsigned int TestTriangleParticipation(const ::NRadEngine::CPhIntersectingPair &, ::NRadEngine::CPhBody &, unsigned __int64, ::NRadEngine::CSimpleTable<unsigned short> *);
    void GenerateOutput();
    CPhMidPhase(::NRadEngine::CPhZone &, ::NRadEngine::CPhBroadPhase *);
    void FrameReset();
    void Reset();
    void Search();
    void SearchForQuery();
};
}
static_assert(sizeof(::NRadEngine::CPhMidPhase) == 24, "sizeof NRadEngine::CPhMidPhase");
static_assert(offsetof(::NRadEngine::CPhMidPhase, broad) == 8, "offsetof NRadEngine::CPhMidPhase::broad");
static_assert(offsetof(::NRadEngine::CPhMidPhase, inquery) == 16, "offsetof NRadEngine::CPhMidPhase::inquery");
static_assert(offsetof(::NRadEngine::CPhMidPhase, pad0) == 20, "offsetof NRadEngine::CPhMidPhase::pad0");

inline void NRadEngine::CPhMidPhase::Reset() {}
