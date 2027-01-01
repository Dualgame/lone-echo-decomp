#include "gs/cgengineresources.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "gs/cgbuffer.h"
#include "gs/cgdynamicindexbuffer.h"
#include "gs/cgdynamicvertexbuffer.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgirradiancevolumes.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/cgsurfacemanager.h"
#include "gs/svertextypes.h"
#include "gs/data/cgshape.h"
#include "gs/data/cgvertexformat.h"
#include "numerics/crandom.h"
#include "numerics/halfvectors.h"
#include "numerics/sphericalharmonics.h"
#include "containers/csimpletable.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"

namespace NRadEngine {
static const CSymbol64 kBokehTextureNames[8] = { RAD_SYM("bokeh_circle"), RAD_SYM("bokeh_nonagon"), RAD_SYM("bokeh_octagon"), RAD_SYM("bokeh_heptagon"),
                                                 RAD_SYM("bokeh_hex"), RAD_SYM("bokeh_pentagon"), RAD_SYM("bokeh_cross"), RAD_SYM("bokeh_square") };
static const CSymbol64 kLightBufferNames[4] = { RAD_SYM("Procedural_PointLight"), RAD_SYM("Procedural_DirectionLight"), RAD_SYM("Procedural_SpotLight"),
                                                RAD_SYM("Procedural_VolumeLight") };
static const CSymbol64 kDitherFadePatternName = RAD_SYM("def_alpha_test_grad");
}

namespace NRadEngine {
static void InitDirectionalLight(CGDynamicVertexBuffer &vb, CGDynamicIndexBuffer &ib, CAllocator &allocator)
{
    CGVertexFormat format;
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    const unsigned __int64 numverts = 4;
    const unsigned __int64 numindices = 6;
    C3Vector verts[numverts];
    verts[0] = C3Vector(-1.0f, 1.0f, 1.0f);
    verts[1] = C3Vector(1.0f, 1.0f, 1.0f);
    verts[2] = C3Vector(1.0f, -1.0f, 1.0f);
    verts[3] = C3Vector(-1.0f, -1.0f, 1.0f);
    vb.Initialize(format, numverts, 0, kLightBufferNames[2], allocator, verts);
    unsigned short indices[numindices];
    indices[0] = 0;
    indices[1] = 2;
    indices[2] = 1;
    indices[3] = 2;
    indices[4] = 0;
    indices[5] = 3;
    ib.Initialize(CGIndexBuffer::eU16, numindices, 0, kLightBufferNames[2], allocator, indices);
}
}

namespace NRadEngine {
static void InitPointLight(CGDynamicVertexBuffer &vb, CGDynamicIndexBuffer &ib, float &scale, CAllocator &allocator)
{
    CGVertexFormat format;
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    const unsigned __int64 segments = 8;
    const unsigned __int64 numverts = CGShape::NumVerticesForSolidSphere(segments);
    const unsigned __int64 numindices = CGShape::NumIndicesForSolidSphere(segments);
    CSimpleTable<C3Vector> verts;
    verts.Init(numverts, 0, CMemoryContext::CurrentPtr());
    verts.SetUsed(numverts);
    CSimpleTable<unsigned short> indices;
    indices.Init(numindices, 0, CMemoryContext::CurrentPtr());
    indices.SetUsed(numindices);
    unsigned short vert = 0;
    unsigned short index = 0;
    CGShape::SetupIndexedSolidSphere(vert, index, &verts[0], &indices[0], &scale, segments);
    vb.Initialize(format, numverts, 0, kLightBufferNames[0], allocator, &verts[0]);
    ib.Initialize(CGIndexBuffer::eU16, numindices, 0, kLightBufferNames[0], allocator, &indices[0]);
}
}

namespace NRadEngine {
static void InitSpotLight(CGDynamicVertexBuffer &vb, CGDynamicIndexBuffer &ib, CSimpleTable<C3Vector> &verts, CSimpleTable<unsigned short> &indices, float &scale,
                          CAllocator &allocator)
{
    CGVertexFormat format;
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    const unsigned __int64 numverts = 22;
    const unsigned __int64 numindices = 120;
    verts.Init(numverts, 0, CMemoryContext::CurrentPtr());
    verts.SetUsed(numverts);
    indices.Init(numindices, 0, CMemoryContext::CurrentPtr());
    indices.SetUsed(numindices);
    unsigned short vert = 0;
    unsigned short index = 0;
    CGShape::SetupIndexedSolidCone(vert, index, &verts[0], &indices[0], &scale);
    vb.Initialize(format, numverts, 0, kLightBufferNames[1], allocator, &verts[0]);
    ib.Initialize(CGIndexBuffer::eU16, numindices, 0, kLightBufferNames[1], allocator, &indices[0]);
}
}

