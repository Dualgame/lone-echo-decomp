#pragma once

#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include <stddef.h>
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SNSLobbyTerminateProcess; }
namespace NRadEngine { struct SNSLobbyRegistrationSuccess; }
namespace NRadEngine { struct SNSLobbyRegistrationFailure; }
namespace NRadEngine { struct SNSLobbySessionStarting; }
namespace NRadEngine { struct SNSLobbySessionError; }
namespace NRadEngine { template <class T0, __int64 N1> class CTempTable; }
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { namespace NRadGame {
class CR14NetDedicatedLobby : public ::NRadEngine::NRadGame::CR14NetLobby {
public:
    float startsessiontimeout;
    ::NRadEngine::SPad<4> pad_;
protected:
    void TerminateProcessCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyTerminateProcess> &);
    void RegistrationSuccessCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationSuccess> &);
    void RegistrationFailureCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbyRegistrationFailure> &);
    void SessionStartingCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionStarting> &);
    void SessionErrorCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionError> &);
    void RegisterEvents();
    int AcceptEntrantsCB(::NRadEngine::CTempTable<unsigned __int64,0> &);
public:
    CR14NetDedicatedLobby(::NRadEngine::NRadGame::CR14NetGame &);
    virtual ~CR14NetDedicatedLobby();
    virtual void Update(float);
    virtual void EndLobby(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetDedicatedLobby) == 1064, "sizeof NRadEngine::NRadGame::CR14NetDedicatedLobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetDedicatedLobby, startsessiontimeout) == 1056, "offsetof NRadEngine::NRadGame::CR14NetDedicatedLobby::startsessiontimeout");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetDedicatedLobby, pad_) == 1060, "offsetof NRadEngine::NRadGame::CR14NetDedicatedLobby::pad_");

inline NRadEngine::NRadGame::CR14NetDedicatedLobby::~CR14NetDedicatedLobby() {}
