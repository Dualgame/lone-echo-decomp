#include "game/r14/r14components/cr14parentedconstraintcs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "components/ctransformcs.h"
#include "components/cphysicscs.h"
#include "nodes/cphysicsnode.h"

namespace NRadEngine { namespace NRadGame {
int CR14ParentedConstraintCS::InitParentedConstraintCI(SR14ParentedConstraintCI& ci, const SR14ParentedConstraintCD::SProperties& cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void* context)
{
    SActor actor(cd.lookup.actorid);
    ci.dataidx = dataidx;
    ci.transform.Find(gamespace, actor, kEmptySymbol);
    ci.physics.Find(gamespace, actor, kEmptySymbol);
    CTransformCS* transformcs = ci.transform.ComponentSystem<CTransformCS>();
    SCompactPoolHandle transformhandle = ci.transform.Component();
    ci.parenttransform = ci.transform.ComponentSystem<CTransformCS>()->Parent(ci.transform.Component());
    ci.parentphysics.Find(ci.parenttransform, kEmptySymbol);
    ci.parentnode = static_cast<const CNode3D*>(transformcs->Node(transformhandle)->Parent());
    ci.previouslocaltoparent = transformcs->LocalTransform(transformhandle);
    transformcs->DetachFromParent(transformhandle, 0);
    ci.attached = 0;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14ParentedConstraintCS::CR14ParentedConstraintCS(const CComponentSystemInit& init)
    : CComponentSystem(init), datatable(0) {}
}}

namespace NRadEngine { namespace NRadGame {
CR14ParentedConstraintCS::~CR14ParentedConstraintCS() {}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14ParentedConstraintCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    return InitializeComponentsFromData(datatable, components, &CR14ParentedConstraintCS::InitParentedConstraintCI, 0);
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14ParentedConstraintCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14ParentedConstraintCS::UpdateBeforePhysics() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14ParentedConstraintCI &ci = components.entries[i];
        unsigned int wakeup = 0;
        if (ci.parentphysics.Valid()) {
        } else if (ci.parenttransform.Valid()) {
            wakeup = ci.transform.ComponentSystem<CTransformCS>()->Node(ci.transform.Component())->AncestorTransformDirty();
        } else if (ci.parentnode) {
            wakeup = ci.parentnode->AncestorTransformDirty();
        }
        if (wakeup) ci.physics.ComponentSystem<CPhysicsCS>()->GetST()->WakeDescendants(ci.physics.Component());
        CPhysicsCS::MT *pcs = ci.physics.ComponentSystem<CPhysicsCS>();
        SCompactPoolHandle pcomp = ci.physics.Component();
        unsigned int enabled = pcs->Enabled(pcomp);
        if (ci.attached && enabled) {
            if (ci.parenttransform.Valid()) {
                ci.transform.ComponentSystem<CTransformCS>()->DeferredDetachFromParent(ci.transform.Component(), 0);
                ci.attached = 0;
            }
        } else if (!ci.attached && !enabled && ci.parenttransform.Valid()) {
            ci.transform.ComponentSystem<CTransformCS>()->DeferredAttachToTransform(ci.transform.Component(), ci.parenttransform, EAttachOffsetType(1), CTransfQ::identity, 0);
            ci.attached = 1;
        }
    }
}
}}

void NRadEngine::NRadGame::CR14ParentedConstraintCS::UpdateAfterPhysics() {}
