#include "engine/libs/error/errormacros.h"
#include "game/rx/rxgame/crxgame.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/rx/rxresource/crxresources.h"
#include "game/rx/rxcomponents/crxcomponentresources.h"
#include "game/rx/rxcomponents/factories_rxcomponents.h"
#include "game/rx/rxcomponents/crxcomponentdataregistry.h"

namespace NRadEngine { namespace NRadGame {
int CRxGame::InitFactories() {
    RAD_RETURN_ON_ERROR(CncaGame::InitFactories());
    CRxResources::InstallFactories();
    CRxComponentResources::InstallFactories();
    CRxComponentSystems::InstallFactories();
    CRxComponentDataRegistry::InstallFactories(componentdatareg);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CRxGame::ShutdownFactories() {
    RAD_RETURN_ON_ERROR(CncaGame::ShutdownFactories());
    CRxResources::UninstallFactories();
    CRxComponentSystems::UninstallFactories();
    CRxComponentResources::UninstallFactories();
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void InstallRxComponentScriptNodeBindings();
void RxRegisterComponentSystemInitMethods(CncaGameSpace &);
void RxRegisterComponentSystemUpdates(CncaGameSpace &);

int CRxGame::InitScriptNodes() {
    RAD_RETURN_ON_ERROR(CncaGame::InitScriptNodes());
    InstallRxComponentScriptNodeBindings();
    return 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
int CRxGame::InitComponentResourceLoadCallbacks() {
    RAD_RETURN_ON_ERROR(CncaGame::InitComponentResourceLoadCallbacks());
    RAD_RETURN_ON_ERROR(CRxComponentResources::InstallLoadCallbacks(componentresourceloadcbs));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void RxInstallComponentSystemShutdownPriorities(CComponentSystemPriorities &);
void RxInstallComponentSystemEnablePriorities(CComponentSystemPriorities &);
void RxInstallComponentSystemDisablePriorities(CComponentSystemPriorities &);
void RxInstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &);
int CRxGame::InitComponentPriorities() {
    RxInstallComponentSystemShutdownPriorities(compsysshutdownpriorities);
    RxInstallComponentSystemEnablePriorities(compsysenablepriorities);
    RxInstallComponentSystemDisablePriorities(compsysdisablepriorities);
    RxInstallComponentSystemSaveLoadPriorities(compsyssaveloadpriorities);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CRxGame::CRxGame(const CMainArgs &args) : CncaGame(args) {}
}}
namespace NRadEngine { namespace NRadGame {

void CRxGame::RegisterComponentSystemInitMethods(CncaGameSpace &gamespace) const { RxRegisterComponentSystemInitMethods(gamespace); }
}}
namespace NRadEngine { namespace NRadGame {

void CRxGame::RegisterComponentSystemUpdates(CncaGameSpace &gamespace) const { RxRegisterComponentSystemUpdates(gamespace); }
}}
