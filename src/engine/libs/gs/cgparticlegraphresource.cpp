#include "gs/cgparticlegraphresource.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CGParticleGraphResource::Reset() { data.Reset(); }
}
namespace NRadEngine {
int CGParticleGraphResource::Load(SResourceLoadContext &context) { return data.AttachToStream(context.data[0], context.data[1]); }
}
