#pragma once

#include "engine/libs/json/json.h"
#include "engine/libs/netservice/cnslobby.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SNSLobbySessionStarting; }
namespace NRadEngine { template <class T0, __int64 N1> class CTempTable; }
namespace NRadEngine { class CNSLobby; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
class CR14NetLobby {
public:
    enum ELobbyStatus : int { eIdle = 0, eMenu = 1, eBrowser = 2, eFinding = 3, eRegistering = 4, eCreating = 5, eJoinQueued = 6, eJoinPending = 7, eJoined = 8, eStartingSession = 9, eInGame = 10, eCompleted = 11, eTerminated = 12, eCreationFailed = 13, eConnectionFailed = 14, eJoinErrorInternal = 15, eJoinErrorBadRequest = 16, eJoinErrorTimeout = 17, eJoinErrorLobbyInvalid = 18, eJoinErrorLobbyIncompatible = 19, eJoinErrorLobbyNoCrossplay = 20, eJoinErrorLobbyLocked = 21, eJoinErrorLobbyFull = 22, eKicked = 23, eDisconnected = 24, eGameFailed = 25, eLastNonFatalError = 25 };
    ::NRadEngine::NRadGame::CR14NetGame & netgame;
    ::NRadEngine::CBroadcaster & broadcaster;
    ::NRadEngine::CNSLobby nslobby;
    ::NRadEngine::CJson matchconfig;
    unsigned __int64 status;
protected:
    void SessionStartingCB(const ::NRadEngine::SMsg<::NRadEngine::SNSLobbySessionStarting> &);
    void FindEntrantSlots(::NRadEngine::CTempTable<unsigned __int64,0> &);
public:
    CR14NetLobby(::NRadEngine::NRadGame::CR14NetGame &);
    virtual ~CR14NetLobby();
    virtual void Update(float);
    virtual void EndLobby(unsigned int);
    virtual void ProcessUI();
    ::NRadEngine::CNSLobby & NSLobby();
    const ::NRadEngine::CNSLobby & NSLobby() const;
    unsigned __int64 Status() const;
    ::NRadEngine::CSymbol64 DefaultLevel(::NRadEngine::CSymbol64) const;
    unsigned int Private() const;
    virtual ::NRadEngine::CSymbol64 GameType() const;
    virtual ::NRadEngine::CSymbol64 Level() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLobby) == 1056, "sizeof NRadEngine::NRadGame::CR14NetLobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobby, nslobby) == 24, "offsetof NRadEngine::NRadGame::CR14NetLobby::nslobby");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobby, matchconfig) == 1032, "offsetof NRadEngine::NRadGame::CR14NetLobby::matchconfig");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLobby, status) == 1048, "offsetof NRadEngine::NRadGame::CR14NetLobby::status");

inline ::NRadEngine::CNSLobby & NRadEngine::NRadGame::CR14NetLobby::NSLobby() { return nslobby; }
inline unsigned __int64 NRadEngine::NRadGame::CR14NetLobby::Status() const { return status; }
