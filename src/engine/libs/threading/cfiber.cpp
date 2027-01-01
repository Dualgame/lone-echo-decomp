#include "engine/libs/threading/cfiber.h"
#include "threading/cfiber.h"
#include "os/thread/csysfiber.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/threading/cthreadselect.h"
#include "engine/libs/resource/cassetcontext.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
void CFiber::SContext::Get()
{
    allocator = CMemoryContext::CurrentPtr();
    assetctxt.SetArchive(CThreadSelect<CArchive, 1>::Instance());
    assetctxt.SetResourceTable(CThreadSelect<CResourceTable, 0x52455343>::Instance());
}
}

namespace NRadEngine {
void CFiber::SContext::Set() const
{
    CMemoryContext::SetCurrent(allocator);
    CThreadSelect<CArchive, 1>::SelectInstance(assetctxt.Archive());
    CThreadSelect<CResourceTable, 0x52455343>::SelectInstance(assetctxt.ResourceTable());
}
}

namespace NRadEngine {

void CFiber::StaticRun(void *data) {
    CFiber *fiber = static_cast<CFiber *>(data);
    fiber->Run();
    fiber->complete = TRUE;
    while (1)
        Suspend(FALSE);
}
}
namespace NRadEngine {
void CFiber::Run() {}
}

namespace NRadEngine {
void CFiber::SuspendFiber(unsigned int force) {
    if (disabled)
        return;
    RAD_ASSERT(CSysFiber::CurrentFiberID() == fiberid);
    if (complete || (synccount <= 0 && (force || runduration <= 0.0f || runtimer.DeltaAsSecondsF() > runduration)))
        CSysFiber::Suspend();
}
}

NRadEngine::CFiber::CFiber() : fiberid(nullptr), begun(0), complete(0), runduration(-1.0f), synccount(0) {}

namespace NRadEngine {
CFiber::~CFiber()
{
    Shutdown();
}
}

namespace NRadEngine {
void CFiber::Initialize()
{
    fiberid = CSysFiber::CreateFiber(StaticRun, this);
    begun = FALSE;
    complete = FALSE;
}
}

namespace NRadEngine {
void CFiber::Shutdown()
{
    if (fiberid) {
        CSysFiber::DestroyFiber(fiberid);
        fiberid = 0;
    }
}
}

namespace NRadEngine {
void CFiber::SetSync() {
    if (CSysFiber::CurrentFiberID())
        static_cast<CFiber *>(CSysFiber::CurrentFiberContext())->synccount++;
}
}

namespace NRadEngine {
void CFiber::Suspend(unsigned int force) {
    if (CSysFiber::CurrentFiberID())
        static_cast<CFiber *>(CSysFiber::CurrentFiberContext())->SuspendFiber(force);
}
}

namespace NRadEngine {
void CFiber::Resume()
{
    if (fiberid == nullptr) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Resuming a fiber that's not initialized"); } while (0);
        return;
    }
    if (CSysFiber::CurrentFiberID() == fiberid) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to resume fiber 0x%llX recursively", fiberid); } while (0);
        return;
    }
    if (CSysFiber::CurrentFiberID() && disabled) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Suspend disabled, would never yield, ignoring resume to fiber 0x%llX", fiberid); } while (0);
        return;
    }
    if (complete)
        return;
    SContext prevcontext;
    prevcontext.Get();
    if (begun)
        context.Set();
    else
        context.Init();
    CSysFiber::Resume(fiberid);
    context.Get();
    prevcontext.Set();
    begun = 1;
}
}

namespace NRadEngine {
unsigned int CFiber::disabled;
}

namespace NRadEngine {
void CFiber::RunForDuration(float duration) {
    runduration = duration;
    runtimer.Save();
    Resume();
    runduration = -1.0f;
}
}
