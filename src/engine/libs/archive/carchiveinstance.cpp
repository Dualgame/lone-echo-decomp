#include "archive/carchiveinstance.h"
#include "archive/carchiveloader.h"
#include "archive/carchiveresource.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cglobal.h"
#include "resource/cresourceinstance.h"

namespace NRadEngine {
int CArchiveInstance::Load(CSymbol64 name, unsigned int flags)
{
    CArchiveResource *archive = 0;
    if (int erval = CGlobal<CArchiveLoader, 0>::Instance()->LoadArchive(name, &CMemoryContext::Current(), &archive))
        return erval;
    resource = archive;
    return CResourceInstance::Load(name, flags);
}
}

#include "engine/libs/archive/carchiveinstance.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/archive/carchiveloader.h"
#include "engine/libs/archive/carchiveresource.h"
namespace NRadEngine {
int CArchiveInstance::Unload(unsigned int immediate) {
    RAD_RETURN_ON_ERROR(CGlobal<CArchiveLoader>::Instance()->UnloadArchive(*Resource(), 0));
    resource = 0;
    RAD_RETURN_ON_ERROR(CResourceInstance::Unload(immediate));
    return 0;
}
}
