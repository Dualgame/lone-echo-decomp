#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "gs/cgirradiancevolumes.h"
#include "numerics/c3vector.h"
#include "numerics/c44matrix.h"
#include "gs/cgengineresources.h"
#include "gs/data/sgirradiancevolumedata.h"
#include "engine/libs/essentials/cglobal.h"
#include <float.h>
#include "numerics/cmath.h"
#include "gs/cgengineuniforms.h"

#include "gs/cgbuffer.h"
#include "gs/cgtextureresource.h"
#include "numerics/cobb.h"
#include "numerics/c33matrix.h"
#include "resource/cresourceloader.h"
#include "essentials/cmemorycontext.h"
#include "threading/cthreaddata.h"
#include "containers/cstackallocator.h"
#include "error/errormacros.h"
#include "numerics/srbftypes.h"
#include "gs/compute/cgcomputelighting.h"
#include "essentials/safecast.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CGIrradianceVolumes::kIrradianceTextureName[] = {
    RAD_SYM("k_irradiance_0"),
    RAD_SYM("k_irradiance_1"),
    RAD_SYM("k_irradiance_2"),
    RAD_SYM("k_irradiance_3"),
    RAD_SYM("k_irradiance_4"),
    RAD_SYM("k_irradiance_5"),
    RAD_SYM("k_irradiance_6"),
    RAD_SYM("k_irradiance_7"),
    RAD_SYM("k_irradiance_8"),
    RAD_SYM("k_irradiance_9"),
    RAD_SYM("k_irradiance_10"),
    RAD_SYM("k_irradiance_11"),
};
const CSymbol64 CGIrradianceVolumes::kDirLightShadowVolumeName = RAD_SYM("k_dirlight_shadow_volume");
const CSymbol64 CGIrradianceVolumes::kLightShadowVolumeName = RAD_SYM("k_light_shadow_volume");
}

namespace NRadEngine {
static C44Matrix BuildInvOBBTransform(const COBB &obb, const C44Matrix &transform)
{
    C44Matrix scale;
    scale.Scale(C3Vector(1.0f) / obb.HalfDims());
    C33Matrix rotation;
    obb.Orientation().ToRotationMatrix(rotation);
    const C44Matrix invobb = C44Matrix::InverseRotationTranslation(rotation, obb.Center());
    return transform * invobb * scale;
}
}

namespace NRadEngine {
static void CalculateVolumeDensities(const CGIrradianceVolumesData &data, CTable<float> &densities)
{
    const unsigned __int64 count = data.VolumeCount();
    densities.Grow(0.0f, count);
    for (unsigned __int64 i = 0; i < count; ++i) {
        const SGIrradianceVolumeData &volume = data.Volume(i);
        densities[i] = 1.0f / (volume.xstep * volume.ystep * volume.zstep);
    }
}
}

namespace NRadEngine {
static void PickPrimaryLight(unsigned int lightmask, const SGForwardLight *dirlights, unsigned int primarylightidx, SGForwardLight &dirlight)
{
    if (primarylightidx < 7 && (lightmask & (1 << primarylightidx)))
        dirlight = dirlights[primarylightidx];
}
}

