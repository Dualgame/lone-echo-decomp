#pragma once
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "gs/cgdrawdataset.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CGMeshListResource; }
namespace NRadEngine { class CGStaticInstanceResource; }
namespace NRadEngine { class CGDynamicInstanceResource; }
namespace NRadEngine { struct SGProbeResources; }
namespace NRadEngine { class CGIrradianceVolumes; }
namespace NRadEngine { class CGBoneCache; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CActiveSceneSets; }
namespace NRadEngine { class CGMeshData; }
namespace NRadEngine { class CGDrawDataSet; }
namespace NRadEngine { struct SComputeBlendShapeEntry; }
namespace NRadEngine { class CGDrawData; }
namespace NRadEngine { struct SGMeshInit; }
namespace NRadEngine { struct SGMeshRenderContext; }
namespace NRadEngine { struct SGMeshShadowRenderContext; }
namespace NRadEngine { struct SGMeshCascadeRenderContext; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { struct SGIrradianceQuery; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EShaderType : int; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { class CLinearAllocator; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
struct SGMeshInit {
public:
    const ::NRadEngine::CResourceInstanceT<::NRadEngine::CGMeshListResource> *meshlist = nullptr;
    const ::NRadEngine::CGStaticInstanceResource *instancelist = nullptr;
    const ::NRadEngine::CGDynamicInstanceResource *dyninstlist = nullptr;
    const ::NRadEngine::SGProbeResources *specprobes = nullptr;
    const ::NRadEngine::CGIrradianceVolumes *irrvols = nullptr;
    const ::NRadEngine::CGBoneCache *bonecache = nullptr;
    const ::NRadEngine::CTableXT<::NRadEngine::CGMaterial> *scenematerials = nullptr;
    const ::NRadEngine::CTableXT<::NRadEngine::CGShaderSetInstance> *shadersets = nullptr;
    ::NRadEngine::CAllocator *drawdataallocator = nullptr;
    const ::NRadEngine::SGBufferInput *dirlightbuffer = nullptr;
    unsigned __int64 meshidx = 0xffffffffffffffff;
    const ::NRadEngine::C3Vector *cavg = nullptr;
    float sortbias = 0.0f;
    unsigned char enablepropedit = 0;
    unsigned char initvbdesc = 1;
    unsigned char instanced = 0;
    unsigned char dynamicinstancing = 0;
    unsigned char enableditherprepass = 0;
    ::NRadEngine::SPad<7> padding;
    const ::NRadEngine::CGBuffer *irrcbuffer = nullptr;
    const ::NRadEngine::CGBuffer *reflcbuffer = nullptr;
    const ::NRadEngine::CGBuffer *transfcbuffer = nullptr;
    const ::NRadEngine::CGMaterial & GetMaterial(unsigned int) const;
    const ::NRadEngine::CGShaderSetInstance & GetShaderSet(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::SGMeshInit) == 136, "sizeof NRadEngine::SGMeshInit");
static_assert(offsetof(::NRadEngine::SGMeshInit, meshlist) == 0, "offsetof NRadEngine::SGMeshInit::meshlist");
static_assert(offsetof(::NRadEngine::SGMeshInit, instancelist) == 8, "offsetof NRadEngine::SGMeshInit::instancelist");
static_assert(offsetof(::NRadEngine::SGMeshInit, dyninstlist) == 16, "offsetof NRadEngine::SGMeshInit::dyninstlist");
static_assert(offsetof(::NRadEngine::SGMeshInit, specprobes) == 24, "offsetof NRadEngine::SGMeshInit::specprobes");
static_assert(offsetof(::NRadEngine::SGMeshInit, irrvols) == 32, "offsetof NRadEngine::SGMeshInit::irrvols");
static_assert(offsetof(::NRadEngine::SGMeshInit, bonecache) == 40, "offsetof NRadEngine::SGMeshInit::bonecache");
static_assert(offsetof(::NRadEngine::SGMeshInit, scenematerials) == 48, "offsetof NRadEngine::SGMeshInit::scenematerials");
static_assert(offsetof(::NRadEngine::SGMeshInit, shadersets) == 56, "offsetof NRadEngine::SGMeshInit::shadersets");
static_assert(offsetof(::NRadEngine::SGMeshInit, drawdataallocator) == 64, "offsetof NRadEngine::SGMeshInit::drawdataallocator");
static_assert(offsetof(::NRadEngine::SGMeshInit, dirlightbuffer) == 72, "offsetof NRadEngine::SGMeshInit::dirlightbuffer");
static_assert(offsetof(::NRadEngine::SGMeshInit, meshidx) == 80, "offsetof NRadEngine::SGMeshInit::meshidx");
static_assert(offsetof(::NRadEngine::SGMeshInit, cavg) == 88, "offsetof NRadEngine::SGMeshInit::cavg");
static_assert(offsetof(::NRadEngine::SGMeshInit, sortbias) == 96, "offsetof NRadEngine::SGMeshInit::sortbias");
static_assert(offsetof(::NRadEngine::SGMeshInit, enablepropedit) == 100, "offsetof NRadEngine::SGMeshInit::enablepropedit");
static_assert(offsetof(::NRadEngine::SGMeshInit, initvbdesc) == 101, "offsetof NRadEngine::SGMeshInit::initvbdesc");
static_assert(offsetof(::NRadEngine::SGMeshInit, instanced) == 102, "offsetof NRadEngine::SGMeshInit::instanced");
static_assert(offsetof(::NRadEngine::SGMeshInit, dynamicinstancing) == 103, "offsetof NRadEngine::SGMeshInit::dynamicinstancing");
static_assert(offsetof(::NRadEngine::SGMeshInit, enableditherprepass) == 104, "offsetof NRadEngine::SGMeshInit::enableditherprepass");
static_assert(offsetof(::NRadEngine::SGMeshInit, padding) == 105, "offsetof NRadEngine::SGMeshInit::padding");
static_assert(offsetof(::NRadEngine::SGMeshInit, irrcbuffer) == 112, "offsetof NRadEngine::SGMeshInit::irrcbuffer");
static_assert(offsetof(::NRadEngine::SGMeshInit, reflcbuffer) == 120, "offsetof NRadEngine::SGMeshInit::reflcbuffer");
static_assert(offsetof(::NRadEngine::SGMeshInit, transfcbuffer) == 128, "offsetof NRadEngine::SGMeshInit::transfcbuffer");
namespace NRadEngine {
struct SGMeshRenderContext {
public:
    ::NRadEngine::CGRenderCollector & rendercollector;
    const ::NRadEngine::C44Matrix & scenetransf;
    const ::NRadEngine::CActiveSceneSets * activesets;
    SGMeshRenderContext(::NRadEngine::CGRenderCollector &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::CActiveSceneSets *);
};
}
static_assert(sizeof(::NRadEngine::SGMeshRenderContext) == 24, "sizeof NRadEngine::SGMeshRenderContext");
static_assert(offsetof(::NRadEngine::SGMeshRenderContext, activesets) == 16, "offsetof NRadEngine::SGMeshRenderContext::activesets");
namespace NRadEngine {
struct SGMeshShadowRenderContext {
public:
    ::NRadEngine::CGRenderCollector & rendercollector;
    const ::NRadEngine::CActiveSceneSets * activesets;
    unsigned int shadowmapidx;
    unsigned int shadowdrawmask;
    float cameradist;
    ::NRadEngine::SPad<4> pad0;
    SGMeshShadowRenderContext(::NRadEngine::CGRenderCollector &, const ::NRadEngine::CActiveSceneSets *, unsigned int, unsigned int, float);
};
}
static_assert(sizeof(::NRadEngine::SGMeshShadowRenderContext) == 32, "sizeof NRadEngine::SGMeshShadowRenderContext");
static_assert(offsetof(::NRadEngine::SGMeshShadowRenderContext, activesets) == 8, "offsetof NRadEngine::SGMeshShadowRenderContext::activesets");
static_assert(offsetof(::NRadEngine::SGMeshShadowRenderContext, shadowmapidx) == 16, "offsetof NRadEngine::SGMeshShadowRenderContext::shadowmapidx");
static_assert(offsetof(::NRadEngine::SGMeshShadowRenderContext, shadowdrawmask) == 20, "offsetof NRadEngine::SGMeshShadowRenderContext::shadowdrawmask");
static_assert(offsetof(::NRadEngine::SGMeshShadowRenderContext, cameradist) == 24, "offsetof NRadEngine::SGMeshShadowRenderContext::cameradist");
static_assert(offsetof(::NRadEngine::SGMeshShadowRenderContext, pad0) == 28, "offsetof NRadEngine::SGMeshShadowRenderContext::pad0");
namespace NRadEngine {
struct SGMeshCascadeRenderContext {
public:
    ::NRadEngine::CGRenderCollector & rendercollector;
    const ::NRadEngine::CActiveSceneSets * activesets;
    unsigned int sphereidx;
    float cameradist;
    unsigned __int64 shadowmapidx;
    unsigned __int64 dirlightidx;
    SGMeshCascadeRenderContext(::NRadEngine::CGRenderCollector &, const ::NRadEngine::CActiveSceneSets *, unsigned int, float, unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SGMeshCascadeRenderContext) == 40, "sizeof NRadEngine::SGMeshCascadeRenderContext");
static_assert(offsetof(::NRadEngine::SGMeshCascadeRenderContext, activesets) == 8, "offsetof NRadEngine::SGMeshCascadeRenderContext::activesets");
static_assert(offsetof(::NRadEngine::SGMeshCascadeRenderContext, sphereidx) == 16, "offsetof NRadEngine::SGMeshCascadeRenderContext::sphereidx");
static_assert(offsetof(::NRadEngine::SGMeshCascadeRenderContext, cameradist) == 20, "offsetof NRadEngine::SGMeshCascadeRenderContext::cameradist");
static_assert(offsetof(::NRadEngine::SGMeshCascadeRenderContext, shadowmapidx) == 24, "offsetof NRadEngine::SGMeshCascadeRenderContext::shadowmapidx");
static_assert(offsetof(::NRadEngine::SGMeshCascadeRenderContext, dirlightidx) == 32, "offsetof NRadEngine::SGMeshCascadeRenderContext::dirlightidx");
namespace NRadEngine {
class CGMesh {
public:
    const ::NRadEngine::CGMeshData * meshdata;
    ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> drawdatasets;
    ::NRadEngine::CTable<float> blendshapeweights;
    ::NRadEngine::SComputeBlendShapeEntry * computeblendshape;
    unsigned int needssortkey;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
protected:
    int OverrideBlendShapeBuffer(::NRadEngine::CGDrawData *);
    int OverrideBlendShapeBuffer(::NRadEngine::CGDrawDataSet &);
    unsigned int HasMorphTargets() const;
    void InitializeBlendShapes(unsigned int, unsigned int, const ::NRadEngine::CGBuffer *, const ::NRadEngine::CGBuffer *);
public:
    CGMesh()
        : meshdata(nullptr)
        , drawdatasets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , blendshapeweights(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
        , computeblendshape(nullptr)
        , needssortkey(0)
        , flags(0)
    {
    }
    ~CGMesh() { RAD_ASSERT(dbgdata == nullptr);}
    int Initialize(const ::NRadEngine::SGMeshInit &);
    int Shutdown();
    void SubmitBlendShapeBuffers();
    void Render(::NRadEngine::SGMeshRenderContext &, unsigned short) const;
    void RenderInstanced(::NRadEngine::SGMeshRenderContext &, unsigned short, unsigned short, const ::NRadEngine::C3Vector &) const;
    void RenderShadow(::NRadEngine::SGMeshShadowRenderContext &) const;
    void RenderShadowCascade(::NRadEngine::SGMeshCascadeRenderContext &, unsigned short) const;
    const ::NRadEngine::CGMeshData * MeshData() const;
    void SetReflectionProbeMap(const ::NRadEngine::SGProbeResources *, unsigned int);
    void SetInstanceCount(unsigned int, unsigned int);
    void SetInstanceCounts(const unsigned int *, const unsigned int *);
    void SetIndirectDrawArgs(const ::NRadEngine::SGIndirectArgs &, unsigned int, unsigned int, unsigned int);
    void SetLightMap(const ::NRadEngine::SGLightMapTextures *);
    void SetIrradiance(const ::NRadEngine::SGIrradianceQuery &);
    void OverrideInputBuffer(::NRadEngine::CSymbol64, ::NRadEngine::EShaderType, const ::NRadEngine::SGBufferInput *);
    void OverrideTexture(::NRadEngine::CSymbol64, ::NRadEngine::EShaderType, const ::NRadEngine::SGTexture *);
    unsigned __int64 ComputeVBDescSize() const;
    void InitializeVBDesc(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::CGRawVertexBuffer *, unsigned int, ::NRadEngine::CLinearAllocator &);
    const ::NRadEngine::CBox & AABB() const;
    const ::NRadEngine::CSphere & BoundingSphere() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned int HasBlendShapeWeights() const;
    const ::NRadEngine::CTable<float> & BlendShapeWeights() const;
    ::NRadEngine::CTable<float> & BlendShapeWeights();
    unsigned __int64 NumBlendShapes();
    unsigned int LightMapIndex() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & DrawDataSets();
    const ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & DrawDataSets() const;
};
}
static_assert(sizeof(::NRadEngine::CGMesh) == 136, "sizeof NRadEngine::CGMesh");
static_assert(offsetof(::NRadEngine::CGMesh, meshdata) == 0, "offsetof NRadEngine::CGMesh::meshdata");
static_assert(offsetof(::NRadEngine::CGMesh, drawdatasets) == 8, "offsetof NRadEngine::CGMesh::drawdatasets");
static_assert(offsetof(::NRadEngine::CGMesh, blendshapeweights) == 64, "offsetof NRadEngine::CGMesh::blendshapeweights");
static_assert(offsetof(::NRadEngine::CGMesh, computeblendshape) == 120, "offsetof NRadEngine::CGMesh::computeblendshape");
static_assert(offsetof(::NRadEngine::CGMesh, needssortkey) == 128, "offsetof NRadEngine::CGMesh::needssortkey");
static_assert(offsetof(::NRadEngine::CGMesh, flags) == 132, "offsetof NRadEngine::CGMesh::flags");

namespace NRadEngine {
}

#include "engine/libs/gs/data/cgmeshlistdata.h"
inline unsigned int NRadEngine::CGMesh::LightMapIndex() const { RAD_ASSERT(meshdata); return meshdata->lightmapindex; }
inline unsigned int NRadEngine::CGMesh::HasBlendShapeWeights() const { return blendshapeweights.Used() > 0; }
inline unsigned __int64 NRadEngine::CGMesh::NumBlendShapes() { return meshdata->morphcount; }

inline NRadEngine::SGMeshCascadeRenderContext::SGMeshCascadeRenderContext(::NRadEngine::CGRenderCollector &rendercollector, const ::NRadEngine::CActiveSceneSets *activesets, unsigned int sphereidx, float cameradist, unsigned __int64 shadowmapidx, unsigned __int64 dirlightidx) : rendercollector(rendercollector), activesets(activesets), sphereidx(sphereidx), cameradist(cameradist), shadowmapidx(shadowmapidx), dirlightidx(dirlightidx) {}

inline const ::NRadEngine::CBox & NRadEngine::CGMesh::AABB() const { RAD_ASSERT(meshdata != nullptr); return meshdata->aabb; }
inline const ::NRadEngine::CSphere & NRadEngine::CGMesh::BoundingSphere() const { RAD_ASSERT(meshdata != nullptr); return meshdata->sphere; }

namespace NRadEngine {
inline SGMeshRenderContext::SGMeshRenderContext(CGRenderCollector &rendercollector_, const C44Matrix &scenetransf_, const CActiveSceneSets *activesets_)
    : rendercollector(rendercollector_), scenetransf(scenetransf_), activesets(activesets_) {}
inline SGMeshShadowRenderContext::SGMeshShadowRenderContext(CGRenderCollector &rendercollector_, const CActiveSceneSets *activesets_, unsigned int shadowmapidx_, unsigned int shadowdrawmask_, float cameradist_)
    : rendercollector(rendercollector_), activesets(activesets_), shadowmapidx(shadowmapidx_), shadowdrawmask(shadowdrawmask_), cameradist(cameradist_), pad0(0)
{
}
}

inline const ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & NRadEngine::CGMesh::DrawDataSets() const { return drawdatasets; }
inline ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & NRadEngine::CGMesh::DrawDataSets() { return drawdatasets; }

#include "engine/libs/gs/cgmaterial.h"
namespace NRadEngine {
inline const CGMaterial &SGMeshInit::GetMaterial(unsigned int idx) const { return (*scenematerials)[idx]; }
inline const CGShaderSetInstance &SGMeshInit::GetShaderSet(unsigned int idx) const { return (*shadersets)[idx]; }
}

inline ::NRadEngine::CTable<float> & NRadEngine::CGMesh::BlendShapeWeights() { return blendshapeweights; }
