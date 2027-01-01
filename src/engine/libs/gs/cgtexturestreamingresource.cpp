#include "gs/cgtexturestreamingresource.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CGTextureStreamingResource::Reset() { tsdata.Reset(); }
}
namespace NRadEngine {
int CGTextureStreamingResource::Load(SResourceLoadContext &context) { RAD_RETURN_ON_ERROR(tsdata.AttachToStream(context.data[0])); return 0; }
}
