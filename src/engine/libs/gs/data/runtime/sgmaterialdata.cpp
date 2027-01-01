#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/gs/cgshaderset.h"
namespace NRadEngine {
const char *SShaderInputData::kResourceTypeNames[12] = {"Texture1D", "Texture1DArray", "Texture2D", "Texture2DArray", "Texture2DMS", "Texture2DMSArray", "Texture3D", "TextureCube",
    "TextureCubeArray", "FormattedBuffer", "StructuredBuffer", "ByteAddressBuffer"};
}

NRadEngine::SSamplerData::SSamplerData() : name(::NRadEngine::CSymbol64((__int64)-1)), wraps(0), wrapt(0), wrapr(0), minlod(0), maxlod(12), maxaniso(1), enginesampler(0), bias(0.0f), minfilter(1), maxfilter(1), filtermips(0), slot(0xff) {}

#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/serialize.h"
namespace NRadEngine {
unsigned int SSamplerData::operator==(const SSamplerData &rhs) const {
    return wraps == rhs.wraps && wrapt == rhs.wrapt && wrapr == rhs.wrapr && minlod == rhs.minlod && maxaniso == rhs.maxaniso &&
           CMath::FuzzyCmpEQ(bias, rhs.bias, 1.9073486e-06f) && minfilter == rhs.minfilter && maxfilter == rhs.maxfilter &&
           filtermips == rhs.filtermips;
}
int SSamplerData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, wraps, RAD_SYM("wraps")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, wrapt, RAD_SYM("wrapt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, wrapr, RAD_SYM("wrapr")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, minlod, RAD_SYM("minlod")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxlod, RAD_SYM("maxlod")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxaniso, RAD_SYM("maxaniso")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, enginesampler, RAD_SYM("enginesampler")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bias, RAD_SYM("bias")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, minfilter, RAD_SYM("minfilter")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxfilter, RAD_SYM("maxfilter")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, filtermips, RAD_SYM("filtermips")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, slot, RAD_SYM("slot")));
    return 0;
}
int SShaderInputInfo::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, inputname, RAD_SYM("inputname")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, layer, RAD_SYM("layer")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, uscale, RAD_SYM("uscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, vscale, RAD_SYM("vscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, engineresource, RAD_SYM("engineresource")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, type, RAD_SYM("type")));
    return 0;
}
int SShaderInputData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, inputname, RAD_SYM("inputname")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, textureassetid, RAD_SYM("textureassetid")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, type, RAD_SYM("type")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, layer, RAD_SYM("layer")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, engineresource, RAD_SYM("engineresource")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, slot, RAD_SYM("slot")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, uscale, RAD_SYM("uscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, vscale, RAD_SYM("vscale")));
    return 0;
}
}
