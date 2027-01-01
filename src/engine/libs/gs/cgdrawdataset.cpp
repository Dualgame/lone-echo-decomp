#include "error/errormacros.h"
#include "essentials/cmemory.h"
#include "gs/cgirradiancevolumes.h"
#include "gs/cgdrawdataset.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "gs/cgdrawdata.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderpool.h"
#include "essentials/csymbol64.h"
#include "gs/gstypes.h"
#include "gs/gstypes_win7.h"
#include "gs/cgindexbuffer.h"
#include "gs/cgmaterial.h"
#include "gs/cgmaterialresource.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgrenderer.h"
#include "gs/data/sgmaterialdata.h"
#include "error/cerrmsg.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "essentials/safecast.h"
#include "gs/cgengineresources.h"
#include "gs/cglightmaps.h"
#include "gs/cgreflectionprobes.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"

namespace NRadEngine {
static void OverrideLightMapTextures(CGDrawData &drawdata, const SGLightMapTextures *textures)
{
    RAD_ASSERT(textures != nullptr);
    RAD_ASSERT(!textures->btextures.IsNull());
    RAD_ASSERT(!textures->ao0.IsNull());
    RAD_ASSERT(!textures->ao1.IsNull());
    RAD_ASSERT(!textures->dirlightocclusion.IsNull());
    RAD_ASSERT(!textures->punctualocclusion.IsNull());
    RAD_ASSERT(drawdata.Initialized());
    drawdata.OverrideTexture(&textures->btextures, CGLightMaps::kLightMapsTextureName, ePixelShader);
    drawdata.OverrideTexture(&textures->ao0, CGLightMaps::kLightMapAO0TextureName, ePixelShader);
    drawdata.OverrideTexture(&textures->ao1, CGLightMaps::kLightMapAO1TextureName, ePixelShader);
    drawdata.OverrideTexture(&textures->dirlightocclusion, CGLightMaps::kLightMapDLOcclusionMapName, ePixelShader);
    drawdata.OverrideTexture(&textures->punctualocclusion, CGLightMaps::kLightMapPOcclusionMapName, ePixelShader);
}
}
namespace NRadEngine {
void OverrideIrradianceTextures(CGDrawData &drawdata, const SGIrradianceTextures *textures);
}

namespace NRadEngine {
void OverrideIrradianceTextures(CGDrawData &drawdata, const SGIrradianceTextures *textures)
{
    for (unsigned __int64 i = 0; i < 9; ++i)
    {
        const CSymbol64 texname = CGIrradianceVolumes::kIrradianceTextureName[i];
        drawdata.OverrideTexture(textures ? &textures->irradiance[i] : nullptr, texname, ePixelShader);
    }
    drawdata.OverrideTexture(textures ? &textures->dirlightshadowvolume : nullptr, CGIrradianceVolumes::kDirLightShadowVolumeName, (EShaderType)4);
    drawdata.OverrideTexture(textures ? &textures->lightshadowvolume : nullptr, CGIrradianceVolumes::kLightShadowVolumeName, (EShaderType)4);
}
}

namespace NRadEngine {
unsigned int CGDrawDataSet::ShouldRenderShadow(float cameradist) const {
    if (shadowfadedist > 0.0f)
        return shadowfadedist > cameradist;
    return 1;
}
}

namespace NRadEngine {
void CGDrawDataSet::RenderCommon(CGRenderCollector &rendercollector, unsigned short vpmask,
                                 unsigned short dithervpmask, int sortpriority,
                                 unsigned int sortposidx, unsigned int enablegputiming) const {
    CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)mainpool;
    rendercollector.AddMainPassDrawData(pool, &maindraw, vpmask,
                                       sortpriority, sortposidx, enablegputiming);

    if (flags.True(0x10)) {
        pool = (CGRenderPool::ERenderPool)prepasspool;
        rendercollector.AddPrepassDrawData(pool, PrepassDraw(), vpmask);
        if (flags.True(0x20) && dithervpmask)
            rendercollector.AddPrepassDrawData(CGRenderPool::eAlphaTestPrepass, DitherPrepassDraw(), dithervpmask);
    }

    const CGDrawData *altfxdraw = AltFXDraw();
    if (flags.True(0x8) && altfxdraw)
        rendercollector.AddDrawData(CGRenderPool::eAlternateFXGeo, altfxdraw, vpmask, 0, -1);

