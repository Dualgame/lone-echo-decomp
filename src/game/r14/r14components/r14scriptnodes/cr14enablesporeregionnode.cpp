#include "game/r14/r14components/r14scriptnodes/cr14enablesporeregionnode.h"
#include "components/scriptnodes/ccomponentscriptnode.h"
#include "containers/cstackallocator.h"
#include "containers/ctable.h"
#include "game/cncagamespace.h"
#include "game/r14/r14components/cr14biosporecs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/input/cinputdevice.h"
#include "logging/writelog.h"
#include "numerics/cobb.h"
#include "numerics/ctransf.h"
#include "threading/cthreaddata.h"
#include "runtime/data/sshapelist.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::NRadGame::CR14EnableSporeRegionNode::CR14EnableSporeRegionNode() {}

namespace NRadEngine { namespace NRadGame {
void CR14EnableSporeRegionNode::Enter(const SR14EnableSporeRegionNodeData &data)
{
    CncaGameSpace::MT *gamespace = GameSpaceMT(kEmptySymbol);
    CThreadData<CStackAllocator, 0> stkalloc;
    const SShapeLists &shapelists = gamespace->ShapeLists();
    const unsigned __int64 nshapes = shapelists.BoxCount(data.volumename);
    if (nshapes == 0) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0,
                            "~ CR14EnableSporeRegionNode can't find volume ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tVolume:           %s\n",
                            context->script->name.String(), context->currentnode, gamespace->LevelNameStr(), data.volumename.String()); } while (0);
        return;
    }

    CTable<const COBB *> boxes(CMemParmsT<unsigned __int64>(nshapes, 0, stkalloc));
    shapelists.Boxes(data.volumename, boxes);
    COBB volume = *boxes[0];
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToWorld(leveltoworld);
    volume = volume.Transform(leveltoworld);
    CR14BioSporeCS::GlobalEnableRegion(gamespace, volume, data.enable);
}
}}

void NRadEngine::NRadGame::CR14EnableSporeRegionNode::Exit(const ::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData &) {}
unsigned int NRadEngine::NRadGame::CR14EnableSporeRegionNode::Update(const ::NRadEngine::NRadGame::SR14EnableSporeRegionNodeData &) { return 0; }