namespace NRadEngine {
int CGIrradianceVolumes::Initialize(const CGIrradianceVolumesData &data, CTable<SGTexture> &textures, CTable<SGTexture> &dirlightshadowvolumes,
                                    CTable<SGTexture> &lightshadowvolumes, CTable<SGTexture> &diffusetextures)
{
    attacheddata = &data;
    const unsigned __int64 count = data.VolumeCount();
    irrtextures.Reserve(count);
    CAllocator &allocator = CMemoryContext::System();
    CGlobal<CGEngineResources> engineresources(0);
    const SGTexture &default3dtexture = engineresources->GetDefault3DTexture();
    unsigned __int64 textureindex = 0;
    for (unsigned __int64 i = 0; i < count; ++i) {
        irrtextures.Grow();
        irrtextures[i] = (SGIrradianceTextures *)allocator.AllocAligned(4, sizeof(SGIrradianceTextures));
        const unsigned __int64 basiscount = data.BasisCount(i);
        for (unsigned __int64 basis = 0; basis < basiscount; ++basis) {
            irrtextures[i]->irradiance[basis] = textures[textureindex];
            ++textureindex;
        }
        irrtextures[i]->dirlightshadowvolume = dirlightshadowvolumes[i];
        irrtextures[i]->lightshadowvolume = lightshadowvolumes[i];
        if (i < diffusetextures.Used())
            irrtextures[i]->diffuseirradiance = diffusetextures[i];
        else
            irrtextures[i]->diffuseirradiance = SGTexture();
        for (unsigned __int64 basis = basiscount; basis < 9; ++basis)
            irrtextures[i]->irradiance[basis] = default3dtexture;
    }
    CalculateVolumeDensities(data, volumedensities);
    if (count != 0) {
        invobbtransforms.Init(count, 0, CMemoryContext::CurrentPtr());
        invobbtransforms.GrowAll();
        UpdateOBBTransforms(C44Matrix());
        irrcbuffers.InitConstruct(count, 0, CMemoryContext::CurrentPtr());
        for (CGBuffer &buffer : irrcbuffers) {
            SGConstantBufferInit init;
            init.size = sizeof(SGIrradianceUniforms);
            init.name = "Irradiance Constant Buffer";
            init.slot = 4;
            buffer.Initialize(init, CMemoryContext::Gpu());
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CGIrradianceVolumes::Initialize(const CGIrradianceVolumesData &ivdata)
{
    RAD_RETURN_ON_ERROR(Shutdown());
    const unsigned __int64 volumecount = ivdata.VolumeCount();
    CResourceLoader *loader = CGlobal<CResourceLoader>::Instance();
    resources.Setup(CMemParmsT<unsigned __int64>(volumecount * 12, 0, CMemoryContext::CurrentPtr()));
    dirshadowresources.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));
    lightshadowresources.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));
    diffuseresources.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));

    CTable<SGTexture> textures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    CTable<SGTexture> dirshadowtextures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    CTable<SGTexture> lightshadowtextures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    CTable<SGTexture> diffusetextures(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    textures.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    dirshadowtextures.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    lightshadowtextures.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    diffusetextures.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    textures.Setup(CMemParmsT<unsigned __int64>(volumecount * 12, 0, CMemoryContext::CurrentPtr()));
    dirshadowtextures.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));
    lightshadowtextures.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));
    diffusetextures.Setup(CMemParmsT<unsigned __int64>(volumecount, 0, CMemoryContext::CurrentPtr()));

    for (unsigned __int64 volidx = 0; volidx < volumecount; ++volidx) {
        const unsigned __int64 basiscount = ivdata.BasisCount(volidx);
        for (unsigned __int64 basisidx = 0; basisidx < basiscount; ++basisidx) {
            resources.Grow();
            CGTextureResource *&textureresource = resources.GetLast();
            const CSymbol64 texturename = ivdata.BasisTextureName(volidx, basisidx);
            RAD_RETURN_ON_ERROR(loader->Load(textureresource, texturename, (CGTextureResourceInit *)nullptr));
            textures.Grow(textureresource->Texture());
        }

        dirshadowresources.Grow();
        CGTextureResource *&dirshadowresource = dirshadowresources.GetLast();
        const CSymbol64 dirshadowname = ivdata.DirShadowVolumeName(volidx);
        RAD_RETURN_ON_ERROR(loader->Load(dirshadowresource, dirshadowname, (CGTextureResourceInit *)nullptr));
        dirshadowtextures.Grow(dirshadowresource->Texture());

        lightshadowresources.Grow();
        CGTextureResource *&lightshadowresource = lightshadowresources.GetLast();
        const CSymbol64 lightshadowname = ivdata.LightShadowVolumeName(volidx);
        RAD_RETURN_ON_ERROR(loader->Load(lightshadowresource, lightshadowname, (CGTextureResourceInit *)nullptr));
        lightshadowtextures.Grow(lightshadowresource->Texture());

        if (ivdata.DiffuseTextureName(volidx) != kEmptySymbol) {
            diffuseresources.Grow();
            CGTextureResource *&diffusetextureresource = diffuseresources.GetLast();
            RAD_RETURN_ON_ERROR(loader->Load(diffusetextureresource, ivdata.DiffuseTextureName(volidx), (CGTextureResourceInit *)nullptr));
            diffusetextures.Grow(diffusetextureresource->Texture());
        }
    }

    RAD_RETURN_ON_ERROR(Initialize(ivdata, textures, dirshadowtextures, lightshadowtextures, diffusetextures));
    return 0;
}
}