    const CGDrawData *velocitydraw = VelocityDraw();
    if (flags.True(0x400) && velocitydraw)
        rendercollector.AddDrawData(CGRenderPool::eVelocity, velocitydraw, vpmask, sortpriority, sortposidx);

    const CGDrawData *outlinedraw = OutlineDraw();
    if (flags.True(0x1000) && outlinedraw) {
        pool = (CGRenderPool::ERenderPool)outlinepool;
        rendercollector.AddDrawData(pool, outlinedraw, vpmask, sortpriority, sortposidx);
    }
}
}

namespace NRadEngine {
int CGDrawDataSet::Initialize(const SGDrawDataInit &init, const SGDrawDataSettings &settings)
{
    materialtype = init.material->MaterialType();
    sortpriority = int8_(settings.sortpriority);
    sortbias = settings.sortbias;
    flags.SetFlags(0);
    flags.SetTo(0x80, settings.shadowonly);
    flags.SetTo(0x100, settings.enablemorphing);

    unsigned char numpassdraws = 0;
    const unsigned int enableshadow = settings.enableshadow && CGMaterial::IsShadowMaterialType(materialtype) && init.material->CastShadows();
    if (enableshadow) {
        shadowdrawmask = uint8_(CGMaterial::ShadowDrawMask(materialtype));
        flags.Set(0x40);
        depthonlyidx = numpassdraws++;
        cascadeidx = depthonlyidx;
    }
    const unsigned int enableprepass = CGMaterial::IsPrepassMaterialType(materialtype) && !settings.shadowonly && CGRenderConfig::EnablePrepass() &&
                                       (materialtype != CGMaterial::eMTSolidTransparent || CGRenderConfig::EnableSolidTransparents());
    unsigned int enableditherprepass = 0;
    if (enableprepass) {
        flags.Set(0x10);
        prepassidx = numpassdraws++;
        if (settings.enableditherprepass) {
            flags.Set(0x20);
            ditherprepassidx = numpassdraws++;
            enableditherprepass = 1;
        }
    }
    if (settings.usealternatefx && !settings.shadowonly) {
        flags.Set(0x8);
        altfxidx = numpassdraws++;
    }
    if (init.material->OutputTransparentVelocity() && !settings.shadowonly) {
        flags.Set(0x400);
        velocityidx = numpassdraws++;
    }
    if (settings.outlinemode != 0 && !settings.shadowonly) {
        flags.Set(0x800);
        flags.Set(0x1000);
        outlineidx = numpassdraws++;
    }
    passdraws.InitConstruct(numpassdraws, 0, CMemoryContext::CurrentPtr());

    shadowfadedist = init.material->ShadowFadeDistance();
    if (settings.shadowfadedist != -1.0f)
        shadowfadedist = settings.shadowfadedist;
    scenemask = settings.scenemask;

    if (!settings.shadowonly) {
        if (!CGMaterial::IsMainPassMaterialType(materialtype)) {
            const char *assetid = init.material->AssetID().String();
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x105, RAD_SYM("RAD:CODE ERROR"), "Only main pass material types are supported for meshes, cannot use material %s on a mesh", assetid);
        }
        RAD_RETURN_ON_ERROR(InitMainPassDraw(init, settings, maindraw, mainpool, irradiancecbidx, probeboxcbidx));
        if (flags.True(0x8))
            RAD_RETURN_ON_ERROR(InitAltFXDraw(init, settings, passdraws[altfxidx]));
        if (flags.True(0x400))
            RAD_RETURN_ON_ERROR(InitVelocityDraw(init, settings, passdraws[velocityidx]));
        if (flags.True(0x800))
            RAD_RETURN_ON_ERROR(InitOutlineDraw(init, settings, passdraws[outlineidx], outlinepool));
    }
    if (enableprepass)
        RAD_RETURN_ON_ERROR(InitPrepassDraw(init, settings, 0, passdraws[prepassidx], prepasspool));
    if (enableditherprepass)
        RAD_RETURN_ON_ERROR(InitPrepassDraw(init, settings, 1, passdraws[ditherprepassidx], ditherfadepool));
    if (enableshadow) {
        const unsigned int instanced = init.instanced;
        const CGRenderPool::ERenderPool pool = CGRenderer::ShadowRenderPool(0, instanced);
        SGDrawDataInit shadowinit = init;
        shadowinit.renderstate = CGRenderer::RenderPoolState(pool);
        RAD_RETURN_ON_ERROR(InitDepthOnlyDraw(shadowinit, settings, 0, 0, passdraws[depthonlyidx]));
        shadowpool = (unsigned short)pool;
        const CGRenderPool::ERenderPool cpool = CGRenderer::CascadeRenderPool(0, instanced);
        cascadepool = (unsigned short)cpool;
    }
    SetReflectionProbeMap(settings.specprobes, 0);
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataSet::Shutdown(CAllocator &allocator)
{
    if (maindraw.Initialized())
        RAD_RETURN_ON_ERROR(maindraw.Shutdown(allocator));
    for (auto &passdraw : passdraws) {
        RAD_RETURN_ON_ERROR(passdraw.Shutdown(allocator));
        passdraw.~CGDrawData();
    }
    passdraws.Reset(0);
    depthonlyidx = 0xff;
    prepassidx = 0xff;
    ditherprepassidx = 0xff;
    altfxidx = 0xff;
    velocityidx = 0xff;
    cascadeidx = 0xff;
    outlineidx = 0xff;
    specprobes = 0;
    lightmaps = 0;
    irradiance = 0;
    flags = 0;
    return 0;
}
}
namespace NRadEngine {
void CGDrawDataSet::Render(CGRenderCollector &rendercollector, unsigned short vpmask, unsigned short dithervpmask, unsigned int enablegputiming) const
{
    if (flags.True(0x80))
        return;
    RenderCommon(rendercollector, vpmask, dithervpmask, sortpriority, 0xffffffff, enablegputiming);
}
}
namespace NRadEngine {
void CGDrawDataSet::Render(CGRenderCollector &rendercollector, unsigned short vpmask, unsigned short dithervpmask, const C3Vector &sortpos, unsigned int enablegputiming) const
{
    if (flags.True(0x80))
        return;
    const unsigned int sortposidx = rendercollector.AddSortPosition(sortpos, sortbias);
    RenderCommon(rendercollector, vpmask, dithervpmask, sortpriority, sortposidx, enablegputiming);
}
}