namespace NRadEngine {
static void InitQuadAirLight(CGDynamicVertexBuffer &vb, CGDynamicIndexBuffer &ib, CSimpleTable<unsigned short> &indices, CAllocator &allocator)
{
    CGVertexFormat format;
    format.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    const unsigned __int64 numverts = 8;
    const unsigned __int64 numindices = 36;
    CSimpleTable<C3Vector> verts;
    verts.Init(numverts, 0, CMemoryContext::CurrentPtr());
    verts.SetUsed(numverts);
    indices.Init(numindices, 0, CMemoryContext::CurrentPtr());
    indices.SetUsed(numindices);
    unsigned short vert = 0;
    unsigned short index = 0;
    CGShape::SetupIndexedSolidBox(vert, index, &verts[0], &indices[0]);
    vb.Initialize(format, numverts, 0, kLightBufferNames[3], allocator, &verts[0]);
    ib.Initialize(CGIndexBuffer::eU16, numindices, 0, kLightBufferNames[3], allocator, &indices[0]);
}
}

namespace NRadEngine {
static void SetupMultiResResources(CGBuffer &multiresmaskib, CGBuffer &multiresinnermaskib)
{
    {
    const unsigned int numindices = 48;
    const unsigned short indices[numindices] = { 0, 1, 5, 5, 4, 0, 1, 2, 6, 6, 5, 1, 2, 3, 7, 7, 6, 2, 4, 5, 9, 9, 8, 4, 6, 7, 11, 11, 10, 6, 8, 9, 13, 13, 12, 8,
                                                 9, 10, 14, 14, 13, 9, 10, 11, 15, 15, 14, 10 };
    unsigned short indices2[numindices * 2];
    for (unsigned int i = 0; i < numindices; ++i)
        indices2[i] = indices[i];
    for (unsigned int i = 0; i < numindices; ++i)
        indices2[numindices + i] = indices[i] + 16;
    SGIndexBufferInit ibinit;
    ibinit.numelements = numindices * 2;
    ibinit.ibtype = eIB_U16;
    ibinit.dynamic = 0;
    ibinit.data = indices2;
    ibinit.name = "Multi-Res Mask IB";
    multiresmaskib.Initialize(ibinit, CMemoryContext::GpuStack());
    }
    {
    unsigned short innerindices[12] = { 0, 1, 3, 3, 2, 0, 4, 5, 7, 7, 6, 4 };
    SGIndexBufferInit ibinit;
    ibinit.numelements = 12;
    ibinit.ibtype = eIB_U16;
    ibinit.dynamic = 0;
    ibinit.data = innerindices;
    ibinit.name = "Multi-Res Mask IB";
    multiresinnermaskib.Initialize(ibinit, CMemoryContext::GpuStack());
    }
}
}

