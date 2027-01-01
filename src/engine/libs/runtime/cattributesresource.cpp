#include "runtime/cattributesresource.h"
namespace NRadEngine {

}
namespace NRadEngine {
void CAttributesResource::Reset() {
    attribdata.mem = nullptr;
    attribdata.size = 0;
}
}
namespace NRadEngine {
int CAttributesResource::Load(SResourceLoadContext &context) { return attribdata.AttachToStream(context.data[0]); }
}
