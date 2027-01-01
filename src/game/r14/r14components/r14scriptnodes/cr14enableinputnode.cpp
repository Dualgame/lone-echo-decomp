#include "game/r14/r14components/r14scriptnodes/cr14enableinputnode.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "game/r14/r14utils/cr14utils.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14EnableInputNode::CR14EnableInputNode() {}
void NRadEngine::NRadGame::CR14EnableInputNode::Enter(const ::NRadEngine::NRadGame::SR14EnableInputNodeData &) {}

void NRadEngine::NRadGame::CR14EnableInputNode::Exit(const ::NRadEngine::NRadGame::SR14EnableInputNodeData &) {}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14EnableInputNode::Update(const SR14EnableInputNodeData &data) {
    CComponentHandle<CR14PlayerNavCS> hplayer;
    ComponentHandle(hplayer, CR14Utils::kActorIDPlayer, CR14PlayerNavCS::Identity_());
    if (hplayer.Valid()) {
        CR14PlayerNavCS::MT *navcs = hplayer.ComponentSystem<CR14PlayerNavCS>();
        const SCompactPoolHandle handle = hplayer.Component();
        if (data.inputall) {
            navcs->DeferredEnableFeature(handle, eR14PCFAll, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
        } else {
            if (data.inputgrableft)
                navcs->DeferredEnableFeature(handle, eR14PCFGrabLeft, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputgrabright)
                navcs->DeferredEnableFeature(handle, eR14PCFGrabRight, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputironmanleft)
                navcs->DeferredEnableFeature(handle, eR14PCFIronManLeft, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputironmanright)
                navcs->DeferredEnableFeature(handle, eR14PCFIronManRight, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputanalogleft)
                navcs->DeferredEnableFeature(handle, eR14PCFAnalogLeft, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputanalogright)
                navcs->DeferredEnableFeature(handle, eR14PCFAnalogRight, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputsync)
                navcs->DeferredEnableFeature(handle, eR14PCFSync, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputdetach)
                navcs->DeferredEnableFeature(handle, eR14PCFDetach, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputbumpers)
                navcs->DeferredEnableFeature(handle, eR14PCFBumpers, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputspeedboost)
                navcs->DeferredEnableFeature(handle, eR14PCFSpeedBoost, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
            if (data.inputbrake)
                navcs->DeferredEnableFeature(handle, eR14PCFBrake, (ER14PlayerDisableCategory)(1 << data.disablecategory), data.enable);
        }
    } else {
        do {
            CFixedStringT<256> actorname_(CR14Utils::kActorIDPlayer.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CR14EnableInputNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), CR14PlayerNavCS::Identity_().String());
            } while (0);
        } while (0);
    }
    return 0;
}
}}