namespace NRadEngine {
int CGIrradianceVolumes::Shutdown()
{
    if (!attacheddata)
        return 0;
    CResourceLoader *loader = CGlobal<CResourceLoader>::Instance();
    for (CGTextureResource *resource : resources)
        RAD_RETURN_ON_ERROR(loader->Unload(*resource));
    resources.Reset();
    for (CGTextureResource *resource : dirshadowresources)
        RAD_RETURN_ON_ERROR(loader->Unload(*resource));
    dirshadowresources.Reset();
    for (CGTextureResource *resource : lightshadowresources)
        RAD_RETURN_ON_ERROR(loader->Unload(*resource));
    lightshadowresources.Reset();
    for (CGTextureResource *resource : diffuseresources)
        RAD_RETURN_ON_ERROR(loader->Unload(*resource));
    diffuseresources.Reset();
    for (SGIrradianceTextures *textures : irrtextures)
        CMemoryContext::System().FreeAligned(textures);
    irrtextures.RemoveAll();
    for (CGBuffer &buffer : irrcbuffers) {
        buffer.Shutdown();
        CMemory::Destruct(&buffer);
    }
    irrcbuffers.Reset(0);
    volumedensities.RemoveAll();
    invobbtransforms.Reset(0);
    attacheddata = 0;
    forceirradiancerefresh = 1;
    return 0;
}
}

namespace NRadEngine {

void CGIrradianceVolumes::QueryDistance(const C3Vector &pos, float &distancesq, float &density, unsigned __int64 &volumeindex) const
{
    distancesq = FLT_MAX;
    volumeindex = -1;
    density = 0.0f;

    if (!attacheddata)
        return;

    const unsigned __int64 volumecount = attacheddata->VolumeCount();
    for (unsigned __int64 volidx = 0; volidx < volumecount; ++volidx) {
        const SGIrradianceVolumeData &volume = attacheddata->Volume(volidx);
        const float curdensity = volumedensities[volidx];
        C3Vector boxpos = pos * invobbtransforms[volidx];

        C3Vector clampedpos = boxpos;
        if (clampedpos.x < -1.0f)
            clampedpos.x = -1.0f;
        else if (clampedpos.x > 1.0f)
            clampedpos.x = 1.0f;
        if (clampedpos.y < -1.0f)
            clampedpos.y = -1.0f;
        else if (clampedpos.y > 1.0f)
            clampedpos.y = 1.0f;
        if (clampedpos.z < -1.0f)
            clampedpos.z = -1.0f;
        else if (clampedpos.z > 1.0f)
            clampedpos.z = 1.0f;

        C3Vector diff = boxpos - clampedpos;
        diff = diff * volume.obb.halfdims;
        float distsq = diff.SquaredMag();

        if (boxpos.x >= -1.0f && boxpos.y >= -1.0f && boxpos.z >= -1.0f &&
            boxpos.x <= 1.0f && boxpos.y <= 1.0f && boxpos.z <= 1.0f)
            distsq = 0.0f;

        if (distsq < distancesq) {
            distancesq = distsq;
            volumeindex = volidx;
            density = curdensity;
        } else if (CMath::FuzzyCmpEQ(distsq, distancesq, FLT_EPSILON) && curdensity > density) {
            volumeindex = volidx;
            density = curdensity;
        }
    }
}

}

