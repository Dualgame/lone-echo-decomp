#include "io/cstreamingioprocessor.h"
#include "io/cstreamingioprocessordata.h"
#include "containers/cfixedstring.h"
#include "containers/cmemblock.h"
#include "containers/cqueue.h"
#include "containers/ctable.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/callocator.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cplatformservice.h"
#include "essentials/csymbol64.h"
#include "essentials/padding.h"
#include "logging/writelog.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/cmath.h"
#include "os/coodlecompression.h"
#include "os/csyscompression.h"
#include "os/csysfile.h"
#include "os/csystime.h"
#include "os/thread/csysthread.h"

#include "engine/libs/essentials/padding.h"
#include "engine/libs/io/cstreamingioprocessordata.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { struct SParallelDecompStateData; }
namespace NRadEngine {
struct SDecompressionIOState {
public:
    unsigned int initialized;
    unsigned int blockindex;
    unsigned __int64 currentreadsize;
    unsigned __int64 blockdatastart;
    unsigned __int64 taskcount;
    unsigned __int64 totaltaskcount;
    ::NRadEngine::CMemBlock * currentiobuffer;
    ::NRadEngine::SParallelDecompStateData * decompstate;
};
}
static_assert(sizeof(::NRadEngine::SDecompressionIOState) == 56, "sizeof NRadEngine::SDecompressionIOState");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, initialized) == 0, "offsetof NRadEngine::SDecompressionIOState::initialized");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, blockindex) == 4, "offsetof NRadEngine::SDecompressionIOState::blockindex");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, currentreadsize) == 8, "offsetof NRadEngine::SDecompressionIOState::currentreadsize");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, blockdatastart) == 16, "offsetof NRadEngine::SDecompressionIOState::blockdatastart");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, taskcount) == 24, "offsetof NRadEngine::SDecompressionIOState::taskcount");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, totaltaskcount) == 32, "offsetof NRadEngine::SDecompressionIOState::totaltaskcount");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, currentiobuffer) == 40, "offsetof NRadEngine::SDecompressionIOState::currentiobuffer");
static_assert(offsetof(::NRadEngine::SDecompressionIOState, decompstate) == 48, "offsetof NRadEngine::SDecompressionIOState::decompstate");
namespace NRadEngine {
struct SActiveIORequest {
public:
    __int64 file;
    unsigned short active;
    unsigned short closefile;
    ::NRadEngine::SPad<4> padding;
    unsigned __int64 readsize;
    ::NRadEngine::SInternalStreamingRequest request;
    ::NRadEngine::SDecompressionIOState decompressionstate;
};
}
static_assert(sizeof(::NRadEngine::SActiveIORequest) == 752, "sizeof NRadEngine::SActiveIORequest");
static_assert(offsetof(::NRadEngine::SActiveIORequest, file) == 0, "offsetof NRadEngine::SActiveIORequest::file");
static_assert(offsetof(::NRadEngine::SActiveIORequest, active) == 8, "offsetof NRadEngine::SActiveIORequest::active");
static_assert(offsetof(::NRadEngine::SActiveIORequest, closefile) == 10, "offsetof NRadEngine::SActiveIORequest::closefile");
static_assert(offsetof(::NRadEngine::SActiveIORequest, padding) == 12, "offsetof NRadEngine::SActiveIORequest::padding");
static_assert(offsetof(::NRadEngine::SActiveIORequest, readsize) == 16, "offsetof NRadEngine::SActiveIORequest::readsize");
static_assert(offsetof(::NRadEngine::SActiveIORequest, request) == 24, "offsetof NRadEngine::SActiveIORequest::request");
static_assert(offsetof(::NRadEngine::SActiveIORequest, decompressionstate) == 696, "offsetof NRadEngine::SActiveIORequest::decompressionstate");

namespace NRadEngine {
static const unsigned __int64 tickfrequency = CSysTime::GetTicksPerSecond();

static unsigned __int64 GetTicks() { return CSysTime::GetTick(); }

static unsigned __int64 GetElaspedNs(unsigned __int64 start)
{
    const unsigned __int64 delta = GetTicks() - start;
    return delta * 1000000 / tickfrequency;
}

static __int64 IOThreadMain(void *userdata);

CStreamingIOProcessor::CStreamingIOProcessor() : taskscheduler(nullptr), streamingdata(nullptr)
{
}

CStreamingIOProcessor::~CStreamingIOProcessor()
{
    RAD_ASSERT(taskscheduler == 0);
    RAD_ASSERT(streamingdata == 0);
}
}

