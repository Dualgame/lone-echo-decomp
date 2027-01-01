#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include "engine/libs/runtime/cruntimeresources.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/runtime/clensresource.h"
#include "engine/libs/runtime/clensconfigresource.h"
#include "engine/libs/runtime/chitfxresource.h"
#include "engine/libs/runtime/cpoiconfigresource.h"
#include "engine/libs/runtime/cvoresource.h"
#include "engine/libs/runtime/cpassthroughresource.h"

namespace NRadEngine {
static CFactoryInstaller<CQuantizerResource, CFactory> *quantizerresource;
static CFactoryInstaller<CLensResource, CFactory> *lensresource;
static CFactoryInstaller<CLensConfigResource, CFactory> *lensconfigresource;
static CFactoryInstaller<CHitFXResource, CFactory> *hitfxresource;
static CFactoryInstaller<CPOIConfigResource, CFactory> *poiconfigresource;
static CFactoryInstaller<CVOResource, CFactory> *voresource;
static CFactoryInstaller<CPassthroughResource, CFactory> *passthroughresource;
}

namespace NRadEngine {
void CRuntimeResources::InstallFactories()
{
    quantizerresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CQuantizerResource, CFactory>))) CFactoryInstaller<CQuantizerResource, CFactory>();
    lensresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CLensResource, CFactory>))) CFactoryInstaller<CLensResource, CFactory>();
    lensconfigresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CLensConfigResource, CFactory>))) CFactoryInstaller<CLensConfigResource, CFactory>();
    hitfxresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CHitFXResource, CFactory>))) CFactoryInstaller<CHitFXResource, CFactory>();
    poiconfigresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CPOIConfigResource, CFactory>))) CFactoryInstaller<CPOIConfigResource, CFactory>();
    voresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CVOResource, CFactory>))) CFactoryInstaller<CVOResource, CFactory>();
    passthroughresource = new (CMemoryContext::Current().Alloc(sizeof(CFactoryInstaller<CPassthroughResource, CFactory>))) CFactoryInstaller<CPassthroughResource, CFactory>();
    CQuantizerResource::RegisterResourceType();
    CLensResource::RegisterResourceType();
    CLensConfigResource::RegisterResourceType();
    CHitFXResource::RegisterResourceType();
    CPOIConfigResource::RegisterResourceType();
    CVOResource::RegisterResourceType();
    CPassthroughResource::RegisterResourceType();
}
}

namespace NRadEngine {
void CRuntimeResources::UninstallFactories()
{
    CGlobal<CFileTypes>::Instance()->UnregisterType(CQuantizerResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CLensResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CLensConfigResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CHitFXResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CPOIConfigResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CVOResource::Identity_());
    CGlobal<CFileTypes>::Instance()->UnregisterType(CPassthroughResource::Identity_());
    RAD_DELETE(quantizerresource);
    RAD_DELETE(lensresource);
    RAD_DELETE(lensconfigresource);
    RAD_DELETE(hitfxresource);
    RAD_DELETE(poiconfigresource);
    RAD_DELETE(voresource);
    RAD_DELETE(passthroughresource);
    quantizerresource = nullptr;
    lensresource = nullptr;
    lensconfigresource = nullptr;
    hitfxresource = nullptr;
    poiconfigresource = nullptr;
    voresource = nullptr;
    passthroughresource = nullptr;
}
}

namespace NRadEngine {
void CPassthroughResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CVOResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
