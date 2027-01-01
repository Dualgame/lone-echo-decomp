#include "game/r14net/r14netcomponents/r14netscriptnodes/cr14netuserinvolumeexpression.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::NRadGame::CR14NetUserInVolumeExpression::CR14NetUserInVolumeExpression() : userid(::NRadEngine::CSymbol64((__int64)-1)), volume(::NRadEngine::CSymbol64((__int64)-1)) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetUserInVolumeExpression::operator()(SOutput &output, SScriptThread &context) const {
    CncaGameSpace::MT *gs = SComponentNodeUtils::GameSpaceMT(context, kEmptySymbol);
    const CR14NetGameMT *game = gs->GameMT<CR14Game>()->NetGameMT();
    const SR14NetUserId netuserid(userid);
    const SActorGUID actorguid = game->UserActor(netuserid);
    output.output = false;
    CComponentHandle<CTransformCS> xformcomphandle(gs, actorguid, kEmptySymbol);
    xformcomphandle.Find(gs, actorguid, kEmptySymbol);
    if (!xformcomphandle.Valid()) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14NetUserInVolumeExpression couldn't find valid transform component on actor");
        } while (0);
        return;
    }
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists &shapelists = gs->ShapeLists();
    const unsigned __int64 nboxes = shapelists.BoxCount(volume);
    const unsigned __int64 nspheres = shapelists.SphereCount(volume);
    const unsigned __int64 nshapes = nboxes + nspheres;
    if (nshapes == 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "CR14NetUserInVolumeExpression couldn't find volume %s",
                                volume.String());
        } while (0);
        return;
    }
    CTransfQ leveltoworld;
    gs->ComputeLevelToWorld(leveltoworld);
    CTransformCS::MT *xformcompsys = xformcomphandle.ComponentSystem<CTransformCS>();
    const C3Vector actorposition = xformcompsys->ComputeLocalToWorldTransfQ(xformcomphandle.Component()).T();
    if (nboxes > 0) {
        CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(nboxes, 0, stkalloc));
        shapelists.Boxes(volume, boxes);
        for (unsigned __int64 boxidx = 0, count = boxes.Used(); boxidx < count; ++boxidx) {
            const COBB *boxvolume = boxes[boxidx];
            if (boxvolume->Transform(leveltoworld).Intersects(actorposition)) {
                output.output = true;
                break;
            }
        }
    } else if (nspheres > 0) {
        CTable<const CSphere *> spheres(CMemParmsT<unsigned __int64>(nspheres, 0, stkalloc));
        shapelists.Spheres(volume, spheres);
        for (unsigned __int64 sphereidx = 0, count = spheres.Used(); sphereidx < count; ++sphereidx) {
            const CSphere *spherevolume = spheres[sphereidx];
            const CSphere worldsphere(spherevolume->c + leveltoworld.T(), spherevolume->r);
            if (worldsphere.Intersects(actorposition)) {
                output.output = true;
                break;
            }
        }
    }
}
}}
