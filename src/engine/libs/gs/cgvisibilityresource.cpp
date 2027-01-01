#include "gs/cgvisibilityresource.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CGVisibilityResource::Reset() { visdata.Reset(); }
}
namespace NRadEngine {
int CGVisibilityResource::Load(SResourceLoadContext &context) { RAD_RETURN_ON_ERROR(visdata.AttachToStream(context.data[0])); return 0; }
}

namespace NRadEngine {
const unsigned __int64 CGVisibilityResource::kDataVersion = 0xb09820c1ULL;
}