namespace NRadEngine {
int CStreamingIOProcessor::Initialize(CTaskScheduler *taskscheduler_, CAllocator *allocator_)
{
    CAllocatorSelect sel_(allocator_);
    taskscheduler = taskscheduler_;
    const unsigned __int64 decompbuffersize = CSysCompression::StreamingBlockSize() * 2;
    const unsigned __int64 decodeblocksize = 0x20000;
    streamingdata = RAD_NEW(SStreamingProcessorData)();
    streamingdata->shutdown = 0;
    streamingdata->taskscheduler = taskscheduler_;
    streamingdata->newrequests.Initialize(512);
    streamingdata->completedrequests.Initialize(512);
    streamingdata->paralleldecompstates.Initialize(32);
    streamingdata->decomptaskdata.Initialize(32);
    streamingdata->decodebuffers.Initialize(32);
    streamingdata->decompressionbuffers.Initialize(8);
    streamingdata->pendingrequestcount = 0;
    streamingdata->decompbuffersize = decompbuffersize;
    streamingdata->allocator = allocator_;
    for (unsigned __int64 i = 0; i < eStreamingSystemCount; ++i)
        pendingcounts[i].count = 0;
    if (decompbuffersize != ~0ull)
    {
        const unsigned __int64 iobuffersize = decompbuffersize + sizeof(SChunkHeader);
        for (unsigned __int64 i = 0; i < 8; ++i)
            streamingdata->decompressionbuffers.Entry(i).Resize(iobuffersize, 1);
    }
    const unsigned __int64 decodebuffersize = CSysCompression::DecodeBufferSize(decodeblocksize);
    for (unsigned __int64 i = 0; i < 32; ++i)
        streamingdata->decodebuffers.Entry(i).Resize(decodebuffersize, 1);
    CSysThread::CreateWaitEvent(streamingdata->requestsemaphore, 0, 0);
    CSysThread::GenerateThread(iothreadhandle, threadid, IOThreadMain, streamingdata, "Streaming IO Thread", 0);
    if (!iothreadhandle)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cstreamingioprocessor.cpp", 183, RAD_SYM("RAD:CODE ERROR"), "Failed to create Streaming IO Thread");
    return 0;
}
}

namespace NRadEngine {
void CStreamingIOProcessor::Shutdown()
{
    RAD_ASSERT(streamingdata);
    taskscheduler = nullptr;
    CAllocatorSelect sel_(streamingdata->allocator);
    RAD_ASSERT(*static_cast<volatile __int64 *>(&streamingdata->pendingrequestcount) == 0);
    streamingdata->shutdown = 1;
    CSysThread::SignalWaitEvent(streamingdata->requestsemaphore);
    CSysThread::WaitForThreadToEnd(iothreadhandle);
    CSysThread::DestroyWaitEvent(streamingdata->requestsemaphore);
    for (unsigned __int64 i = 0; i < 8; ++i)
        streamingdata->decompressionbuffers.Entry(i).Resize(0, 1);
    for (unsigned __int64 i = 0; i < 32; ++i)
        streamingdata->decodebuffers.Entry(i).Resize(0, 1);
    streamingdata->newrequests.Shutdown();
    streamingdata->completedrequests.Shutdown();
    streamingdata->paralleldecompstates.Shutdown();
    streamingdata->decompressionbuffers.Shutdown();
    streamingdata->decomptaskdata.Shutdown();
    streamingdata->decodebuffers.Shutdown();
    RAD_DELETE(streamingdata);
    streamingdata = nullptr;
}
}

namespace NRadEngine {
int CStreamingIOProcessor::ReadFileAsync(EStreamingSystem system, const SFileRequestData &filedata, const SStreamingRequestData &requestdata, void (*synccallback)(SStreamingRequestData &), void (*asynccallback)(SStreamingRequestData &))
{
    SInternalStreamingRequest request;
    request.rwmode = 0;
    request.system = system;
    request.filedata = filedata;
    request.requestdata = requestdata;
    request.synccallback = synccallback;
    request.asynccallback = asynccallback;
    CSysThread::AtomicIncrementVariable64(&streamingdata->pendingrequestcount);
    CSysThread::AtomicIncrementVariable64(&pendingcounts[system].count);
    if (!streamingdata->newrequests.Enqueue(request))
    {
        CSysThread::AtomicDecrementVariable64(&streamingdata->pendingrequestcount);
        CSysThread::AtomicDecrementVariable64(&pendingcounts[system].count);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cstreamingioprocessor.cpp", 337, RAD_SYM("RAD:CODE ERROR"), "Attempted to enqueue too many streaming requests at once");
    }
    CSysThread::SignalWaitEvent(streamingdata->requestsemaphore);
    return 0;
}
}

