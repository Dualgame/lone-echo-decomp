#include "engine/libs/resource/cresourceinstaller.h"
#include "game/rx/rxcomponents/crxcomponentresources.h"
#include "game/rx/rxcomponents/crxcomponentresource.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
class CRxComponentResourceInstallers {
public:
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CRxHealthCR> CRxHealthCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CRxRespawnTargetCR> CRxRespawnTargetCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CRxRespawnCR> CRxRespawnCRfactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxComponentResourceInstallers) == 48, "sizeof NRadEngine::NRadGame::CRxComponentResourceInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentResourceInstallers, CRxHealthCRfactoryinst) == 0, "offsetof NRadEngine::NRadGame::CRxComponentResourceInstallers::CRxHealthCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentResourceInstallers, CRxRespawnTargetCRfactoryinst) == 16, "offsetof NRadEngine::NRadGame::CRxComponentResourceInstallers::CRxRespawnTargetCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentResourceInstallers, CRxRespawnCRfactoryinst) == 32, "offsetof NRadEngine::NRadGame::CRxComponentResourceInstallers::CRxRespawnCRfactoryinst");
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CRxComponentResourceInstallers *installers;

void CRxComponentResources::InstallFactories() {
    installers = RAD_NEW(CRxComponentResourceInstallers)();
}
}}

namespace NRadEngine { namespace NRadGame {
void CRxComponentResources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
} }

#include "game/rx/rxcomponents/crxcomponentresources.h"
namespace NRadEngine { namespace NRadGame {
int CRxComponentResources::InstallLoadCallbacks(CComponentResourceLoadCallbacks &loadcbs) {
    RAD_CHECK_RETURN(loadcbs.Register(CRxHealthCS::Identity_(), LoadResource<CRxHealthCRI, CRxHealthCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CRxRespawnTargetCS::Identity_(), LoadResource<CRxRespawnTargetCRI, CRxRespawnTargetCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CRxRespawnCS::Identity_(), LoadResource<CRxRespawnCRI, CRxRespawnCS>));
    return 0;
}
}}
