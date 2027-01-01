#include "gs/cgrenderpool.h"
#include "containers/radixsort.h"

namespace NRadEngine {
void CGRenderPool::SortDescendingUint32()
{
    const unsigned __int64 primcount = primkeys.Used();
    if (primcount < 2)
        return;
    CTable<unsigned int> &unsorted = *renderorder;
    CTable<unsigned int> &sorted = &indices1 == renderorder ? indices2 : indices1;
    unsigned int *data = &primkeys[0].u;
    for (unsigned __int64 i = 0; i < primcount; ++i)
        data[i] = ~data[i];
    RadixSortIndices(data, &unsorted[0], &sorted[0], primcount, 0);
    renderorder = &sorted;
}
}

namespace NRadEngine {
static const char *kRenderPoolNames[CGRenderPool::kNumRenderPools] = {
    "Prepass Opaques", "Prepass Alpha Tested", "Skydome Prepass", "Prepass Solid Transparents", "Prepass Outlines Depth-Fail 0", "Prepass Outlines Depth-Fail 1",
    "Prepass Outlines Depth-Fail 2", "Prepass Outlines Depth-Fail 3", "Skirts", "Alternate FX Geo", "Forward Opaques", "Opaque Alpha-Tested", "Transparents",
    "Forward Opaques Timed", "Opaque Alpha-Tested Timed", "Transparents Timed", "LowResTransparents", "Dynamic Transparents (No ZTest)", "Refraction", "Skydome",
    "Velocity", "Transparents (Post AA)", "Particles", "Low-res Particles", "Light Shafts (Back Face)", "Light Shafts (Front Face)", "Air light (Back Face)",
    "Air light (Front Face)", "Directional Air Light", "Debug Opaques", "Debug Transparents", "Prepass Dynamic Opaques", "Dynamic Forward Opaques",
    "Dynamic Transparents", "Cascaded Shadow Map Geometry", "Cascaded Shadow Map Instanced", "Cascaded Shadow Map Dynamics", "Cascaded Shadow Map Geo 2",
    "Cascaded Shadow Map Instanced Geo 2", "Outlines", "Outlines Depth-Fail 0", "Outlines Depth-Fail 1", "Outlines Depth-Fail 2", "Outlines Depth-Fail 3",
    "Outlines (Legacy)", "Shadow Map Geometry", "Shadow Map Instanced", "Shadow Map Dynamics", "Debug 2D", "Opaques 2D", "Transparents 2D", "Text", "UI2" };
const char *CGRenderPool::RenderPoolName(ERenderPool pool) { return kRenderPoolNames[pool]; }
}
