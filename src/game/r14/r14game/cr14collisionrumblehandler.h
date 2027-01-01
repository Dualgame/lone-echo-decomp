#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { namespace NRadGame { class CR14RumbleCS; }}
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { namespace NRadGame {
class CR14CollisionRumbleHandler {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14RumbleCS> rumble;
    unsigned __int64 cbcont;
    unsigned int initialized;
    ::NRadEngine::SPad<4> pad_;
protected:
    unsigned int PhysicsBodyContactCB(const ::NRadEngine::SPhCollisionEventRecord &);
public:
    CR14CollisionRumbleHandler();
    ~CR14CollisionRumbleHandler();
    void Initialize(::NRadEngine::CncaGameSpace *);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler) == 48, "sizeof NRadEngine::NRadGame::CR14CollisionRumbleHandler");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler, playernav) == 0, "offsetof NRadEngine::NRadGame::CR14CollisionRumbleHandler::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler, rumble) == 16, "offsetof NRadEngine::NRadGame::CR14CollisionRumbleHandler::rumble");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler, cbcont) == 32, "offsetof NRadEngine::NRadGame::CR14CollisionRumbleHandler::cbcont");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler, initialized) == 40, "offsetof NRadEngine::NRadGame::CR14CollisionRumbleHandler::initialized");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CollisionRumbleHandler, pad_) == 44, "offsetof NRadEngine::NRadGame::CR14CollisionRumbleHandler::pad_");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::CR14CollisionRumbleHandler::CR14CollisionRumbleHandler() : cbcont(0xffffffffffffffff), initialized(0) {}
