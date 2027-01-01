#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14StaticArtTouchInteractCS; }}
namespace NRadEngine { namespace NRadGame { class CR14LevelTouchInteractCS; }}
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame { enum EGrabTarget : unsigned int; } }
namespace NRadEngine { class CRay; }
namespace NRadEngine { namespace NRadGame { struct SMeshHit; }}
namespace NRadEngine { class CPhId; }
namespace NRadEngine { namespace NRadGame {
class CR14TouchInteractQuery {
public:
    ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS * staticartcs;
    ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * lvlphcs;
    ::NRadEngine_CncaGameSpace_MT * gs;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    CR14TouchInteractQuery();
    int Initialize(::NRadEngine::CncaGameSpace::MT *);
    int Shutdown();
    static unsigned int RayQueryStatic(const ::NRadEngine::CncaGameSpace::MT *, const ::NRadEngine::CRay &, ::NRadEngine::NRadGame::SMeshHit &, float &);
    static unsigned int RayQueryDynamic(const ::NRadEngine::CncaGameSpace::MT *, const ::NRadEngine::CRay &, ::NRadEngine::CPhId, ::NRadEngine::NRadGame::SMeshHit &, float &);
    static ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> HandleFromPhTarget(::NRadEngine::CPhTarget, unsigned int, ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS *, ::NRadEngine::NRadGame::CR14LevelTouchInteractCS *, ::NRadEngine::NRadGame::EGrabTarget, ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &);
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14TouchInteractCS> Query(const ::NRadEngine::CRay &, float, ::NRadEngine::NRadGame::SMeshHit &, ::NRadEngine::NRadGame::EGrabTarget, ::NRadEngine::CPhId);
    void SetPlayerNav(const ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TouchInteractQuery) == 40, "sizeof NRadEngine::NRadGame::CR14TouchInteractQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractQuery, staticartcs) == 0, "offsetof NRadEngine::NRadGame::CR14TouchInteractQuery::staticartcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractQuery, lvlphcs) == 8, "offsetof NRadEngine::NRadGame::CR14TouchInteractQuery::lvlphcs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractQuery, gs) == 16, "offsetof NRadEngine::NRadGame::CR14TouchInteractQuery::gs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TouchInteractQuery, hplayernav) == 24, "offsetof NRadEngine::NRadGame::CR14TouchInteractQuery::hplayernav");

inline void NRadEngine::NRadGame::CR14TouchInteractQuery::SetPlayerNav(const ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> &a0) { hplayernav = a0; }
