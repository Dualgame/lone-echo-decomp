#include "engine/libs/resource/cresourceinstaller.h"
#include "game/r14/r14resources/cr14pointscanresource.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
class CR14ResourceInstallers {
public:
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14PointScanResource> CR14PointScanResourcefactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ResourceInstallers) == 16, "sizeof NRadEngine::NRadGame::CR14ResourceInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14ResourceInstallers, CR14PointScanResourcefactoryinst) == 0, "offsetof NRadEngine::NRadGame::CR14ResourceInstallers::CR14PointScanResourcefactoryinst");
#include "game/r14/r14resources/cr14resources.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CR14ResourceInstallers *installers;

void CR14Resources::InstallFactories() {
    installers = RAD_NEW_IN_(CMemoryContext::Current(), CR14ResourceInstallers)();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Resources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
} }
