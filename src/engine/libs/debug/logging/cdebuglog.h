#pragma once

#include <stddef.h>
namespace NRadEngine {
class CDebugLog {
    void Open(const char *);
    void Close();
public:
    __int64 handle;
    CDebugLog();
    ~CDebugLog();
    void Start(const char *);
    void Stop();
    unsigned int Started() const;
    void Write(const char *, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CDebugLog) == 8, "sizeof NRadEngine::CDebugLog");
static_assert(offsetof(::NRadEngine::CDebugLog, handle) == 0, "offsetof NRadEngine::CDebugLog::handle");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CDebugLog::CDebugLog() : handle(0) {}
