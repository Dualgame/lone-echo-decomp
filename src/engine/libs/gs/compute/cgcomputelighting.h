#pragma once
#include "engine/libs/gs/cgresourcetracker.h"

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdepthbuffer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cggpulabel.h"
#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CGAreaLightInstance; }
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGIrradianceTexture; }
namespace NRadEngine { struct SGAOVolumeData; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SGAOVolume; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { struct SGBufferOutput; }
namespace NRadEngine { enum ELightType : int; }
namespace NRadEngine { enum EUpdateFrequency : int; }
namespace NRadEngine {
struct SGIrradianceTexture {
public:
    const ::NRadEngine::SGTexture * basistextures;
    const ::NRadEngine::SGTexture * diffusetexture;
    const ::NRadEngine::SGTexture * dirlightshadow;
    const ::NRadEngine::SGTexture * lightshadow;
    ::NRadEngine::C44Matrix invtransform;
    ::NRadEngine::SGForwardLight dirlight;
    ::NRadEngine::C3Vector halfdims;
    float density;
    unsigned int volumeindex;
    unsigned short bakeddirlightshadow;
    unsigned short sh;
};
}
static_assert(sizeof(::NRadEngine::SGIrradianceTexture) == 168, "sizeof NRadEngine::SGIrradianceTexture");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, basistextures) == 0, "offsetof NRadEngine::SGIrradianceTexture::basistextures");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, diffusetexture) == 8, "offsetof NRadEngine::SGIrradianceTexture::diffusetexture");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, dirlightshadow) == 16, "offsetof NRadEngine::SGIrradianceTexture::dirlightshadow");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, lightshadow) == 24, "offsetof NRadEngine::SGIrradianceTexture::lightshadow");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, invtransform) == 32, "offsetof NRadEngine::SGIrradianceTexture::invtransform");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, dirlight) == 96, "offsetof NRadEngine::SGIrradianceTexture::dirlight");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, halfdims) == 144, "offsetof NRadEngine::SGIrradianceTexture::halfdims");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, density) == 156, "offsetof NRadEngine::SGIrradianceTexture::density");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, volumeindex) == 160, "offsetof NRadEngine::SGIrradianceTexture::volumeindex");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, bakeddirlightshadow) == 164, "offsetof NRadEngine::SGIrradianceTexture::bakeddirlightshadow");
static_assert(offsetof(::NRadEngine::SGIrradianceTexture, sh) == 166, "offsetof NRadEngine::SGIrradianceTexture::sh");
namespace NRadEngine {
class CGComputeLighting {
public:
    static const float kAODistanceScale;
    struct SParticleLightingConsts {
        static const ::NRadEngine::EUpdateFrequency frequency = eUpdatePerDraw;
        ::NRadEngine::C44Matrix invtransforms[32];
        ::NRadEngine::C4Vector halfdims[32];
        ::NRadEngine::C3Vector irradiancetint;
        unsigned int shadowbakemask;
        unsigned int shmask;
        unsigned int numirradiancevolumes;
        unsigned int numpointlights;
        unsigned int numdirlights;
        unsigned int numspotlights;
    };
    struct SGClusterConstants {
    public:
        unsigned int instanceoffset;
    };
    struct SGViewportData {
    public:
        ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance const *,64> lights[2];
        ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance const *,64> plights[3];
        ::NRadEngine::CFixedTable<::NRadEngine::SGAOVolume,128> aovolumes;
        unsigned int intersectscount[2];
        unsigned __int64 totalnumplights;
        unsigned __int64 totalnumlights[2];
        unsigned __int64 totalnumao;
        SGViewportData() : totalnumplights(0), totalnumao(0) {
            for (unsigned __int64 i = 0; i < 2; ++i) {
                totalnumlights[i] = 0;
                intersectscount[i] = 0;
            }
        }
    };
    ::NRadEngine::CSimpleTable<::NRadEngine::CGComputeLighting::SGViewportData> viewports;
    unsigned int numclustersx;
    unsigned int numclustersy;
    ::NRadEngine::CGBuffer lightsbuffer;
    ::NRadEngine::CGBuffer lightboundsbuffer;
    ::NRadEngine::CGBuffer lightclusterbuffer;
    ::NRadEngine::CGBuffer lightindexbuffer;
    ::NRadEngine::CGBuffer lightmeshvb[2];
    ::NRadEngine::CGBuffer lightmeshib[2];
    float lightmeshscale[2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> clustervs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> clustervs_stereo;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> clusterps_front;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> clusterps_back;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> clusterps_intersect;
    ::NRadEngine::CGDepthBuffer clusterdepth;
    const ::NRadEngine::CGLightInstance * potentialdirlights[14];
    __int64 numpotentialdirlights;
    const ::NRadEngine::CGLightInstance * currentdirlight;
    ::NRadEngine::CGBuffer plightsbuffer;
    ::NRadEngine::CGBuffer sortedirrdlbuffer;
    ::NRadEngine::CFixedTable<::NRadEngine::CGAreaLightInstance const *,256> arealights[3];
    ::NRadEngine::CGBuffer arealightsbuffer;
    unsigned __int64 totalnumarealights;
    ::NRadEngine::CGDepthBuffer * depth;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> particlelightingcs;
    ::NRadEngine::CFixedTable<::NRadEngine::SGIrradianceTexture,32> irradiancetextures;
    ::NRadEngine::CGBuffer aovolumebuffer;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> aovolumecs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> aoclearcs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> aoupscalecs[3];
    ::NRadEngine::CGRenderTexture * aovolumetarget;
    ::NRadEngine::CGRenderTexture * aoupscaletarget;
    ::NRadEngine::CGRenderTexture * normalstarget;
    ::NRadEngine::CGRenderTexture * lowresdepth;
    ::NRadEngine::CGDepthBuffer * nonmsaadepth;
    ::NRadEngine::CGGPULabel computelabels[4];
    unsigned int aocleared;
    unsigned int padding;
    ::NRadEngine::CGBuffer clustercbuffer;
    ::NRadEngine::CGBuffer aovolumecbuffer;
    ::NRadEngine::CGEngineUniforms<::NRadEngine::CGComputeLighting::SParticleLightingConsts> plightconsts;
protected:
    void ComputeAOVolumes(::NRadEngine::CGSComputeContext &, unsigned __int64);
    void UpscaleAO(::NRadEngine::CGSComputeContext &, unsigned __int64);
    void ClearAO(::NRadEngine::CGSComputeContext &);
    int InitializePS();
    int ShutdownPS();
public:
    CGComputeLighting();
    ~CGComputeLighting();
    int Initialize();
    int Shutdown();
    void SubmitBegin();
    void SubmitEnd();
    void UpdateBuffers();
    void EndFrame();
    void GenerateLightClusters(::NRadEngine::SGThreadContext &, unsigned __int64);
    void AsyncComputeAOVolumes(::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext &, unsigned __int64);
    void WaitForAOVolumes(::NRadEngine::SGThreadContext &, unsigned __int64);
    void AddLight(const ::NRadEngine::CGLightInstance &, unsigned int);
    void AddIrradianceVolume(const ::NRadEngine::SGIrradianceTexture &);
    void AddAOVolume(const ::NRadEngine::SGAOVolumeData &, unsigned __int64, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &);
    static void AddAOVolume(::NRadEngine::CFixedTable<::NRadEngine::SGAOVolume,128> &, const ::NRadEngine::SGAOVolumeData &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &);
    void AddPotentialDirLight(const ::NRadEngine::CGLightInstance &);
    const ::NRadEngine::CGLightInstance * ComputePrimaryDirLight();
    void AddAreaLight(const ::NRadEngine::CGAreaLightInstance &);
    unsigned int AreaLightCounts() const;
    int BeforeResize();
    int OnResize();
    void ComputeGpuParticleLighting(::NRadEngine::SGThreadContext &, unsigned __int64, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGBufferInput &, const ::NRadEngine::SGTexture &, const ::NRadEngine::SGIndirectArgs &, const ::NRadEngine::SGBufferOutput &);
    unsigned int NumClustersX() const;
    unsigned int NumClustersY() const;
    const ::NRadEngine::CFixedTable<::NRadEngine::SGIrradianceTexture,32> & IrradianceTextures() const;
    unsigned int GetNumParticleLights(::NRadEngine::ELightType, unsigned __int64) const;
    const ::NRadEngine::SGBufferInput & GetParticleLightBufferInput() const;
    const ::NRadEngine::SGBufferInput & GetSortedIrradianceDirLightsBufferInput() const;
    unsigned __int64 NumAOVolumes(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CGComputeLighting::SParticleLightingConsts) == 2596, "sizeof ::NRadEngine::CGComputeLighting::SParticleLightingConsts");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, invtransforms) == 0, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::invtransforms");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, halfdims) == 2048, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::halfdims");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, irradiancetint) == 2560, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::irradiancetint");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, shadowbakemask) == 2572, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::shadowbakemask");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, shmask) == 2576, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::shmask");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, numirradiancevolumes) == 2580, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::numirradiancevolumes");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, numpointlights) == 2584, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::numpointlights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, numdirlights) == 2588, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::numdirlights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SParticleLightingConsts, numspotlights) == 2592, "offsetof ::NRadEngine::CGComputeLighting::SParticleLightingConsts::numspotlights");
