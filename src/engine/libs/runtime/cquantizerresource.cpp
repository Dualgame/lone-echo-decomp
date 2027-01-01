#include "runtime/cquantizerresource.h"

namespace NRadEngine {
CQuantizerResource::CQuantizerResource(const CPresenceInit &init) : CResource(init) {  }
}

namespace NRadEngine {
NRadEngine::CQuantizerResource::~CQuantizerResource() {}
}
namespace NRadEngine {
void CQuantizerResource::Reset() {}
}

namespace NRadEngine {
int CQuantizerResource::Load(SResourceLoadContext &context) { return q.AttachToStream(context.data[0]); }
}

namespace NRadEngine {
const CQuantizer &CQuantizerResource::Quantizer() const { return q; }
}
