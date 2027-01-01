#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/nodes/clevel.h"
#include "components/ctransformcs.h"
#include "nodes/cphysicsnode.h"
#include "essentials/callocator.h"
#include "components/ccomponentsystem.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "numerics/c3vector.h"
#include "numerics/ctransf.h"
#include "containers/ccompactpool.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include <stddef.h>
#include "components/cmodelcs.h"
namespace NRadEngine { class CNode; }
namespace NRadEngine { namespace  {
struct SInitTransformCI {
public:
    ::NRadEngine::CNode * rootnode;
};
}}
static_assert(sizeof(::NRadEngine::SInitTransformCI) == 8, "sizeof NRadEngine::SInitTransformCI");
static_assert(offsetof(::NRadEngine::SInitTransformCI, rootnode) == 0, "offsetof NRadEngine::SInitTransformCI::rootnode");

#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/game/data/snodegraph.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/game/cncagame.h"
namespace NRadEngine {
int STransformCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CTransformCS &>(cs).SaveLoadCI(s, hcomp);
}
}

namespace NRadEngine {
static void SetParentToRoot(STransformCI &ci, CNode *root, const CTransfQ &xf) {
    ci.node->LinkToParent(root);
    ci.node->SetT(xf.T());
    ci.node->SetQ(xf.R());
    ci.node->SetS(C3Vector(xf.S()));
}
}

namespace NRadEngine {
static CTransfQ AttachComputeInitialOffset(EAttachOffsetType type, const CTransfQ &parentxf, const CTransfQ &childxf, CTransfQ offset) {
    switch (type) {
    case eAttachOffsetSnap: return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    case eAttachOffsetAuto: return CTransfQ::CalcLocal(parentxf, childxf);
    case eAttachOffsetFixed: return offset;
    default: RAD_ASSERT(0);
    }
    return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
}
}

namespace NRadEngine {
int CTransformCS::InitTransformCI(STransformCI &ci, const STransformCD::SProperties &data, SComponentID, SCompactPoolHandle, unsigned __int64 dataidx, void *userdata) {
    SInitTransformCI *compinit = static_cast<SInitTransformCI *>(userdata);
    const CTransfQ &xf = data.initialxf;
    ci.dataidx = dataidx;
    ci.node = RAD_NEW_IN_(*mspace, CPhysicsNode)(CPhysicsNode::DefaultInit());
    ci.node->status.Set(4, 0);
    ci.node->LinkToParent(compinit->rootnode);
    ci.node->SetT(xf.T());
    ci.node->SetQ(xf.r);
    ci.node->SetS(C3Vector(xf.S()));
    return 0;
}
}

