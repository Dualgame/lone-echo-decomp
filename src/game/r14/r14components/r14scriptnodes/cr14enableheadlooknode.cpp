#include "game/r14/r14components/r14scriptnodes/cr14enableheadlooknode.h"
#include "game/r14/r14components/cr14headlookcs.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableHeadlookNode::CR14EnableHeadlookNode() {}
namespace NRadEngine { namespace NRadGame {
void CR14EnableHeadlookNode::Enter(const SR14EnableHeadlookNodeData &data) {
    SActor actor;
    CncaGameSpace::MT *gs;
    if (!Actor(data.actorname, gs, actor)) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnableHeadlookNode couldn't find actor %s",
                                data.actorname.String());
        } while (0);
        return;
    }
    CR14HeadlookCS::MT *headlookcs = nullptr;
    CComponentHandle<CR14HeadlookCS> hheadlook(GameSpaceMT(kEmptySymbol), data.actorname, kEmptySymbol);
    if (hheadlook.Valid())
        headlookcs = hheadlook.ComponentSystem<CR14HeadlookCS>();
    if (headlookcs == nullptr) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnableHeadlookNode couldn't find an R14Headlook component system");
        } while (0);
        return;
    }
    const SCompactPoolHandle handle = hheadlook.Component();
    if (!headlookcs->IsComponentValid(handle)) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14EnableHeadlookNode couldn't find a R14Headlook component %s on actor %s",
                                data.componentname.String(), data.actorname.String());
        } while (0);
        return;
    }
    if (data.enable) {
        if (data.targetplayer) {
            headlookcs->TargetActor(handle, kEmptySymbol, kEmptySymbol, kEmptySymbol);
            headlookcs->TargetPlayer(handle, 1, data.playertargetposition);
        } else {
            headlookcs->TargetActor(handle, data.targetactor, data.targetactorgs, data.targetjoint);
            headlookcs->TargetPlayer(handle, 0, 0);
        }
        if (headlookcs->HeadLook(handle) != data.useheadlook)
            headlookcs->SetHeadLook(handle, data.useheadlook);
        if (headlookcs->SmoothPursuit(handle) != data.usesmoothpursuitmovement)
            headlookcs->SetSmoothPursuit(handle, data.usesmoothpursuitmovement);
        if (headlookcs->Saccade(handle) != data.usesaccademovement)
            headlookcs->SetSaccade(handle, data.usesaccademovement);
        if (headlookcs->Vergence(handle) != data.usevergencemovement)
            headlookcs->SetVergence(handle, data.usevergencemovement);
        if (headlookcs->Blinks(handle) != data.useblinks)
            headlookcs->SetBlinks(handle, data.useblinks);
        if (headlookcs->AdditiveHeadAnimations(handle) != data.useadditiveheadanimations)
            headlookcs->SetAdditiveHeadAnimation(handle, data.useadditiveheadanimations);
        if (data.ignoremaxextent)
            headlookcs->SetIgnoreMaxExtent(handle, data.ignoremaxextent);
    } else {
        headlookcs->SetHeadLook(handle, 0);
        headlookcs->SetSmoothPursuit(handle, 0);
        headlookcs->SetSaccade(handle, 0);
        headlookcs->SetVergence(handle, 0);
        headlookcs->SetBlinks(handle, 0);
        headlookcs->SetAdditiveHeadAnimation(handle, 0);
        headlookcs->SetIgnoreMaxExtent(handle, 0);
    }
}
}}

void NRadEngine::NRadGame::CR14EnableHeadlookNode::Exit(const ::NRadEngine::NRadGame::SR14EnableHeadlookNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14EnableHeadlookNode::Update(const ::NRadEngine::NRadGame::SR14EnableHeadlookNodeData &) { return 0; }
