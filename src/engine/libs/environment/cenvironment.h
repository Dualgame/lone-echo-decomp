#pragma once
#include "essentials/csymbol64.h"
#include "threading/cthread.h"

namespace NRadEngine {

struct SEnvironmentData;

class CEnvironment {
public:
    SEnvironmentData *data;
    CEnvironment();
    ~CEnvironment();
    int GetTlsHandle(CSymbol64 classname, unsigned __int64 index);
    void *GetGlobal(CSymbol64 classname, unsigned __int64 index) const;
    void SetGlobal(CSymbol64 classname, unsigned __int64 index, void *value);
    class CScopedLock {
    public:
        CThreadLocker lock;
        CScopedLock(CEnvironment &);
    };
    void *GetGlobalUnsafe(CSymbol64 classname, unsigned __int64 index) const;
    void SetGlobalUnsafe(CSymbol64 classname, unsigned __int64 index, void *value);
};
static_assert(sizeof(::NRadEngine::CEnvironment) == 8, "sizeof NRadEngine::CEnvironment");

}
