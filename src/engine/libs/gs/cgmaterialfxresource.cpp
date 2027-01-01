#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgmaterialfxresource.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"

namespace NRadEngine {
void CGMaterialFXResource::Reset() { fxdata = nullptr; }
}
namespace NRadEngine {
int CGMaterialFXResource::Load(SResourceLoadContext &context)
{
    CBinaryStreamInspectorAttach attach(context.data[0]);
    RAD_RETURN_ON_ERROR(attach.Fixup(fxdata));
    return 0;
}
}
