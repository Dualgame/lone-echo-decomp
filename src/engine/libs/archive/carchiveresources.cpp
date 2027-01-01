#include "archive/carchiveresources.h"
#include "archive/carchiveresource.h"
#include "presence/cfactoryinstaller.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "essentials/cglobal.h"
#include "io/cfiletypes.h"
namespace NRadEngine {
static CFactoryInstaller<CArchiveResource, CFactory> *archiveresource = 0;
}

namespace NRadEngine {
void CArchiveResources::InstallFactories() {
    typedef CFactoryInstaller<CArchiveResource, CFactory> TInstaller;
    archiveresource = RAD_NEW(TInstaller)();
    CArchiveResource::RegisterResourceType();
}
}

namespace NRadEngine {

void CArchiveResources::UninstallFactories()
{
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CArchiveResource::Identity_());
    CAllocator *saved = CMemoryContext::CurrentPtr();
    CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
    CAllocator *current = CMemoryContext::CurrentPtr();
    current->Free(CMemory::Destruct(archiveresource));
    CMemoryContext::SetCurrent(saved);
    archiveresource = 0;
}
}