static_assert(sizeof(::NRadEngine::CGComputeLighting) == 16136, "sizeof NRadEngine::CGComputeLighting");
static_assert(offsetof(::NRadEngine::CGComputeLighting, viewports) == 0, "offsetof NRadEngine::CGComputeLighting::viewports");
static_assert(offsetof(::NRadEngine::CGComputeLighting, numclustersx) == 32, "offsetof NRadEngine::CGComputeLighting::numclustersx");
static_assert(offsetof(::NRadEngine::CGComputeLighting, numclustersy) == 36, "offsetof NRadEngine::CGComputeLighting::numclustersy");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightsbuffer) == 40, "offsetof NRadEngine::CGComputeLighting::lightsbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightboundsbuffer) == 88, "offsetof NRadEngine::CGComputeLighting::lightboundsbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightclusterbuffer) == 136, "offsetof NRadEngine::CGComputeLighting::lightclusterbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightindexbuffer) == 184, "offsetof NRadEngine::CGComputeLighting::lightindexbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightmeshvb) == 232, "offsetof NRadEngine::CGComputeLighting::lightmeshvb");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightmeshib) == 328, "offsetof NRadEngine::CGComputeLighting::lightmeshib");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lightmeshscale) == 424, "offsetof NRadEngine::CGComputeLighting::lightmeshscale");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clustervs) == 432, "offsetof NRadEngine::CGComputeLighting::clustervs");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clustervs_stereo) == 480, "offsetof NRadEngine::CGComputeLighting::clustervs_stereo");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clusterps_front) == 528, "offsetof NRadEngine::CGComputeLighting::clusterps_front");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clusterps_back) == 560, "offsetof NRadEngine::CGComputeLighting::clusterps_back");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clusterps_intersect) == 592, "offsetof NRadEngine::CGComputeLighting::clusterps_intersect");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clusterdepth) == 624, "offsetof NRadEngine::CGComputeLighting::clusterdepth");
static_assert(offsetof(::NRadEngine::CGComputeLighting, potentialdirlights) == 1200, "offsetof NRadEngine::CGComputeLighting::potentialdirlights");
static_assert(offsetof(::NRadEngine::CGComputeLighting, numpotentialdirlights) == 1312, "offsetof NRadEngine::CGComputeLighting::numpotentialdirlights");
static_assert(offsetof(::NRadEngine::CGComputeLighting, currentdirlight) == 1320, "offsetof NRadEngine::CGComputeLighting::currentdirlight");
static_assert(offsetof(::NRadEngine::CGComputeLighting, plightsbuffer) == 1328, "offsetof NRadEngine::CGComputeLighting::plightsbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, sortedirrdlbuffer) == 1376, "offsetof NRadEngine::CGComputeLighting::sortedirrdlbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, arealights) == 1424, "offsetof NRadEngine::CGComputeLighting::arealights");
static_assert(offsetof(::NRadEngine::CGComputeLighting, arealightsbuffer) == 7592, "offsetof NRadEngine::CGComputeLighting::arealightsbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, totalnumarealights) == 7640, "offsetof NRadEngine::CGComputeLighting::totalnumarealights");
static_assert(offsetof(::NRadEngine::CGComputeLighting, depth) == 7648, "offsetof NRadEngine::CGComputeLighting::depth");
static_assert(offsetof(::NRadEngine::CGComputeLighting, particlelightingcs) == 7656, "offsetof NRadEngine::CGComputeLighting::particlelightingcs");
static_assert(offsetof(::NRadEngine::CGComputeLighting, irradiancetextures) == 7688, "offsetof NRadEngine::CGComputeLighting::irradiancetextures");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aovolumebuffer) == 13072, "offsetof NRadEngine::CGComputeLighting::aovolumebuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aovolumecs) == 13120, "offsetof NRadEngine::CGComputeLighting::aovolumecs");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aoclearcs) == 13152, "offsetof NRadEngine::CGComputeLighting::aoclearcs");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aoupscalecs) == 13184, "offsetof NRadEngine::CGComputeLighting::aoupscalecs");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aovolumetarget) == 13280, "offsetof NRadEngine::CGComputeLighting::aovolumetarget");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aoupscaletarget) == 13288, "offsetof NRadEngine::CGComputeLighting::aoupscaletarget");
static_assert(offsetof(::NRadEngine::CGComputeLighting, normalstarget) == 13296, "offsetof NRadEngine::CGComputeLighting::normalstarget");
static_assert(offsetof(::NRadEngine::CGComputeLighting, lowresdepth) == 13304, "offsetof NRadEngine::CGComputeLighting::lowresdepth");
static_assert(offsetof(::NRadEngine::CGComputeLighting, nonmsaadepth) == 13312, "offsetof NRadEngine::CGComputeLighting::nonmsaadepth");
static_assert(offsetof(::NRadEngine::CGComputeLighting, computelabels) == 13320, "offsetof NRadEngine::CGComputeLighting::computelabels");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aocleared) == 13384, "offsetof NRadEngine::CGComputeLighting::aocleared");
static_assert(offsetof(::NRadEngine::CGComputeLighting, padding) == 13388, "offsetof NRadEngine::CGComputeLighting::padding");
static_assert(offsetof(::NRadEngine::CGComputeLighting, clustercbuffer) == 13392, "offsetof NRadEngine::CGComputeLighting::clustercbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, aovolumecbuffer) == 13440, "offsetof NRadEngine::CGComputeLighting::aovolumecbuffer");
static_assert(offsetof(::NRadEngine::CGComputeLighting, plightconsts) == 13488, "offsetof NRadEngine::CGComputeLighting::plightconsts");
static_assert(sizeof(::NRadEngine::CGComputeLighting::SGViewportData) == 6744, "sizeof NRadEngine::CGComputeLighting::SGViewportData");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, lights) == 0, "offsetof NRadEngine::CGComputeLighting::SGViewportData::lights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, plights) == 1040, "offsetof NRadEngine::CGComputeLighting::SGViewportData::plights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, aovolumes) == 2600, "offsetof NRadEngine::CGComputeLighting::SGViewportData::aovolumes");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, intersectscount) == 6704, "offsetof NRadEngine::CGComputeLighting::SGViewportData::intersectscount");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, totalnumplights) == 6712, "offsetof NRadEngine::CGComputeLighting::SGViewportData::totalnumplights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, totalnumlights) == 6720, "offsetof NRadEngine::CGComputeLighting::SGViewportData::totalnumlights");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGViewportData, totalnumao) == 6736, "offsetof NRadEngine::CGComputeLighting::SGViewportData::totalnumao");
static_assert(sizeof(::NRadEngine::CGComputeLighting::SGClusterConstants) == 4, "sizeof NRadEngine::CGComputeLighting::SGClusterConstants");
static_assert(offsetof(::NRadEngine::CGComputeLighting::SGClusterConstants, instanceoffset) == 0, "offsetof NRadEngine::CGComputeLighting::SGClusterConstants::instanceoffset");

