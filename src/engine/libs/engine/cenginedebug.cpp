#include "engine/libs/engine/cenginedebug.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
namespace NRadEngine {
int CEngineDebug::Initialize(CNodeUI *rootnodeui, CNode3D *rootnode3d) {
    for (unsigned __int64 i = 0; i < 64; ++i) {
        frametimebuffer[i] = 0;
        gputimebuffer[i] = 0.0f;
    }
    return 0;
}
int CEngineDebug::Shutdown() {
    hasrootuinode = 1;
    hasroot3dnode = 1;
    return 0;
}
}
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/cgshadowmappool.h"

#include "engine/libs/engine/cenginedebug.h"
namespace NRadEngine {
void CEngineDebug::AddDebugPrim(EDebugPrim primtype, C3Vector pos, C3Vector endpos, C3Vector rot, C3Vector scale, C4Vector color, C4Vector outlinecolor, const char *text) {
    SDebugPrim prim;
    prim.primtype = primtype;
    prim.pos = pos;
    prim.endpos = endpos;
    prim.scale = scale;
    prim.rot = rot;
    prim.color = color;
    prim.outlinecolor = outlinecolor;
    prim.text.Reset();
    prim.text.Append(text);
    debugprims.Grow(prim);
}
}

void NRadEngine::CEngineDebug::RemoveDebugPrims() { debugprims.RemoveAll(); }

#include "engine/libs/numerics/c33matrix.h"
namespace NRadEngine {
static C33Matrix kAxis(200.0f);
}
