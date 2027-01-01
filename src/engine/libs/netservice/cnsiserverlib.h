#pragma once

namespace NRadEngine { class CNSLobby; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CJson; }
namespace NRadEngine { template <class T0, __int64 N1> class CArrayView; }
namespace NRadEngine { struct SUuid; }
namespace NRadEngine {
class CNSIServerLib {
public:
    virtual unsigned int Initialize(::NRadEngine::CNSLobby &, ::NRadEngine::CBroadcaster &) = 0;
    virtual void Terminate() = 0;
    virtual void Update(float) = 0;
    virtual void RequestRegistration(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const ::NRadEngine::CJson &) = 0;
    virtual void Unregister() = 0;
    virtual void EndSession() = 0;
    virtual void LockPlayerSessions() = 0;
    virtual void UnlockPlayerSessions() = 0;
    virtual void AcceptPlayerSessions(const ::NRadEngine::CArrayView<::NRadEngine::SUuid const,0> &) = 0;
    virtual void RemovePlayerSession(const ::NRadEngine::SUuid &) = 0;
};
}
static_assert(sizeof(::NRadEngine::CNSIServerLib) == 8, "sizeof NRadEngine::CNSIServerLib");
