#pragma once
#include <stddef.h>
#include "essentials/padding.h"
#include "containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/os/utilities/csyssavedata.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/threading/clockfreepool.h"
#include "engine/libs/threading/clockfreequeue.h"

namespace NRadEngine {

class CAllocator;
class CTaskKernel;
class CTaskScheduler;
struct STask;
struct SStreamingProcessorData;

enum EStreamingSystem : int {
    eStreamingAudio = 0, eStreamingArchive = 1, eStreamingTexture = 2, eStreamingSave = 3, eStreamingSyncLoad = 4, eStreamingSystemCount = 5
};

struct SFileRequestData {
    __int64 filehandle;
    CFixedStringT<512> filename;
    unsigned __int64 currpos;
    unsigned int readuncompressed;
    unsigned int subtype;
    CSymbol64 name;
    CSymbol64 type;
    unsigned __int64 version;
    unsigned __int64 readoffset;
    unsigned __int64 readsize;
    SFileRequestData(CFixedStringT<512> filename_, __int64 filehandle_, unsigned int readuncompressed_, unsigned __int64 readoffset_, unsigned __int64 readsize_);
};
static_assert(sizeof(SFileRequestData) == 576, "sizeof NRadEngine::SFileRequestData");
static_assert(offsetof(SFileRequestData, subtype) == 532, "offsetof NRadEngine::SFileRequestData::subtype");
static_assert(offsetof(SFileRequestData, readsize) == 568, "offsetof NRadEngine::SFileRequestData::readsize");

struct SInternalStreamingRequest {
    unsigned __int64 rwmode;
    SFileRequestData filedata;
    SStreamingRequestData requestdata;
    void (*synccallback)(SStreamingRequestData &);
    void (*asynccallback)(SStreamingRequestData &);
    EStreamingSystem system;
    unsigned int assetserverrequest;
    SInternalStreamingRequest();
};
static_assert(sizeof(SInternalStreamingRequest) == 672, "sizeof NRadEngine::SInternalStreamingRequest");
static_assert(offsetof(SInternalStreamingRequest, requestdata) == 584, "offsetof NRadEngine::SInternalStreamingRequest::requestdata");

struct SParallelDecompStateData {
    __int64 decompressiontaskcount;
    __int64 errcount;
    SStreamingProcessorData *streamingiodata;
    SInternalStreamingRequest request;
    CTable<__int64> bufferrefcounts;
};
static_assert(sizeof(SParallelDecompStateData) == 752, "sizeof NRadEngine::SParallelDecompStateData");

struct SDecodeState {
    char *currentrawptr;
    char *currentcompressedptr;
    char *rawend;
    unsigned int decodeoffset;
    unsigned int compressedleft;
    unsigned char decodermem[8192];
    char *decoderptr;
    SDecodeState() : decoderptr(nullptr) {}
};
static_assert(sizeof(SDecodeState) == 8232, "sizeof NRadEngine::SDecodeState");

struct SDecompressionTaskData {
    SParallelDecompStateData *decompstate;
    CMemBlock *compressedblock;
    CMemBlock *decodebuffer;
    unsigned __int64 blockoffset;
    unsigned __int64 compressedsize;
    char *outputaddr;
    unsigned __int64 outputsize;
    __int64 *ioblockatomic;
    SDecodeState decodestate;
};
static_assert(sizeof(SDecompressionTaskData) == 8296, "sizeof NRadEngine::SDecompressionTaskData");

struct SStreamingProcessorData {
    CTaskScheduler *taskscheduler;
    CLockFreeQueue<SInternalStreamingRequest> newrequests;
    CLockFreeQueue<SInternalStreamingRequest> completedrequests;
    CLockFreePool<SParallelDecompStateData> paralleldecompstates;
    CLockFreePool<SDecompressionTaskData> decomptaskdata;
    CLockFreePool<CMemBlock> decompressionbuffers;
    CLockFreePool<CMemBlock> decodebuffers;
    CAllocator *allocator;
    __int64 pendingrequestcount;
    unsigned __int64 requestsemaphore;
    unsigned __int64 decompbuffersize;
    unsigned int shutdown;
    SPad<4> _pad;
};
static_assert(sizeof(SStreamingProcessorData) == 864, "sizeof NRadEngine::SStreamingProcessorData");

void ReportStreamingErrors(const CFixedStringT<512> &filename, SStreamingRequestData &requestdata);
void FreeIOBuffer(CMemBlock *iobuffer, SStreamingProcessorData *data, SInternalStreamingRequest &request);
void HandleCompletedDecompressionTask(SParallelDecompStateData *decompstate);
void Task_StreamingDecompression(CTaskKernel &kernel, const STask &task);

}