namespace NRadEngine {
void CGDrawDataSet::RenderShadow(CGRenderCollector &rendercollector, unsigned int shadowmapidx, float camdist, unsigned int drawmask) const
{
    const CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)shadowpool;
    const CGDrawData *depthonlydraw = DepthOnlyDraw();
    if (depthonlydraw && (shadowdrawmask & drawmask) && ShouldRenderShadow(camdist))
        rendercollector.AddShadowDrawData(shadowmapidx, depthonlydraw, pool);
}
}

namespace NRadEngine {

const CGDrawData *CGDrawDataSet::CascadeDraw() const {
    return GetPassDraw(cascadeidx);
}

void CGDrawDataSet::RenderShadowCascade(CGRenderCollector &rendercollector, unsigned short vpmask, unsigned int sphereidx, float cameradist, unsigned __int64 shadowmapidx) const {
    CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)cascadepool;
    const CGDrawData *cascadedraw = CascadeDraw();
    if (cascadedraw && flags.True(0x40) && ShouldRenderShadow(cameradist))
        rendercollector.AddCascadeDrawData(sphereidx, cascadedraw, pool, vpmask, shadowmapidx);
}

}

namespace NRadEngine {
void CGDrawDataSet::SetReflectionProbeMap(const SGProbeResources *resources, unsigned int force)
{
    RAD_ASSERT(resources != nullptr);
    if (specprobes == resources && flags.False(0x1) && !force)
        return;
    specprobes = resources;
    flags.Clear(0x1);
    if (!maindraw.Initialized())
        return;
    maindraw.OverrideTexture(&resources->cubemaps, CGReflectionProbes::kReflectionProbeCubemapName, ePixelShader);
    if (probeboxcbidx != 0xffffffff) {
        RAD_ASSERT(resources->boundingboxes != nullptr);
        maindraw.OverrideGlobalConstantBuffer(probeboxcbidx, resources->boundingboxes);
    }
}
}
namespace NRadEngine {

void CGDrawDataSet::SetLightMap(const SGLightMapTextures *textures, unsigned int force)
{
    if (lightmaps == textures && flags.False(0x2) && !force)
        return;
    lightmaps = textures;
    flags.Clear(0x2);
    if (!maindraw.Initialized())
        return;
    OverrideLightMapTextures(maindraw, textures);
}
}