namespace NRadEngine {
int CGEngineResources::Initialize()
{
    CAllocator &gpustack = CMemoryContext::GpuStack();
    RAD_RETURN_ON_ERROR(Shutdown());
    RAD_RETURN_ON_ERROR(airlight.LoadAndInit(RAD_SYM("airlight"), 0));
    RAD_RETURN_ON_ERROR(lightshaft.LoadAndInit(RAD_SYM("lightshaft"), 0));
    RAD_RETURN_ON_ERROR(volumelight.LoadAndInit(RAD_SYM("volumelight"), 0));
    RAD_RETURN_ON_ERROR(fog.Initialize());
    skin.Initialize();
    RAD_RETURN_ON_ERROR(depthonlymaterial.LoadAndInit(RAD_SYM("depthonly"), 1));
    depthonlymaterial.SetBlendMode((EBlendMode)16);
    RAD_RETURN_ON_ERROR(altfxmaterial.LoadAndInit(RAD_SYM("altfxdraw"), 1));
    RAD_RETURN_ON_ERROR(prepassmaterial.LoadAndInit(RAD_SYM("prepass"), 0));
    RAD_RETURN_ON_ERROR(velocitymaterial.LoadAndInit(RAD_SYM("velocity"), 0));
    RAD_RETURN_ON_ERROR(outlinematerial.LoadAndInit(RAD_SYM("outline"), 0));
    for (unsigned __int64 i = 0; i < 8; ++i)
        RAD_RETURN_ON_ERROR(bokehtextures[i].LoadAndInit(kBokehTextureNames[i], 0));
    InitDirectionalLight(vertexbuffers[2], indexbuffers[2], gpustack);
    InitPointLight(vertexbuffers[0], indexbuffers[0], lightscales[0], gpustack);
    InitSpotLight(vertexbuffers[1], indexbuffers[1], coneverts, coneindices, lightscales[1], gpustack);
    InitQuadAirLight(vertexbuffers[3], indexbuffers[3], quadindices, gpustack);
    lightscales[2] = 1.0f;
    lightscales[3] = 1.0f;

    unsigned int data = 0;
    unsigned __int64 memsz = 0;
    CGSurfaceManager::CreateTexture2D(default2dtexture, 1, 1, memsz, eR8G8B8A8eUNORM, 1, 0, 0, 0, 1, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 0, gpustack, &data, "default 2D texture");
    CGSurfaceManager::CreateTexture3D(default3dtexture, 1, 1, 1, memsz, 1, eR8G8B8A8eUNORM, 0, 0, 0, 0, gpustack, &data, "default 3D texture");
    unsigned short shadowdata = 0xffff;
    unsigned __int64 shadowmemz = 0;
    CGSurfaceManager::CreateTexture3D(default3dshadowtexture, 1, 1, 1, shadowmemz, 1, eR16eUNORM, 0, 0, 0, 0, gpustack, &shadowdata, "default 3D texture");
    for (unsigned __int64 i = 0; i < 9; ++i)
        defaultirradiance.irradiance[i] = default3dtexture.Texture();
    defaultirradiance.dirlightshadowvolume = default3dshadowtexture.Texture();
    defaultirradiance.lightshadowvolume = default3dshadowtexture.Texture();

    SGIrradianceUniforms irrconstants;
    irrconstants.SetDefaults();
    SGConstantBufferInit defirrcbinit;
    defirrcbinit.size = sizeof(irrconstants);
    defirrcbinit.dynamic = 0;
    defirrcbinit.slot = 4;
    defirrcbinit.data = &irrconstants;
    defirrcbinit.name = "Default Irradiance Constants";
    defaultirradiancecb.Initialize(defirrcbinit, gpustack);

    CRandom random(0);
    float randvalues[4096];
    for (unsigned __int64 i = 0; i < 4096; ++i)
        randvalues[i] = random.real_();
    SGStructuredBufferInit bufferinit(randvalues, sizeof(float), 4096, 0, 0, 0, 0, 0, "random buffer");
    randombuffer.Initialize(bufferinit, gpustack);
    CGlobal<CGRenderTargetManager> rtmanager(0);
    rtmanager->RegisterBuffer(RAD_SYM("k_random_buffer"), &randombuffer);
    CGSurfaceManager::CreateTexture2D(randomtexture, 64, 64, memsz, eR32eFLOAT, 1, 0, 0, 0, 1, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 0, gpustack, randvalues, "k_random_texture");
    rtmanager->RegisterTexture(RAD_SYM("k_random_texture"), &randomtexture.Texture());

    unsigned int probetexels[6] = { 0 };
    defaultambientspec = CGSurfaceManager::CreateCubeTexture(1, eR11G11B10eFLOAT, 1, probetexels, memsz, 1, 1, gpustack, "ambient_spec_default");
    SGReflectionProbeBox boxdata[64];
    SGConstantBufferInit boxinit;
    boxinit.size = sizeof(boxdata);
    boxinit.name = "ambient_spec_box_default";
    boxinit.data = boxdata;
    boxinit.slot = 7;
    defaultprobebox.Initialize(boxinit, gpustack);
    proberesources.cubemaps = defaultambientspec.Texture();
    proberesources.boundingboxes = &defaultprobebox;

    unsigned int gitexels[2] = { 0 };
    CGSurfaceManager::CreateTexture2D(defaultgimap, 1, 1, memsz, eR11G11B10eFLOAT, 1, 0, 0, 0, 2, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 1, gpustack, gitexels, "gi_lightmap_default");
    SH4Half hbasisone(SH4::HBasisOne());
    C4HVector ao0;
    C4HVector ao1;
    ao0.x = hbasisone.c[0];
    ao0.y = hbasisone.c[1];
    ao1.x = hbasisone.c[2];
    ao1.y = hbasisone.c[3];
    C4HVector ao0texels[2] = { ao0, ao0 };
    CGSurfaceManager::CreateTexture2D(defaultao0map, 1, 1, memsz, eR16G16B16A16eFLOAT, 1, 0, 0, 0, 2, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 1, gpustack, ao0texels, "ao0_lightmap_default");
    C4HVector ao1texels[2] = { ao1, ao1 };
    CGSurfaceManager::CreateTexture2D(defaultao1map, 1, 1, memsz, eR16G16B16A16eFLOAT, 1, 0, 0, 0, 2, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 1, gpustack, ao1texels, "ao0_lightmap_default");
    unsigned short dotexels[2] = { 0xffff, 0xffff };
    CGSurfaceManager::CreateTexture2D(defaultbakedshadowmap, 1, 1, memsz, eR16eUNORM, 1, 0, 0, 0, 2, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 1, gpustack, dotexels, "baked_shadow_map_default");
    unsigned short potexels[2] = { 0xffff, 0xffff };
    CGSurfaceManager::CreateTexture2D(defaultpunctualshadowmap, 1, 1, memsz, eR16eUNORM, 1, 0, 0, 0, 2, 0, 0, (EMSAAMode)0, (EEQAASamples)0, 1, gpustack, potexels, "baked_shadow_map_default");
    defaultlightmaps.btextures = defaultgimap.Texture();
    defaultlightmaps.ao0 = defaultao0map.Texture();
    defaultlightmaps.ao1 = defaultao1map.Texture();
    defaultlightmaps.dirlightocclusion = defaultbakedshadowmap.Texture();
    defaultlightmaps.punctualocclusion = defaultpunctualshadowmap.Texture();

    RAD_RETURN_ON_ERROR(irislightmap.LoadAndInit(RAD_SYM("iris_irradiance"), 1));
    rtmanager->RegisterTexture(RAD_SYM("k_iris_light_map"), irislightmap.Texture());
    RAD_RETURN_ON_ERROR(ditherpatterntexture.LoadAndInit(kDitherFadePatternName, 0));
    rtmanager->RegisterTexture(RAD_SYM("k_dither_fade_pattern_map"), ditherpatterntexture.Texture());

    SPosTex fstriverts[3];
    fstriverts[0].pos = C3Vector(-1.0f, 1.0f, 1.0f);
    fstriverts[0].uv = C2Vector(0.0f, 0.0f);
    fstriverts[1].pos = C3Vector(3.0f, 1.0f, 1.0f);
    fstriverts[1].uv = C2Vector(2.0f, 0.0f);
    fstriverts[2].pos = C3Vector(-1.0f, -3.0f, 1.0f);
    fstriverts[2].uv = C2Vector(0.0f, 2.0f);
    SPosTex fsquadverts[4];
    fsquadverts[0].pos = C3Vector(-1.0f, 1.0f, 1.0f);
    fsquadverts[0].uv = C2Vector(0.0f, 0.0f);
    fsquadverts[1].pos = C3Vector(1.0f, 1.0f, 1.0f);
    fsquadverts[1].uv = C2Vector(1.0f, 0.0f);
    fsquadverts[2].pos = C3Vector(1.0f, -1.0f, 1.0f);
    fsquadverts[2].uv = C2Vector(1.0f, 1.0f);
    fsquadverts[3].pos = C3Vector(-1.0f, -1.0f, 1.0f);
    fsquadverts[3].uv = C2Vector(0.0f, 1.0f);
    fstrianglevb.Initialize(SPosTex::VertexFormat(), 3, 0, RAD_SYM("Procedural_FS"), gpustack, fstriverts);
    fsquadvb.Initialize(SPosTex::VertexFormat(), 4, 0, RAD_SYM("Procedural_FS"), gpustack, fsquadverts);
    unsigned short fsindices[6];
    fsindices[0] = 0;
    fsindices[1] = 1;
    fsindices[2] = 2;
    fsindices[3] = 2;
    fsindices[4] = 3;
    fsindices[5] = 0;
    fstriangleib.Initialize(CGIndexBuffer::eU16, 3, 0, RAD_SYM("Procedural_FS"), gpustack, fsindices);
    fsquadib.Initialize(CGIndexBuffer::eU16, 6, 0, RAD_SYM("Procedural_FS"), gpustack, fsindices);
    SetupMultiResResources(multiresmaskib, multiresinnermaskib);
    return 0;
}
}

