#include "engine/libs/script/cscriptresources.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static CFactoryInstaller<CScriptResource, CFactory> *scriptresource = 0;
}

namespace NRadEngine {
void CScriptResources::InstallFactories()
{
    CScriptResource::InitializeBindings();
    scriptresource = new (CMemoryContext::Current().Alloc(sizeof(*scriptresource))) CFactoryInstaller<CScriptResource, CFactory>;
    CGlobal<CFileTypes, 0> filetypes(0);
    CScriptResource::RegisterResourceType();
    CResource::RegisterProxyResourceType(RAD_SYM("StreamingScript"), ePrimarySubType, 0xb2b09cd5);
}
}
namespace NRadEngine {

void CScriptResources::UninstallFactories()
{
    CResource::UnregisterProxyResourceType(RAD_SYM("StreamingScript"), ePrimarySubType);
    CScriptResource::ShutdownBindings();
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CScriptResource::Identity_());
    RAD_DELETE(scriptresource);
    scriptresource = 0;
}
}
