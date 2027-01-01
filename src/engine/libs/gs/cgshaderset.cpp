#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgstatecache_win7.h"
#include "gs/data/cgshadersetdata.h"
#include "essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
namespace NRadEngine {
int CGShaderSet::Initialize(CStream &stream, CStream &gpustream, CAllocator &allocator)
{
    CBinaryStreamInspectorAttach attach(stream);
    RAD_RETURN_ON_ERROR(attach.Fixup(data));
    char *gpumem = NULL;
    RAD_RETURN_ON_ERROR(gpustream.Attach(gpumem, data->gpumemsize));
    CGStateCache *statecache = CGlobal<CGStateCache>::Instance();
    for (unsigned __int64 i = 0; i < 5; ++i) {
        if (data->bytecodesizes[i] == 0)
            continue;
        const unsigned int headersz = (unsigned int)data->headers[i].Size();
        void *bytecode = gpumem + data->bytecodeoffsets[i];
        const unsigned int bytecodesize = data->bytecodesizes[i];
        RAD_RETURN_ON_ERROR(shaders[i].Initialize(statecache, (EShaderType)i, data->headers[i].Get(), headersz,
                bytecode, bytecodesize, data->shadertypes[i], data->permutationkey, data->assetid, data->hashes[i],
                data->inputfmt, data->rootsignaturehash, data->psusagetable));
    }
    return 0;
}
}

namespace NRadEngine {
int CGShaderSet::Shutdown(CAllocator &allocator)
{
    CGStateCache *statecache = CGlobal<CGStateCache>::Instance();
    for (unsigned __int64 i = 0; i < 5; ++i)
        shaders[i].Shutdown(statecache, data->assetid);
    data = 0;
    return 0;
}
}
