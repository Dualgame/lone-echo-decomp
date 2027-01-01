#pragma once

#include <stddef.h>
namespace NRadEngine { struct SWebSocketData; }
namespace NRadEngine { class CWebSocket; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine {
class CWebSocket {
public:
    ::NRadEngine::SWebSocketData * data;
    CWebSocket();
    CWebSocket(const ::NRadEngine::CWebSocket &);
    CWebSocket(::NRadEngine::CWebSocket &&);
    ~CWebSocket();
    ::NRadEngine::CWebSocket & operator=(const ::NRadEngine::CWebSocket &);
    ::NRadEngine::CWebSocket & operator=(::NRadEngine::CWebSocket &&);
    int Update();
    int Connect(const ::NRadEngine::CUriContainer &);
    int Send(const char *, unsigned __int64);
    int Receive(char *, unsigned __int64 &);
    int Ping();
    unsigned int Connected() const;
};
}
static_assert(sizeof(::NRadEngine::CWebSocket) == 8, "sizeof NRadEngine::CWebSocket");
static_assert(offsetof(::NRadEngine::CWebSocket, data) == 0, "offsetof NRadEngine::CWebSocket::data");
