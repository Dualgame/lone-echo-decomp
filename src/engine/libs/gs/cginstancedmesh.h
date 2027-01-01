#pragma once

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgmesh.h"
#include <stddef.h>
namespace NRadEngine { class CGBuffer; }
namespace NRadEngine { struct SGLightMapTextures; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGMeshRenderContext; }
namespace NRadEngine { struct SGInstancedMeshInit; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGRawVertexBuffer; }
namespace NRadEngine { class CLinearAllocator; }
namespace NRadEngine { class CGDrawDataSet; }
namespace NRadEngine { struct SGMeshCascadeRenderContext; }
namespace NRadEngine { struct SGMeshShadowRenderContext; }
namespace NRadEngine {
struct SGInstancedMeshInit : public ::NRadEngine::SGMeshInit {
public:
    unsigned int instancecount = 0;
    unsigned int totalnuminstances = 0;
    const ::NRadEngine::CGBuffer *visbuffers = nullptr;
    const ::NRadEngine::CGBuffer *globaldatabuffer = nullptr;
    const ::NRadEngine::CGBuffer *lodfadeamtbuffer = nullptr;
    const ::NRadEngine::CGBuffer *lodfadeoffsbuffer = nullptr;
    const ::NRadEngine::SGLightMapTextures *lightmaptextures = nullptr;
    unsigned __int64 numlightmaptextures = 0;
    const ::NRadEngine::SGBufferInput *offsetbuffer = nullptr;
};
}
static_assert(sizeof(::NRadEngine::SGInstancedMeshInit) == 200, "sizeof NRadEngine::SGInstancedMeshInit");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, instancecount) == 136, "offsetof NRadEngine::SGInstancedMeshInit::instancecount");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, totalnuminstances) == 140, "offsetof NRadEngine::SGInstancedMeshInit::totalnuminstances");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, visbuffers) == 144, "offsetof NRadEngine::SGInstancedMeshInit::visbuffers");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, globaldatabuffer) == 152, "offsetof NRadEngine::SGInstancedMeshInit::globaldatabuffer");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, lodfadeamtbuffer) == 160, "offsetof NRadEngine::SGInstancedMeshInit::lodfadeamtbuffer");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, lodfadeoffsbuffer) == 168, "offsetof NRadEngine::SGInstancedMeshInit::lodfadeoffsbuffer");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, lightmaptextures) == 176, "offsetof NRadEngine::SGInstancedMeshInit::lightmaptextures");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, numlightmaptextures) == 184, "offsetof NRadEngine::SGInstancedMeshInit::numlightmaptextures");
static_assert(offsetof(::NRadEngine::SGInstancedMeshInit, offsetbuffer) == 192, "offsetof NRadEngine::SGInstancedMeshInit::offsetbuffer");
namespace NRadEngine {
class CGInstancedMesh {
public:
    ::NRadEngine::CGMesh mesh;
    const ::NRadEngine::SGBufferInput * offsetsbuffer;
    ::NRadEngine::CGBuffer irrcbuffer;
    const ::NRadEngine::CGBuffer * visbuffer;
    const ::NRadEngine::CGBuffer * globaldatabuffer;
    const ::NRadEngine::CGBuffer * lodfadeamtbuffer;
    const ::NRadEngine::CGBuffer * lodfadeoffsbuffer;
    unsigned int instancecount;
    ::NRadEngine::SPad<4> _pad0;
protected:
    void RenderCommon(::NRadEngine::SGMeshRenderContext &);
public:
    CGInstancedMesh()
        : mesh(), offsetsbuffer(nullptr), irrcbuffer(), visbuffer(nullptr), globaldatabuffer(nullptr), lodfadeamtbuffer(nullptr), lodfadeoffsbuffer(nullptr), instancecount(0), _pad0(0) {}
    ~CGInstancedMesh();
    int Initialize(const ::NRadEngine::SGInstancedMeshInit &);
    int Shutdown();
    unsigned __int64 ComputeVBDescSize() const;
    void InitializeVBDesc(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::CGRawVertexBuffer *, unsigned int, ::NRadEngine::CLinearAllocator &);
    unsigned int InstanceCount() const;
    ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & DrawDataSets();
    const ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & DrawDataSets() const;
    void SetInstanceCounts(const unsigned int *, const unsigned int *);
    void Render(::NRadEngine::SGMeshRenderContext &, unsigned short, unsigned short);
    void RenderShadowCascade(::NRadEngine::SGMeshCascadeRenderContext &, unsigned short);
    void RenderShadow(::NRadEngine::SGMeshShadowRenderContext &);
};
}
static_assert(sizeof(::NRadEngine::CGInstancedMesh) == 232, "sizeof NRadEngine::CGInstancedMesh");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, mesh) == 0, "offsetof NRadEngine::CGInstancedMesh::mesh");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, offsetsbuffer) == 136, "offsetof NRadEngine::CGInstancedMesh::offsetsbuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, irrcbuffer) == 144, "offsetof NRadEngine::CGInstancedMesh::irrcbuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, visbuffer) == 192, "offsetof NRadEngine::CGInstancedMesh::visbuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, globaldatabuffer) == 200, "offsetof NRadEngine::CGInstancedMesh::globaldatabuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, lodfadeamtbuffer) == 208, "offsetof NRadEngine::CGInstancedMesh::lodfadeamtbuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, lodfadeoffsbuffer) == 216, "offsetof NRadEngine::CGInstancedMesh::lodfadeoffsbuffer");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, instancecount) == 224, "offsetof NRadEngine::CGInstancedMesh::instancecount");
static_assert(offsetof(::NRadEngine::CGInstancedMesh, _pad0) == 228, "offsetof NRadEngine::CGInstancedMesh::_pad0");

#include "engine/libs/gs/cgmesh.h"
#include "engine/libs/containers/ctablext.h"
inline NRadEngine::CGInstancedMesh::~CGInstancedMesh() {}

namespace NRadEngine {
}

inline unsigned __int64 NRadEngine::CGInstancedMesh::ComputeVBDescSize() const { return mesh.ComputeVBDescSize(); }
inline ::NRadEngine::CTableXT<::NRadEngine::CGDrawDataSet> & NRadEngine::CGInstancedMesh::DrawDataSets() { return mesh.DrawDataSets(); }
inline void NRadEngine::CGInstancedMesh::RenderCommon(::NRadEngine::SGMeshRenderContext &) {}
