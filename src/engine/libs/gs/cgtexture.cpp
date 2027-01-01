#include "gs/cgtexture.h"
#include "essentials/cglobal.h"
#include "resource/cresourceloader.h"
#include "gs/cgtextureresource.h"

namespace NRadEngine {
int CGTexture::Load(CSymbol64 name, unsigned int flags)
{
    if (name != kEmptySymbol) {
        RAD_RETURN_ON_ERROR(LoadResource<CGTextureResource>(name, nullptr));
    }
    return CResourceInstance::Load(name, flags);
}
}

namespace NRadEngine {
int CGTexture::Unload(unsigned int recursiveunload)
{
    return CResourceInstance::Unload(1);
}
}

namespace NRadEngine {
int CGTexture::Initialize() { return CResourceInstance::Initialize(); }
int CGTexture::Shutdown() { return CResourceInstance::Shutdown(); }
}