namespace NRadEngine {

void CGIrradianceVolumes::GetVolumeData(unsigned __int64 volumeindex, const SGForwardLight *dirlights,
                                        unsigned int primarydirlightidx, SGIrradianceQuery &query) const
{
    const SGIrradianceVolumeData &vol = attacheddata->Volume(volumeindex);

    query.irradiancetransform = invobbtransforms[volumeindex];
    query.irradiancetextures = irrtextures[volumeindex];
    query.irradiancecbuffer = &irrcbuffers[volumeindex];
    query.basistype = vol.basistype;
    query.basiscount = kBasisCount[vol.basistype];
    query.dirlightinfluencetype = 0;

    unsigned int index;
    if (volumeindex == (unsigned __int64)-1)
        index = (unsigned int)-1;
    else
        index = (unsigned int)volumeindex;
    query.volumeindex = volumequeryoffset + index;

    if (vol.primarylighttype == 1) {
        if (vol.dirlightidx & (1 << primarydirlightidx)) {
            query.dirlightinfluencetype = 1;
            query.dirlightidx = primarydirlightidx;
            return;
        }
    } else if (vol.primarylighttype == 2) {
        query.dirlightinfluencetype = 2;
        query.dirlightidx = vol.dirlightidx;
    }
}

}

namespace NRadEngine {
void CGIrradianceVolumes::UpdateOBBTransforms(const C44Matrix &transform)
{
    if (!attacheddata)
        return;
    const unsigned __int64 count = attacheddata->VolumeCount();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const SGIrradianceVolumeData &volume = attacheddata->Volume(i);
        invobbtransforms[i] = BuildInvOBBTransform(volume.obb, transform);
    }
}
}

namespace NRadEngine {

unsigned int CGIrradianceVolumes::Query(const C3Vector &pos, SGIrradianceQuery &query) const
{
    float distancesq = FLT_MAX;
    unsigned __int64 volumeindex = -1;
    float density = 0.0f;

    QueryDistance(pos, distancesq, density, volumeindex);

    if (volumeindex == -1) {
        GetEmptyQuery(query);
        return 0;
    }

    const SGIrradianceVolumeData &vol = attacheddata->Volume(volumeindex);
    const C44Matrix &invobbtransform = invobbtransforms[volumeindex];
    query.irradiancetransform = invobbtransform;
    query.irradiancetextures = irrtextures[volumeindex];
    query.irradiancecbuffer = &irrcbuffers[volumeindex];
    query.basistype = vol.basistype;
    query.basiscount = kBasisCount[vol.basistype];
    query.dirlightinfluencetype = vol.primarylighttype;
    query.dirlightidx = vol.dirlightidx;
    query.volumeindex = volumequeryoffset + volumeindex;
    return 1;
}

}

