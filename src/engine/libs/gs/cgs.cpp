#include "engine/libs/presence/cpresence.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/gs/cgmaterialresource.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/gs/data/cgvisibilitydata.h"
#include "engine/libs/gs/data/cgtexturestreamingdata.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "presence/cpresence.h"
#include "presence/cpresencefactory.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include <new>
#include "gs/cgs.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "gs/cgmaterialresource.h"
#include "gs/cgtextureresource.h"
#include "gs/cgshadersetresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgsceneresource.h"
#include "presence/cfactoryinstaller.h"
#include "gs/gstypes.h"
#include "essentials/callocator.h"
#include "gs/cgreflectionproberesource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgpuparticleeffectresource.h"
#include "gs/cgdynamicinstanceresource.h"
#include "gs/cglightmapresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgvisibilityresource.h"
#include "archive/carchive.h"
#include "io/cfiletypes.h"
#include "threading/cdeferredmethodqueue.h"
#pragma warning(disable: 4100 4189 4244 4800 4661)
#include "engine/libs/essentials/csymbol64.h"
#include "gs/cgstaticinstanceresource.h"
#include "gs/cgspriterenderer.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cglensflareresource.h"
#include "gs/cgmaterialfxresource.h"
#include "gs/cgparticlegraphresource.h"
#include "gs/cgbufferpool.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgrawinterface.h"
namespace NRadEngine {
CFixedStringT<128> CGS::adapternames[10];
CFixedStringT<128> CGS::displaynames[16];
}

namespace NRadEngine {
SGThreadContext CGS::mainthreadcontext;
static CFactoryInstaller<CGTextureResource, CFactory> *textureresource;
static CFactoryInstaller<CGSceneResource, CFactory> *sceneresource;
static CFactoryInstaller<CGParticleGraphResource, CFactory> *particlegraphresource;
static CFactoryInstaller<CGPUParticleEffectResource, CFactory> *gpupsysresource;
static CFactoryInstaller<CGMaterialResource, CFactory> *materialresource;
static CFactoryInstaller<CGMeshListResource, CFactory> *meshlistresource;
static CFactoryInstaller<CGVisibilityResource, CFactory> *visresource;
static CFactoryInstaller<CGReflectionProbeResource, CFactory> *reflectresource;
static CFactoryInstaller<CGTextureStreamingResource, CFactory> *tsresource;
static CFactoryInstaller<CGFSEffectsResource, CFactory> *fseffectsresource;
static CFactoryInstaller<CGLensFlareResource, CFactory> *lensflareresource;
static CFactoryInstaller<CGMaterialFXResource, CFactory> *matfxresource;
static CFactoryInstaller<CGShaderSetResource, CFactory> *shadersetresource;
static CFactoryInstaller<CGStaticInstanceResource, CFactory> *staticinstanceresource;
static CFactoryInstaller<CGDynamicInstanceResource, CFactory> *dynamicinstanceresource;
static CFactoryInstaller<CGLightMapResource, CFactory> *lightmapresource;
static CFactoryInstaller<CGStandaloneShaderResource, CFactory> *shaderresource;
}

namespace NRadEngine {
int CGS::InitCommon()
{
    CAllocator &gpustack = CMemoryContext::GpuStack();
    CAllocator &system = CMemoryContext::System();
    CSystemAllocatorSelect sel_;
    RAD_RETURN_ON_ERROR(CGRawInterface::Initialize());
    CGlobal<CGSpriteRenderer> spriterenderer(RAD_NEW_IN_(system, CGSpriteRenderer));
    spriterenderer->Initialize();
    CGlobal<CGEngineUniforms<SGPerFrameUniforms>> frameuniforms(RAD_NEW_IN_(system, CGEngineUniforms<SGPerFrameUniforms>)());
    frameuniforms->Initialize(gpustack, (EBufferLifetime)0);
    bonecachepool = RAD_NEW_IN_(system, CGBufferPool);
    bonecacheprevpool = RAD_NEW_IN_(system, CGBufferPool);
    bonecachevect = RAD_NEW_IN_(system, CGBufferPool);
    const unsigned __int64 numbones = kBoneCacheMemory / kBoneSize;
    bonecachepool->Initialize(kBoneCurrSize, numbones, "Bone Cache Pool");
    bonecacheprevpool->Initialize(kBonePrevSize, numbones, "Bone Cache Pool Previous");
    bonecachevect->Initialize(kBoneVectSize, numbones, "Bone Cache Pool Vector");
    deferredqueue = RAD_NEW_IN_(system, CDeferredMethodQueue);
    deferredqueue->Initialize(256, 32768, CMemoryContext::Current());
    initialized = 1;
    return 0;
}
}

