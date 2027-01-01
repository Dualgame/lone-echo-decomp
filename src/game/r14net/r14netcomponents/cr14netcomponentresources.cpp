#include "engine/libs/properties/cpropertylist.h"
#include "game/rx/rxcomponents/crxhealthcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include "game/r14net/r14netcomponents/cr14netcomponentresource.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
class CR14NetComponentResourceInstallers {
public:
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14FrisbeeCR> CR14FrisbeeCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetBotCR> CR14NetBotCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetLeaderboardUICR> CR14NetLeaderboardUICRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetPhysicsCR> CR14NetPhysicsCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetSpectatorCameraCR> CR14NetSpectatorCameraCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetPunchCR> CR14NetPunchCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetPunchableCR> CR14NetPunchableCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetTouchInteractCR> CR14NetTouchInteractCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetVoipBroadcasterCR> CR14NetVoipBroadcasterCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetVoipReceiverCR> CR14NetVoipReceiverCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14PlayerBroadcasterCR> CR14PlayerBroadcasterCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14NetTeleportGroupCR> CR14NetTeleportGroupCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::NRadGame::CR14RemotePlayerCR> CR14RemotePlayerCRfactoryinst;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers) == 208, "sizeof NRadEngine::NRadGame::CR14NetComponentResourceInstallers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14FrisbeeCRfactoryinst) == 0, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14FrisbeeCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetBotCRfactoryinst) == 16, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetBotCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetLeaderboardUICRfactoryinst) == 32, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetLeaderboardUICRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetPhysicsCRfactoryinst) == 48, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetPhysicsCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetSpectatorCameraCRfactoryinst) == 64, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetSpectatorCameraCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetPunchCRfactoryinst) == 80, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetPunchCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetPunchableCRfactoryinst) == 96, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetPunchableCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetTouchInteractCRfactoryinst) == 112, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetTouchInteractCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetVoipBroadcasterCRfactoryinst) == 128, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetVoipBroadcasterCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetVoipReceiverCRfactoryinst) == 144, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetVoipReceiverCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14PlayerBroadcasterCRfactoryinst) == 160, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14PlayerBroadcasterCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14NetTeleportGroupCRfactoryinst) == 176, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14NetTeleportGroupCRfactoryinst");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetComponentResourceInstallers, CR14RemotePlayerCRfactoryinst) == 192, "offsetof NRadEngine::NRadGame::CR14NetComponentResourceInstallers::CR14RemotePlayerCRfactoryinst");

#include "game/r14net/r14netcomponents/cr14netcomponentresources.h"
#include <new>
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
static CR14NetComponentResourceInstallers *installers;

void CR14NetComponentResources::InstallFactories() {
    installers = RAD_NEW(CR14NetComponentResourceInstallers)();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetComponentResources::UninstallFactories() {
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}}
