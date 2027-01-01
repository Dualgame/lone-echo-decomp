#include "i18n/ci18nresources.h"
#include "i18n/resource/clanguagetableresource.h"
#include "presence/cfactoryinstaller.h"
#include "io/cfiletypes.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "essentials/cglobal.h"
namespace NRadEngine {
static CFactoryInstaller<CLanguageTableResource, CFactory> *languagetableresource = 0;
}

namespace NRadEngine {
void Ci18nResources::InstallFactories()
{
    languagetableresource = new (CMemoryContext::Current().Alloc(sizeof(*languagetableresource))) CFactoryInstaller<CLanguageTableResource, CFactory>;
    CLanguageTableResource::RegisterResourceType();
}
}

namespace NRadEngine {

void Ci18nResources::UninstallFactories()
{
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CLanguageTableResource::Identity_());
    CAllocator *saved = CMemoryContext::CurrentPtr();
    CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
    CAllocator *current = CMemoryContext::CurrentPtr();
    current->Free(CMemory::Destruct(languagetableresource));
    CMemoryContext::SetCurrent(saved);
    languagetableresource = 0;
}
}