inline unsigned __int64 NRadEngine::CGComputeLighting::NumAOVolumes(unsigned __int64 viewportidx) const { return viewports[viewportidx].aovolumes.Used(); }

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kClusteredLights = RAD_SYM("k_clustered_lights");
static ::NRadEngine::CSymbol64 kLightClusters = RAD_SYM("k_light_clusters");
static ::NRadEngine::CSymbol64 kAreaLights = RAD_SYM("k_area_lights");
static ::NRadEngine::CSymbol64 kAOVolumes = RAD_SYM("k_ao_volumes");
}
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
inline const CFixedTable<SGIrradianceTexture, 32> &CGComputeLighting::IrradianceTextures() const { return irradiancetextures; }
}

namespace NRadEngine {
inline unsigned int CGComputeLighting::GetNumParticleLights(ELightType lighttype, unsigned __int64 viewportidx) const {
    if (!viewports.Used())
        return 0;
    RAD_ASSERT(lighttype < kNumLightTypes);
    return (unsigned int)viewports[viewportidx].plights[lighttype].Used();
}
inline const SGBufferInput &CGComputeLighting::GetParticleLightBufferInput() const { return plightsbuffer.BufferInput(); }
inline const SGBufferInput &CGComputeLighting::GetSortedIrradianceDirLightsBufferInput() const { return sortedirrdlbuffer.BufferInput(); }
}

namespace NRadEngine {
}

inline unsigned int NRadEngine::CGComputeLighting::NumClustersX() const { return numclustersx; }
inline unsigned int NRadEngine::CGComputeLighting::NumClustersY() const { return numclustersy; }