namespace NRadEngine {
int CStreamingIOProcessor::WriteFileAsync(EStreamingSystem system, const SFileRequestData &filedata, const SStreamingRequestData &requestdata, void (*synccallback)(SStreamingRequestData &), void (*asynccallback)(SStreamingRequestData &))
{
    SInternalStreamingRequest request;
    request.rwmode = 1;
    request.system = system;
    request.filedata = filedata;
    request.requestdata = requestdata;
    request.synccallback = synccallback;
    request.asynccallback = asynccallback;
    CSysThread::AtomicIncrementVariable64(&streamingdata->pendingrequestcount);
    CSysThread::AtomicIncrementVariable64(&pendingcounts[system].count);
    if (!streamingdata->newrequests.Enqueue(request))
    {
        CSysThread::AtomicDecrementVariable64(&streamingdata->pendingrequestcount);
        CSysThread::AtomicDecrementVariable64(&pendingcounts[system].count);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cstreamingioprocessor.cpp", 390, RAD_SYM("RAD:CODE ERROR"), "Attempted to enqueue too many streaming requests at once");
    }
    CSysThread::SignalWaitEvent(streamingdata->requestsemaphore);
    return 0;
}
}

namespace NRadEngine {
void CStreamingIOProcessor::WaitBarrier(EStreamingSystem system)
{
    while (*static_cast<volatile __int64 *>(&pendingcounts[system].count))
        Update();
}
}

namespace NRadEngine {
void CStreamingIOProcessor::Update()
{
    RAD_ASSERT(streamingdata);
    SInternalStreamingRequest completedrequest_;
    while (streamingdata->completedrequests.Dequeue(completedrequest_))
    {
        if (completedrequest_.requestdata.status != 2)
            ReportStreamingErrors(completedrequest_.filedata.filename, completedrequest_.requestdata);
        if (completedrequest_.synccallback)
            completedrequest_.synccallback(completedrequest_.requestdata);
        CSysThread::AtomicDecrementVariable64(&streamingdata->pendingrequestcount);
        CSysThread::AtomicDecrementVariable64(&pendingcounts[completedrequest_.system].count);
    }
}
}

namespace NRadEngine {
static void FailStreamingRequest(unsigned __int64 failcode, SStreamingProcessorData *data, SInternalStreamingRequest &request)
{
    request.requestdata.status = failcode;
    if (request.asynccallback)
        request.asynccallback(request.requestdata);
    data->completedrequests.Enqueue(request);
}

static void FailParallelDecompression(SParallelDecompStateData *decompstate, __int64 unissuedtasks)
{
    CSysThread::AtomicIncrementVariable64(&decompstate->errcount);
    const __int64 count = CSysThread::AtomicDecrementVariable64(&decompstate->decompressiontaskcount);
    if (count == unissuedtasks + 1)
        HandleCompletedDecompressionTask(decompstate);
}
}

namespace NRadEngine {
static void FailReadRequest(__int64 &file, SInternalStreamingRequest &request, SStreamingProcessorData *data)
{
    RAD_CHECK_NOBREAK(CSysFile::Close(file));
    request.requestdata.status = 9;
    if (request.asynccallback)
        request.asynccallback(request.requestdata);
    data->completedrequests.Enqueue(request);
}
}

namespace NRadEngine {
static CMemBlock *AllocateIOBuffer(SStreamingProcessorData *data, SInternalStreamingRequest &)
{
    CMemBlock *iobuffer = data->decompressionbuffers.Alloc();
    while (!iobuffer)
    {
        CSysThread::Sleep(1);
        iobuffer = data->decompressionbuffers.Alloc();
    }
    return iobuffer;
}

void FreeIOBuffer(CMemBlock *iobuffer, SStreamingProcessorData *data, SInternalStreamingRequest &)
{
    data->decompressionbuffers.Free(iobuffer);
}
}

