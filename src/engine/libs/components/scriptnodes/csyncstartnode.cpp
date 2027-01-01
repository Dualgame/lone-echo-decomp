#include "engine/libs/components/scriptnodes/csyncstartnode.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/runtime/data/sshapelist.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CSyncStartNode::CSyncStartNode() {}

namespace NRadEngine {
void CSyncStartNode::Enter(const SSyncNodeData &data) {
    CComponentHandle<CSyncCS> sync;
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
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncStartNode can't find transform in level ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tTransform:        %s\n",
                                        context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.targettransform.String());
                } while (0);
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
        CncaGameSpace::MT *targetgs = GameSpaceMT(kEmptySymbol)->GameSpaceMT(setup.targetgamespace);
        CComponentHandle<CTransformCS> htargettf;
        htargettf.Find(targetgs, setup.target, kEmptySymbol);
        if (setup.flags.False(2) && !htargettf.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncStartNode needs to have a valid Target Actor OR Target Transform ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSelf:             %s\n\tTarget Actor:     %s\n\tTarget Transform: %s\n",
                                    context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.self.String(), data.target.String(), data.targettransform.String());
            } while (0);
            return;
        }
        setup.xrange = C2Vector(data.xrangemin, data.xrangemax);
        setup.zrange = C2Vector(data.zrangemin, data.zrangemax);
        setup.orijoint = data.orijoint;
        CSyncCS::MT *scs = sync.ComponentSystem<CSyncCS>();
        scs->DeferredSyncToTarget(sync.Component(), setup);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "~ CSyncStartNode can't find ncaSync on self or target actors ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tLevel:            %s\n\tSelf:             %s\n\tTarget:           %s\n",
                                context->script->name.String(), context->currentnode, GameSpaceMT(kEmptySymbol)->LevelNameStr(), data.self.String(), data.target.String());
        } while (0);
    }
}
}

void NRadEngine::CSyncStartNode::Exit(const ::NRadEngine::SSyncNodeData &) {}
unsigned int NRadEngine::CSyncStartNode::Update(const ::NRadEngine::SSyncNodeData &) { return 0; }