namespace NRadEngine {

void CGDrawDataSet::SetIrradiance(const SGIrradianceQuery &irradiance_, unsigned int force)
{
    if (irradiance == irradiance_.irradiancetextures && irradiancecbuffer == irradiance_.irradiancecbuffer && flags.False(0x4) && !force && !CGIrradianceVolumes::ForceRefresh())
        return;
    irradiance = irradiance_.irradiancetextures;
    irradiancecbuffer = irradiance_.irradiancecbuffer;
    flags.Clear(0x4);
    if (!maindraw.Initialized())
        return;
    OverrideIrradianceTextures(maindraw, irradiance_.irradiancetextures);
    if (irradiancecbidx != 0xffffffff)
        maindraw.OverrideGlobalConstantBuffer(irradiancecbidx, irradiance_.irradiancecbuffer);
}
}

namespace NRadEngine {
void CGDrawDataSet::SetDirLightBuffer(const SGBufferInput *dirlights)
{
    if (!dirlights)
        return;
    CGDrawData *draws[1] = { &maindraw };
    for (unsigned __int64 i = 0; i < 1; ++i) {
        if (!draws[i] || !draws[i]->Initialized())
            continue;
        draws[i]->OverrideBuffer(dirlights, RAD_SYM("k_level_dir_lights"), (EShaderType)4);
    }
}
}

namespace NRadEngine {
void CGDrawDataSet::SetInstanceCount(unsigned int instancecount, unsigned int ditherfadecount) {
    if (maindraw.Initialized()) {
        maindraw.insttype = CGDrawDataBase::eDefault;
        maindraw.numinstances = instancecount;
    }
    if (flags.True(0x20)) {
        for (unsigned __int64 i = 0; i < passdraws.Used(); ++i) {
            CGDrawData &passdraw = passdraws[i];
            if (i == prepassidx) {
                passdraw.insttype = CGDrawDataBase::eDefault;
                passdraw.numinstances = instancecount - ditherfadecount;
            } else if (i == ditherprepassidx) {
                passdraw.insttype = CGDrawDataBase::eDefault;
                passdraw.numinstances = ditherfadecount;
            } else {
                passdraw.insttype = CGDrawDataBase::eDefault;
                passdraw.numinstances = instancecount;
            }
        }
    } else {
        for (CGDrawData &passdraw : passdraws) {
            passdraw.insttype = CGDrawDataBase::eDefault;
            passdraw.numinstances = instancecount;
        }
    }
}
}

namespace NRadEngine {
void CGDrawDataSet::SetInstanceCounts(const unsigned int *instancecounts, const unsigned int *dithercounts)
{
    if (maindraw.Initialized())
        maindraw.SetInstanceCounts(instancecounts, dithercounts);
    for (CGDrawData &draw : passdraws)
        draw.SetInstanceCounts(instancecounts, dithercounts);
}
}

namespace NRadEngine {
void CGDrawDataSet::SetIndirectDrawArgs(const SGIndirectArgs &args, unsigned int offset, unsigned int visstride)
{
    if (maindraw.Initialized())
        maindraw.SetIndirectDrawArgs(args, offset, visstride);
    for (CGDrawData &draw : passdraws)
        draw.SetIndirectDrawArgs(args, offset, visstride);
}
}

namespace NRadEngine {
unsigned int CGDrawDataSet::OverrideInputBuffer(::NRadEngine::CSymbol64 name, ::NRadEngine::EShaderType shadertype, const ::NRadEngine::SGBufferInput * buffer) {
    unsigned int ret = 0;
    if (maindraw.Initialized())
        ret |= maindraw.OverrideBuffer(buffer, name, shadertype);
    for (::NRadEngine::CGDrawData & draw : passdraws)
        ret |= draw.OverrideBuffer(buffer, name, shadertype);
    return ret;
}
}

namespace NRadEngine {
void CGDrawDataSet::OverrideTexture(CSymbol64 name, EShaderType type, const SGTexture* texture) {
    if (maindraw.Initialized())
        maindraw.OverrideTexture(texture, name, type);
    for (CGDrawData& drawdata : passdraws)
        drawdata.OverrideTexture(texture, name, type);
}
}