namespace NRadEngine {
static CMemBlock *AllocateDecodeBuffer(SStreamingProcessorData *data, SInternalStreamingRequest &)
{
    CMemBlock *decodebuffer = data->decodebuffers.Alloc();
    while (!decodebuffer)
    {
        CSysThread::Sleep(1);
        decodebuffer = data->decodebuffers.Alloc();
    }
    return decodebuffer;
}
}

namespace NRadEngine {
static SDecompressionTaskData *AllocateDecompTask(SStreamingProcessorData *data, SInternalStreamingRequest &)
{
    SDecompressionTaskData *taskdata = data->decomptaskdata.Alloc();
    while (!taskdata)
    {
        CSysThread::Sleep(1);
        taskdata = data->decomptaskdata.Alloc();
    }
    return taskdata;
}
}

namespace NRadEngine {
static void EnsureAllocation(SInternalStreamingRequest &request, unsigned __int64 size)
{
    SStreamingRequestData &data = request.requestdata;
    if (data.resultaddr == nullptr)
    {
        RAD_ASSERT(data.memspace);
        void *mem = data.memspace->AllocAligned(data.alignment, size);
        RAD_ASSERT(mem != nullptr);
        data.resultaddr = (char *)mem;
        data.resultdatasize = size;
    }
    RAD_ASSERT(size <= data.resultdatasize);
}
}

namespace NRadEngine {
static void StartDecompressionTask(CMemBlock *compressedblock, unsigned __int64 bufferoffset, unsigned __int64 compsize, unsigned __int64 bufferindex, SParallelDecompStateData *decompstate, SInternalStreamingRequest &request, SStreamingProcessorData *data)
{
    CMemBlock *decodebuffer = AllocateDecodeBuffer(data, request);
    SDecompressionTaskData *taskdata = AllocateDecompTask(data, request);
    taskdata->compressedblock = compressedblock;
    taskdata->decodebuffer = decodebuffer;
    taskdata->blockoffset = bufferoffset;
    taskdata->compressedsize = compsize;
    taskdata->decompstate = decompstate;
    taskdata->outputaddr = request.requestdata.resultaddr;
    taskdata->outputsize = request.requestdata.resultdatasize;
    taskdata->ioblockatomic = &decompstate->bufferrefcounts[bufferindex];
    unsigned int added = 0;
    while (!added)
    {
        added = data->taskscheduler->AddTask(Task_StreamingDecompression, taskdata, 0, nullptr, nullptr, ~0u, ~0u, (ETaskPriority)3, "<task>", 0x800000ff);
        RAD_ASSERT(added);
        if (!added)
            CSysThread::Sleep(1);
    }
}

static unsigned int ReadNextBlock(SStreamingProcessorData *, __int64 &file, CMemBlock *iobuffer, unsigned __int64 offset, unsigned __int64 readsize, SActiveIORequest &)
{
    unsigned __int64 actualread = readsize;
    if (OutputError(CSysFile::Read(file, iobuffer->GetString() + offset, readsize, &actualread), NWriteLog::eError))
        return 0;
    return 1;
}
}

namespace NRadEngine {
static void ReadUncompressed(SStreamingProcessorData *data, SActiveIORequest &activestate)
{
    __int64 &file = activestate.file;
    const unsigned __int64 readsize = activestate.readsize;
    const unsigned int closefile = activestate.closefile;
    SInternalStreamingRequest &request = activestate.request;
    EnsureAllocation(request, readsize);
    unsigned __int64 filereadsize;
    RAD_ASSERT(request.requestdata.resultaddr);
    int err = CSysFile::Read(file, request.filedata.readoffset, request.requestdata.resultaddr, readsize, &filereadsize);
    activestate.active = 0;
    if (OutputError(err, NWriteLog::eError) || readsize != filereadsize)
    {
        if (closefile)
            OutputError(CSysFile::Close(file), NWriteLog::eError);
        FailStreamingRequest(5, data, request);
        return;
    }
    if (closefile)
    {
        err = CSysFile::Close(file);
        if (OutputError(err, NWriteLog::eError))
        {
            FailStreamingRequest(9, data, request);
            return;
        }
    }
    request.requestdata.status = 2;
    if (request.asynccallback)
        request.asynccallback(request.requestdata);
    data->completedrequests.Enqueue(request);
}
}

