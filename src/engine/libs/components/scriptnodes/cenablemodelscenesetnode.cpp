#include "engine/libs/components/cmodelcs.h"
#include "components/scriptnodes/cenablemodelscenesetnode.h"
#include "components/cmodelcs.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
void CEnableModelSceneSetNode::PerformSetOperation(unsigned int enable, unsigned int groupmask, unsigned int viewports) {
    if (hmodel.Valid()) {
        CModelCS *cs = hmodel.ComponentSystem<CModelCS>();
        SCompactPoolHandle comp = hmodel.Component();
        if (enable) {
            if (lockowner) {
                if (isgroup)
                    cs->DeferredForceActivateSceneSetGroup(comp, setidx, viewports);
                else
                    cs->DeferredForceActivateSceneSet(comp, setidx, groupmask, viewports);
            } else {
                if (isgroup)
                    cs->DeferredActivateSceneSetGroup(comp, setidx, viewports);
                else
                    cs->DeferredActivateSceneSet(comp, setidx, groupmask, viewports);
            }
        } else {
            if (lockowner) {
                if (isgroup)
                    cs->DeferredForceDeactivateSceneSetGroup(comp, setidx, viewports);
                else
                    cs->DeferredForceDeactivateSceneSet(comp, setidx, groupmask, viewports);
            } else {
                if (isgroup)
                    cs->DeferredDeactivateSceneSetGroup(comp, setidx, viewports);
                else
                    cs->DeferredDeactivateSceneSet(comp, setidx, groupmask, viewports);
            }
        }
    }
}
}

namespace NRadEngine {
void CEnableModelSceneSetNode::Enter(const SEnableModelSceneSetNodeData &data) {
    ComponentHandle(hmodel, data.actor, data.model);
    if (hmodel.Valid()) {
        CModelCS::MT *mcs = hmodel.ComponentSystem<CModelCS>();
        SCompactPoolHandle model = hmodel.Component();
        setidx = mcs->LookupSceneSetSet(model, data.name);
        if (setidx == -1) {
            setidx = mcs->LookupSceneSetGroup(model, data.name);
            isgroup = 1;
        }
        viewportmask = data.viewportmask;
        if (setidx == -1) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CEnableModelSceneSetNode can't find set ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tActor:            %s\n\tModel:            %s\n\tSet:              %s\n\tVPMask:           0x%x\n",
                                    context->script->name.String(), context->currentnode, data.actor.String(), data.model.String(), data.name.String(), data.viewportmask);
            } while (0);
            return;
        }
        if (data.behavior == 2)
            prevactivemask = mcs->GetSceneSetActiveMaskBit(model, setidx);
        if (!mcs->IsSceneSetLocked(model, setidx)) {
            mcs->DeferredLockSceneSet(model, setidx);
            lockowner = 1;
        }
    } else {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "EnableModelSceneSetNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.model.String());
            } while (0);
        } while (0);
    }
}
}

namespace NRadEngine {
void CEnableModelSceneSetNode::Exit(const SEnableModelSceneSetNodeData& data)
{
    if (setidx == -1) return;
    switch (data.behavior) {
    case 1:
        PerformSetOperation(!data.enable, 0, viewportmask);
        break;
    case 2:
        if (data.enable) PerformSetOperation(0, 0, ~prevactivemask & viewportmask);
        else if (prevactivemask) PerformSetOperation(1, 0, prevactivemask);
        break;
    }
    if (lockowner && hmodel.Valid())
        hmodel.ComponentSystem<CModelCS>()->DeferredUnlockSceneSet(hmodel.Component(), setidx);
}
}

namespace NRadEngine {
unsigned int CEnableModelSceneSetNode::Update(const SEnableModelSceneSetNodeData &data) {
    if (hmodel.Valid() && setidx != -1 && viewportmask)
        PerformSetOperation(data.enable, data.exclusive, viewportmask);
    return 0;
}
}
