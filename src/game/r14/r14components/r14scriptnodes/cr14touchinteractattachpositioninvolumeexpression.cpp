#include "game/r14/r14components/r14scriptnodes/cr14touchinteractattachpositioninvolumeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/cmodelcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
namespace NRadEngine { namespace NRadGame {
void CR14TouchInteractAttachPositionInVolumeExpression::operator()(SOutput &output, SScriptThread &context) const {
    CComponentHandle<CR14TouchInteractCS> touch;
    CComponentHandle<CModelCS> model;
    SComponentNodeUtils::ComponentHandle(context, touch, actor, kEmptySymbol);
    SComponentNodeUtils::ComponentHandle(context, model, actor, kEmptySymbol);
    if (!touch.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractAttachPositionInVolumeExpression couldn't find valid touch component on actor %s",
                                actor.String());
        } while (0);
        return;
    }
    if (!model.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractAttachPositionInVolumeExpression couldn't find valid model component on actor %s",
                                actor.String());
        } while (0);
        return;
    }
    CThreadData<CStackAllocator, 0> stackalloc;
    CModelCS::MT *mcs = model.ComponentSystem<CModelCS>();
    const SShapeLists &shapes = mcs->ShapeLists(model.Component());
    CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(shapes.BoxCount(volume), 0, stackalloc));
    shapes.Boxes(volume, boxes);
    if (boxes.Used() == 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14TouchInteractAttachPositionInVolumeExpression couldn't find volume %s on actor %s",
                                volume.String(), actor.String());
        } while (0);
        return;
    }
    output.output = false;
    CR14TouchInteractCS::MT *tics = touch.ComponentSystem<CR14TouchInteractCS>();
    const SCompactPoolHandle ticomp = touch.Component();
    if (tics->Held(ticomp)) {
        const EArm arm = tics->GrabbedByArm(ticomp, eLeftArm) ? eLeftArm : eRightArm;
        const C3Vector attachpos = CTransfQ::Combine(tics->AttachObjectToHandTransform(ticomp, arm).Inverse(), tics->ComputeLocalToWorldTransfQ(ticomp)).T();
        for (unsigned __int64 i = 0, count = boxes.Used(); i < count; ++i) {
            const COBB worldbox = boxes[i]->Transform(mcs->ComputeLocalToWorldTransfQ(model.Component()));
            if (worldbox.Encloses(attachpos)) {
                output.output = true;
                break;
            }
        }
    }
}
}}
