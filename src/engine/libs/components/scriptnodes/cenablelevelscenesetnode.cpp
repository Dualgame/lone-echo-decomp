#include "engine/libs/components/scriptnodes/cenablelevelscenesetnode.h"

#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
void CEnableLevelSceneSetNode::PerformSetOperation(CncaGameSpace::MT *gs, unsigned int enable, unsigned int groupmask, unsigned int viewports) {
    if (!gs)
        return;
    if (enable) {
        if (lockowner) {
            if (isgroup)
                gs->DeferredForceActivateSceneSetGroup(setidx, viewports);
            else
                gs->DeferredForceActivateSceneSet(setidx, groupmask, viewports);
        } else {
            if (isgroup)
                gs->DeferredActivateSceneSetGroup(setidx, viewports);
            else
                gs->DeferredActivateSceneSet(setidx, groupmask, viewports);
        }
    } else {
        if (lockowner) {
            if (isgroup)
                gs->DeferredForceDeactivateSceneSetGroup(setidx, viewports);
            else
                gs->DeferredForceDeactivateSceneSet(setidx, groupmask, viewports);
        } else {
            if (isgroup)
                gs->DeferredDeactivateSceneSetGroup(setidx, viewports);
            else
                gs->DeferredDeactivateSceneSet(setidx, groupmask, viewports);
        }
    }
}
}
namespace NRadEngine {
void CEnableLevelSceneSetNode::Enter(const SEnableLevelSceneSetNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs) {
        setidx = gs->LookupSceneSetSet(data.name);
        if (setidx == -1) {
            setidx = gs->LookupSceneSetGroup(data.name);
            isgroup = 1;
        }
        viewportmask = data.viewportmask;
        if (setidx == -1) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ CEnableLevelSceneSetNode can't find set ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSet:              %s\n\tVPMask:           0x%x\n",
                                context->script->name.String(), context->currentnode, gs->LevelNameStr(), data.name.String(), data.viewportmask); } while (0);
            return;
        }
        if (data.behavior == 2)
            prevactivemask = gs->GetSceneSetActiveViewportMask(setidx);
        if (!gs->IsSceneSetLocked(setidx)) {
            gs->DeferredLockSceneSet(setidx);
            lockowner = 1;
        }
    } else {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ CEnableLevelSceneSetNode can't find level ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSet:              %s\n\tVPMask:           0x%x\n",
                            context->script->name.String(), context->currentnode, data.level.String(), data.name.String(), data.viewportmask); } while (0);
    }
}
}

namespace NRadEngine {
void CEnableLevelSceneSetNode::Exit(const SEnableLevelSceneSetNodeData &data) {
    if (setidx == -1)
        return;
    CncaGameSpace::MT *gamespace = GameSpaceMT(data.level);
    switch (data.behavior) {
    case 1:
        PerformSetOperation(gamespace, !data.enable, 0, viewportmask);
        break;
    case 2:
        if (data.enable)
            PerformSetOperation(gamespace, 0, 0, viewportmask & ~prevactivemask);
        else if (prevactivemask)
            PerformSetOperation(gamespace, 0, 0, prevactivemask);
        break;
    default:
        break;
    }
    if (lockowner && gamespace)
        gamespace->DeferredUnlockSceneSet(setidx);
}
}

namespace NRadEngine {
unsigned int CEnableLevelSceneSetNode::Update(const SEnableLevelSceneSetNodeData &data) {
    CncaGameSpace::MT *gs = GameSpaceMT(data.level);
    if (gs && setidx != -1 && viewportmask)
        PerformSetOperation(gs, data.enable, data.exclusive, viewportmask);
    return 0;
}
}
