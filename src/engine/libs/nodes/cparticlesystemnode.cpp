#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gui/gui.h"

#include "engine/libs/nodes/cparticlesystemnode.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
void CParticleSystemNode::OnSimulationAfter(float elapsed) {
    C44Matrix pstransf(ToLocal());
    C44Matrix parentmatrix;
    for (CNode3D *nodeiter = static_cast<CNode3D *>(Parent()); nodeiter && nodeiter->Category() == CNode3D::Category_();
         nodeiter = static_cast<CNode3D *>(nodeiter->Parent()))
        parentmatrix *= C44Matrix(nodeiter->ToLocal());
    particlesystem.Transform() = pstransf;
    if (RealTimeSim())
        elapsed = CGlobal<CClock>::Instance()->RealTimeDelta();
    particlesystem.Update(elapsed, parentmatrix);
}
}
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/nodes/clevel.h"

namespace NRadEngine {
void CParticleSystemNode::Render(const SRenderContext &context) {
    C44Matrix pstransfinv;
    ToLocal().ToMatrixInverse(pstransfinv);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
        particlesystem.Render(*context.collector, pstransfinv * C44Matrix(FlattenedWorldTransform()), vpidx, nullptr);
}
}
