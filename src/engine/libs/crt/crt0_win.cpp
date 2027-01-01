namespace NRadEngine {
class CMemoryConstructor {
public:
    CMemoryConstructor();
    ~CMemoryConstructor();
};
}
static_assert(sizeof(::NRadEngine::CMemoryConstructor) == 1, "sizeof NRadEngine::CMemoryConstructor");
#include "engine/libs/crt/crt0.h"
#include "engine/libs/essentials/celephantallocator.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemoryelephant.h"
#include "engine/libs/essentials/cmemorymt.h"
#include "engine/libs/essentials/csharedallocator.h"
#include "engine/libs/os/csysheap.h"
#include "engine/libs/threading/cspinlock.h"
#include "engine/libs/environment/cenvironment.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/os/csysos.h"
#include <windows.h>

namespace NRadEngine {
extern const unsigned __int64 kSystemMemoryWin;
extern const unsigned __int64 kTextureMemoryWin;
extern const unsigned __int64 kResizableTextureHeapWin;
extern const unsigned __int64 kExternalMemoryWin;

static __declspec(align(64)) char kEngineSystemAllocator[sizeof(CElephantAllocator)] = {0};
static __declspec(align(64)) char kEngineSystemLock[sizeof(CSpinLock)] = {0};
static __declspec(align(64)) char kEnginePagedAllocator[sizeof(CSharedAllocator)] = {0};
static __declspec(align(64)) char kEngineTextureAllocator[sizeof(CElephantAllocator)] = {0};
static __declspec(align(64)) char kEngineTextureLock[sizeof(CSpinLock)] = {0};
static __declspec(align(64)) char kEngineExternalAllocator[sizeof(CElephantAllocator)] = {0};
static __declspec(align(64)) char kEngineExternalLock[sizeof(CSpinLock)] = {0};

static void InitializeElephant()
{
    const unsigned int allowresize = 1;
    CMemoryElephant::Initialize(allowresize);
    CMemoryMT::Initialize();
    CMemoryContext::Initialize(CMemoryMT::Interface());
    SElephantHeapSettings settings;
    settings.allowresize = allowresize;
    SElephantHeapSettings texsettings;
    texsettings.allowresize = kResizableTextureHeapWin ? 1 : 0;
    texsettings.allowoom = kResizableTextureHeapWin ? 0 : 1;
    CMemory::Construct<CSpinLock>(kEngineSystemLock);
    CMemory::Construct<CSpinLock>(kEngineTextureLock);
    CMemory::Construct<CSpinLock>(kEngineExternalLock);
    CAllocator *system = CreateElephantAllocator(kEngineSystemAllocator, kSystemMemoryWin, eSystemHeap, "System", kEngineSystemLock, settings);
    CAllocator *texture = CreateElephantAllocator(kEngineTextureAllocator, kTextureMemoryWin, eGpuHeap, "Texture", kEngineTextureLock, texsettings);
    CAllocator *external = CreateElephantAllocator(kEngineExternalAllocator, kExternalMemoryWin, eSystemHeap, "External", kEngineExternalLock, settings);
    CSharedAllocator *paged = new (kEnginePagedAllocator) CSharedAllocator;
    do {
    } while (0);
    paged->Initialize(nullptr, nullptr, 0, "Paged", nullptr);
    CAllocator *baseallocators[eNumBaseAllocators] = {system, system, texture, system, external, paged, paged, paged, system, system};
    CMemoryContext::SetBaseAllocators(baseallocators);
}
}

namespace NRadEngine {
static __declspec(align(64)) char kToolsSystemAllocator[sizeof(CSharedAllocator)] = {0};

static void ShutdownElephant()
{
    CMemoryContext::SystemPaged().~CAllocator();
    DestroyElephantAllocator(CMemoryContext::External());
    DestroyElephantAllocator(CMemoryContext::Texture());
    DestroyElephantAllocator(CMemoryContext::System());
    CMemoryContext::Shutdown();
    CMemoryElephant::Shutdown();
    CMemoryMT::Shutdown();
}
}

namespace NRadEngine {
static void InitializeMemoryMT()
{
    CMemoryMT::Initialize();
    CMemoryContext::Initialize(CMemoryMT::Interface());
    CSharedAllocator *system = new (kToolsSystemAllocator) CSharedAllocator;
    do {
    } while (0);
    system->Initialize(nullptr, nullptr, 0, "System", nullptr);
    CAllocator *baseallocators[eNumBaseAllocators] = {system, system, system, system, system, system, system, system, system, system};
    CMemoryContext::SetBaseAllocators(baseallocators);
}
}

namespace NRadEngine {
static void ShutdownMemoryMT()
{
    CMemoryContext::System().~CAllocator();
    CMemoryContext::Shutdown();
    CMemoryMT::Shutdown();
}
}

extern "C" const int gMemoryConstructor;
extern "C" extern const int gMemoryConstructor_Default = 1;
#pragma comment(linker, "/alternatename:gMemoryConstructor=gMemoryConstructor_Default")
namespace NRadEngine {

CMemoryConstructor::CMemoryConstructor()
{
    CSymbol64::Initialize();
    CThreadData<CAllocator, 0>::InitData(0);
    if (gMemoryConstructor == 0)
        InitializeElephant();
    else if (gMemoryConstructor == 1)
        InitializeMemoryMT();
    else
        do {
        } while (0);
    CGlobal<CEnvironment>::InitData();
    CThreadData<CAllocator, 0>::PushData();
}

CMemoryConstructor::~CMemoryConstructor()
{
    CGlobal<CEnvironment>::ShutdownData();
    if (gMemoryConstructor == 0)
        ShutdownElephant();
    else if (gMemoryConstructor == 1)
        ShutdownMemoryMT();
    else
        do {
        } while (0);
    CThreadData<CAllocator, 0>::UnselectInstance();
}
}

namespace NRadEngine {
static CMemoryConstructor memorysystem;
}
namespace NRadEngine {
extern unsigned int gLoggingInitialized;
}

namespace NRadEngine {
void CRT0::InitPlatform() {
    gLoggingInitialized = 1;
    CSysOS::Init();
    CSysOS::InitDbgSymbolLookups();
}
}

namespace NRadEngine {
__int64 Main(const char *argv);
void CRT0::Exit(__int64) {
    CSysOS::Shutdown();
    gLoggingInitialized = 0;
}
static int RADMainCRT() {
    CRT0::Init();
    const char *argsv = GetCommandLineA();
    const __int64 retval = Main(argsv);
    CRT0::Exit(retval);
    return (int)retval;
}
}
int WINAPI WinMain(HINSTANCE hinst, HINSTANCE previnstance, char *cmdline, int cmdshow) { return NRadEngine::RADMainCRT(); }
