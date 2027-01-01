#include "engine/libs/components/scriptnodes/cteleportnode.h"
#include "engine/libs/components/ctransformcs.h"
#include "game/cncagame.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/ctransf.h"

#include "engine/libs/essentials/csymbol64.h"
NRadEngine::CTeleportNode::CTeleportNode() {}
namespace NRadEngine {
void CTeleportNode::Enter(const STeleportNodeData &data) {
    CComponentHandle<CTransformCS> hxf;
    ComponentHandle(hxf, data.actor, kEmptySymbol);
    if (!hxf.Valid()) {
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n",
                                    context->script->name.String(), "TeleportNode", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii());
            } while (0);
        } while (0);
        return;
    }
    CTransformCS::MT *xfcs = hxf.ComponentSystem<CTransformCS>();
    RAD_ASSERT(xfcs != nullptr);
    CncaGameSpace::MT *gs = nullptr;
    if (data.targetgamespace != kEmptySymbol) {
        gs = GameSpaceMT(data.targetgamespace);
        if (gs == nullptr) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "TeleportNode couldn't find a gamespace named '%s'",
                                    data.targetgamespace.String());
            } while (0);
            return;
        }
    } else {
        gs = GameSpaceMT(kEmptySymbol);
    }
    RAD_ASSERT(gs != nullptr);
    const SActor actor = xfcs->ComponentOwner(hxf.Component());
    CTransfQ xf;
    if (data.mode == 0) {
        CThreadData<CStackAllocator, 0> stkalloc;
        const SShapeLists &shapelists = gs->ShapeLists();
        const unsigned __int64 ntransforms = shapelists.TransformCount(data.targetlocator);
        if (ntransforms == 0) {
            const unsigned __int64 npoints = shapelists.PointCount(data.targetlocator);
            if (npoints == 0) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "TeleportNode couldn't find a locator named '%s'",
                                        data.targetlocator.String());
                } while (0);
                return;
            }
            CTable<const C3Vector *> points(CMemParmsT<unsigned __int64>(npoints, 0, stkalloc));
            shapelists.Points(data.targetlocator, points);
            xf.T() = *points[0];
            xf.R() = xfcs->ComputeLocalToWorldTransfQ(hxf.Component()).R();
        } else {
            CTable<const CTransfQ *> transforms(CMemParmsT<unsigned __int64>(ntransforms, 0, stkalloc));
            shapelists.Transforms(data.targetlocator, transforms);
            xf.T() = transforms[0]->T();
            xf.R() = transforms[0]->R();
        }
        CTransfQ leveltoworld;
        gs->ComputeLevelToWorld(leveltoworld);
        xf.Append(leveltoworld);
    } else if (data.mode == 1) {
        CComponentHandle<CTransformCS> htargetxf;
        htargetxf.Find(gs, data.targetactor, data.targettransform);
        if (!htargetxf.Valid()) {
            gs = SComponentNodeUtils::GameSpaceMT(*context, kEmptySymbol);
            htargetxf.Find(gs, data.targetactor, data.targettransform);
            if (!htargetxf.Valid()) {
                do {
                    CFixedStringT<256> actorname_(data.targetactor.String());
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0,
                                            "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                            context->script->name.String(), "TeleportNode", context->currentnode,
                                            actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.targettransform.String());
                    } while (0);
                } while (0);
                return;
            }
        }
        CTransformCS::MT *targetxfcs = htargetxf.ComponentSystem<CTransformCS>();
        xf = targetxfcs->ComputeLocalToWorldTransfQ(htargetxf.Component());
        xf.S() = 1.0f;
    } else if (data.mode == 2) {
        xf.T() = data.targetpos;
        xf.R().FromEulerAngles(data.targetori.x, data.targetori.y, data.targetori.z);
        CTransfQ leveltoworld;
        gs->ComputeLevelToWorld(leveltoworld);
        xf.Append(leveltoworld);
    } else if (data.mode == 3) {
        xf.T() = data.targetpos;
        xf.R().FromEulerAngles(data.targetori.x, data.targetori.y, data.targetori.z);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "TeleportNode encountered an unrecognized mode\n\tScript:           %s\n\tNode UUID:        %08llx\n\tMode:             %u\n",
                                context->script->name.String(), context->currentnode, data.mode);
        } while (0);
    }
    xfcs->GameSpaceMT()->GameMT<CncaGame>()->WorldTeleport(xfcs->GameSpaceMT(), actor, xf);
}
}

void NRadEngine::CTeleportNode::Exit(const ::NRadEngine::STeleportNodeData &) {}
unsigned int NRadEngine::CTeleportNode::Update(const ::NRadEngine::STeleportNodeData &) { return 0; }
