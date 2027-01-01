#include "engine/libs/components/scriptnodes/csyncnode.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"

NRadEngine::CSyncNode::CSyncNode() {}

namespace NRadEngine {
void CSyncNode::Enter(const SSyncNodeData &data) {
    ComponentHandle(sync, data.self, kEmptySymbol);
    if (!sync.Valid())
        ComponentHandle(sync, data.target, kEmptySymbol);
    if (sync.Valid()) {
        SSyncSetup setup;
        setup.groupname = data.groupname;
        setup.self = data.self;
        setup.selfjoint = data.selfjoint;
        setup.selfrefpoint = data.selfrefpoint;
        CncaGameSpace::MT *tempgamespace = GameSpaceMT(kEmptySymbol);
        SActor tempactor;
        setup.selfgamespace = Actor(data.self, tempgamespace, tempactor) ? tempgamespace->LevelName() : kEmptySymbol;
        setup.target = data.target;
        setup.targetjoint = data.targetjoint;
        setup.targetrefpoint = data.targetrefpoint;
        tempgamespace = GameSpaceMT(kEmptySymbol);
        setup.targetgamespace = Actor(data.target, tempgamespace, tempactor) ? tempgamespace->LevelName() : kEmptySymbol;
        if (data.targettransform != kEmptySymbol) {
            const SShapeLists &shapelists = GameSpaceMT(kEmptySymbol)->ShapeLists();
            const unsigned __int64 ntransforms = shapelists.TransformCount(data.targettransform);
            if (ntransforms > 0) {
                CThreadData<CStackAllocator, 0> stkalloc;
                CTable<const CTransfQ *> transforms(CMemParmsT<unsigned __int64>(ntransforms, 0, stkalloc));
                shapelists.Transforms(data.targettransform, transforms);
                CTransfQ leveltoworld;
                GameSpaceMT(kEmptySymbol)->ComputeLevelToWorld(leveltoworld);
                setup.targettransform = CTransfQ::Combine(*transforms[0], leveltoworld);
                setup.flags.Set(2);
            } else {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncNode can't find transform in level ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tTransform:        %s\n",
                                        context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.targettransform.String());
                } while (0);
                return;
            }
        }
        setup.selfpercent = SCompromiseData(data.selfpercent);
        setup.targetpercent = SCompromiseData(data.targetpercent);
        setup.time = data.synctime;
        setup.rotationfirstblendtime = data.rotationfirstblendtime;
        setup.flags.SetTo(1, data.primary);
        setup.flags.SetTo(0x10, data.reversesynconcomplete);
        setup.flags.Set(0xc);
        setup.flags.SetTo(0x20, data.synctranslation);
        setup.flags.SetTo(0x40, data.syncrotation);
        setup.flags.SetTo(0x80, data.usepushout);
        CncaGameSpace::MT *targetgamespace = GameSpaceMT(kEmptySymbol)->GameSpaceMT(setup.targetgamespace);
        CComponentHandle<CTransformCS> htargettf;
        htargettf.Find(targetgamespace, setup.target, kEmptySymbol);
        if (setup.flags.False(2) && !htargettf.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncNode needs to have a valid Target Actor OR Target Transform ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSelf:             %s\n\tTarget Actor:     %s\n\tTarget Transform: %s\n",
                                    context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.self.String(), data.target.String(), data.targettransform.String());
            } while (0);
            return;
        }
        setup.xrange = C2Vector(data.xrangemin, data.xrangemax);
        setup.zrange = C2Vector(data.zrangemin, data.zrangemax);
        setup.orijoint = data.orijoint;
        CSyncCS::MT *scs = sync.ComponentSystem<CSyncCS>();
        scs->DeferredSyncToTarget(sync.Component(), setup);
        marker = scs->DeferredMethodMarker();
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncNode can't find ncaSync on self or target actors ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSelf:             %s\n\tTarget:           %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.self.String(), data.target.String());
        } while (0);
    }
}
}

namespace NRadEngine {
void CSyncNode::Exit(const SSyncNodeData &data) {
    if (sync.Valid()) {
        CSyncCS::MT *scs = sync.ComponentSystem<CSyncCS>();
        scs->DeferredExitSync(sync.Component());
    }
}
}

namespace NRadEngine {
unsigned int CSyncNode::Update(const SSyncNodeData &) {
    if (!marker.Ready())
        return 1;
    if (!sync.Valid())
        return 0;
    if (sync.ComponentSystem<CSyncCS>()->Synced(sync.Component()))
        return 0;
    return 1;
}
}
