#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CFixedLockFreeQueue; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBaseErr; }
typedef ::NRadEngine::CFixedLockFreeQueue<unsigned __int64,1024> NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024;
namespace NRadEngine {
template <> class CFixedLockFreeQueue<unsigned __int64,1024> : public ::NRadEngine::CLockFreeQueue<unsigned __int64> {
public:
    ::NRadEngine::CLockFreeQueue<unsigned __int64>::SNode * nodes;
    unsigned char nodestorage[65600];
    CFixedLockFreeQueue();
    ~CFixedLockFreeQueue();
};
}
static_assert(sizeof(::NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024) == 65952, "sizeof NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024");
static_assert(offsetof(::NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024, nodes) == 344, "offsetof NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024::nodes");
static_assert(offsetof(::NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024, nodestorage) == 352, "offsetof NRadEngine_CFixedLockFreeQueue_unsigned___int64_1024::nodestorage");
namespace NRadEngine {
class CErrorQueue {
    static const int kQueueSize;
public:
    ::NRadEngine::CFixedLockFreeQueue<unsigned __int64,1024> queue;
    ::NRadEngine::CSymbol64 currentcode;
    unsigned __int64 currentsize;
private:
    static const unsigned __int64 kMaxErrorSize;
public:
    unsigned __int64 currenterror[128];
    void AddError(::NRadEngine::CSymbol64, ::NRadEngine::CBaseErr *, unsigned __int64);
    unsigned int HasEntries() const;
    unsigned int NextError();
    ::NRadEngine::CSymbol64 GetCurrentErrorCode() const;
    const ::NRadEngine::CBaseErr * GetCurrentError() const;
    unsigned __int64 GetCurrentErrorSize() const;
};
}
static_assert(sizeof(::NRadEngine::CErrorQueue) == 66992, "sizeof NRadEngine::CErrorQueue");
static_assert(offsetof(::NRadEngine::CErrorQueue, queue) == 0, "offsetof NRadEngine::CErrorQueue::queue");
static_assert(offsetof(::NRadEngine::CErrorQueue, currentcode) == 65952, "offsetof NRadEngine::CErrorQueue::currentcode");
static_assert(offsetof(::NRadEngine::CErrorQueue, currentsize) == 65960, "offsetof NRadEngine::CErrorQueue::currentsize");
static_assert(offsetof(::NRadEngine::CErrorQueue, currenterror) == 65968, "offsetof NRadEngine::CErrorQueue::currenterror");

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CErrorQueue::GetCurrentErrorCode() const { return currentcode; }
inline unsigned __int64 NRadEngine::CErrorQueue::GetCurrentErrorSize() const { return currentsize; }
