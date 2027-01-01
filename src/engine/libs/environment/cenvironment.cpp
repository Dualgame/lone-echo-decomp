#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/csimplekeytable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/threading/cthread.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SEnvironmentData {
public:
    ::NRadEngine::CThreadLock tlsmutex;
    ::NRadEngine::CThreadLock globalmutex;
    ::NRadEngine::CSimpleKeyTable<int,::NRadEngine::CTable,::NRadEngine::CPair<::NRadEngine::CSymbol64,unsigned __int64> > tlstable;
    ::NRadEngine::CSimpleKeyTable<void *,::NRadEngine::CTable,::NRadEngine::CPair<::NRadEngine::CSymbol64,unsigned __int64> > globaltable;
};
}
static_assert(sizeof(::NRadEngine::SEnvironmentData) == 208, "sizeof NRadEngine::SEnvironmentData");
static_assert(offsetof(::NRadEngine::SEnvironmentData, tlsmutex) == 0, "offsetof NRadEngine::SEnvironmentData::tlsmutex");
static_assert(offsetof(::NRadEngine::SEnvironmentData, globalmutex) == 40, "offsetof NRadEngine::SEnvironmentData::globalmutex");
static_assert(offsetof(::NRadEngine::SEnvironmentData, tlstable) == 80, "offsetof NRadEngine::SEnvironmentData::tlstable");
static_assert(offsetof(::NRadEngine::SEnvironmentData, globaltable) == 144, "offsetof NRadEngine::SEnvironmentData::globaltable");
#include "environment/cenvironment.h"
#include "essentials/cmemorycontext.h"
#include "os/thread/csysthread.h"

namespace NRadEngine {
CEnvironment::CEnvironment() : data(0) { data = RAD_NEW_IN_(CMemoryContext::System(), SEnvironmentData)(); }
}

namespace NRadEngine {
CEnvironment::~CEnvironment() {
    RAD_DELETE_IN_(CMemoryContext::System(), data);
    data = 0;
}
}

namespace NRadEngine {
int CEnvironment::GetTlsHandle(CSymbol64 classname, unsigned __int64 index) {
    CPair<CSymbol64, unsigned __int64> key(classname, index);
    CThreadLocker lock(data->tlsmutex);
    unsigned __int64 at;
    int handle;
    if (data->tlstable.FindKey(key, at)) {
        handle = data->tlstable[at].Value();
    } else {
        handle = CSysThread::CreateTLS();
        data->tlstable.AddKeyAtIndex(key, handle, at);
    }
    return handle;
}
}

namespace NRadEngine {
void *CEnvironment::GetGlobal(CSymbol64 classname, unsigned __int64 index) const { CThreadLocker locker(data->globalmutex); return GetGlobalUnsafe(classname, index); }
}

namespace NRadEngine {
void CEnvironment::SetGlobal(CSymbol64 classname, unsigned __int64 index, void *value) {
    CThreadLocker lock(data->globalmutex);
    SetGlobalUnsafe(classname, index, value);
}
}

namespace NRadEngine {
CEnvironment::CScopedLock::CScopedLock(CEnvironment &env) : lock(env.data->globalmutex) {}
}

namespace NRadEngine {
void *CEnvironment::GetGlobalUnsafe(CSymbol64 classname, unsigned __int64 index) const {
    CPair<CSymbol64, unsigned __int64> key(classname, index);
    void *value = 0;
    unsigned __int64 at = (unsigned __int64)-1;
    if (data) {
        if (data->globaltable.FindKey(key, at))
            value = data->globaltable[at].Value();
    }
    return value;
}
}

namespace NRadEngine {
void CEnvironment::SetGlobalUnsafe(CSymbol64 classname, unsigned __int64 index, void *value) {
    CPair<CSymbol64, unsigned __int64> key(classname, index);
    unsigned __int64 at = (unsigned __int64)-1;
    unsigned int keyfound = data->globaltable.FindKey(key, at);
    if (value) {
        data->globaltable.AddKeyAtIndex(key, value, at);
    } else {
        data->globaltable.Remove(at, 1);
    }
}
}
