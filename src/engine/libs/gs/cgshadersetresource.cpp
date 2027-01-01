#include "gs/cgshaderinput.h"
#include "gs/cgshadersetresource.h"
#include "engine/libs/numerics/srbftypes.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#include "resource/cresourceinstance.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/gs/data/sgmaterialdata.h"

namespace NRadEngine {
int CGShaderSetResource::Load(SResourceLoadContext& context) {
    RAD_RETURN_ON_ERROR(shadersetresdata.Initialize(context.data[0], context.data[1], *CMemoryContext::CurrentPtr()));
    return 0;
}
}

namespace NRadEngine {
void CGShaderSetResource::Reset()
{
    OutputError(shadersetresdata.Shutdown(*CMemoryContext::CurrentPtr()), NWriteLog::eError);
}
}

namespace NRadEngine {
int CGShaderSetInstance::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    RAD_RETURN_ON_ERROR(LoadResource<CGShaderSetResource>(assetid, nullptr));
    shaderset = &static_cast<CGShaderSetResource *>(resource)->ShaderSet();
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {
int CGShaderSetInstance::Unload(unsigned int recursiveunload)
{
    shaderset = nullptr;
    RAD_CHECK_RETURN(CResourceInstance::Unload(1));
    return 0;
}
}

namespace NRadEngine {
int CGShaderSetInstance::Initialize()
{
    RAD_ASSERT(shaderset);
    CArchive *archive = resource == nullptr ? nullptr : resource->Archive();
    CArchiveSelect select_(archive);
    for (unsigned __int64 type = 0; type < 5; type++) {
        const CTable<SShaderInputData> &srcinputs = shaderset->ShaderInputs((EShaderType)type);
        const unsigned __int64 numinputs = srcinputs.Used();
        if (!numinputs)
            continue;
        CTableXT<CGShaderInput> &inputs = shaderinputs[type];
        inputs.SetAllocator(CMemoryContext::System());
        inputs.SetExpansion(1);
        inputs.Grow(0, numinputs);
        for (unsigned __int64 i = 0; i < numinputs; i++)
            RAD_RETURN_ON_ERROR(inputs[i].Initialize(&srcinputs[i]));
    }
    RAD_RETURN_ON_ERROR(CResourceInstance::Initialize());
    return 0;
}
}

namespace NRadEngine {
int CGShaderSetInstance::Shutdown()
{
    for (unsigned __int64 type = 0; type < 5; ++type) {
        CTableXT<CGShaderInput> &inputs = shaderinputs[type];
        const unsigned __int64 numinputs = inputs.Used();
        for (unsigned __int64 i = 0; i < numinputs; ++i)
            RAD_RETURN_ON_ERROR(inputs[i].Shutdown());
        inputs.Reset();
    }
    return CResourceInstance::Shutdown();
}
}