namespace NRadEngine {
static void ReadAndDecompress(SStreamingProcessorData *data, SActiveIORequest &activestate)
{
    __int64 &file = activestate.file;
    const unsigned __int64 totalreadsize = activestate.readsize;
    SDecompressionIOState &iostate = activestate.decompressionstate;
    const unsigned int closefile = activestate.closefile;
    SInternalStreamingRequest &request = activestate.request;
    const unsigned __int64 iobuffersize = CSysCompression::StreamingBlockSize() * 2 + sizeof(SChunkHeader);
    const unsigned __int64 blocksize = CSysCompression::StreamingBlockSize();
    if (!iostate.initialized)
    {
        iostate.currentreadsize = 0;
        iostate.currentiobuffer = AllocateIOBuffer(data, request);
        const unsigned __int64 readsize = CMath::Min(blocksize, totalreadsize);
        if (!ReadNextBlock(data, file, iostate.currentiobuffer, iobuffersize - readsize, readsize, activestate))
        {
            FreeIOBuffer(iostate.currentiobuffer, data, request);
            FailReadRequest(file, request, data);
            activestate.active = 0;
            iostate.initialized = 0;
            return;
        }
        iostate.currentreadsize += readsize;
        iostate.blockdatastart = iobuffersize - readsize;
        const SCompressionHeader *compheader = (const SCompressionHeader *)(iostate.currentiobuffer->GetString() + iostate.blockdatastart);
        iostate.blockdatastart += sizeof(SCompressionHeader);
        if (compheader->header != 0x53534552504d4f43)
        {
            FreeIOBuffer(iostate.currentiobuffer, data, request);
            FailReadRequest(file, request, data);
            activestate.active = 0;
            iostate.initialized = 0;
            return;
        }
        EnsureAllocation(request, compheader->rawsize);
        const unsigned __int64 ioreadcount = (totalreadsize - 1 + blocksize) / blocksize;
        iostate.totaltaskcount = (compheader->rawsize - 1 + blocksize) / blocksize;
        iostate.decompstate = data->paralleldecompstates.Alloc();
        RAD_ASSERT(iostate.decompstate);
        iostate.decompstate->decompressiontaskcount = iostate.totaltaskcount + 1;
        iostate.decompstate->errcount = 0;
        iostate.decompstate->streamingiodata = data;
        iostate.decompstate->request = request;
        const __int64 zero = 0;
        iostate.decompstate->bufferrefcounts.SetUsed(0, 0);
        iostate.decompstate->bufferrefcounts.Grow(&zero, ioreadcount);
        iostate.blockindex = 0;
        iostate.taskcount = 0;
        iostate.initialized = 1;
    }
    else if (iostate.taskcount != iostate.totaltaskcount)
    {
        CMemBlock *nextiobuffer = AllocateIOBuffer(data, request);
        const unsigned __int64 readsize = CMath::Min(blocksize, totalreadsize - iostate.currentreadsize);
        const unsigned __int64 remainingdata = iobuffersize - iostate.blockdatastart;
        if (remainingdata > 0)
        {
            RAD_ASSERT(iostate.currentiobuffer != 0);
            RAD_ASSERT(remainingdata + readsize <= iobuffersize);
            CMemory::Copy(nextiobuffer->GetString() + (iobuffersize - (readsize + remainingdata)), iostate.currentiobuffer->GetString() + iostate.blockdatastart, remainingdata);
        }
        const __int64 iocount = CSysThread::AtomicDecrementVariable64(&iostate.decompstate->bufferrefcounts[iostate.blockindex]);
        RAD_ASSERT(iocount >= 1);
        if (iocount == 1)
        {
            FreeIOBuffer(iostate.currentiobuffer, data, request);
            iostate.currentiobuffer = nullptr;
        }
        if (!ReadNextBlock(data, file, nextiobuffer, iobuffersize - readsize, readsize, activestate))
        {
            FreeIOBuffer(nextiobuffer, data, request);
            FailParallelDecompression(iostate.decompstate, iostate.totaltaskcount - iostate.taskcount);
            activestate.active = 0;
            iostate.initialized = 0;
            return;
        }
        iostate.currentreadsize += readsize;
        iostate.blockdatastart = iobuffersize - (readsize + remainingdata);
        iostate.currentiobuffer = nextiobuffer;
        ++iostate.blockindex;
    }
    const SChunkHeader *blockheader = (const SChunkHeader *)(iostate.currentiobuffer->GetString() + iostate.blockdatastart);
    unsigned __int64 availabletaskcount = 0;
    unsigned __int64 tempdatastart = iostate.blockdatastart;
    const SChunkHeader *tempheader = (const SChunkHeader *)(iostate.currentiobuffer->GetString() + tempdatastart);
    while (iobuffersize - tempdatastart >= tempheader->compressedsize + sizeof(SChunkHeader))
    {
        tempdatastart += sizeof(SChunkHeader) + tempheader->compressedsize;
        ++availabletaskcount;
        tempheader = (const SChunkHeader *)(iostate.currentiobuffer->GetString() + tempdatastart);
        const unsigned __int64 remainingdata = iobuffersize - tempdatastart;
        if (remainingdata < sizeof(SChunkHeader) || iostate.taskcount + availabletaskcount == iostate.totaltaskcount)
            break;
    }
    iostate.decompstate->bufferrefcounts[iostate.blockindex] = availabletaskcount + 1;
    for (unsigned __int64 i = 0; i < availabletaskcount; ++i)
    {
        StartDecompressionTask(iostate.currentiobuffer, iostate.blockdatastart, blockheader->compressedsize, iostate.blockindex, iostate.decompstate, request, data);
        iostate.blockdatastart += blockheader->compressedsize + sizeof(SChunkHeader);
        blockheader = (const SChunkHeader *)(iostate.currentiobuffer->GetString() + iostate.blockdatastart);
        ++iostate.taskcount;
    }
    if (iostate.taskcount == iostate.totaltaskcount)
    {
        activestate.active = 0;
        iostate.initialized = 0;
        const __int64 iocount = CSysThread::AtomicDecrementVariable64(&iostate.decompstate->bufferrefcounts[iostate.blockindex]);
        RAD_ASSERT(iocount >= 1);
        if (iocount == 1)
        {
            FreeIOBuffer(iostate.currentiobuffer, data, request);
            iostate.currentiobuffer = nullptr;
        }
        const __int64 count = CSysThread::AtomicDecrementVariable64(&iostate.decompstate->decompressiontaskcount);
        RAD_ASSERT(count >= 1);
        if (count == 1)
            HandleCompletedDecompressionTask(iostate.decompstate);
    }
    if (iostate.taskcount == iostate.totaltaskcount && closefile)
    {
        int err = CSysFile::Close(file);
        if (OutputError(err, NWriteLog::eError))
        {
            RAD_ASSERT(0);
            CSysThread::AtomicIncrementVariable64(&iostate.decompstate->errcount);
        }
    }
}
}

