#include "ui2/resource/cuicanvasresource.h"
#include "io/cbinarystreaminspectorattach.h"
#include "ui2/data/suicanvasdata.h"
namespace NRadEngine {
const unsigned __int64 CUICanvasResource::kDataVersion = 0x10ba49916ULL;
}

namespace NRadEngine {
void CUICanvasResource::Reset() { data = nullptr; }
}

namespace NRadEngine {
int CUICanvasResource::Load(SResourceLoadContext &context) {
    CBinaryStreamInspectorAttach attach(context.data[0]);
    return attach.Fixup(data);
}
}