namespace NRadEngine {
int CTransformCS::FinishInitTransformCI(void *context) {
    SInitTransformCI *compinit = static_cast<SInitTransformCI *>(context);
    for (unsigned short compidx = 0; compidx < components.numitems; ++compidx) {
        STransformCI &transfci = components.entries[compidx];
        STransformCD::SProperties &transfcd = (*datatable)[transfci.dataidx];
        SCompactPoolHandle comphandle = components.HandleFromCompactIndex(compidx);
        SComponentID compid = components.Owner(comphandle);
        const CTransfQ &xf = transfcd.initialxf;
        switch (transfcd.parenttype) {
        case 0:
            SetParentToRoot(transfci, compinit->rootnode, xf);
            break;
        case 1: {
            CMemParmsT<unsigned __int64> mparms(gamespace->NumNodeGraphs(), 0, CThreadData<CStackAllocator, 0>::Instance());
            CTable<const SNodeGraph *> nodegraphs(mparms);
            gamespace->NodeGraphs(nodegraphs);
            SetParentToRoot(transfci, compinit->rootnode, xf);
            for (unsigned __int64 ngidx = 0, numnodegraphs = nodegraphs.Used(); ngidx < numnodegraphs; ++ngidx) {
                const SNodeGraph &nodegraph = *nodegraphs[ngidx];
                const unsigned int vtx = nodegraph.Handle(transfcd.lookup.actornodeid);
                if (vtx != (unsigned int)-1) {
                    const unsigned int parentvtx = nodegraph.Parent(vtx);
                    if (parentvtx != (unsigned int)-1) {
                        CSymbol64 parentnodeid = nodegraph.NodeID(parentvtx);
                        SActor actor((unsigned short)-1);
                        if (gamespace->LocalActor(parentnodeid, actor)) {
                            SCompactPoolHandle parentcomp = Component(actor, kEmptySymbol);
                            if (IsComponentValid(parentcomp)) {
                                CComponentHandle<CTransformCS> parenthandle;
                                parenthandle.Set(GetMT(), parentcomp);
                                AttachToTransform(comphandle, parenthandle, eAttachOffsetAuto, CTransfQ(transfcd.transformoffset.offset, CQuaternion(), 1.0f), 1);
                                break;
                            } else {
                                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "'%s' / '%s' has parent set to Auto but parent in Maya does not have an ncaTransform called '%s'. Will act as though it is not parented.",
                                    gamespace->ActorDisplayName(transfcd.lookup.actorid), compid.componentname.String(), Identity().String()); } while (0);
                            }
                        } else {
                            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "'%s' / '%s' set to Auto must be an actor with an ncaTransform. Will act as though not parented.",
                                gamespace->ActorDisplayName(transfcd.lookup.actorid), compid.componentname.String()); } while (0);
                        }
                    }
                    break;
                }
            }
            break;
        }
        case 2: {
            CSymbol64 parentnodeid = transfcd.parentxf.actor.NodeID();
            CComponentHandle<CTransformCS> parentcomp;
            if (parentnodeid == kEmptySymbol || gamespace->ActorNodeID(compid.actor) == parentnodeid)
                parentcomp.Find(gamespace, compid.actor, transfcd.parentxf.component);
            else
                parentcomp.Find(gamespace, parentnodeid, transfcd.parentxf.component);
            if (!parentcomp.Valid()) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Transform component '%s' on actor '%s' has parent set to transform component '%s' on actor '%s' which cannot be found. Will act as though it is not parented.",
                    compid.componentname.String(), gamespace->ActorDisplayName(transfcd.lookup.actorid), transfcd.parentxf.component.String(), parentnodeid.String()); } while (0);
                SetParentToRoot(transfci, compinit->rootnode, xf);
            } else {
                AttachToTransform(comphandle, parentcomp, (EAttachOffsetType)transfcd.transformoffset.transformoffsettype, CTransfQ(transfcd.transformoffset.offset, CQuaternion(), 1.0f), 1);
            }
            break;
        }
        case 3:
        case 4:
            SetParentToRoot(transfci, compinit->rootnode, xf);
            break;
        default:
            RAD_ASSERT(0);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CTransformCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CTransformCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}

namespace NRadEngine {
CTransformCS::CTransformCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

namespace NRadEngine {
CTransformCS::~CTransformCS() {}
}

namespace NRadEngine {
int CTransformCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    void *compinit = gamespace->GetST()->level;

    erval = InitializeComponentsFromData(datatable, components, &CTransformCS::InitTransformCI, &compinit);
    if (erval)
        return erval;

    return FinishInitTransformCI(&compinit);
}
}

namespace NRadEngine {
int CTransformCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
    {
        CPhysicsNode *&node = components.entries[i].node;
        CAllocator *prev = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(mspace);
        char *mem = CMemory::Destruct(node);
        mspace->Free(mem);
        CMemoryContext::SetCurrent(prev);
        node = 0;
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
int CTransformCS::InitializeModelAttach() {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        const STransformCI &ci = components.entries[i];
        SComponentID compid = components.owners[i];
        const STransformCD::SProperties &data = (*datatable)[ci.dataidx];
        switch (data.parenttype) {
        case 3:
        case 4: {
            CSymbol64 modelactornodeid = data.model.actor.NodeID();
            CComponentHandle<CModelCS> modelhandle;
            if (modelactornodeid == kEmptySymbol || gamespace->ActorNodeID(compid.actor) == modelactornodeid)
                modelhandle.Find(gamespace, compid.actor, data.model.component);
            else
                modelhandle.Find(gamespace, modelactornodeid, data.model.component);
            if (!modelhandle.Valid()) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Transform component '%s' on actor '%s' has parent set to model component '%s' on actor '%s' which cannot be found. Will act as though it is not parented.",
                    data.lookup.name.String(), gamespace->ActorDisplayName(data.lookup.actorid), data.model.component.String(), modelactornodeid.String()); } while (0);
                break;
            }
            SCompactPoolHandle handle = components.HandleFromCompactIndex(i);
            AttachToJointOrRefPoint(handle, modelhandle, data.jointorrefpointname, (EAttachOffsetType)data.transformoffset.transformoffsettype,
                CTransfQ(data.transformoffset.offset, data.transformoffset.rotation, 1.0f), data.parenttype == 4, 1);
            break;
        }
        }
        ci.node->ClearDirty();
    }
    return 0;
}
}