namespace NRadEngine {

void CGIrradianceVolumes::SubmitLightVolumes(const C44Matrix &invscenetransf, const SGForwardLight *dirlights, unsigned int primarylightidx)
{
    CGlobal<CGComputeLighting> computelighting(0);
    volumequeryoffset = uint32_(computelighting->IrradianceTextures().Used());
    const unsigned __int64 volumecount = attacheddata->VolumeCount();
    for (unsigned __int64 volidx = 0; volidx < volumecount; ++volidx) {
        const SGIrradianceVolumeData &volumedata = attacheddata->Volume(volidx);
        SGIrradianceTexture lightvolume;
        RAD_ASSERT(volumedata.basistype == eSH9Basis || volumedata.basistype == eSG9Basis);
        if (volumedata.basistype == eSH9Basis)
            lightvolume.diffusetexture = &irrtextures[volidx]->irradiance[0];
        else if (volumedata.basistype == eSG9Basis)
            lightvolume.diffusetexture = &irrtextures[volidx]->diffuseirradiance;
        lightvolume.basistextures = &irrtextures[volidx]->irradiance[0];
        lightvolume.dirlightshadow = &irrtextures[volidx]->dirlightshadowvolume;
        lightvolume.lightshadow = &irrtextures[volidx]->lightshadowvolume;
        lightvolume.bakeddirlightshadow = volumedata.primarylighttype == 2 ? 1 : 0;
        lightvolume.invtransform = BuildInvOBBTransform(volumedata.obb, invscenetransf);
        lightvolume.halfdims = volumedata.obb.HalfDims();
        lightvolume.dirlight.Reset();
        if (volumedata.primarylighttype == 1) {
            PickPrimaryLight(volumedata.dirlightidx, dirlights, primarylightidx, lightvolume.dirlight);
        } else if (volumedata.primarylighttype == 2) {
            if (volumedata.dirlightidx < 7)
                lightvolume.dirlight = dirlights[volumedata.dirlightidx];
        }
        lightvolume.sh = volumedata.basistype == eSH9Basis ? 1 : 0;
        lightvolume.density = 1.0f / (volumedata.xstep * volumedata.ystep * volumedata.zstep);
        computelighting->AddIrradianceVolume(lightvolume);

        SGIrradianceUniforms constants;
        constants.k_irradiance_transform = lightvolume.invtransform;
        constants.k_irradiance_dirlight_influence = 0;
        constants.k_irradiance_dirlight_idx = 0xffff0000;
        constants.k_irradiance_volume_idx = uint32_(volidx) + volumequeryoffset;
        if (volumedata.primarylighttype == 1) {
            if (volumedata.dirlightidx & (1 << primarylightidx)) {
                constants.k_irradiance_dirlight_influence = 1;
                constants.k_irradiance_dirlight_idx = primarylightidx;
            }
        } else if (volumedata.primarylighttype == 2) {
            constants.k_irradiance_dirlight_influence = 2;
            constants.k_irradiance_dirlight_idx = volumedata.dirlightidx;
        }
        irrcbuffers[volidx].MapAndSetData(constants);
    }

    if (volumecount == 0) {
        CGlobal<CGEngineResources> engineresources(0);
        const SGIrradianceTextures *defaulttextures = engineresources->DefaultIrradiance();
        SGIrradianceTexture dummyvolume;
        dummyvolume.diffusetexture = &defaulttextures->irradiance[0];
        dummyvolume.basistextures = &defaulttextures->irradiance[0];
        dummyvolume.dirlightshadow = &defaulttextures->dirlightshadowvolume;
        dummyvolume.lightshadow = &defaulttextures->lightshadowvolume;
        dummyvolume.bakeddirlightshadow = 0;
        dummyvolume.invtransform = C44Matrix();
        dummyvolume.halfdims = C3Vector(1.0f, 1.0f, 1.0f);
        dummyvolume.sh = 1;
        PickPrimaryLight(0xffffffff, dirlights, primarylightidx, dummyvolume.dirlight);
        computelighting->AddIrradianceVolume(dummyvolume);
    }
}
}

namespace NRadEngine {
unsigned int CGIrradianceVolumes::forceirradiancerefresh;
}

namespace NRadEngine {
const SGIrradianceTextures *CGIrradianceVolumes::GetDefaultIrradiance()
{
    return CGlobal<CGEngineResources>::Instance()->DefaultIrradiance();
}
}

namespace NRadEngine {
const CGBuffer &CGIrradianceVolumes::GetDefaultIrradianceCB() { return CGlobal<CGEngineResources>::Instance()->DefaultIrradianceCB(); }
}

namespace NRadEngine {
void CGIrradianceVolumes::GetEmptyQuery(SGIrradianceQuery &query)
{
    query.irradiancetransform = C44Matrix();
    query.irradiancetextures = GetDefaultIrradiance();
    query.irradiancecbuffer = &GetDefaultIrradianceCB();
    query.basistype = 1;
    query.basiscount = kBasisCount[query.basistype];
    query.volumeindex = -1;
    query.dirlightinfluencetype = 1;
    query.dirlightidx = -1;
}
}