namespace NRadEngine {
unsigned int CGDrawDataSet::InSceneSetMask(const SSceneSetMaskData &mask) const
{
    if (!scenemask)
        return 0;
    for (unsigned __int64 i = 0; i < 4; ++i) {
        if (scenemask->mask.data[i] & mask.data[i])
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataSet::InitMainPassDraw(const SGDrawDataInit &init_, const SGDrawDataSettings &settings, CGDrawData &drawdata, unsigned short &renderpool, unsigned int &irradiancecbidx, unsigned int &probeboxcbidx) {
    SGDrawDataInit init = init_;
    const CGMaterialResource *matresource = static_cast<const CGMaterialResource *>(init_.material->resource);
    CGMaterial::EMaterialType mattype = static_cast<CGMaterial::EMaterialType>(matresource->data->mattype);
    const unsigned int transparent = CGMaterial::IsTransparentMaterialType(mattype);
    CGRenderPool::ERenderPool pool = CGRenderer::MainPassRenderPool(mattype);
    init.renderstate = CGRenderer::RenderPoolState(pool);
    renderpool = static_cast<unsigned short>(pool);
    irradiancecbidx = 0xffffffff;
    if (CGRenderConfig::VREnabled())
        init.stereoinstancing = 1;
    if (transparent && mattype != CGMaterial::eMTRefraction && mattype != CGMaterial::eMTSkirt) {
        init.applyblendstate = 1;
        init.renderstate.blendmode = init.material->blendmode;
    }
    int erval = drawdata.Initialize(init);
    if (erval == 0) {
        if (settings.transfcbuffer)
            drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 0x11);
        if (settings.irrcbuffer) {
            unsigned __int64 numgcbuffers = drawdata.numgcbuffers;
            irradiancecbidx = (numgcbuffers == 0xffffffffffffffffull) ? 0xffffffff : static_cast<unsigned int>(numgcbuffers);
            drawdata.AddGlobalConstantBuffer(settings.irrcbuffer, 0x10);
        }
        if (settings.reflcbuffer)
            drawdata.AddGlobalConstantBuffer(settings.reflcbuffer, 0x11);
        if (settings.specprobes) {
            unsigned __int64 numgcbuffers = drawdata.numgcbuffers;
            probeboxcbidx = (numgcbuffers == 0xffffffffffffffffull) ? 0xffffffff : static_cast<unsigned int>(numgcbuffers);
            drawdata.AddGlobalConstantBuffer(settings.specprobes->boundingboxes, 0x10);
        }
        return 0;
    }
    return erval;
}
}

namespace NRadEngine {
int CGDrawDataSet::InitDepthOnlyDraw(const SGDrawDataInit &init, const SGDrawDataSettings &settings, unsigned int useforprepass, unsigned int enabledither, CGDrawData &drawdata)
{
    SGDrawDataInit depthonlyinit = init;
    depthonlyinit.applyblendstate = 0;
    depthonlyinit.prepassdraw = (unsigned char)useforprepass;
    if (useforprepass && enabledither && settings.ditherdepthonlyshader) {
        depthonlyinit.shaderset = settings.ditherdepthonlyshader;
        depthonlyinit.SetPermutation(settings.ditherdepthonlyshader->ShaderSet().Permutation());
    } else if (settings.depthonlyshader) {
        depthonlyinit.shaderset = settings.depthonlyshader;
        depthonlyinit.SetPermutation(settings.depthonlyshader->ShaderSet().Permutation());
    } else {
        const CGlobal<CGEngineResources> engineresources(nullptr);
        const CGMaterial &depthonlymat = engineresources->DepthOnlyMaterial();
        depthonlyinit.material = &depthonlymat;
        depthonlyinit.SetPermutation(8);
        depthonlyinit.AddPermutation(init.permutation & 0x4240);
        if (init.instanced) {
            depthonlyinit.AddPermutation(0x100);
            if (init.dynamicinstancing)
                depthonlyinit.AddPermutation(0x1000);
        }
        if (useforprepass && CGRenderConfig::VREnabled()) {
            depthonlyinit.AddPermutation(0x100000);
            depthonlyinit.stereoinstancing = 1;
        }
        if (enabledither)
            depthonlyinit.AddPermutation(0x2000000);
        depthonlyinit.shaderset = depthonlyinit.material->GetShaderSet(depthonlyinit.permutation);
        if (!depthonlyinit.shaderset)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x30b, RAD_SYM("RAD:CODE ERROR"), "Depth-only material doesn't have permutation %08X", depthonlyinit.permutation);
    }
    if (useforprepass && CGRenderConfig::VREnabled())
        depthonlyinit.stereoinstancing = 1;
    RAD_RETURN_ON_ERROR(drawdata.Initialize(depthonlyinit));
    if (settings.transfcbuffer)
        drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 1);
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataSet::InitAltFXDraw(const SGDrawDataInit &init, const SGDrawDataSettings &settings, CGDrawData &drawdata)
{
    const CGlobal<CGEngineResources> engineresources(nullptr);
    const CGMaterial &altfxmaterial = engineresources->GetAltFXMaterial();
    SGDrawDataInit altfxinit = init;
    altfxinit.material = &altfxmaterial;
    altfxinit.applyblendstate = 0;
    if (CGRenderConfig::VREnabled())
        altfxinit.stereoinstancing = 1;
    altfxinit.SetPermutation(8);
    altfxinit.AddPermutation(init.permutation & 0x4240);
    if (init.instanced) {
        altfxinit.AddPermutation(0x100);
        if (init.dynamicinstancing)
            altfxinit.AddPermutation(0x1000);
    }
    altfxinit.shaderset = altfxinit.material->GetShaderSet(altfxinit.permutation);
    if (!altfxinit.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x336, RAD_SYM("RAD:CODE ERROR"), "Alt FX material doesn't have permutation %08X", altfxinit.permutation);
    altfxinit.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eAlternateFXGeo);
    RAD_RETURN_ON_ERROR(drawdata.Initialize(altfxinit));
    if (settings.transfcbuffer)
        drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 1);
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataSet::InitPrepassDraw(const SGDrawDataInit &init, const SGDrawDataSettings &settings, unsigned int enabledither, CGDrawData &drawdata, unsigned char &renderpool)
{
    const CGMaterial::EMaterialType mattype = init.material->MaterialType();
    const EMeshOutlineMode outlinemode = settings.outlinemode;
    const CGRenderPool::ERenderPool pool = CGRenderer::PrepassRenderPool(mattype, outlinemode, enabledither);
    renderpool = (unsigned char)pool;
    SGDrawDataInit prepassinit = init;
    prepassinit.renderstate = CGRenderer::RenderPoolState(pool);
    prepassinit.applyblendstate = 0;
    prepassinit.prepassdraw = 1;
    if (CGRenderConfig::EnableMinimalPrepass())
        return InitDepthOnlyDraw(prepassinit, settings, 1, enabledither, drawdata);
    if (enabledither && settings.ditherprepassshader) {
        prepassinit.shaderset = settings.ditherprepassshader;
        prepassinit.SetPermutation(settings.ditherprepassshader->ShaderSet().Permutation());
    } else if (settings.prepassshader) {
        prepassinit.shaderset = settings.prepassshader;
        prepassinit.SetPermutation(settings.prepassshader->ShaderSet().Permutation());
    } else if (enabledither && settings.ditherdepthonlyshader) {
        prepassinit.shaderset = settings.ditherdepthonlyshader;
        prepassinit.SetPermutation(settings.ditherdepthonlyshader->ShaderSet().Permutation());
    } else if (settings.depthonlyshader) {
        prepassinit.shaderset = settings.depthonlyshader;
        prepassinit.SetPermutation(settings.depthonlyshader->ShaderSet().Permutation());
    } else {
        const unsigned int transparent = CGMaterial::IsTransparentMaterialType(mattype);
        const CGlobal<CGEngineResources> engineresources(nullptr);
        const CGMaterial &prepassmat = transparent ? engineresources->DepthOnlyMaterial() : engineresources->PrepassMaterial();
        prepassinit.material = &prepassmat;
        if (mattype == CGMaterial::eMTSkydome) {
            prepassinit.SetPermutation(0x80000);
        } else {
            prepassinit.SetPermutation(8);
            prepassinit.AddPermutation(init.permutation & 0x4240);
            if (init.instanced) {
                prepassinit.AddPermutation(0x100);
                if (init.dynamicinstancing)
                    prepassinit.AddPermutation(0x1000);
            }
        }
        if (enabledither)
            prepassinit.AddPermutation(0x2000000);
        if (CGRenderConfig::VREnabled())
            prepassinit.AddPermutation(0x100000);
        prepassinit.shaderset = prepassinit.material->GetShaderSet(prepassinit.permutation);
        if (!prepassinit.shaderset)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x38b, RAD_SYM("RAD:CODE ERROR"), "Prepass material doesn't have permutation %08X", prepassinit.permutation);
    }
    if (CGRenderConfig::VREnabled())
        prepassinit.stereoinstancing = 1;
    RAD_RETURN_ON_ERROR(drawdata.Initialize(prepassinit));
    if (settings.transfcbuffer)
        drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 1);
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataSet::InitVelocityDraw(const SGDrawDataInit &init, const SGDrawDataSettings &settings, CGDrawData &drawdata)
{
    const CGlobal<CGEngineResources> engineresources(nullptr);
    const CGMaterial &velocitymaterial = engineresources->VelocityMaterial();
    SGDrawDataInit velocityinit = init;
    velocityinit.material = &velocitymaterial;
    velocityinit.applyblendstate = 0;
    if (CGRenderConfig::VREnabled())
        velocityinit.stereoinstancing = 1;
    velocityinit.SetPermutation(8);
    velocityinit.AddPermutation(init.permutation & 0x4240);
    if (init.instanced) {
        velocityinit.AddPermutation(0x100);
        if (init.dynamicinstancing)
            velocityinit.AddPermutation(0x1000);
    }
    if (CGRenderConfig::VREnabled())
        velocityinit.AddPermutation(0x100000);
    velocityinit.shaderset = velocityinit.material->GetShaderSet(velocityinit.permutation);
    if (!velocityinit.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x3b8, RAD_SYM("RAD:CODE ERROR"), "Velocity material doesn't have permutation %08X", velocityinit.permutation);
    velocityinit.renderstate = CGRenderer::RenderPoolState(CGRenderPool::eVelocity);
    RAD_RETURN_ON_ERROR(drawdata.Initialize(velocityinit));
    if (settings.transfcbuffer)
        drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 1);
    return 0;
}
}

