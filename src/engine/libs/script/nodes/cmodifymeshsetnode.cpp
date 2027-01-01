#include "engine/libs/script/nodes/cmodifymeshsetnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/nodes/cmodel.h"

namespace NRadEngine {
void CModifyMeshSetNode::Enter(const SModifyMeshSetNodeData &data) {
    CModel *model = Lookup<CModel>(data.actor, data.attachment);
    if (model != nullptr) {
        CGScene &scene = model->Scene();
        if (data.name == kEmptySymbol) {
            if (data.deactivate)
                scene.ActivateAllSets();
            else
                scene.DeactivateAllSets();
        } else {
            const unsigned int setidx = scene.Data().Sets().LookupSet(data.name);
            if (setidx == 0xffffffff) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Script attempting to modify missing mesh set 0x%llx, operation ignored", (unsigned __int64)data.name); } while (0);
            } else {
                if (data.exclusive) {
                    if (data.deactivate)
                        scene.ActivateAllSets();
                    else
                        scene.DeactivateAllSets();
                }
                if (data.deactivate)
                    scene.DeactivateSet(setidx, 0, 0xffffffff);
                else
                    scene.ActivateSet(setidx, 0, 0xffffffff);
            }
        }
    }
}
}
