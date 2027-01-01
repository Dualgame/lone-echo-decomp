#include "font/cfont2.h"
#include "resource/cresourceinstance.h"
#include "error/errormacros.h"
#include "engine/libs/resource/cresourceloader.h"

namespace NRadEngine {
CFont2::CFont2() : languageid(0) {}
}

namespace NRadEngine {
CFont2::~CFont2() {
    OutputError(Shutdown(), NWriteLog::eError);
    OutputError(Unload(1), NWriteLog::eError);
}
}

namespace NRadEngine {
int CFont2::Load(CSymbol64 assetid, unsigned int recursiveload) {
    RAD_RETURN_ON_ERROR(LoadResource<CFont2Resource>(assetid, 0));
    CSymbol64 textureid = CSymbol64::Append(assetid, "_clr", 1);
    RAD_RETURN_ON_ERROR(texture.Load(textureid, 1));
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CFont2::Unload(unsigned int recursiveunload)
{
    if (recursiveunload) {
        RAD_RETURN_ON_ERROR(texture.Unload(recursiveunload));
    }
    return CResourceInstance::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CFont2::Initialize() {
    if (!texture.Initialized())
        RAD_RETURN_ON_ERROR(texture.Initialize());
    return CResourceInstance::Initialize();
}
}

namespace NRadEngine {
int CFont2::Shutdown() {
    if (texture.Initialized()) {
        RAD_RETURN_ON_ERROR(texture.UnloadAndShutdown());
    }
    if (Loaded() && Initialized())
        return CResourceInstance::Shutdown();
    return 0;
}
}