namespace NRadEngine {
int CGEngineResources::Shutdown()
{
    for (unsigned __int64 i = 0; i < 4; ++i) {
        vertexbuffers[i].Shutdown(kLightBufferNames[i]);
        indexbuffers[i].Shutdown(kLightBufferNames[i]);
    }
    if (airlight.Initialized())
        RAD_RETURN_ON_ERROR((&airlight)->Shutdown());
    if (airlight.Loaded())
        RAD_RETURN_ON_ERROR((&airlight)->Unload(1));
    if (lightshaft.Initialized())
        RAD_RETURN_ON_ERROR((&lightshaft)->Shutdown());
    if (lightshaft.Loaded())
        RAD_RETURN_ON_ERROR((&lightshaft)->Unload(1));
    if (volumelight.Initialized())
        RAD_RETURN_ON_ERROR((&volumelight)->Shutdown());
    if (volumelight.Loaded())
        RAD_RETURN_ON_ERROR((&volumelight)->Unload(1));
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (bokehtextures[i].Initialized())
            RAD_RETURN_ON_ERROR((&bokehtextures[i])->Shutdown());
        if (bokehtextures[i].Loaded())
            RAD_RETURN_ON_ERROR((&bokehtextures[i])->Unload(1));
    }
    if (depthonlymaterial.Initialized())
        RAD_RETURN_ON_ERROR((&depthonlymaterial)->Shutdown());
    if (depthonlymaterial.Loaded())
        RAD_RETURN_ON_ERROR((&depthonlymaterial)->Unload(1));
    if (altfxmaterial.Initialized())
        RAD_RETURN_ON_ERROR((&altfxmaterial)->Shutdown());
    if (altfxmaterial.Loaded())
        RAD_RETURN_ON_ERROR((&altfxmaterial)->Unload(1));
    RAD_RETURN_ON_ERROR(prepassmaterial.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(velocitymaterial.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(outlinematerial.UnloadAndShutdown());
    randombuffer.Shutdown();
    CGSurfaceManager::DestroyTexture(randomtexture, 0, 1);
    CGSurfaceManager::DestroyTexture(default2dtexture, 0, 1);
    default2dtexture = SGTextureData();
    CGSurfaceManager::DestroyTexture(default3dtexture, 0, 1);
    default3dtexture = SGTextureData();
    CGSurfaceManager::DestroyTexture(default3dshadowtexture, 0, 1);
    default3dshadowtexture = SGTextureData();
    CGSurfaceManager::DestroyTexture(defaultambientspec, 0, 1);
    defaultprobebox.Shutdown();
    CGSurfaceManager::DestroyTexture(defaultgimap, 0, 1);
    CGSurfaceManager::DestroyTexture(defaultao0map, 0, 1);
    CGSurfaceManager::DestroyTexture(defaultao1map, 0, 1);
    CGSurfaceManager::DestroyTexture(defaultbakedshadowmap, 0, 1);
    CGSurfaceManager::DestroyTexture(defaultpunctualshadowmap, 0, 1);
    RAD_RETURN_ON_ERROR(irislightmap.UnloadAndShutdown());
    RAD_RETURN_ON_ERROR(ditherpatterntexture.UnloadAndShutdown());
    proberesources = SGProbeResources();
    defaultlightmaps = SGLightMapTextures();
    defaultirradiance = SGIrradianceTextures();
    defaultirradiancecb.Shutdown();
    fstrianglevb.Shutdown(RAD_SYM("Procedural_FS"));
    fstriangleib.Shutdown(RAD_SYM("Procedural_FS"));
    fsquadvb.Shutdown(RAD_SYM("Procedural_FS"));
    fsquadib.Shutdown(RAD_SYM("Procedural_FS"));
    multiresmaskib.Shutdown();
    multiresinnermaskib.Shutdown();
    skin.Shutdown();
    return fog.Shutdown();
}
}
