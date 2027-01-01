namespace NRadEngine { namespace NRadGame {
class CRxResourceInstallers {
public:
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxResourceInstallers) == 1, "sizeof NRadEngine::NRadGame::CRxResourceInstallers");

#include <new>
#include "game/rx/rxresource/crxresources.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemory.h"
namespace NRadEngine { namespace NRadGame {
static CRxResourceInstallers *installers;

void CRxResources::InstallFactories() {
    installers = RAD_NEW(CRxResourceInstallers)();
}
}}
#include "engine/libs/essentials/inspect.h"

namespace NRadEngine {
void NRadGame::CRxResources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = 0;
    }
}
}