namespace NRadEngine {
int CTransformCS::SaveLoadCI(CGameSaveStream &s, SCompactPoolHandle hcomp) {
    STransformCI &ci = components.Get(hcomp);
    CTransfQ localxf(ci.node->ToLocal());
    s.Copy(localxf);
    CncaGame &game = *gamespace->GetST()->Game();
    ci.parentxf.SaveLoad(s, game);
    ci.parentmodel.SaveLoad(s, game);
    s.Copy(ci.attachname);
    s.Copy(ci.attachisrefpoint);
    CTransfQ worldxf = ComputeLocalToWorldTransfQ(hcomp);
    s.Copy(worldxf);
    if (s.Loading()) {
        if (ci.parentxf.Valid())
            AttachToTransform(hcomp, ci.parentxf, eAttachOffsetFixed, localxf, 1);
        else if (ci.parentmodel.Valid())
            AttachToJointOrRefPoint(hcomp, ci.parentmodel, ci.attachname, eAttachOffsetFixed, localxf, ci.attachisrefpoint, 1);
        else
            AttachToRoot(hcomp);
        ci.node->SetT(localxf.T());
        ci.node->SetQ(localxf.R());
        ci.node->SetS(C3Vector(localxf.S()));
    }
    return 0;
}
}
namespace NRadEngine {
void CTransformCS::Attach(SCompactPoolHandle h, CNode &node) {
    const STransformCI &ci = components.Get(h);
    node.LinkToParent(ci.node);
}
}
namespace NRadEngine {
void CTransformCS::Attach(SCompactPoolHandle h, CNode *node) {
    RAD_ASSERT(node != 0);
    Attach(h, *node);
}
}

namespace NRadEngine {
void CTransformCS::AttachToRoot(SCompactPoolHandle h) {
    STransformCI &transformci = components.Get(h);
    transformci.node->LinkToParent(gamespace->GetST()->Level());
    transformci.parentxf.Invalidate();
    transformci.parentmodel.Invalidate();
    transformci.attachname = kEmptySymbol;
    transformci.attachisrefpoint = 0;
}
}

namespace NRadEngine {
void CTransformCS::DetachFromParent(SCompactPoolHandle transfhandle, unsigned int physicspull) {
    STransformCI &ci = components.Get(transfhandle);
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    GameSpaceMT()->ComputeLevelToWorld(leveltoworld);
    CTransfQ localtoworld = ComputeLocalToWorldTransfQ(transfhandle);
    CTransfQ localtolevel = CTransfQ::Combine(localtoworld, leveltoworld.Inverse());
    DeferredAttachToRoot(transfhandle);
    DeferredSetLocalTransform(transfhandle, localtolevel);
    ci.node->SetNeverPulls(physicspull);
}
}

namespace NRadEngine {
void CTransformCS::AttachToJointOrRefPoint(SCompactPoolHandle transform, CComponentHandle<CModelCS> model, CSymbol64 name, EAttachOffsetType attachoffsettype, CTransfQ offset, unsigned int isrefpoint, unsigned int physicspull) {
    STransformCI &ci = components.Get(transform);
    const STransformCD::SProperties &data = (*datatable)[ci.dataidx];
    CModelCS::MT *modelcs = model.ComponentSystem<CModelCS>();
    SCompactPoolHandle modelcomp = model.Component();
    unsigned int jointidx = (unsigned int)-1;
    unsigned __int64 refpointidx = (unsigned __int64)-1;
    if (!isrefpoint)
        jointidx = modelcs->JointIndex(modelcomp, name);
    else
        refpointidx = modelcs->RefPointIndex(modelcomp, name);
    if (jointidx == (unsigned int)-1 && refpointidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Transform component '%s' on actor '%s' attempting to attach to joint or refpoint '%s' which cannot be found on the model. Will act as though it is not parented.",
            data.lookup.name.String(), gamespace->ActorName(data.lookup.actorid).String(), name.String()); } while (0);
        return;
    }
    CTransfQ leveltoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToWorld(leveltoworld);
    CTransfQ attachxf(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!isrefpoint)
        attachxf = modelcs->ComputeJointToWorldTransfQ(modelcomp, jointidx);
    else
        attachxf = modelcs->ComputeRefPointToWorldTransfQ(modelcomp, refpointidx);
    CTransfQ childxf(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (gamespace->Initializing())
        childxf = CTransfQ::Combine(data.initialxf, leveltoworld);
    else
        childxf = ComputeLocalToWorldTransfQ(transform);
    CTransfQ local = AttachComputeInitialOffset(attachoffsettype, attachxf, childxf, offset);
    ci.node->SetT(local.T());
    ci.node->SetQ(local.R());
    ci.node->SetNeverPulls(physicspull);
    if (!isrefpoint)
        modelcs->DeferredAttachToJoint(ci.node, modelcomp, jointidx);
    else
        modelcs->DeferredAttachToRefPoint(ci.node, modelcomp, refpointidx, 1);
    ci.parentxf.Invalidate();
    ci.parentmodel = model;
    ci.attachname = name;
    ci.attachisrefpoint = isrefpoint;
}
}

