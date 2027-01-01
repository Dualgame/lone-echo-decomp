#pragma once
#include "io/cstreamingioprocessordata.h"
#include "containers/ctable.h"
#include "threading/cspinlockptr.h"

namespace NRadEngine {

class CAllocator;
class CTaskScheduler;
struct SStreamingProcessorData;

struct SStreamingAtomic {
    __int64 count;
    unsigned char pad[56];
};
static_assert(sizeof(::NRadEngine::SStreamingAtomic) == 64, "sizeof NRadEngine::SStreamingAtomic");

class CStreamingIOProcessor {
public:
    CTaskScheduler *taskscheduler;
    SStreamingProcessorData *streamingdata;
    unsigned __int64 iothreadhandle;
    unsigned __int64 threadid;
    SStreamingAtomic pendingcounts[eStreamingSystemCount];
    CStreamingIOProcessor();
    ~CStreamingIOProcessor();
    int Initialize(CTaskScheduler *, CAllocator *);
    void Shutdown();
    static int OpenFile(const char *, unsigned int, __int64 *);
    static int CloseFile(__int64);
    int ReadFileSync(EStreamingSystem, const SFileRequestData &, const SStreamingRequestData &, void (*)(SStreamingRequestData &));
    int ReadFileAsync(EStreamingSystem, const SFileRequestData &, const SStreamingRequestData &, void (*synccallback)(SStreamingRequestData &), void (*asynccallback)(SStreamingRequestData &));
    int WriteFileSync(EStreamingSystem, const SFileRequestData &, const SStreamingRequestData &, void (*)(SStreamingRequestData &));
    int WriteFileAsync(EStreamingSystem, const SFileRequestData &, const SStreamingRequestData &, void (*synccallback)(SStreamingRequestData &), void (*asynccallback)(SStreamingRequestData &));
    void WaitBarrier(EStreamingSystem);
    void Update();
};
static_assert(sizeof(CStreamingIOProcessor) == 352, "sizeof NRadEngine::CStreamingIOProcessor");

}
