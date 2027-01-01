#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"
#include "components/cparticleforcecs.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "components/ctransformcs.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "gs/data/sggpupsysdata.h"
#include "essentials/safecast.h"
#include <stddef.h>
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitParticleForceCI {
public:
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitParticleForceCI) == 8, "sizeof NRadEngine::SInitParticleForceCI");
static_assert(offsetof(::NRadEngine::SInitParticleForceCI, tcs) == 0, "offsetof NRadEngine::SInitParticleForceCI::tcs");
#include <float.h>
#include "gs/compute/cggpupsystemrenderer.h"
#include "numerics/ctransf.h"
#include "numerics/cmath.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine {
int SParticleForceCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(height);
    s.Copy(radius);
    s.Copy(killradius);
    s.Copy(magnitude);
    return 0;
}
}

namespace NRadEngine {
int CParticleForceCS::InitParticleForceCI(SParticleForceCI &ci, const SParticleForceCD::SProperties &properties, SComponentID id, SCompactPoolHandle, unsigned __int64 dataidx, void *compinit)
{
    ci.dataidx = uint32_(dataidx);
    ci.forceidx = uint32_(forces.Used());
    CTransformCS *tcs = *static_cast<CTransformCS **>(compinit);
    ci.htransf = tcs->Component(id.actor, kEmptySymbol);
    forces.Grow(SGGPUPSysForce());
    SGGPUPSysForce &force = forces[ci.forceidx];
    force.forcetype = static_cast<SGGPUPSysForce::EForceType>(properties.forcetype);
    force.filterid = properties.filterid;
    ci.height = properties.height;
    ci.radius = properties.radius;
    ci.killradius = properties.killradius;
    ci.magnitude = properties.magnitude;
    return 0;
}
}

namespace NRadEngine {
int CParticleForceCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CParticleForceCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
CParticleForceCS::CParticleForceCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr) {}
}

namespace NRadEngine {
CParticleForceCS::~CParticleForceCS() {}
}

namespace NRadEngine {
int CParticleForceCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    CTransformCS *context = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    const unsigned __int64 numforces = NumComponentInstancesFromData(datatable);
    forces.Init(numforces, 0, &Allocator());
    return InitializeComponentsFromData(datatable, components, &CParticleForceCS::InitParticleForceCI, &context);
}
}

namespace NRadEngine {
int CParticleForceCS::Shutdown()
{
    components.Shutdown();
    forces.Reset(0);
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CParticleForceCS::Update()
{
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();
    CGlobal<CGGPUPSystemRenderer> renderer(nullptr);
    for (unsigned __int64 i = 0; i < components.numenabled; ++i) {
        SParticleForceCI &ci = components.entries[i];
        CTransfQ transf = tcs->ComputeLocalToWorldTransfQ(ci.htransf);
        C3Vector pos = transf.T();
        float scale = transf.S();
        C3Vector axis = transf.R() * C3Vector::unity;
        axis *= CMath::Min(ci.height * 0.5f * scale, FLT_EPSILON);
        SGGPUPSysForce &force = forces[ci.dataidx];
        force.pos = pos - axis;
        force.endpos = pos + axis;
        force.radius = ci.radius * scale;
        force.killradius = ci.killradius * scale;
        force.magnitude = ci.magnitude * scale;
        renderer->AddForce(&force);
    }
}
}
