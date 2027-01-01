#include "physics/resource/cphysicsresource.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CPhysicsResource::Reset() { physicsdata.Reset(); }
}
namespace NRadEngine {
int CPhysicsResource::Load(SResourceLoadContext &context) { return physicsdata.AttachToStream(context.data[0]); }
}