namespace NRadEngine {
int CGS::ShutdownCommon()
{
    CAllocator &system = CMemoryContext::System();
    CSystemAllocatorSelect sel_;
    ShutdownDisplayModes();
    {
        CGlobal<CGSpriteRenderer> spriterenderer(0);
        if (CGlobal<CGSpriteRenderer>::Instance()) {
            spriterenderer->Shutdown();
            RAD_DELETE_IN_(system, CGlobal<CGSpriteRenderer>::Instance());
            CGlobal<CGSpriteRenderer>::UnselectInstance();
        }
        CGlobal<CGEngineUniforms<SGPerFrameUniforms>> frameuniforms(0);
        if (CGlobal<CGEngineUniforms<SGPerFrameUniforms>>::Instance()) {
            frameuniforms->Shutdown();
            RAD_DELETE_IN_(system, CGlobal<CGEngineUniforms<SGPerFrameUniforms>>::Instance());
            CGlobal<CGEngineUniforms<SGPerFrameUniforms>>::UnselectInstance();
        }
    }
    if (bonecachepool)
        bonecachepool->Shutdown();
    if (bonecachevect)
        bonecachevect->Shutdown();
    if (bonecacheprevpool)
        bonecacheprevpool->Shutdown();
    RAD_DELETE_IN_(system, bonecachepool);
    RAD_DELETE_IN_(system, bonecachevect);
    RAD_DELETE_IN_(system, bonecacheprevpool);
    if (deferredqueue)
        deferredqueue->Shutdown();
    RAD_DELETE_IN_(system, deferredqueue);
    RAD_RETURN_ON_ERROR(CGRawInterface::Shutdown());
    initialized = 0;
    return 0;
}
}

