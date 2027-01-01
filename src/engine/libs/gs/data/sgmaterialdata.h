#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SShaderInputData; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
struct SGMaterialData {
    static const unsigned __int64 kVersion;
    ::NRadEngine::CSymbol64 materialfx;
    ::NRadEngine::C4Vector bakecolor;
    ::NRadEngine::C4Vector bakeemissivecolor;
    unsigned short blendmode;
    unsigned short mattype;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float shadowfadedist;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::CTable<unsigned int> materialprops;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> materialpropoffsets;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> uvsets;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::CSymbol64> permutations;
    ::NRadEngine::CTable<::NRadEngine::SShaderInputData> auxillaryinputs;
    SGMaterialData();
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SGMaterialData) == 352, "sizeof NRadEngine::SGMaterialData");
static_assert(offsetof(::NRadEngine::SGMaterialData, materialfx) == 0, "offsetof NRadEngine::SGMaterialData::materialfx");
static_assert(offsetof(::NRadEngine::SGMaterialData, bakecolor) == 8, "offsetof NRadEngine::SGMaterialData::bakecolor");
static_assert(offsetof(::NRadEngine::SGMaterialData, bakeemissivecolor) == 24, "offsetof NRadEngine::SGMaterialData::bakeemissivecolor");
static_assert(offsetof(::NRadEngine::SGMaterialData, blendmode) == 40, "offsetof NRadEngine::SGMaterialData::blendmode");
static_assert(offsetof(::NRadEngine::SGMaterialData, mattype) == 42, "offsetof NRadEngine::SGMaterialData::mattype");
static_assert(offsetof(::NRadEngine::SGMaterialData, flags) == 44, "offsetof NRadEngine::SGMaterialData::flags");
static_assert(offsetof(::NRadEngine::SGMaterialData, shadowfadedist) == 48, "offsetof NRadEngine::SGMaterialData::shadowfadedist");
static_assert(offsetof(::NRadEngine::SGMaterialData, _pad) == 52, "offsetof NRadEngine::SGMaterialData::_pad");
static_assert(offsetof(::NRadEngine::SGMaterialData, materialprops) == 56, "offsetof NRadEngine::SGMaterialData::materialprops");
static_assert(offsetof(::NRadEngine::SGMaterialData, materialpropoffsets) == 112, "offsetof NRadEngine::SGMaterialData::materialpropoffsets");
static_assert(offsetof(::NRadEngine::SGMaterialData, uvsets) == 176, "offsetof NRadEngine::SGMaterialData::uvsets");
static_assert(offsetof(::NRadEngine::SGMaterialData, permutations) == 232, "offsetof NRadEngine::SGMaterialData::permutations");
static_assert(offsetof(::NRadEngine::SGMaterialData, auxillaryinputs) == 296, "offsetof NRadEngine::SGMaterialData::auxillaryinputs");
namespace NRadEngine {
struct SShaderInputInfo {
public:
    ::NRadEngine::CSymbol64 inputname;
    unsigned int layer;
    float uscale;
    float vscale;
    unsigned short engineresource;
    unsigned short type;
    SShaderInputInfo();
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SShaderInputInfo) == 24, "sizeof NRadEngine::SShaderInputInfo");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, inputname) == 0, "offsetof NRadEngine::SShaderInputInfo::inputname");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, layer) == 8, "offsetof NRadEngine::SShaderInputInfo::layer");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, uscale) == 12, "offsetof NRadEngine::SShaderInputInfo::uscale");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, vscale) == 16, "offsetof NRadEngine::SShaderInputInfo::vscale");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, engineresource) == 20, "offsetof NRadEngine::SShaderInputInfo::engineresource");
static_assert(offsetof(::NRadEngine::SShaderInputInfo, type) == 22, "offsetof NRadEngine::SShaderInputInfo::type");
namespace NRadEngine {
struct SShaderInputData {
    static const char * kResourceTypeNames[12];
    ::NRadEngine::CSymbol64 inputname;
    ::NRadEngine::CSymbol64 textureassetid;
    unsigned short type;
    unsigned short layer;
    unsigned short engineresource;
    unsigned short slot;
    float uscale;
    float vscale;
    SShaderInputData();
    unsigned int IsTextureResourceType() const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SShaderInputData) == 32, "sizeof NRadEngine::SShaderInputData");
static_assert(offsetof(::NRadEngine::SShaderInputData, inputname) == 0, "offsetof NRadEngine::SShaderInputData::inputname");
static_assert(offsetof(::NRadEngine::SShaderInputData, textureassetid) == 8, "offsetof NRadEngine::SShaderInputData::textureassetid");
static_assert(offsetof(::NRadEngine::SShaderInputData, type) == 16, "offsetof NRadEngine::SShaderInputData::type");
static_assert(offsetof(::NRadEngine::SShaderInputData, layer) == 18, "offsetof NRadEngine::SShaderInputData::layer");
static_assert(offsetof(::NRadEngine::SShaderInputData, engineresource) == 20, "offsetof NRadEngine::SShaderInputData::engineresource");
static_assert(offsetof(::NRadEngine::SShaderInputData, slot) == 22, "offsetof NRadEngine::SShaderInputData::slot");
static_assert(offsetof(::NRadEngine::SShaderInputData, uscale) == 24, "offsetof NRadEngine::SShaderInputData::uscale");
static_assert(offsetof(::NRadEngine::SShaderInputData, vscale) == 28, "offsetof NRadEngine::SShaderInputData::vscale");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SGMaterialData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(materialfx);
    RAD_INSPECT(bakecolor);
    RAD_INSPECT(bakeemissivecolor);
    RAD_INSPECT(blendmode);
    RAD_INSPECT(mattype);
    RAD_INSPECT(flags);
    RAD_INSPECT(shadowfadedist);
    RAD_INSPECT(_pad);
    RAD_INSPECT_TABLE(materialprops, "materialprops");
    RAD_INSPECT(materialpropoffsets);
    RAD_INSPECT_TABLE(uvsets, "uvsets");
    RAD_INSPECT(permutations);
    RAD_INSPECT_TABLE(auxillaryinputs, "auxillaryinputs");
    return 0;
}
}
namespace NRadEngine {
template <class I> int SShaderInputInfo::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(inputname);
    RAD_INSPECT(layer);
    RAD_INSPECT(uscale);
    RAD_INSPECT(vscale);
    RAD_INSPECT(engineresource);
    RAD_INSPECT(type);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SShaderInputData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(inputname);
    RAD_INSPECT(textureassetid);
    RAD_INSPECT(type);
    RAD_INSPECT(layer);
    RAD_INSPECT(engineresource);
    RAD_INSPECT(slot);
    RAD_INSPECT(uscale);
    RAD_INSPECT(vscale);
    return 0;
}
}

inline unsigned int NRadEngine::SShaderInputData::IsTextureResourceType() const { return type < 9; }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SShaderInputData::SShaderInputData() : inputname(::NRadEngine::CSymbol64((__int64)-1)), textureassetid(::NRadEngine::CSymbol64((__int64)-1)), type(2), layer(0), engineresource(0), slot(0xffff), uscale(1.0f), vscale(1.0f) {}
