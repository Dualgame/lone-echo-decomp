#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/error/errormacros.h"

namespace NRadEngine {
int CResourceInstance::Load(CSymbol64 assetid, unsigned int autohotswap) {
    flags.Set(1);
    return 0;
}
}

namespace NRadEngine {
int CResourceInstance::Unload(unsigned int wait) {
    if (resource) {
        RAD_CHECK_RETURN(CGlobal<CResourceLoader>(0)->Unload(*resource));
        resource = 0;
    }
    flags.Clear(1);
    return 0;
}
}

namespace NRadEngine {
int CResourceInstance::Initialize() {
    flags.Set(2);
    return 0;
}
}

namespace NRadEngine {
int CResourceInstance::Shutdown() {
    flags.Clear(2);
    return 0;
}
}

namespace NRadEngine {
int CResourceInstance::LoadAndInit(CSymbol64 assetid, unsigned int autohotswap) {
    RAD_CHECK_RETURN(Load(assetid, 1));
    RAD_CHECK_RETURN(Initialize());
    return 0;
}
}

namespace NRadEngine {
int CResourceInstance::UnloadAndShutdown() {
    if (flags.True(2)) {
        if (int e = Shutdown()) return e;
    }
    if (flags.True(1)) {
        if (int e = Unload(1)) return e;
    }
    resource = 0;
    return 0;
}
}