namespace NRadEngine {
void CGS::InstallFactories()
{
    if (sceneresource)
        return;
    textureresource = new (CMemoryContext::Current().Alloc(sizeof(*textureresource))) CFactoryInstaller<CGTextureResource, CFactory>;
    sceneresource = new (CMemoryContext::Current().Alloc(sizeof(*sceneresource))) CFactoryInstaller<CGSceneResource, CFactory>;
    particlegraphresource = new (CMemoryContext::Current().Alloc(sizeof(*particlegraphresource))) CFactoryInstaller<CGParticleGraphResource, CFactory>;
    gpupsysresource = new (CMemoryContext::Current().Alloc(sizeof(*gpupsysresource))) CFactoryInstaller<CGPUParticleEffectResource, CFactory>;
    materialresource = new (CMemoryContext::Current().Alloc(sizeof(*materialresource))) CFactoryInstaller<CGMaterialResource, CFactory>;
    meshlistresource = new (CMemoryContext::Current().Alloc(sizeof(*meshlistresource))) CFactoryInstaller<CGMeshListResource, CFactory>;
    visresource = new (CMemoryContext::Current().Alloc(sizeof(*visresource))) CFactoryInstaller<CGVisibilityResource, CFactory>;
    reflectresource = new (CMemoryContext::Current().Alloc(sizeof(*reflectresource))) CFactoryInstaller<CGReflectionProbeResource, CFactory>;
    tsresource = new (CMemoryContext::Current().Alloc(sizeof(*tsresource))) CFactoryInstaller<CGTextureStreamingResource, CFactory>;
    fseffectsresource = new (CMemoryContext::Current().Alloc(sizeof(*fseffectsresource))) CFactoryInstaller<CGFSEffectsResource, CFactory>;
    lensflareresource = new (CMemoryContext::Current().Alloc(sizeof(*lensflareresource))) CFactoryInstaller<CGLensFlareResource, CFactory>;
    matfxresource = new (CMemoryContext::Current().Alloc(sizeof(*matfxresource))) CFactoryInstaller<CGMaterialFXResource, CFactory>;
    shadersetresource = new (CMemoryContext::Current().Alloc(sizeof(*shadersetresource))) CFactoryInstaller<CGShaderSetResource, CFactory>;
    staticinstanceresource = new (CMemoryContext::Current().Alloc(sizeof(*staticinstanceresource))) CFactoryInstaller<CGStaticInstanceResource, CFactory>;
    dynamicinstanceresource = new (CMemoryContext::Current().Alloc(sizeof(*dynamicinstanceresource))) CFactoryInstaller<CGDynamicInstanceResource, CFactory>;
    lightmapresource = new (CMemoryContext::Current().Alloc(sizeof(*lightmapresource))) CFactoryInstaller<CGLightMapResource, CFactory>;
    shaderresource = new (CMemoryContext::Current().Alloc(sizeof(*shaderresource))) CFactoryInstaller<CGStandaloneShaderResource, CFactory>;
    CGTextureResource::RegisterResourceType();
    CGMaterialResource::RegisterResourceType();
    CGLensFlareResource::RegisterResourceType();
    CGMaterialFXResource::RegisterResourceType();
    CGParticleGraphResource::RegisterResourceType();
    CGPUParticleEffectResource::RegisterResourceType();
    CGSceneResource::RegisterResourceType();
    CGFSEffectsResource::RegisterResourceType();
    CGMeshListResource::RegisterResourceType();
    CGVisibilityResource::RegisterResourceType();
    CGReflectionProbeResource::RegisterResourceType();
    CGTextureStreamingResource::RegisterResourceType();
    CGShaderSetResource::RegisterResourceType();
    CGStaticInstanceResource::RegisterResourceType();
    CGDynamicInstanceResource::RegisterResourceType();
    CGLightMapResource::RegisterResourceType();
    CGStandaloneShaderResource::RegisterResourceType();
    CResource::RegisterProxyResourceType(RAD_SYM("TexturePackfile"), (EAssetSubType)0, 0x529fe0c2);
    CResource::RegisterProxyResourceType(RAD_SYM("RawTexturePackfile"), (EAssetSubType)0, 0x10b7f3009);
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(RAD_SYM("DataHash"), (EAssetSubType)0));
}
}

namespace NRadEngine {
void CGS::InstallFactoriesHeadless()
{
    if (sceneresource)
        return;
    sceneresource = new (CMemoryContext::Current().Alloc(sizeof(*sceneresource))) CFactoryInstaller<CGSceneResource, CFactory>;
    materialresource = new (CMemoryContext::Current().Alloc(sizeof(*materialresource))) CFactoryInstaller<CGMaterialResource, CFactory>;
    matfxresource = new (CMemoryContext::Current().Alloc(sizeof(*matfxresource))) CFactoryInstaller<CGMaterialFXResource, CFactory>;
    CGSceneResource::RegisterResourceType();
    CGMaterialResource::RegisterResourceType();
    CGMaterialFXResource::RegisterResourceType();
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGTextureResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGLensFlareResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGParticleGraphResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGPUParticleEffectResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGFSEffectsResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGMeshListResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGVisibilityResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGReflectionProbeResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGTextureStreamingResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGShaderSetResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGStaticInstanceResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGDynamicInstanceResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGLightMapResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(CGStandaloneShaderResource::Identity_(), (EAssetSubType)0));
    CArchive::IgnoreAssetType(CResource::ComputeAssetType(RAD_SYM("DataHash"), (EAssetSubType)0));
}
}

