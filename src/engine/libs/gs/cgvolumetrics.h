#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SGAtmosphericVolumeParams {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTransfQS transfqs;
    ::NRadEngine::C4Vector centerhd;
    float roffsetstart;
    float roffsetend;
    float rscale;
    unsigned int clampfaroffset;
    ::NRadEngine::C4Vector albedodensity;
    float gintensity;
    ::NRadEngine::C2Vector contrast;
    ::NRadEngine::SPad<4> _pad;
    SGAtmosphericVolumeParams();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SGAtmosphericVolumeParams) == 120, "sizeof NRadEngine::SGAtmosphericVolumeParams");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, name) == 0, "offsetof NRadEngine::SGAtmosphericVolumeParams::name");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, transfqs) == 8, "offsetof NRadEngine::SGAtmosphericVolumeParams::transfqs");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, centerhd) == 56, "offsetof NRadEngine::SGAtmosphericVolumeParams::centerhd");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, roffsetstart) == 72, "offsetof NRadEngine::SGAtmosphericVolumeParams::roffsetstart");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, roffsetend) == 76, "offsetof NRadEngine::SGAtmosphericVolumeParams::roffsetend");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, rscale) == 80, "offsetof NRadEngine::SGAtmosphericVolumeParams::rscale");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, clampfaroffset) == 84, "offsetof NRadEngine::SGAtmosphericVolumeParams::clampfaroffset");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, albedodensity) == 88, "offsetof NRadEngine::SGAtmosphericVolumeParams::albedodensity");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, gintensity) == 104, "offsetof NRadEngine::SGAtmosphericVolumeParams::gintensity");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, contrast) == 108, "offsetof NRadEngine::SGAtmosphericVolumeParams::contrast");
static_assert(offsetof(::NRadEngine::SGAtmosphericVolumeParams, _pad) == 116, "offsetof NRadEngine::SGAtmosphericVolumeParams::_pad");

#include "engine/libs/io/serialize.h"
namespace NRadEngine {
inline int SGAtmosphericVolumeParams::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, transfqs, RAD_SYM("transfqs")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, centerhd, RAD_SYM("centerhd")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, gintensity, RAD_SYM("gintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, roffsetstart, RAD_SYM("roffsetstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, roffsetend, RAD_SYM("roffsetend")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, rscale, RAD_SYM("rscale")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, clampfaroffset, RAD_SYM("clampfaroffset")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, albedodensity, RAD_SYM("albedodensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, gintensity, RAD_SYM("gintensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, contrast, RAD_SYM("contrast")));
    RAD_RETURN_ON_ERROR(SerializePad(serializer, _pad, "_pad", __FILE__, __LINE__));
    return 0;
}
}
