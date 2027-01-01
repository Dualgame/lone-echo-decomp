#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgshader.h"
#include <stddef.h>
namespace NRadEngine { struct SSamplerData; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CGShaderSetData; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGShaderProgram; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { struct SShaderInputData; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct mmhash128; }
namespace NRadEngine {
struct SSamplerData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int wraps;
    unsigned int wrapt;
    unsigned int wrapr;
    unsigned char minlod;
    unsigned char maxlod;
    unsigned char maxaniso;
    unsigned char enginesampler;
    float bias;
    unsigned char minfilter;
    unsigned char maxfilter;
    unsigned char filtermips;
    unsigned char slot;
    SSamplerData();
    unsigned int operator==(const ::NRadEngine::SSamplerData &) const;
    int Serialize(::NRadEngine::CSerializer &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SSamplerData) == 32, "sizeof NRadEngine::SSamplerData");
static_assert(offsetof(::NRadEngine::SSamplerData, name) == 0, "offsetof NRadEngine::SSamplerData::name");
static_assert(offsetof(::NRadEngine::SSamplerData, wraps) == 8, "offsetof NRadEngine::SSamplerData::wraps");
static_assert(offsetof(::NRadEngine::SSamplerData, wrapt) == 12, "offsetof NRadEngine::SSamplerData::wrapt");
static_assert(offsetof(::NRadEngine::SSamplerData, wrapr) == 16, "offsetof NRadEngine::SSamplerData::wrapr");
static_assert(offsetof(::NRadEngine::SSamplerData, minlod) == 20, "offsetof NRadEngine::SSamplerData::minlod");
static_assert(offsetof(::NRadEngine::SSamplerData, maxlod) == 21, "offsetof NRadEngine::SSamplerData::maxlod");
static_assert(offsetof(::NRadEngine::SSamplerData, maxaniso) == 22, "offsetof NRadEngine::SSamplerData::maxaniso");
static_assert(offsetof(::NRadEngine::SSamplerData, enginesampler) == 23, "offsetof NRadEngine::SSamplerData::enginesampler");
static_assert(offsetof(::NRadEngine::SSamplerData, bias) == 24, "offsetof NRadEngine::SSamplerData::bias");
static_assert(offsetof(::NRadEngine::SSamplerData, minfilter) == 28, "offsetof NRadEngine::SSamplerData::minfilter");
static_assert(offsetof(::NRadEngine::SSamplerData, maxfilter) == 29, "offsetof NRadEngine::SSamplerData::maxfilter");
static_assert(offsetof(::NRadEngine::SSamplerData, filtermips) == 30, "offsetof NRadEngine::SSamplerData::filtermips");
static_assert(offsetof(::NRadEngine::SSamplerData, slot) == 31, "offsetof NRadEngine::SSamplerData::slot");
namespace NRadEngine {
class CGShaderSet {
public:
    ::NRadEngine::CGShaderProgram shaders[5];
    ::NRadEngine::CGShaderSetData * data;
    CGShaderSet();
    ~CGShaderSet()
    {
    }
    int Initialize(::NRadEngine::CStream &, ::NRadEngine::CStream &, ::NRadEngine::CAllocator &);
    int Shutdown(::NRadEngine::CAllocator &);
    const ::NRadEngine::CGShaderProgram & Shader(::NRadEngine::EShaderType) const;
    const ::NRadEngine::CTable<::NRadEngine::SShaderInputData> & ShaderInputs(::NRadEngine::EShaderType) const;
    const ::NRadEngine::CTable<::NRadEngine::SSamplerData> & Samplers(::NRadEngine::EShaderType) const;
    const ::NRadEngine::CGVertexFormat & InputFormat() const;
    ::NRadEngine::CSymbol64 MaterialAssetID() const;
    unsigned int Permutation() const;
    ::NRadEngine::CSymbol64 PermutationID() const;
    unsigned int TessellationEnabled() const;
    unsigned int GSEnabled() const;
    unsigned int SRTShader() const;
    ::NRadEngine::mmhash128 CodeHash() const;
    unsigned int ByteCodeHash(::NRadEngine::EShaderType) const;
    ::NRadEngine::CGShaderSetData & Data();
};
}
static_assert(sizeof(::NRadEngine::CGShaderSet) == 408, "sizeof NRadEngine::CGShaderSet");
static_assert(offsetof(::NRadEngine::CGShaderSet, shaders) == 0, "offsetof NRadEngine::CGShaderSet::shaders");
static_assert(offsetof(::NRadEngine::CGShaderSet, data) == 400, "offsetof NRadEngine::CGShaderSet::data");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SSamplerData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(wraps);
    RAD_INSPECT(wrapt);
    RAD_INSPECT(wrapr);
    RAD_INSPECT(minlod);
    RAD_INSPECT(maxlod);
    RAD_INSPECT(maxaniso);
    RAD_INSPECT(enginesampler);
    RAD_INSPECT(bias);
    RAD_INSPECT(minfilter);
    RAD_INSPECT(maxfilter);
    RAD_INSPECT(filtermips);
    RAD_INSPECT(slot);
    return 0;
}
}

#include "engine/libs/gs/data/cgshadersetdata.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
inline const ::NRadEngine::CGShaderProgram & NRadEngine::CGShaderSet::Shader(::NRadEngine::EShaderType type) const { return shaders[type]; }
inline const ::NRadEngine::CTable<::NRadEngine::SShaderInputData> & NRadEngine::CGShaderSet::ShaderInputs(::NRadEngine::EShaderType type) const { return data->inputs[type]; }
inline const ::NRadEngine::CTable<::NRadEngine::SSamplerData> & NRadEngine::CGShaderSet::Samplers(::NRadEngine::EShaderType type) const { return data->samplers[type]; }
inline ::NRadEngine::CSymbol64 NRadEngine::CGShaderSet::PermutationID() const { RAD_ASSERT(data != 0); return data->assetid; }

inline unsigned int NRadEngine::CGShaderSet::Permutation() const { RAD_ASSERT(data != 0); return data->permutationkey; }

inline NRadEngine::CGShaderSet::CGShaderSet() : data(nullptr) {}

namespace NRadEngine {
}
