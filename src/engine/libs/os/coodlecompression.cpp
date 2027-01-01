#include "engine/libs/os/coodlecompression.h"
#include <stddef.h>
namespace NRadEngine {
struct SQuantum {
public:
    unsigned int rawlength;
    unsigned int compressedlength;
    unsigned int isblockstart;
};
}
static_assert(sizeof(::NRadEngine::SQuantum) == 12, "sizeof NRadEngine::SQuantum");
static_assert(offsetof(::NRadEngine::SQuantum, rawlength) == 0, "offsetof NRadEngine::SQuantum::rawlength");
static_assert(offsetof(::NRadEngine::SQuantum, compressedlength) == 4, "offsetof NRadEngine::SQuantum::compressedlength");
static_assert(offsetof(::NRadEngine::SQuantum, isblockstart) == 8, "offsetof NRadEngine::SQuantum::isblockstart");

#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
struct OodleMallocVTable {
    void *m_context;
    void *(*m_pMalloc)(void *, __int64);
    void *(*m_pMallocAligned)(void *, __int64, int);
    void (*m_pFree)(void *, void *);
    void (*m_pFreeSized)(void *, void *, __int64);
    int m_bigAlignment;
    void *(*m_pMallocBig)(void *, __int64);
    void (*m_pFreeBig)(void *, void *);
    int (*m_pValidatePointer)(void *, void *, __int64);
};
struct OodleInitOptions {
    const OodleMallocVTable *m_pBaseVTable;
    int m_OodleInit_LockFreePageAllocator;
    int m_OodleInit_DebugAllocator;
    int m_num_handles_log2;
    int m_OodleInit_ThreadLog;
    int m_OodleInit_Log;
    int m_OodleInit_Log_Header;
    const char *m_OodleInit_Log_FileName;
    int m_OodleInit_Log_FlushEachWrite;
    int m_OodleInit_BreakOnLogError;
    int m_OodleInit_Telemetry;
    void *m_OodleInit_Telemetry_Context;
    int m_OodleInit_StackTrace;
    int m_OodleInit_LeakTrack;
    int m_OodleInit_SimpleProf;
    int m_OodleInit_FuzzTest;
    int m_OodleInit_ThreadProfilerEnabled;
    int m_OodleInit_IOQ;
    int m_OodleInit_IOQ_Log;
    int m_OodleInit_IOQ_BreakOnError;
    int m_OodleInit_IOQ_Threaded;
    int m_OodleInit_IOQ_CheckAlignment;
    int m_OodleInit_SPU;
    int m_OodleInit_SPU_Synchronous;
    int m_OodleInit_Workers;
    int m_OodleInit_Workers_Count;
};
static_assert(sizeof(OodleMallocVTable) == 72, "sizeof OodleMallocVTable");
static_assert(sizeof(OodleInitOptions) == 120, "sizeof OodleInitOptions");
enum Oodle_Init_GetDefaults_DebugSystems : int { Oodle_Init_GetDefaults_DebugSystems_No = 0, Oodle_Init_GetDefaults_DebugSystems_Yes = 1 };
enum Oodle_Init_GetDefaults_Threads : int { Oodle_Init_GetDefaults_Threads_No = 0, Oodle_Init_GetDefaults_Threads_Yes = 1 };
extern "C" {
__declspec(dllimport) int Oodle_Init_GetDefaults(unsigned int, OodleInitOptions *, Oodle_Init_GetDefaults_DebugSystems, Oodle_Init_GetDefaults_Threads);
__declspec(dllimport) int Oodle_Init(unsigned int, const OodleInitOptions *);
}
namespace NRadEngine {
void *OodleMalloc(void *a, __int64 n) { return ((CAllocator *)a)->AllocAligned(0x10, n); }
}
namespace NRadEngine {
void *OodleMallocAligned(void *a, __int64 n, int al) { return ((CAllocator *)a)->AllocAligned(al, n); }
}

namespace NRadEngine {
void OodleFree(void *a, void *p) { ((CAllocator *)a)->FreeAligned(p); }
void OodleFreeSized(void *a, void *p, __int64) { ((CAllocator *)a)->FreeAligned(p); }
void *OodleMallocBig(void *a, __int64 n) { return ((CAllocator *)a)->AllocAligned(0x1000, n); }
void OodleFreeBig(void *a, void *p) { ((CAllocator *)a)->FreeAligned(p); }
int OodleValidatePointer(void *, void *, __int64) { return 1; }

static unsigned int kThreadingEnabled = 1;
static unsigned int kInitialized = 0;
static ::OodleMallocVTable oodlevtable;

}
namespace NRadEngine {

}
namespace NRadEngine {

}

