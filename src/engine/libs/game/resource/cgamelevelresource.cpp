#include "engine/libs/game/resource/cradsourceresource.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/resource/cgamelevelresource.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/game/data/sgameleveldata.h"

namespace NRadEngine {
int CGameLevelInstance::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    RAD_RETURN_ON_ERROR(CResourceInstanceT<CGameLevelResource>::Load(assetid, recursiveload));
    const SGameLevelData &data = Resource()->Data();
    if (data.componentspace != kEmptySymbol)
        RAD_RETURN_ON_ERROR(componentspace.Load(data.componentspace, recursiveload));
    const unsigned __int64 radsourcecnt = data.radsources.Used();
    radsources.Setup(CMemParmsT<unsigned __int64>(radsourcecnt, 0, CMemoryContext::CurrentPtr()), 0);
    radsources.GrowAll(nullptr);
    for (unsigned __int64 i = 0; i < radsourcecnt; ++i)
        RAD_RETURN_ON_ERROR(radsources[i].Load(data.radsources[i], recursiveload));
    return 0;
}
}

namespace NRadEngine {
int CGameLevelInstance::Unload(unsigned int recursiveunload)
{
    for (unsigned __int64 i = 0, iused = radsources.Used(); i < iused; ++i)
        RAD_RETURN_ON_ERROR(radsources[i].Unload(recursiveunload));
    radsources.RemoveAll();
    if ((__int64)Resource()->Data().componentspace != (__int64)kEmptySymbol) {
        int erval = componentspace.Unload(recursiveunload);
        if (erval)
            return erval;
    }
    return CResourceInstanceT<CGameLevelResource>::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CGameLevelInstance::Initialize()
{
    int erval = CResourceInstanceT<CGameLevelResource>::Initialize();
    if (erval)
        return erval;
    if (Resource()->Data().componentspace != kEmptySymbol) {
        erval = componentspace.Initialize();
        if (erval)
            return erval;
    }
    unsigned __int64 iused = radsources.Used();
    for (unsigned __int64 i = 0; i < iused; ++i)
        RAD_RETURN_ON_ERROR(radsources[i].Initialize());
    return 0;
}
}

namespace NRadEngine {
int CGameLevelInstance::Shutdown()
{
    unsigned __int64 iused = radsources.Used();
    for (unsigned __int64 i = 0; i < iused; ++i)
        RAD_RETURN_ON_ERROR(radsources[i].Shutdown());
    if (Resource()->Data().componentspace != kEmptySymbol) {
        int erval = componentspace.Shutdown();
        if (erval)
            return erval;
    }
    return CResourceInstanceT<CGameLevelResource>::Shutdown();
}
}
