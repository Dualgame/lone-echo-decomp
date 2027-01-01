#include "engine/libs/runtime/cpassthroughresource.h"
namespace NRadEngine {
void CPassthroughResource::Reset() {
    data.mem = nullptr;
    data.size = 0;
}
int CPassthroughResource::Load(SResourceLoadContext &context) { return data.AttachToStream(context.data[0]); }
}
