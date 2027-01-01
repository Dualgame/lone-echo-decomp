#pragma once

#include "engine/libs/gs/cgdynamicmesh.h"
#include "engine/libs/nodes/cnode3d.h"
#include <stddef.h>
namespace NRadEngine { struct SGDynamicMeshInit; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CGDynamicMesh; }
namespace NRadEngine {
class CDynamicMeshNode : public ::NRadEngine::CNode3D {
public:
    unsigned __int64 numvertices;
    unsigned __int64 numindices;
    ::NRadEngine::CGDynamicMesh mesh;
    CDynamicMeshNode();
    virtual ~CDynamicMeshNode();
    int Initialize(const ::NRadEngine::SGDynamicMeshInit &);
    int Initialize(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::SGDynamicMeshInit &);
    void Shutdown();
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void Render(const ::NRadEngine::SRenderContext &);
    void RenderShadows(const ::NRadEngine::SRenderContext &, unsigned int);
    void RenderCascade(const ::NRadEngine::SRenderContext &);
    ::NRadEngine::CGDynamicMesh & Mesh();
    void SetRenderSize(unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CDynamicMeshNode) == 3432, "sizeof NRadEngine::CDynamicMeshNode");
static_assert(offsetof(::NRadEngine::CDynamicMeshNode, numvertices) == 152, "offsetof NRadEngine::CDynamicMeshNode::numvertices");
static_assert(offsetof(::NRadEngine::CDynamicMeshNode, numindices) == 160, "offsetof NRadEngine::CDynamicMeshNode::numindices");
static_assert(offsetof(::NRadEngine::CDynamicMeshNode, mesh) == 168, "offsetof NRadEngine::CDynamicMeshNode::mesh");

inline ::NRadEngine::CGDynamicMesh & NRadEngine::CDynamicMeshNode::Mesh() { return mesh; }
