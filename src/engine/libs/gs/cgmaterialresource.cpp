#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgmaterialresource.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
#include "engine/libs/gs/cgresourcetracker.h"

namespace NRadEngine {
void CGMaterialResource::Reset() { data = 0; }
}

namespace NRadEngine {
int CGMaterialResource::Load(SResourceLoadContext &context)
{
    CBinaryStreamInspectorAttach attach(context.data[0]);
    RAD_RETURN_ON_ERROR(attach.Fixup(data));
    return 0;
}
}

namespace NRadEngine {
const unsigned __int64 CGMaterialResource::kDataVersion = 0x109e6e476ULL;
}

namespace NRadEngine {
void CGMaterialResource::AddDebugTweaks() {}
}

namespace NRadEngine {
const CTable<unsigned int> &CGMaterialResource::GetMaterialProperties() const
{
    return data->materialprops;
}
}

namespace NRadEngine {
const CMap<CSymbol64, unsigned int> &CGMaterialResource::GetMaterialPropertyOffsetMap() const { return data->materialpropoffsets; }
}
