#include "engine/libs/components/scriptnodes/cenablecollisionnode.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CEnableCollisionNode::CEnableCollisionNode() {}
void NRadEngine::CEnableCollisionNode::Enter(const ::NRadEngine::SEnableCollisionNodeData &) {}

void NRadEngine::CEnableCollisionNode::Exit(const ::NRadEngine::SEnableCollisionNodeData &) {}
namespace NRadEngine {
unsigned int CEnableCollisionNode::Update(const SEnableCollisionNodeData &data) {
    CComponentHandle<CPhysicsCS> hphysics;
    ComponentHandle(hphysics, data.actor, data.model);
    if (hphysics.Valid()) {
        CPhysicsCS::MT *physics = hphysics.ComponentSystem<CPhysicsCS>();
        CPhysicsCS::SEnableCollisionOpts opts(0);
        opts.enable = data.enable ? 1 : 0;
        opts.allbodies = 1;
        opts.affectstatics = data.statics ? 1 : 0;
        if (physics->GameSpaceMT()->LevelName() == RAD_SYM("stn_int_itc_liv") && hphysics.Component().index == 0)
            opts.affectstatics = 0;
        opts.affectdynamics = data.dynamics ? 1 : 0;
        opts.affectqueries = data.affectqueries ? 1 : 0;
        physics->DeferredEnableCollision(hphysics.Component(), opts, kEmptySymbol);
    } else
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableCollisionNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.model.String());
            } while (0);
        } while (0);
    return 0;
}
}
