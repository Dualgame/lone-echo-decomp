#include "engine/libs/simulation/particles/cparticlesystemresource.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/simulation/particles/csimulation.h"
#include "engine/libs/presence/cfactoryinstaller.h"
namespace NRadEngine {
int CSimulation::Initialize() {
    RAD_CHECK_RETURN(Shutdown());
    RAD_ASSERT(psresource == 0);
    typedef CFactoryInstaller<CParticleSystemResource, CFactory> TInstaller;
    psresource = RAD_NEW(TInstaller)();
    CParticleSystemResource::RegisterResourceType();
    return 0;
}
}

#include "engine/libs/simulation/particles/csimulation.h"
#include "engine/libs/simulation/particles/cparticlesystemresource.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
namespace NRadEngine {
int CSimulation::Shutdown()
{
    if (psresource) {
        CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CParticleSystemResource::Identity_());
        RAD_DELETE(psresource);
        psresource = 0;
    }
    return 0;
}
}
