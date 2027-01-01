#include "physics/resource/cphysicsresources.h"
#include "physics/resource/cphysicsresource.h"
#include "resource/cresourceinstaller.h"
#include "io/cfiletypes.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {
static CFactoryInstaller<CPhysicsResource, CFactory> *physicsresourcefactory = 0;
}

namespace NRadEngine {
void CPhysicsResources::InstallFactories() {
    typedef CFactoryInstaller<CPhysicsResource, CFactory> TInstaller;
    physicsresourcefactory = RAD_NEW(TInstaller)();
    CPhysicsResource::RegisterResourceType();
}
}
namespace NRadEngine {
void CPhysicsResources::UninstallFactories() {
    CGlobal<CFileTypes>::Instance()->UnregisterType(CPhysicsResource::Identity_());
    RAD_DELETE(physicsresourcefactory);
    physicsresourcefactory = 0;
}
}
