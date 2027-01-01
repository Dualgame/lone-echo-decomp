#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "numerics/ctransf.h"
#include "containers/ccompactpool.h"
#include "physics/cphbody.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14playernavcs.h"

namespace NRadEngine { namespace NRadGame {
void CR14LevelTouchInteractCS::EnableIntegration(SCompactPoolHandle component, unsigned int enable) {
    CPhBody *body = PhBody(component);
    if (body)
        body->SetIntegrates(enable);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14LevelTouchInteractCS::InitR14TouchInteractCI(SR14TouchInteractCI &ci, const SR14LevelTouchInteractCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci = SR14TouchInteractCI();
    ci.dataidx = dataidx;
    ci.flags.Set(0x100);
    SR14TouchInteractCI &comp = components.Get(comphandle);
    comp.flags.Set(4);
    comp.flags.Clear(0x40);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14LevelTouchInteractCS::CR14LevelTouchInteractCS(const CComponentSystemInit &init) : CR14TouchInteractCS(init) {
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14LevelTouchInteractCS::Initialize() {
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14LevelTouchInteractCS::InitR14TouchInteractCI, 0));
    levelinteractcomps.Initialize(&components, *mspace);
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14LevelTouchInteractCI &ci = levelinteractcomps.entries[i];
        ci.frameage = 3;
        ci.bodytarget = CPhTarget();
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14LevelTouchInteractCS::Shutdown() {
    levelinteractcomps.Shutdown();
    components.Shutdown();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14LevelTouchInteractCS::UpdateBeforePhysics(SCompactPoolHandle component, const SPlayerState &playerstate) {
    SR14TouchInteractCI &comp = components.Get(component);
    CPhBody *heldbody = PhBody(component);
    if (!heldbody) {
        CR14PlayerNavCS::MT *playercs = comp.holder.ComponentSystem<CR14PlayerNavCS>();
        if (comp.heldbyarm[0])
            playercs->DeferredForceReleaseHeldObject(comp.holder.Component(), eLeftArm, 1);
        if (comp.heldbyarm[1])
            playercs->DeferredForceReleaseHeldObject(comp.holder.Component(), eRightArm, 1);
    } else {
        CR14TouchInteractCS::UpdateBeforePhysics(component, playerstate);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14LevelTouchInteractCS::UpdateEndOfFrameLevelInteracts() {
    CR14TouchInteractCS::UpdateEndOfFrame();
    for (unsigned short idx = components.numenabled - 1; idx != 0xffff; --idx) {
        SR14TouchInteractCI &holdable = components.entries[idx];
        SR14LevelTouchInteractCI &levelinteract = levelinteractcomps.entries[idx];
        if (holdable.Held()) {
            levelinteract.frameage = 0;
        } else {
            ++levelinteract.frameage;
            if (levelinteract.frameage >= 2) {
                levelinteract.bodytarget = CPhTarget();
                DisableComponent(components.HandleFromCompactIndex(idx), eEnableComponent);
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
SCompactPoolHandle CR14LevelTouchInteractCS::GetFreeHoldable(CPhBody *body) {
    RAD_ASSERT(components.entries != nullptr);
    for (unsigned short idx = 0; idx < components.numenabled; ++idx) {
        SR14LevelTouchInteractCI &levelinteract = levelinteractcomps.entries[idx];
        unsigned int reuseinteract = levelinteract.bodytarget == body->Target();
        if (kAllowDoubleGrabOnUnmoveables)
            reuseinteract &= CanPlayerMoveObject(components.HandleFromCompactIndex(idx));
        if (reuseinteract) {
            levelinteract.frameage = 0;
            return components.HandleFromCompactIndex(idx);
        }
    }
    if (components.numenabled < components.numitems) {
        const unsigned short idx = components.numenabled;
        SR14LevelTouchInteractCI &levelinteract = levelinteractcomps.entries[idx];
        levelinteract.frameage = 0;
        levelinteract.bodytarget = body->Target();
        SCompactPoolHandle poolhandle = components.HandleFromCompactIndex(idx);
        EnableComponent(poolhandle, eEnableComponent);
        return poolhandle;
    }
    RAD_ASSERT(false);
    return SCompactPoolHandle();
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14LevelTouchInteractCS::ComputeParentToWorldTransfQ(SCompactPoolHandle cmpt) const {
    return ComputeLevelToWorldTransfQ(cmpt);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14LevelTouchInteractCS::ComputeLocalToWorldTransfQ(SCompactPoolHandle cmpt) const {
    return TransformWorldImmediate(cmpt);
}
}}

namespace NRadEngine {
static CTransfQ CombineTransfQ(const CTransfQ &a, const CTransfQ &b)
{
    CTransfQ result = a;
    result.Append(b);
    return result;
}
CTransfQ NRadGame::CR14LevelTouchInteractCS::LocalTransform(SCompactPoolHandle component) const
{
    return CombineTransfQ(TransformWorldImmediate(component), ComputeWorldToParentTransfQ(component));
}
}

namespace NRadEngine { namespace NRadGame {
CPhTarget CR14LevelTouchInteractCS::PhTarget(SCompactPoolHandle component) const {
    return levelinteractcomps.Get(component).bodytarget;
}
}}
