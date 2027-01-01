#include "nodes/cdynamicmeshnode.h"
#include "numerics/c34matrix.h"
#include "numerics/c44matrix.h"
#include "gui/gui.h"
#include "scene/c3dscenegraph.h"

namespace NRadEngine {
void CDynamicMeshNode::Render(const SRenderContext & context) {
    if (!numvertices || !numindices)
        return;
    mesh.Render(*context.collector, numvertices, numindices,
                C44Matrix(FlattenedWorldTransform()));
}
}

#include "engine/libs/gui/gui.h"
namespace NRadEngine {
void CDynamicMeshNode::RenderShadows(const SRenderContext &context, unsigned int shadowmapidx)
{
    if (numvertices && numindices)
        mesh.RenderShadows(*context.collector, numvertices, numindices, C44Matrix(FlattenedWorldTransform()), shadowmapidx);
}
void CDynamicMeshNode::RenderCascade(const SRenderContext &context)
{
    if (numvertices && numindices)
        mesh.RenderCascade(*context.collector, numvertices, numindices, C44Matrix(FlattenedWorldTransform()));
}
}