namespace NRadEngine {
static void WriteUncompressed(SStreamingProcessorData *data, SActiveIORequest &activestate)
{
    __int64 &file = activestate.file;
    const unsigned int closefile = activestate.closefile;
    SInternalStreamingRequest &request = activestate.request;
    RAD_ASSERT(request.requestdata.resultaddr);
    int err = CSysFile::Write(file, request.requestdata.resultaddr, request.requestdata.resultdatasize);
    activestate.active = 0;
    if (OutputError(err, NWriteLog::eError))
    {
        if (closefile)
            OutputError(CSysFile::Close(file), NWriteLog::eError);
        FailStreamingRequest(6, data, request);
        return;
    }
    if (closefile)
    {
        err = CSysFile::Close(file);
        if (OutputError(err, NWriteLog::eError))
        {
            FailStreamingRequest(9, data, request);
            return;
        }
    }
    request.requestdata.status = 2;
    if (request.asynccallback)
        request.asynccallback(request.requestdata);
    data->completedrequests.Enqueue(request);
}

static unsigned int SetupPartialReadIORequest(SStreamingProcessorData *, SInternalStreamingRequest &request, SActiveIORequest &activedata)
{
    activedata.active = 1;
    activedata.closefile = 0;
    activedata.file = request.filedata.filehandle;
    activedata.readsize = request.filedata.readsize;
    activedata.request = request;
    return 1;
}
}

namespace NRadEngine {
static unsigned int SetupFullReadIORequest(SStreamingProcessorData *data, SInternalStreamingRequest &request, SActiveIORequest &activedata)
{
    request.assetserverrequest = 0;
    unsigned __int64 readsize = request.filedata.readsize;
    if (request.assetserverrequest) {
        activedata.closefile = 0;
    } else {
        unsigned int exists = 0;
        int err = CSysFile::OpenRead(request.filedata.filename.Ascii(), &activedata.file, &exists, nullptr);
        if (OutputError(err, NWriteLog::eError))
        {
            FailStreamingRequest(4, data, request);
            return 0;
        }
        if (!exists)
        {
            FailStreamingRequest(3, data, request);
            return 0;
        }
        if (readsize == 0)
        {
            if (OutputError(CSysFile::Size(activedata.file, &readsize), NWriteLog::eError))
            {
                FailStreamingRequest(8, data, request);
                return 0;
            }
            readsize -= request.filedata.readoffset;
        }
        activedata.closefile = 1;
    }
    activedata.active = 1;
    activedata.request = request;
    activedata.readsize = readsize;
    return 1;
}
}

