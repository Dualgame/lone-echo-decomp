#include "engine/libs/game/resource/cgameresources.h"
#include "engine/libs/game/resource/cradsourceresource.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include <stddef.h>
#include "engine/libs/game/resource/cgamelevelresource.h"
namespace NRadEngine {
class CGameResourceInstallers {
public:
    ::NRadEngine::CResourceInstaller<::NRadEngine::CGameLevelResource> CGameLevelResourcefactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CRadSourceResource> CRadSourceResourcefactoryinst;
};
}
static_assert(sizeof(::NRadEngine::CGameResourceInstallers) == 32, "sizeof NRadEngine::CGameResourceInstallers");
static_assert(offsetof(::NRadEngine::CGameResourceInstallers, CGameLevelResourcefactoryinst) == 0, "offsetof NRadEngine::CGameResourceInstallers::CGameLevelResourcefactoryinst");
static_assert(offsetof(::NRadEngine::CGameResourceInstallers, CRadSourceResourcefactoryinst) == 16, "offsetof NRadEngine::CGameResourceInstallers::CRadSourceResourcefactoryinst");
#include "engine/libs/essentials/cmemorycontext.h"

namespace NRadEngine {
static CGameResourceInstallers *installers;

void CGameResources::InstallFactories() {
    installers = RAD_NEW_IN_(::NRadEngine::CMemoryContext::Current(), CGameResourceInstallers)();
}
}

namespace NRadEngine {
void CGameResources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}

namespace NRadEngine {
void CRadSourceResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
