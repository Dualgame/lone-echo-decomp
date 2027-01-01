#pragma once

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/hash/murmurhash.h"
#include <stddef.h>
namespace NRadEngine { struct SShaderInputData; }
namespace NRadEngine { struct SSamplerData; }
namespace NRadEngine {
class CGShaderSetData {
public:
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CMemBlock headers[5];
    unsigned int hashes[5];
    unsigned int shadertypes[5];
    unsigned int bytecodeoffsets[5];
    unsigned int bytecodesizes[5];
    unsigned int permutationkey;
    unsigned int gpumemsize;
    ::NRadEngine::CTable<::NRadEngine::SShaderInputData> inputs[5];
    ::NRadEngine::CTable<::NRadEngine::SSamplerData> samplers[5];
    ::NRadEngine::CSymbol64 assetid;
    ::NRadEngine::CSymbol64 materialassetid;
    ::NRadEngine::CGVertexFormat inputfmt;
    ::NRadEngine::mmhash128 codehash;
    ::NRadEngine::CTable<unsigned int> psusagetable;
    ::NRadEngine::CMemBlock texturesrtbuffer;
    unsigned int rootsignaturehash;
    ::NRadEngine::SPad<4> padding;
    CGShaderSetData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CGShaderSetData) == 1184, "sizeof NRadEngine::CGShaderSetData");
static_assert(offsetof(::NRadEngine::CGShaderSetData, headers) == 0, "offsetof NRadEngine::CGShaderSetData::headers");
static_assert(offsetof(::NRadEngine::CGShaderSetData, hashes) == 120, "offsetof NRadEngine::CGShaderSetData::hashes");
static_assert(offsetof(::NRadEngine::CGShaderSetData, shadertypes) == 140, "offsetof NRadEngine::CGShaderSetData::shadertypes");
static_assert(offsetof(::NRadEngine::CGShaderSetData, bytecodeoffsets) == 160, "offsetof NRadEngine::CGShaderSetData::bytecodeoffsets");
static_assert(offsetof(::NRadEngine::CGShaderSetData, bytecodesizes) == 180, "offsetof NRadEngine::CGShaderSetData::bytecodesizes");
static_assert(offsetof(::NRadEngine::CGShaderSetData, permutationkey) == 200, "offsetof NRadEngine::CGShaderSetData::permutationkey");
static_assert(offsetof(::NRadEngine::CGShaderSetData, gpumemsize) == 204, "offsetof NRadEngine::CGShaderSetData::gpumemsize");
static_assert(offsetof(::NRadEngine::CGShaderSetData, inputs) == 208, "offsetof NRadEngine::CGShaderSetData::inputs");
static_assert(offsetof(::NRadEngine::CGShaderSetData, samplers) == 488, "offsetof NRadEngine::CGShaderSetData::samplers");
static_assert(offsetof(::NRadEngine::CGShaderSetData, assetid) == 768, "offsetof NRadEngine::CGShaderSetData::assetid");
static_assert(offsetof(::NRadEngine::CGShaderSetData, materialassetid) == 776, "offsetof NRadEngine::CGShaderSetData::materialassetid");
static_assert(offsetof(::NRadEngine::CGShaderSetData, inputfmt) == 784, "offsetof NRadEngine::CGShaderSetData::inputfmt");
static_assert(offsetof(::NRadEngine::CGShaderSetData, codehash) == 1080, "offsetof NRadEngine::CGShaderSetData::codehash");
static_assert(offsetof(::NRadEngine::CGShaderSetData, psusagetable) == 1096, "offsetof NRadEngine::CGShaderSetData::psusagetable");
static_assert(offsetof(::NRadEngine::CGShaderSetData, texturesrtbuffer) == 1152, "offsetof NRadEngine::CGShaderSetData::texturesrtbuffer");
static_assert(offsetof(::NRadEngine::CGShaderSetData, rootsignaturehash) == 1176, "offsetof NRadEngine::CGShaderSetData::rootsignaturehash");
static_assert(offsetof(::NRadEngine::CGShaderSetData, padding) == 1180, "offsetof NRadEngine::CGShaderSetData::padding");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CGShaderSetData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(headers);
    RAD_INSPECT(hashes);
    RAD_INSPECT(shadertypes);
    RAD_INSPECT(bytecodeoffsets);
    RAD_INSPECT(bytecodesizes);
    RAD_INSPECT(permutationkey);
    RAD_INSPECT(gpumemsize);
    RAD_INSPECT_TABLE(inputs, "inputs");
    RAD_INSPECT_TABLE(samplers, "samplers");
    RAD_INSPECT(assetid);
    RAD_INSPECT(materialassetid);
    RAD_INSPECT(inputfmt);
    RAD_INSPECT(codehash);
    RAD_INSPECT_TABLE(psusagetable, "psusagetable");
    RAD_INSPECT(texturesrtbuffer);
    RAD_INSPECT(rootsignaturehash);
    RAD_INSPECT(padding);
    return 0;
}
}
