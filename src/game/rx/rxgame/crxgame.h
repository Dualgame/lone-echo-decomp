#pragma once

#include "engine/libs/game/cncagame.h"
namespace NRadEngine { class CMainArgs; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { namespace NRadGame {
class CRxGame : public ::NRadEngine::CncaGame {
public:
protected:
    virtual int InitFactories();
    virtual int ShutdownFactories();
    virtual int InitScriptNodes();
    virtual int InitComponentResourceLoadCallbacks();
    virtual int InitComponentPriorities();
public:
    CRxGame(const ::NRadEngine::CMainArgs &);
    virtual void RegisterComponentSystemInitMethods(::NRadEngine::CncaGameSpace &) const;
    virtual void RegisterComponentSystemUpdates(::NRadEngine::CncaGameSpace &) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxGame) == 7040, "sizeof NRadEngine::NRadGame::CRxGame");
