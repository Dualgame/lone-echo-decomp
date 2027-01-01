#include "gs/cgfseffectsresource.h"

namespace NRadEngine {
CGFSEffectsResource::CGFSEffectsResource(const CPresenceInit &init) : CResource(init)
{
}
}

namespace NRadEngine {
CGFSEffectsResource::~CGFSEffectsResource() { Reset(); }
}
namespace NRadEngine {
void CGFSEffectsResource::Reset() { settings = 0; }
}

namespace NRadEngine {
int CGFSEffectsResource::Load(SResourceLoadContext& context) {
    char* data = nullptr;
    int err = context.data[0].Attach(data, 0x480);
    if (err) return err;
    settings = reinterpret_cast<CGFullScreenEffectSettings*>(data);
    return 0;
}
}

namespace NRadEngine {
CGFullScreenEffectSettings &CGFSEffectsResource::Settings()
{
    RAD_ASSERT(settings != 0);
    return *settings;
}
const CGFullScreenEffectSettings &CGFSEffectsResource::Settings() const
{
    RAD_ASSERT(settings != 0);
    return *settings;
}
}