namespace NRadEngine {
void CGS::UninstallFactories()
{
    CResource::UnregisterProxyResourceType(RAD_SYM("RawTexturePackfile"), (EAssetSubType)0);
    CResource::UnregisterProxyResourceType(RAD_SYM("TexturePackfile"), (EAssetSubType)0);
    CGlobal<CFileTypes> filetypes(0);
    if (sceneresource) {
        filetypes->UnregisterType(CGSceneResource::Identity_());
        RAD_DELETE(sceneresource);
        sceneresource = nullptr;
    }
    if (materialresource) {
        filetypes->UnregisterType(CGMaterialResource::Identity_());
        RAD_DELETE(materialresource);
        materialresource = nullptr;
    }
    if (textureresource) {
        filetypes->UnregisterType(CGTextureResource::Identity_());
        RAD_DELETE(textureresource);
        textureresource = nullptr;
    }
    if (gpupsysresource) {
        filetypes->UnregisterType(CGPUParticleEffectResource::Identity_());
        RAD_DELETE(gpupsysresource);
        gpupsysresource = nullptr;
    }
    if (meshlistresource) {
        filetypes->UnregisterType(CGMeshListResource::Identity_());
        RAD_DELETE(meshlistresource);
        meshlistresource = nullptr;
    }
    if (reflectresource) {
        filetypes->UnregisterType(CGReflectionProbeResource::Identity_());
        RAD_DELETE(reflectresource);
        reflectresource = nullptr;
    }
    if (visresource) {
        filetypes->UnregisterType(CGVisibilityResource::Identity_());
        RAD_DELETE(visresource);
        visresource = nullptr;
    }
    if (tsresource) {
        filetypes->UnregisterType(CGTextureStreamingResource::Identity_());
        RAD_DELETE(tsresource);
        tsresource = nullptr;
    }
    if (fseffectsresource) {
        filetypes->UnregisterType(CGFSEffectsResource::Identity_());
        RAD_DELETE(fseffectsresource);
        fseffectsresource = nullptr;
    }
    if (lensflareresource) {
        filetypes->UnregisterType(CGLensFlareResource::Identity_());
        RAD_DELETE(lensflareresource);
        lensflareresource = nullptr;
    }
    if (matfxresource) {
        filetypes->UnregisterType(CGMaterialFXResource::Identity_());
        RAD_DELETE(matfxresource);
        matfxresource = nullptr;
    }
    if (shadersetresource) {
        filetypes->UnregisterType(CGShaderSetResource::Identity_());
        RAD_DELETE(shadersetresource);
        shadersetresource = nullptr;
    }
    if (staticinstanceresource) {
        filetypes->UnregisterType(CGStaticInstanceResource::Identity_());
        RAD_DELETE(staticinstanceresource);
        staticinstanceresource = nullptr;
    }
    if (dynamicinstanceresource) {
        filetypes->UnregisterType(CGDynamicInstanceResource::Identity_());
        RAD_DELETE(dynamicinstanceresource);
        dynamicinstanceresource = nullptr;
    }
    if (lightmapresource) {
        filetypes->UnregisterType(CGLightMapResource::Identity_());
        RAD_DELETE(lightmapresource);
        lightmapresource = nullptr;
    }
    if (particlegraphresource) {
        filetypes->UnregisterType(CGParticleGraphResource::Identity_());
        RAD_DELETE(particlegraphresource);
        particlegraphresource = nullptr;
    }
    if (shaderresource) {
        filetypes->UnregisterType(CGStandaloneShaderResource::Identity_());
        RAD_DELETE(shaderresource);
        shaderresource = nullptr;
    }
}
}

namespace NRadEngine {
void CGS::InitializeDisplayModes(const SGDisplayMode *modes, unsigned __int64 nummodes, const SGDisplayModeRange *ranges, unsigned __int64 numranges)
{
    CSystemAllocatorSelect sel_;
    ShutdownDisplayModes();
    displaymodes = RAD_NEW_ARRAY(SGDisplayMode, nummodes);
    displaymoderanges = RAD_NEW_ARRAY(SGDisplayModeRange, numranges);
    displaycount = numranges;
    CMemory::Copy(displaymodes, modes, nummodes * sizeof(SGDisplayMode));
    CMemory::Copy(displaymoderanges, ranges, numranges * sizeof(SGDisplayModeRange));
}
}

namespace NRadEngine {
void CGS::ShutdownDisplayModes() {
    CSystemAllocatorSelect sel;
    if (displaymodes) {
        CAllocator *const previous = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(CMemory::DestructArray(displaymodes));
        CMemoryContext::SetCurrent(previous);
        displaymodes = 0;
    }
    if (displaymoderanges) {
        CAllocator *const previous = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(CMemory::DestructArray(displaymoderanges));
        CMemoryContext::SetCurrent(previous);
        displaymoderanges = 0;
    }
    displaycount = 0;
}
}

