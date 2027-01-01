#include "engine/libs/runtime/cvoresource.h"

namespace NRadEngine {
void CVOResource::Reset() { vodata.Detach(); }
}
namespace NRadEngine {
int CVOResource::Load(SResourceLoadContext &context) { return vodata.AttachToStream(context.data[0]); }
}