namespace NRadEngine {
void CTransformCS::AttachToTransform(SCompactPoolHandle transform, CComponentHandle<CTransformCS> parent, EAttachOffsetType attachoffsettype, CTransfQ offset, unsigned int physicspull) {
    STransformCI &ci = components.Get(transform);
    const STransformCD::SProperties &data = (*datatable)[ci.dataidx];
    CTransformCS::MT *parentcs = parent.ComponentSystem<CTransformCS>();
    CTransfQ parentxf(C3Vector(1.0f), CQuaternion(), 1.0f);
    CTransfQ childxf(C3Vector(1.0f), CQuaternion(), 1.0f);
    if (gamespace->Initializing()) {
        parentxf = parentcs->InitialTransform(parent.Component());
        childxf = data.initialxf;
    } else {
        parentxf = parentcs->ComputeLocalToLevelTransfQ(parent.Component());
        childxf = ComputeLocalToLevelTransfQ(transform);
    }
    CTransfQ local = AttachComputeInitialOffset(attachoffsettype, parentxf, childxf, offset);
    ci.node->SetNeverPulls(physicspull);
    if (gamespace->Initializing())
        parentcs->GetST()->Attach(parent.Component(), ci.node);
    else
        parentcs->DeferredAttach(parent.Component(), ci.node);
    ci.node->SetT(local.T());
    ci.node->SetQ(local.R());
    ci.parentxf = parent;
    ci.parentmodel.Invalidate();
    ci.attachname = kEmptySymbol;
    ci.attachisrefpoint = 0;
}
}

namespace NRadEngine {
void CTransformCS::AttachToJoint(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CSymbol64 joint, EAttachOffsetType offsetType, CTransfQ transform, unsigned int id) {
    AttachToJointOrRefPoint(handle, model, joint, offsetType, transform, 0, id);
}
}

namespace NRadEngine {
void CTransformCS::AttachToRefPoint(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CSymbol64 refPoint, EAttachOffsetType offsetType, CTransfQ transform, unsigned int id) {
    AttachToJointOrRefPoint(handle, model, refPoint, offsetType, transform, 1, id);
}
}

namespace NRadEngine {
void CTransformCS::DetachFromTransform(SCompactPoolHandle transform, CComponentHandle<CTransformCS> parent, unsigned int physicspull) {
    if (parent.Valid()) {
        STransformCI &ci = components.Get(transform);
        if (parent.ComponentSystem<CTransformCS>()->IsParent(parent.Component(), ci.node)) {
            CTransfQ worldtf = ComputeLocalToWorldTransfQ(transform);
            CTransfQ leveltf(C3Vector(0.0f), CQuaternion(), 1.0f);
            gamespace->ComputeWorldToLevel(leveltf);
            leveltf.Prepend(worldtf);
            SetParentToRoot(ci, gamespace->GetST()->Level(), leveltf);
            ci.node->SetNeverPulls(physicspull);
            ci.parentxf.Invalidate();
        }
    }
}
}

namespace NRadEngine {
CComponentHandle<CTransformCS> CTransformCS::Parent(SCompactPoolHandle hcomp) const { return components.Get(hcomp).parentxf; }
}

namespace NRadEngine {
unsigned int CTransformCS::IsParent(SCompactPoolHandle h, const CNode* child) const
{
    return IsComponentValid(h) && child->parent == components.Get(h).node;
}
}

namespace NRadEngine {
CTransfQ CTransformCS::InitialTransform(SCompactPoolHandle h) const { const STransformCD::SProperties &data = (*datatable)[components.Get(h).dataidx]; return data.initialxf; }
}

namespace NRadEngine {
CTransfQ CTransformCS::LocalTransform(SCompactPoolHandle component) const { return CTransfQ(components.Get(component).node->ToLocal()); }
}

namespace NRadEngine {
const C3Vector &CTransformCS::LocalPosition(SCompactPoolHandle component) const { return components.Get(component).node->ToLocal().T(); }
}

namespace NRadEngine {
const CQuaternion &CTransformCS::LocalRotation(SCompactPoolHandle component) const { return components.Get(component).node->ToLocal().Q(); }
}

namespace NRadEngine {
float CTransformCS::LocalScale(SCompactPoolHandle component) const { return components.Get(component).node->ToLocal().S().x; }
}