namespace NRadEngine {
unsigned __int64 CGS::currframe;
unsigned int CGS::initialized;
::NRadEngine::SGDisplayMode * CGS::displaymodes;
::NRadEngine::SGDisplayModeRange * CGS::displaymoderanges;
unsigned __int64 CGS::displaycount;
unsigned __int64 CGS::adaptercount;
::NRadEngine::CGBufferPool * CGS::bonecachepool;
::NRadEngine::CGBufferPool * CGS::bonecacheprevpool;
::NRadEngine::CGBufferPool * CGS::bonecachevect;
::NRadEngine::CDeferredMethodQueue * CGS::deferredqueue;
}

namespace NRadEngine {
void CGS::SetInvokeImmediate()
{
    if (deferredqueue) deferredqueue->SetInvokeImmediate();
}
}

namespace NRadEngine {
void CGS::ClearInvokeImmediate()
{
    if (deferredqueue) deferredqueue->ClearInvokeImmediate();
}
}

namespace NRadEngine {
void CGS::FlushDeferred()
{
    if (deferredqueue) deferredqueue->InvokeMethods();
}
}

namespace NRadEngine {
void CGS::LockBoneCaches()
{
    if (bonecachepool)
        bonecachepool->Lock();
    if (bonecacheprevpool)
        bonecacheprevpool->Lock();
    if (bonecachevect)
        bonecachevect->Lock();
}
}

namespace NRadEngine {
void CGS::UnlockBoneCaches()
{
    if (bonecachepool)
        bonecachepool->Unlock();
    if (bonecacheprevpool)
        bonecacheprevpool->Unlock();
    if (bonecachevect)
        bonecachevect->Unlock();
}
}

unsigned int NRadEngine::CGS::NeoMode() { return 0; }

namespace NRadEngine {
CGBufferPool &CGS::GetBoneCachePool()
{
    return *bonecachepool;
}
}

namespace NRadEngine {
CGBufferPool &CGS::GetBonePrevCachePool()
{
    return *bonecacheprevpool;
}
}

namespace NRadEngine {
CGBufferPool &CGS::GetBoneVecCachePool()
{
    return *bonecachevect;
}
}

namespace NRadEngine {
unsigned __int64 CGS::DisplayCount()
{
    return displaycount;
}
}

namespace NRadEngine {
inline unsigned __int64 CGS::GetDisplayModes(unsigned __int64 displayidx, const SGDisplayMode *&modes) {
    if (displayidx < displaycount) {
        modes = displaymodes + displaymoderanges[displayidx].first;
        return displaymoderanges[displayidx].count;
    } else {
        modes = 0;
        return 0;
    }
}
}

namespace NRadEngine {
SGDisplayMode CGS::GetBestDisplayMode(unsigned __int64 displayindex) {
    const SGDisplayMode *resm = 0;
    const unsigned __int64 resn = GetDisplayModes(displayindex, resm);
    SGDisplayMode result;
    if (resn > 0) result = resm[resn - 1];
    return result;
}
}

namespace NRadEngine {
SGDisplayMode CGS::GetInitialGuessDisplayMode(unsigned __int64 displayidx, unsigned __int64 *modeidx) {
    const SGDisplayMode *modes = 0;
    const unsigned __int64 nummodes = GetDisplayModes(displayidx, modes);
    SGDisplayMode result;
    if (nummodes > 0) {
        result = modes[nummodes - 1];
        for (unsigned __int64 i = nummodes - 1; i > 0;) {
            --i;
            const SGDisplayMode mode = modes[i];
            if (mode.width == 1920 && mode.height == 1080) {
                result = mode;
                if (modeidx)
                    *modeidx = i;
                break;
            }
        }
    }
    return result;
}
}
namespace NRadEngine {
SGThreadContext &CGS::MainThreadContext()
{
    return mainthreadcontext;
}
}

namespace NRadEngine {
SGThreadContext &CGS::MainThreadContextNoLock() { return mainthreadcontext; }
}
namespace NRadEngine {
void CGS::UnlockMainThreadContext() {}
}
namespace NRadEngine {
void CGS::LockMainThreadContext() {}
}

namespace NRadEngine {
unsigned __int64 CGS::desktopmodeidx = 0xffffffffffffffffULL;
}