namespace NRadEngine {
static const unsigned int kOutlinePermutations[] = { 0x10000, 0x20000, 0x40000, 0x80000 };

int CGDrawDataSet::InitOutlineDraw(const SGDrawDataInit &init, const SGDrawDataSettings &settings, CGDrawData &drawdata, unsigned char &renderpool)
{
    const CGlobal<CGEngineResources> engineresources(nullptr);
    const CGMaterial &outlinematerial = engineresources->OutlineMaterial();
    const EMeshOutlineMode outlinemode = settings.outlinemode;
    RAD_ASSERT(outlinemode != 0);
    if ((unsigned int)outlinemode >= 9)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x3d9, RAD_SYM("RAD:CODE ERROR"), "Invalid outline mode %u", outlinemode);
    SGDrawDataInit outlineinit = init;
    outlineinit.material = &outlinematerial;
    outlineinit.applyblendstate = 0;
    outlineinit.SetPermutation(8);
    outlineinit.AddPermutation(init.permutation & 0x4240);
    if (init.instanced) {
        outlineinit.AddPermutation(0x100);
        if (init.dynamicinstancing)
            outlineinit.AddPermutation(0x1000);
    }
    if (CGRenderConfig::VREnabled()) {
        outlineinit.stereoinstancing = 1;
        outlineinit.AddPermutation(0x100000);
    }
    unsigned int channelidx = 0;
    if ((unsigned int)outlinemode >= 5)
        channelidx = outlinemode - 5;
    else
        channelidx = outlinemode - 1;
    RAD_ASSERT(channelidx < 4);
    outlineinit.AddPermutation(kOutlinePermutations[channelidx]);
    outlineinit.shaderset = outlineinit.material->GetShaderSet(outlineinit.permutation);
    if (!outlineinit.shaderset)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdataset.cpp", 0x3f8, RAD_SYM("RAD:CODE ERROR"), "Outline material doesn't have permutation %08X", outlineinit.permutation);
    const CGRenderPool::ERenderPool pool = CGRenderer::OutlineRenderPool(outlinemode);
    renderpool = uint8_(pool);
    outlineinit.renderstate = CGRenderer::RenderPoolState(pool);
    RAD_RETURN_ON_ERROR(drawdata.Initialize(outlineinit));
    if (settings.transfcbuffer)
        drawdata.AddGlobalConstantBuffer(settings.transfcbuffer, 1);
    return 0;
}
}
