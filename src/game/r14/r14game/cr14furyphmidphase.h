#pragma once

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhZone; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBroadPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhIntersectingPair; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhDebugTrianglePair {
public:
    ::NRadEngine::CPhId b0;
    ::NRadEngine::CPhId b1;
    unsigned short t0;
    unsigned short t1;
    unsigned short next;
    unsigned short pad;
    CR14FuryPhDebugTrianglePair(const ::NRadEngine::CPhId &, const ::NRadEngine::CPhId &, unsigned short, unsigned short);
    void Set(const ::NRadEngine::CPhId &, const ::NRadEngine::CPhId &, unsigned short, unsigned short);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair) == 16, "sizeof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, b0) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::b0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, b1) == 4, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::b1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, t0) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::t0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, t1) == 10, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::t1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, next) == 12, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::next");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair, pad) == 14, "offsetof NRadEngine::NRadGame::CR14FuryPhDebugTrianglePair::pad");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhMidPhase {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone & zone;
    ::NRadEngine::NRadGame::CR14FuryPhBroadPhase * broad;
    unsigned int TestTriangleParticipation(const ::NRadEngine::NRadGame::CR14FuryPhIntersectingPair &, ::NRadEngine::NRadGame::CR14FuryPhBody &, unsigned __int64, ::NRadEngine::CSimpleTable<unsigned short> *);
    void GenerateOutput();
    CR14FuryPhMidPhase(::NRadEngine::NRadGame::CR14FuryPhZone &, ::NRadEngine::NRadGame::CR14FuryPhBroadPhase *);
    void FrameReset();
    void Reset();
    void Search();
    void SearchForQuery();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhMidPhase) == 16, "sizeof NRadEngine::NRadGame::CR14FuryPhMidPhase");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhMidPhase, broad) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhMidPhase::broad");

inline void NRadEngine::NRadGame::CR14FuryPhMidPhase::Reset() {}
