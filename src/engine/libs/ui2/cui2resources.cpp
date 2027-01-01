#include "engine/libs/ui2/cui2resources.h"
#include "engine/libs/ui2/resource/cuicanvasresource.h"
#include "engine/libs/font/cfont2resource.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
static CFactoryInstaller<CUICanvasResource, CFactory> *scriptresource = 0;
static CFactoryInstaller<CFont2Resource, CFactory> *fontresource = 0;
}

namespace NRadEngine {
void CUI2Resources::InstallFactories()
{
    scriptresource = new (CMemoryContext::Current().Alloc(sizeof(*scriptresource))) CFactoryInstaller<CUICanvasResource, CFactory>;
    fontresource = new (CMemoryContext::Current().Alloc(sizeof(*fontresource))) CFactoryInstaller<CFont2Resource, CFactory>;
    CUICanvasResource::RegisterResourceType();
    CFont2Resource::RegisterResourceType();
}
}
namespace NRadEngine {

void CUI2Resources::UninstallFactories()
{
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CUICanvasResource::Identity_());
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CFont2Resource::Identity_());
    RAD_DELETE(scriptresource);
    scriptresource = 0;
    RAD_DELETE(fontresource);
    fontresource = 0;
}
}

namespace NRadEngine {
void CUICanvasResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