namespace NRadEngine {
static unsigned int SetupWriteIORequest(SStreamingProcessorData *data, SInternalStreamingRequest &request, SActiveIORequest &activedata)
{
    if (!request.requestdata.resultaddr || !request.requestdata.resultdatasize)
    {
        FailStreamingRequest(6, data, request);
        return 0;
    }
    unsigned int opened = 0;
    int err = CSysFile::AttemptOpen(request.filedata.filename.Ascii(), 6, &activedata.file, &opened);
    if (OutputError(err, NWriteLog::eError) || !opened)
    {
        FailStreamingRequest(4, data, request);
        return 0;
    }
    activedata.closefile = 1;
    activedata.active = 1;
    activedata.request = request;
    activedata.readsize = request.requestdata.resultdatasize;
    return 1;
}

static void ProcessActiveRequest(SStreamingProcessorData *data, SActiveIORequest &activedata)
{
    CSuppressErrorBreakSelect sb_(activedata.request.requestdata.suppressbreakonerr);
    if (activedata.request.rwmode == 0)
    {
        if (activedata.request.filedata.readuncompressed)
            ReadUncompressed(data, activedata);
        else
            ReadAndDecompress(data, activedata);
    }
    else
        WriteUncompressed(data, activedata);
}
}

namespace NRadEngine {
static __int64 IOThreadMain(void *userdata)
{
    if (!CPlatformService::InitializeEnvironment(0))
    {
        RAD_ASSERT(0);
        return -1;
    }
    SStreamingProcessorData *data = (SStreamingProcessorData *)userdata;
    CAllocatorSelect sel_(data->allocator);
    CQueue<SInternalStreamingRequest> ioqueue[eStreamingSystemCount];
    SActiveIORequest activerequests[eStreamingSystemCount];
    CMemory::Fill(activerequests, 0, sizeof(activerequests));
    unsigned __int64 currentsystem = 0;
    unsigned __int64 systemstart = GetTicks();
    volatile unsigned int &shutdown = data->shutdown;
    while (!shutdown)
    {
        CSysThread::WaitOnEvent(data->requestsemaphore, ~0ull);
        if (shutdown == 1)
            break;
        unsigned __int64 emptycount = 0;
        while (1)
        {
            SInternalStreamingRequest newrequest;
            while (data->newrequests.Dequeue(newrequest))
                ioqueue[newrequest.system].Push(newrequest);
            const unsigned __int64 elaspedsystemtime = GetElaspedNs(systemstart);
            if (elaspedsystemtime > 200)
            {
                currentsystem = (currentsystem + 1) % eStreamingSystemCount;
                systemstart = GetTicks();
                emptycount = 0;
            }
            if (activerequests[currentsystem].active)
            {
                ProcessActiveRequest(data, activerequests[currentsystem]);
                emptycount = 0;
            }
            else if (ioqueue[currentsystem].Used() > 0)
            {
                SInternalStreamingRequest request;
                ioqueue[currentsystem].Pop(request);
                request.assetserverrequest = 0;
                CMemory::Fill(&activerequests[currentsystem], 0, sizeof(SActiveIORequest));
                if (request.rwmode == 0)
                {
                    if (request.filedata.filehandle != -1)
                        SetupPartialReadIORequest(data, request, activerequests[currentsystem]);
                    else
                        SetupFullReadIORequest(data, request, activerequests[currentsystem]);
                }
                else
                    SetupWriteIORequest(data, request, activerequests[currentsystem]);
                if (activerequests[currentsystem].active)
                    ProcessActiveRequest(data, activerequests[currentsystem]);
                emptycount = 0;
            }
            else
            {
                currentsystem = (currentsystem + 1) % eStreamingSystemCount;
                systemstart = GetTicks();
                ++emptycount;
            }
            if (emptycount == eStreamingSystemCount)
                break;
        }
    }
    CPlatformService::ShutdownEnvironment(0);
    return 0;
}
}
