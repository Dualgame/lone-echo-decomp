#include "engine/libs/components/scriptnodes/cplayanimationnode.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/animation/data/sanimspecdata.h"
#include "engine/libs/animation/canimevaluator.h"
#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::CPlayAnimationNode::CPlayAnimationNode() {}

namespace NRadEngine {
void CPlayAnimationNode::Enter(const SPlayAnimationNodeData &data) {
    ComponentHandle(hanim, data.actor, data.component);
    if (hanim.Valid()) {
        SPlayAnimSpec spec;
        data.animspec.FillSpec(spec);
        spec.startutime += TimeUS();
        CAnimationCS::MT *acs = hanim.ComponentSystem<CAnimationCS>();
        acs->DeferredPlayAnimation(hanim.Component(), spec, GameSpaceMT(kEmptySymbol)->LevelName(), &animtree, data.excludedjoints);
        marker = acs->DeferredMethodMarker();
    } else {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CPlayAnimationNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
    }
}
}

void NRadEngine::CPlayAnimationNode::Exit(const ::NRadEngine::SPlayAnimationNodeData &) {}

namespace NRadEngine {
unsigned int CPlayAnimationNode::Update(const SPlayAnimationNodeData &data) {
    if (!hanim.Valid())
        return 0;
    if (!marker.Ready())
        return 1;
    if (!(animtree.Valid() && animtree->Root() && animtree->GetPrimary()))
        return 0;
    if (animtree->Root()->IsFinished())
        return 0;
    if (animtree->GetPrimary()->Looping() || animtree->GetPrimary()->NeverFinish())
        return 0;
    if (GameSpaceMT(kEmptySymbol)->Initializing()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0,
                                "PlayAnimationNode can't block during initialization\n    Script: %s\n    Actor: %s\n    Animation: %s\n    Animset: %s",
                                context->script->name.String(), data.actor.String(), data.animspec.animid.name.String(), data.animspec.animid.animset.String());
        } while (0);
        return 0;
    }
    return 1;
}
}
