#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/rx/rxcomponents/crxrespawncs.h"
#include "game/rx/rxcomponents/crxrespawntargetcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CRxHealthCS; }}
namespace NRadEngine { namespace NRadGame { class CRxRespawnTargetCS; }}
namespace NRadEngine { namespace NRadGame { class CRxRespawnCS; }}
namespace NRadEngine { namespace NRadGame {
class CRxComponentSystemInstallers {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CRxHealthCS,::NRadEngine::CFactory> CRxHealthCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CRxRespawnTargetCS,::NRadEngine::CFactory> CRxRespawnTargetCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::NRadGame::CRxRespawnCS,::NRadEngine::CFactory> CRxRespawnCSfactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxComponentSystemInstallers) == 48, "sizeof NRadEngine::NRadGame::CRxComponentSystemInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentSystemInstallers, CRxHealthCSfactoryinst) == 0, "offsetof NRadEngine::NRadGame::CRxComponentSystemInstallers::CRxHealthCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentSystemInstallers, CRxRespawnTargetCSfactoryinst) == 16, "offsetof NRadEngine::NRadGame::CRxComponentSystemInstallers::CRxRespawnTargetCSfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CRxComponentSystemInstallers, CRxRespawnCSfactoryinst) == 32, "offsetof NRadEngine::NRadGame::CRxComponentSystemInstallers::CRxRespawnCSfactoryinst");
#include "game/rx/rxcomponents/factories_rxcomponents.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CRxComponentSystemInstallers *installers;

void CRxComponentSystems::InstallFactories() {
    installers = RAD_NEW(CRxComponentSystemInstallers)();
}
}}
namespace NRadEngine { namespace NRadGame {
void CRxComponentSystems::UninstallFactories() {
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}}
