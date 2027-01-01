#include "gs/cgdynamicinstanceresource.h"
#include "error/errormacros.h"
#include "gs/cgdynamicinstanceinstance.h"
#include "resource/cresourceinstance.h"
#include "gs/cgmaterial.h"
#include "gs/cgshadersetresource.h"

namespace NRadEngine {
int CGDynamicInstanceInstance::Load(CSymbol64 id, unsigned int flags)
{
    RAD_RETURN_ON_ERROR(LoadResource<CGDynamicInstanceResource>(id, nullptr));
    const CTable<CSymbol64> &materialids = Resource()->data.materials;
    const unsigned __int64 nummats = materialids.Used();
    materials.Grow((const CGMaterial *)0, nummats);
    for (unsigned __int64 i = 0; i < nummats; ++i)
        RAD_RETURN_ON_ERROR(materials[i].Load(materialids[i], 1));
    const CTable<CSymbol64> &shadersetids = Resource()->data.shadersets;
    const unsigned __int64 numsets = shadersetids.Used();
    shadersets.Grow((const CGShaderSetInstance *)0, numsets);
    for (unsigned __int64 i = 0; i < numsets; ++i)
        RAD_RETURN_ON_ERROR(shadersets[i].Load(shadersetids[i], 1));
    const CSymbol64 lightmapsid = Resource()->data.lightmapsid;
    if (lightmapsid != kEmptySymbol)
        RAD_RETURN_ON_ERROR(lightmapresource.Load(lightmapsid, 1));
    RAD_RETURN_ON_ERROR(tsresource.LoadAndInit(id, 0));
    return CResourceInstance::Load(id, flags);
}
}

namespace NRadEngine {
int CGDynamicInstanceInstance::Unload(unsigned int recursiveunload)
{
    for (unsigned __int64 i = 0; i < materials.Used(); ++i)
        RAD_RETURN_ON_ERROR(materials[i].Unload(1));
    materials.Reset();
    for (unsigned __int64 i = 0; i < shadersets.Used(); ++i)
        RAD_RETURN_ON_ERROR(shadersets[i].Unload(1));
    shadersets.Reset();
    if (lightmapresource.Loaded())
        RAD_RETURN_ON_ERROR(lightmapresource.Unload(1));
    RAD_RETURN_ON_ERROR(tsresource.UnloadAndShutdown());
    return CResourceInstance::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CGDynamicInstanceInstance::Initialize()
{
    for (unsigned __int64 i = 0; i < materials.Count(); ++i)
        RAD_RETURN_ON_ERROR(materials[i].Initialize());
    for (unsigned __int64 i = 0; i < shadersets.Count(); ++i)
        RAD_RETURN_ON_ERROR(shadersets[i].Initialize());
    if (lightmapresource.Loaded())
    {
        RAD_RETURN_ON_ERROR(lightmapresource.Initialize());
        RAD_RETURN_ON_ERROR(lightmaps.Initialize(lightmapresource->Data()));
    }
    RAD_RETURN_ON_ERROR(texstreaming.Initialize(tsresource.Resource(), maxstreamingsamples, 0.0f));
    RAD_RETURN_ON_ERROR(CResourceInstance::Initialize());
    return 0;
}
}

namespace NRadEngine {
int CGDynamicInstanceInstance::Shutdown()
{
    for (unsigned __int64 i = 0; i < materials.Used(); ++i)
        RAD_RETURN_ON_ERROR(materials[i].Shutdown());
    for (unsigned __int64 i = 0; i < shadersets.Used(); ++i)
        RAD_RETURN_ON_ERROR(shadersets[i].Shutdown());
    if (lightmapresource.Loaded()) {
        RAD_RETURN_ON_ERROR(lightmaps.Shutdown());
        RAD_RETURN_ON_ERROR(lightmapresource.Shutdown());
    }
    RAD_RETURN_ON_ERROR(texstreaming.Shutdown());
    return CResourceInstance::Shutdown();
}
}
