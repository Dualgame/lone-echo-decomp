#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgmaterial.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/cgrawvertexbuffer.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CGShaderSetInstance; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { struct SGDynamicMeshInit; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CGMaterial; }
namespace NRadEngine {
struct SGDynamicMeshInit {
public:
    ::NRadEngine::CSymbol64 material;
    unsigned __int64 maxverts;
    unsigned __int64 maxindices;
    unsigned int indexsize;
    unsigned int lightmask;
    unsigned int enableshadows;
    unsigned int transnoztest;
    ::NRadEngine::CAllocator * cpuallocator;
    ::NRadEngine::CAllocator * gpuallocator;
    SGDynamicMeshInit();
};
}
static_assert(sizeof(::NRadEngine::SGDynamicMeshInit) == 56, "sizeof NRadEngine::SGDynamicMeshInit");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, material) == 0, "offsetof NRadEngine::SGDynamicMeshInit::material");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, maxverts) == 8, "offsetof NRadEngine::SGDynamicMeshInit::maxverts");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, maxindices) == 16, "offsetof NRadEngine::SGDynamicMeshInit::maxindices");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, indexsize) == 24, "offsetof NRadEngine::SGDynamicMeshInit::indexsize");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, lightmask) == 28, "offsetof NRadEngine::SGDynamicMeshInit::lightmask");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, enableshadows) == 32, "offsetof NRadEngine::SGDynamicMeshInit::enableshadows");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, transnoztest) == 36, "offsetof NRadEngine::SGDynamicMeshInit::transnoztest");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, cpuallocator) == 40, "offsetof NRadEngine::SGDynamicMeshInit::cpuallocator");
static_assert(offsetof(::NRadEngine::SGDynamicMeshInit, gpuallocator) == 48, "offsetof NRadEngine::SGDynamicMeshInit::gpuallocator");
namespace NRadEngine {
class CGDynamicMesh {
public:
    ::NRadEngine::CGRawVertexBuffer vb;
    ::NRadEngine::CGRawIndexBuffer ib;
    ::NRadEngine::CGVertexFormat vformat;
    ::NRadEngine::CGMaterial material;
    const ::NRadEngine::CGShaderSetInstance * shaderset;
    ::NRadEngine::CGDynamicDrawData drawdata;
    ::NRadEngine::CGDynamicDrawData shadowdraw;
    ::NRadEngine::CGDynamicDrawData cascadedraw;
    ::NRadEngine::CGDynamicDrawData prepassdraw;
    unsigned int enableshadows;
    unsigned int transnoztest;
    unsigned int maxverts;
    unsigned int vtxsize;
    ::NRadEngine::CAllocator * cpuallocator;
    ::NRadEngine::CAllocator * gpuallocator;
    void *vtxmem;
    void *idxmem;
    unsigned int mainpool;
    unsigned int prepasspool;
    unsigned int shadowpool;
    unsigned int cascadepool;
    CGDynamicMesh();
    int Initialize(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::SGDynamicMeshInit &);
    int Shutdown();
    void Render(::NRadEngine::CGRenderCollector &, unsigned __int64, unsigned __int64, const ::NRadEngine::C44Matrix &);
    void RenderShadows(::NRadEngine::CGRenderCollector &, unsigned __int64, unsigned __int64, const ::NRadEngine::C44Matrix &, unsigned int);
    void RenderCascade(::NRadEngine::CGRenderCollector &, unsigned __int64, unsigned __int64, const ::NRadEngine::C44Matrix &);
    void *MapVertices();
    void UnmapVertices();
    void *MapIndices();
    void UnmapIndices();
    const ::NRadEngine::CGVertexFormat & VertexFormat();
    unsigned __int64 MaxVertices();
    unsigned __int64 MaxIndices();
    unsigned int IsShadowCasting() const;
    ::NRadEngine::CGMaterial & Material();
    const ::NRadEngine::CGMaterial & Material() const;
};
}
static_assert(sizeof(::NRadEngine::CGDynamicMesh) == 3264, "sizeof NRadEngine::CGDynamicMesh");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, vb) == 0, "offsetof NRadEngine::CGDynamicMesh::vb");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, ib) == 48, "offsetof NRadEngine::CGDynamicMesh::ib");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, vformat) == 96, "offsetof NRadEngine::CGDynamicMesh::vformat");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, material) == 392, "offsetof NRadEngine::CGDynamicMesh::material");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, shaderset) == 536, "offsetof NRadEngine::CGDynamicMesh::shaderset");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, drawdata) == 544, "offsetof NRadEngine::CGDynamicMesh::drawdata");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, shadowdraw) == 1208, "offsetof NRadEngine::CGDynamicMesh::shadowdraw");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, cascadedraw) == 1872, "offsetof NRadEngine::CGDynamicMesh::cascadedraw");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, prepassdraw) == 2536, "offsetof NRadEngine::CGDynamicMesh::prepassdraw");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, enableshadows) == 3200, "offsetof NRadEngine::CGDynamicMesh::enableshadows");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, transnoztest) == 3204, "offsetof NRadEngine::CGDynamicMesh::transnoztest");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, maxverts) == 3208, "offsetof NRadEngine::CGDynamicMesh::maxverts");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, vtxsize) == 3212, "offsetof NRadEngine::CGDynamicMesh::vtxsize");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, cpuallocator) == 3216, "offsetof NRadEngine::CGDynamicMesh::cpuallocator");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, gpuallocator) == 3224, "offsetof NRadEngine::CGDynamicMesh::gpuallocator");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, vtxmem) == 3232, "offsetof NRadEngine::CGDynamicMesh::vtxmem");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, idxmem) == 3240, "offsetof NRadEngine::CGDynamicMesh::idxmem");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, mainpool) == 3248, "offsetof NRadEngine::CGDynamicMesh::mainpool");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, prepasspool) == 3252, "offsetof NRadEngine::CGDynamicMesh::prepasspool");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, shadowpool) == 3256, "offsetof NRadEngine::CGDynamicMesh::shadowpool");
static_assert(offsetof(::NRadEngine::CGDynamicMesh, cascadepool) == 3260, "offsetof NRadEngine::CGDynamicMesh::cascadepool");

inline void NRadEngine::CGDynamicMesh::UnmapIndices() {}
inline void NRadEngine::CGDynamicMesh::UnmapVertices() {}