namespace NRadEngine {
enum OodleLZ_CheckCRC : int { OodleLZ_CheckCRC_No = 0, OodleLZ_CheckCRC_Yes = 1 };
enum OodleLZ_Verbosity : int { OodleLZ_Verbosity_None = 0, OodleLZ_Verbosity_Minimal = 1, OodleLZ_Verbosity_Some = 2, OodleLZ_Verbosity_Lots = 3, OodleLZ_Verbosity_ForceInt = 2147483647 };
extern "C" {
__declspec(dllimport) __int64 OodleLZ_GetDecodeBufferSize(__int64, int);
__declspec(dllimport) __int64 OodleLZ_Decompress(const void *, __int64, void *, __int64, OodleLZ_CheckCRC, OodleLZ_Verbosity, void *, __int64, void *, void *);
}
template <__int64 N>
static int Decompress(const CMemBlockA<N> &compressedmem, CMemBlockA<N> &uncompressedmem) {
    RAD_ASSERT(compressedmem.Size() != 0);
    const unsigned __int64 *header = (const unsigned __int64 *)compressedmem.Get();
    if (header[0] == 0x53534552504d4f43) {
        const __int64 compressedsz = header[2];
        const __int64 uncompressedsz = header[1];
        const __int64 decompressedsz = OodleLZ_GetDecodeBufferSize(uncompressedsz, 0);
        uncompressedmem.Resize(decompressedsz, 1);
        void *rawbuf = uncompressedmem.Get();
        const __int64 result = OodleLZ_Decompress(compressedmem.GetString() + 0x18, compressedsz, rawbuf, uncompressedsz, OodleLZ_CheckCRC_No, OodleLZ_Verbosity_None, 0, 0, 0, 0);
        if (result == 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/coodlecompression.cpp", 428, RAD_SYM("RAD:DATA ERROR"),
                                              "Failed to decompress data. Corruption possible.");
        uncompressedmem.SetSize_(uncompressedsz);
        RAD_ASSERT((unsigned __int64)uncompressedsz <= (unsigned __int64)decompressedsz);
    } else {
        uncompressedmem = compressedmem;
    }
    return 0;
}
}
namespace NRadEngine {

void COodleCompression::Initialize(unsigned __int64 numthreads) {
    if (kInitialized)
        return;
    kThreadingEnabled = numthreads > 0 ? 1 : 0;
    oodlevtable.m_context = &CMemoryContext::External();
    oodlevtable.m_bigAlignment = 0x1000;
    oodlevtable.m_pMalloc = OodleMalloc;
    oodlevtable.m_pMallocAligned = OodleMallocAligned;
    oodlevtable.m_pFree = OodleFree;
    oodlevtable.m_pFreeSized = OodleFreeSized;
    oodlevtable.m_pMallocBig = OodleMallocBig;
    oodlevtable.m_pFreeBig = OodleFreeBig;
    oodlevtable.m_pValidatePointer = OodleValidatePointer;
    ::OodleInitOptions opts;
    Oodle_Init_GetDefaults(0x10008, &opts, Oodle_Init_GetDefaults_DebugSystems_Yes, Oodle_Init_GetDefaults_Threads_Yes);
    opts.m_num_handles_log2 = 14;
    opts.m_pBaseVTable = &oodlevtable;
    opts.m_OodleInit_LockFreePageAllocator = 0;
    if (kThreadingEnabled) {
        opts.m_OodleInit_IOQ_Threaded = 1;
        opts.m_OodleInit_Workers = 1;
        opts.m_OodleInit_Workers_Count = (int)numthreads;
    } else {
        opts.m_OodleInit_IOQ_Threaded = 0;
        opts.m_OodleInit_Workers = 0;
        opts.m_OodleInit_Workers_Count = 0;
    }
    Oodle_Init(0x10008, &opts);
    kInitialized = 1;
}
}

namespace NRadEngine {
extern "C" __declspec(dllimport) int Oodle_Shutdown(int, int, int, int);
void COodleCompression::Shutdown() {
    if (!kInitialized) return;
    kThreadingEnabled = 0;
    Oodle_Shutdown(0, 1, 0, 0);
    kInitialized = 0;
}
}

unsigned __int64 NRadEngine::COodleCompression::StreamingBlockSize() { return 262144; }
namespace NRadEngine {
unsigned __int64 COodleCompression::DecodeBufferSize(unsigned __int64 decompressedsize) { return OodleLZ_GetDecodeBufferSize(decompressedsize, 0); }
}
namespace NRadEngine {

int COodleCompression::Decompress(const CMemBlockA<0> &compressed, CMemBlockA<0> &uncompressed) { return NRadEngine::Decompress<0>(compressed, uncompressed); }
}
namespace NRadEngine {
int COodleCompression::Decompress(const CMemBlockA<16> &compressed, CMemBlockA<16> &uncompressed) { return NRadEngine::Decompress<16>(compressed, uncompressed); }
}
