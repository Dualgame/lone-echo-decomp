#include "gs/cgstandaloneshader.h"
namespace NRadEngine {
void CGStandaloneShaderResource::Reset() {
    if (shaderdata) {
        shaderdata->header.Detach();
        shaderdata->semantics.Detach();
        shaderdata = 0;
    }
    bytecode.Detach();
}
}

#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
int CGStandaloneShaderResource::Load(SResourceLoadContext& context)
{
    CBinaryStreamInspectorAttach attach(context.data[0]);
    RAD_RETURN_ON_ERROR(attach.Fixup(shaderdata));
    if (shaderdata->bytecodesize > 0) {
        char* gpumem = 0;
        RAD_RETURN_ON_ERROR(context.data[1].Attach(gpumem, shaderdata->bytecodesize));
        bytecode.Attach(gpumem, shaderdata->bytecodesize);
    }
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgstandaloneshader.h"
namespace NRadEngine {
int CreateStandaloneShader(const SGStandaloneShaderData &shaderdata, const CMemBlock &bytecode, const CMemBlock *vssemantics, const char *name, SGVertexShader &shader) {
    return CGRawInterface::CreateVertexShader(shaderdata.header.Get(), shaderdata.header.Size(), bytecode.Get(), bytecode.Size(), name, shaderdata.apitype, shader);
}
}

namespace NRadEngine {
int CreateStandaloneShader(const SGStandaloneShaderData &shaderdata, const CMemBlock &bytecode, const CMemBlock *vssemantics, const char *name, SGHullShader &shader) {
    return CGRawInterface::CreateHullShader(shaderdata.header.Get(), shaderdata.header.Size(), bytecode.Get(), bytecode.Size(), name, shaderdata.apitype, shader);
}
int CreateStandaloneShader(const SGStandaloneShaderData &shaderdata, const CMemBlock &bytecode, const CMemBlock *vssemantics, const char *name, SGDomainShader &shader) {
    return CGRawInterface::CreateDomainShader(shaderdata.header.Get(), shaderdata.header.Size(), bytecode.Get(), bytecode.Size(), name, shaderdata.apitype, shader);
}
}

namespace NRadEngine {
int CreateStandaloneShader(const SGStandaloneShaderData &data, const CMemBlock &bytecode, const CMemBlock *srt, const char *name, SGPixelShader &shader)
{
    CTable<unsigned int> dummyusage;
    RAD_RETURN_ON_ERROR(CGRawInterface::CreatePixelShader(data.header.Get(), data.header.Size(), bytecode.Get(), bytecode.Size(), name, data.apitype,
        dummyusage, shader));
    return 0;
}
}

namespace NRadEngine {
int CreateStandaloneShader(const SGStandaloneShaderData &shaderdata, const CMemBlock &bytecode, const CMemBlock *vssemantics, const char *name, SGComputeShader &shader) {
    return CGRawInterface::CreateComputeShader(shaderdata.header.Get(), shaderdata.header.Size(), bytecode.Get(), bytecode.Size(), name, shaderdata.apitype, shader);
}
void DestroyStandaloneShader(SGVertexShader &shader) { CGRawInterface::DestroyVertexShader(shader); }
void DestroyStandaloneShader(SGHullShader &shader) { CGRawInterface::DestroyHullShader(shader); }
void DestroyStandaloneShader(SGDomainShader &shader) { CGRawInterface::DestroyDomainShader(shader); }
void DestroyStandaloneShader(SGPixelShader &shader) { CGRawInterface::DestroyPixelShader(shader); }
void DestroyStandaloneShader(SGComputeShader &shader) { CGRawInterface::DestroyComputeShader(shader); }
}