namespace NRadEngine {
C3Vector CTransformCS::LocalNonUniformScale(SCompactPoolHandle component) const { return components.Get(component).node->ToLocal().S(); }
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeLocalToWorldTransfQ(SCompactPoolHandle h) const { const STransformCI &ci = components.Get(h); return CNode3D::ComputeLocalToWorldTransfQ(ci.node); }
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeWorldToLocalTransfQ(SCompactPoolHandle component) const { return CNode3D::ComputeWorldToLocalTransfQ(components.Get(component).node); }
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeParentToWorldTransfQ(SCompactPoolHandle component) const { return CNode3D::ComputeParentToWorldTransfQ(components.Get(component).node); }
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeWorldToParentTransfQ(SCompactPoolHandle component) const { return CNode3D::ComputeWorldToParentTransfQ(components.Get(component).node); }
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeLocalToLevelTransfQ(SCompactPoolHandle h) const {
    const STransformCI &ci = components.Get(h);
    CTransfQ xf(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLocalToLevel(xf, *ci.node);
    return xf;
}
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeLevelToLocalTransfQ(SCompactPoolHandle component) const {
    const STransformCI &ci = components.Get(component);
    CTransfQ xf;
    gamespace->ComputeLevelToLocal(xf, *ci.node);
    return xf;
}
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeParentToLevelTransfQ(SCompactPoolHandle component) const {
    const STransformCI &ci = components.Get(component);
    CTransfQ xf;
    gamespace->ComputeParentToLevel(xf, *ci.node);
    return xf;
}
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeLevelToParentTransfQ(SCompactPoolHandle component) const {
    const STransformCI &ci = components.Get(component);
    CTransfQ xf;
    gamespace->ComputeLevelToParent(xf, *ci.node);
    return xf;
}
}

namespace NRadEngine {
void CTransformCS::SetLocalTransform(SCompactPoolHandle component, CTransfQ trans)
{
    STransformCI& comp = components.Get(component);
    comp.node->SetT(trans.T());
    comp.node->SetQ(trans.R());
    comp.node->SetS(C3Vector(trans.S()));
}
}

namespace NRadEngine {
void CTransformCS::SetLocalPosition(SCompactPoolHandle component, C3Vector position) {
    components.Get(component).node->SetT(position);
}
}

namespace NRadEngine {
void CTransformCS::SetLocalRotation(SCompactPoolHandle h, CQuaternion q)
{
    components.Get(h).node->SetQ(q);
}
}

namespace NRadEngine {
void CTransformCS::SetLocalScale(SCompactPoolHandle component, float scale)
{
    components.Get(component).node->SetS(C3Vector(scale));
}
}

namespace NRadEngine {
void CTransformCS::SetLocalScale(SCompactPoolHandle h, C3Vector scale)
{
    components.Get(h).node->SetS(scale);
}
}

namespace NRadEngine {
void CTransformCS::Teleport(SCompactPoolHandle hcomp, const CTransfQ &levelxf) {
    const STransformCI &ci = components.Get(hcomp);
    CLocalComponentHandle<CPhysicsCS> hphysics;
    hphysics.Find(GameSpaceMT(), components.Owner(hcomp).actor, kEmptySymbol);
    if (hphysics.Valid())
        return;
    CTransfQ leveltoparent(C3Vector(0.0f), CQuaternion(), 1.0f);
    gamespace->ComputeLevelToParent(leveltoparent, *ci.node);
    CTransfQ localxf = CTransfQ::Combine(levelxf, leveltoparent);
    SetLocalTransform(hcomp, localxf);
}
}

namespace NRadEngine {
CTransfQ CTransformCS::ComputeLocalTransform(const CComponentHandle<CTransformCS> &parent, const CComponentHandle<CTransformCS> &child) {
    CTransfQ childtoworld = child.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(child.Component());
    CTransfQ parenttoworld = parent.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(parent.Component());
    return CTransfQ::CalcLocal(parenttoworld, childtoworld);
}
}

namespace NRadEngine {
void CTransformCS::DeferredDetachFromJoint(SCompactPoolHandle hpool, CComponentHandle<CModelCS> &hmodel, unsigned int neverpulls) const {
    STransformCI &ci = components.Get(hpool);
    CModelCS::MT *modelcs = hmodel.ComponentSystem<CModelCS>();
    modelcs->DeferredDetachFromJoint(ci.node, hmodel.Component());
    ci.node->SetNeverPulls(neverpulls);
    ci.parentxf.Invalidate();
    ci.parentmodel.Invalidate();
    ci.attachname = kEmptySymbol;
    ci.attachisrefpoint = 0;
}
}
