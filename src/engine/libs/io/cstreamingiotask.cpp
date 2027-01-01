#include "engine/libs/io/cstreamingioprocessordata.h"
namespace NRadEngine {
void HandleCompletedDecompressionTask(SParallelDecompStateData *decompstate) {
    SInternalStreamingRequest &request = decompstate->request;
    request.requestdata.status = decompstate->errcount == 0 ? 2 : 9;
    if (request.asynccallback)
        request.asynccallback(request.requestdata);
    decompstate->streamingiodata->completedrequests.Enqueue(request);
    decompstate->streamingiodata->paralleldecompstates.Free(decompstate);
}
}

#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/os/coodlecompression.h"
#include "engine/libs/os/csyscompression.h"
struct _OodleLZDecoder;
enum OodleLZ_Compressor : int { OodleLZ_Compressor_LZH = 0 };
enum OodleLZ_CheckCRC : int { OodleLZ_CheckCRC_No = 0 };
enum OodleLZ_Verbosity : int { OodleLZ_Verbosity_None = 0 };
struct OodleLZ_DecodeSome_Out {
    int decodedCount;
    int compBufUsed;
    int curQuantumRawLen;
    int curQuantumCompLen;
};
static_assert(sizeof(OodleLZ_DecodeSome_Out) == 16, "sizeof OodleLZ_DecodeSome_Out");
extern "C" {
__declspec(dllimport) _OodleLZDecoder *OodleLZDecoder_Create(OodleLZ_Compressor, __int64, void *);
__declspec(dllimport) int OodleLZDecoder_DecodeSome(_OodleLZDecoder *, void *, __int64, __int64, __int64, const void *, __int64, OodleLZ_CheckCRC, OodleLZ_Verbosity, OodleLZ_DecodeSome_Out *);
__declspec(dllimport) void OodleLZDecoder_Destroy(_OodleLZDecoder *);
}
namespace NRadEngine {
static void DecodeOneQuantum(SDecodeState &decodestate, char *decodebuffer, unsigned __int64 decodesize)
{
    unsigned __int64 decwindowavailable = decodesize - decodestate.decodeoffset;
    _OodleLZDecoder *decoder = (_OodleLZDecoder *)decodestate.decoderptr;
    OodleLZ_DecodeSome_Out out;
    int ok = OodleLZDecoder_DecodeSome(decoder, decodebuffer, decodestate.decodeoffset, decodesize, decwindowavailable, decodestate.currentcompressedptr,
                                       decodestate.compressedleft, OodleLZ_CheckCRC_No, OodleLZ_Verbosity_None, &out);
    RAD_ASSERT(ok);
    unsigned int decoded = out.decodedCount;
    unsigned int compused = out.compBufUsed;
    CMemory::Copy(decodestate.currentrawptr, decodebuffer + decodestate.decodeoffset, decoded);
    decodestate.decodeoffset += decoded;
    if (decodestate.decodeoffset == decodesize)
        decodestate.decodeoffset = 0;
    decodestate.currentrawptr += decoded;
    decodestate.currentcompressedptr += compused;
    decodestate.compressedleft -= compused;
}
}

namespace NRadEngine {
static void SetupDecodeState(SDecodeState &decodestate, char *compressedptr, unsigned __int64 compressedsize, unsigned __int64 rawsize, char *rawptr)
{
    char *currentcompressedptr = compressedptr;
    const SChunkHeader &header = *(const SChunkHeader *)currentcompressedptr;
    currentcompressedptr += sizeof(SChunkHeader);
    unsigned __int64 remainingsize = rawsize - header.rawoffset;
    unsigned __int64 blockrawsize = CMath::Min(remainingsize, CSysCompression::StreamingBlockSize());
    _OodleLZDecoder *decoder = OodleLZDecoder_Create(OodleLZ_Compressor_LZH, blockrawsize, decodestate.decodermem);
    decodestate.decoderptr = (char *)decoder;
    decodestate.currentrawptr = rawptr + header.rawoffset;
    decodestate.rawend = rawptr + header.rawoffset + blockrawsize;
    decodestate.currentcompressedptr = currentcompressedptr;
    decodestate.compressedleft = (unsigned int)compressedsize;
    decodestate.decodeoffset = 0;
}
}

#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/callocatorselect.h"
namespace NRadEngine {
static void ShutdownDecodeState(SDecodeState &decodestate)
{
    _OodleLZDecoder *decoder = (_OodleLZDecoder *)decodestate.decoderptr;
    OodleLZDecoder_Destroy(decoder);
    decodestate.decoderptr = nullptr;
}

void Task_StreamingDecompression(CTaskKernel &kernel, const STask &task)
{
    void *userdata = task.mem;
    SDecompressionTaskData *taskdata = (SDecompressionTaskData *)userdata;
    SParallelDecompStateData *decompstate = taskdata->decompstate;
    const unsigned __int64 decodesize = 0x20000;
    char *decodebuffer = taskdata->decodebuffer->GetString();
    char *compressedptr = taskdata->compressedblock->GetString() + taskdata->blockoffset;
    unsigned __int64 compressedsize = taskdata->compressedsize;
    char *rawptr = taskdata->outputaddr;
    RAD_ASSERT(taskdata->decodebuffer->Size() > decodesize);
    CAllocatorSelect sel_(decompstate->streamingiodata->allocator);
    SDecodeState &decodestate = taskdata->decodestate;
    if (decodestate.decoderptr == nullptr)
        SetupDecodeState(decodestate, compressedptr, compressedsize, taskdata->outputsize, rawptr);
    DecodeOneQuantum(decodestate, decodebuffer, decodesize);
    if (decodestate.currentrawptr == decodestate.rawend) {
        ShutdownDecodeState(decodestate);
        __int64 iocount = CSysThread::AtomicDecrementVariable64(taskdata->ioblockatomic);
        RAD_ASSERT(iocount >= 1);
        if (iocount == 1) {
            SInternalStreamingRequest &request = decompstate->request;
            FreeIOBuffer(taskdata->compressedblock, decompstate->streamingiodata, request);
        }
        decompstate->streamingiodata->decodebuffers.Free(taskdata->decodebuffer);
        decompstate->streamingiodata->decomptaskdata.Free(taskdata);
        __int64 count = CSysThread::AtomicDecrementVariable64(&decompstate->decompressiontaskcount);
        RAD_ASSERT(count >= 1);
        if (count == 1)
            HandleCompletedDecompressionTask(decompstate);
    } else {
        unsigned int added = 0;
        while (!added)
            added = kernel.AddTask(&Task_StreamingDecompression, task.mem, 0, 0, 0, (unsigned int)-1, task.mask, (ETaskPriority)3, "<task>", 0x800000ff);
    }
}
}
