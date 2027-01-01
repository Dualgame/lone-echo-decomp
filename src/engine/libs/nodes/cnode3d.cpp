#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "nodes/cnode3d.h"
#include "scene/c3dscenegraph.h"
#include "scene/cupdatelists.h"
#include "numerics/c3vector.h"
#include "nodes/clevel.h"
#include "numerics/cquaternion.h"
#include "numerics/ctransf.h"
#include "numerics/c34matrix.h"
#include "nodes/cmodel.h"
#include "scene/cnode.h"
#include "essentials/cglobal.h"

namespace NRadEngine {
CNode3D::CNode3D(const CPresenceTaggedInit &init)
    : CNode(init), scenegraph(0), nodeidx(0xffff), pad1(), updateidx(), pad2()
{
    scenegraph = CGlobal<C3DSceneGraph>::Instance();
    if (scenegraph)
        nodeidx = scenegraph->AddNode();
}
}

namespace NRadEngine {
CNode3D::~CNode3D()
{
    if (scenegraph && nodeidx != 0xffff) {
        scenegraph->RemoveNode(nodeidx);
        nodeidx = 0xffff;
        scenegraph->UpdateLists().RemoveNode(updateidx);
        updateidx = SUpdateIdx();
    }
}
}

namespace NRadEngine {
CUpdateLists &CNode3D::UpdateLists()
{
    return scenegraph->UpdateLists();
}
}

namespace NRadEngine {
unsigned int CNode3D::AncestorTransformDirty() const {
    unsigned int dirty = status.True(0x80);
    if (!dirty) {
        CNode *p = Parent();
        if (p)
            dirty = static_cast<const CNode3D *>(p)->AncestorTransformDirty();
    }
    return dirty;
}
}

namespace NRadEngine {
void CNode3D::RecursiveRemoveFromUpdateList(unsigned int force) {
    for (CNode* child = children.head; child;) {
        CNode* following = static_cast<CNode*>(child->next);
        if (force || !(child->status.flags[0] & 0x40))
            static_cast<CNode3D*>(child)->RecursiveRemoveFromUpdateList(1);
        child = following;
    }
    scenegraph->UpdateLists().RemoveNode(updateidx);
    updateidx = SUpdateIdx();
}
}

namespace NRadEngine {
void CNode3D::RecursiveAddToUpdateList() {
    CNode *child = children.Head();
    while (child) {
        CNode *next = static_cast<CNode *>(child->Next());
        if (child->Visible())
            static_cast<CNode3D *>(child)->RecursiveAddToUpdateList();
        child = next;
    }
    if (updateidx == SUpdateIdx() && Visible())
        updateidx = AddToUpdateList();
}
}

namespace NRadEngine {
SUpdateIdx CNode3D::AddToUpdateList() {
    return SUpdateIdx();
}
}

namespace NRadEngine {
static unsigned int AreParentsVisible(CNode3D* node) {
    CNode* curr = node;
    if (!curr)
        return 1;
    if (curr->status.flags[0] & 0x40)
        return curr->Visible();
    while (curr) {
        if (!curr->Visible())
            return 0;
        curr = curr->Parent();
    }
    return 1;
}
}

namespace NRadEngine {
void CNode3D::LinkToParent(CNode *newparent)
{
    CNode::LinkToParent(newparent);
    if (!newparent) {
        if (nodeidx != 0xffff)
            scenegraph->UnlinkNodeFromParent(nodeidx);
        RecursiveRemoveFromUpdateList(1);
    } else {
        const unsigned short parentidx = static_cast<CNode3D *>(newparent)->nodeidx;
        if (parentidx != nodeidx) {
            scenegraph->LinkNodeToParent(nodeidx, parentidx);
            if (AreParentsVisible(this))
                RecursiveAddToUpdateList();
            else
                RecursiveRemoveFromUpdateList(0);
        }
    }
}
}

namespace NRadEngine {

void CNode3D::SetVisible(unsigned int s) {
    status.SetTo(1, s);
    if (s) {
        if (AreParentsVisible(this))
            RecursiveAddToUpdateList();
    } else {
        RecursiveRemoveFromUpdateList(0);
    }
}
}

namespace NRadEngine {
void CNode3D::LinkToSceneGraphRoot()
{
    scenegraph->LinkNodeToParent(nodeidx, scenegraph->RootNodeIdx());
    RecursiveAddToUpdateList();
}
}

namespace NRadEngine {
void CNode3D::PushTransformToPhysics(const CTransfQ &worldtoparent, unsigned int force, unsigned int options)
{
    if (status.True(0x10)) {
        const unsigned int push = force != 0 || status.True(0x80);
        CTransfQ localtoworld(C3Vector(0.0f), CQuaternion(), 1.0f);
        localtoworld.SetT(scenegraph->ctrs[nodeidx].T());
        localtoworld.SetR(scenegraph->ctrs[nodeidx].R());
        localtoworld.SetS(1.0f);
        localtoworld.Append(worldtoparent);
        for (CNode *child = children.head; child; child = static_cast<CNode *>(child->next)) {
            if (child->IsA(CNode3D::Identity_(), CNode3D::Identity_()))
                static_cast<CNode3D *>(child)->PushTransformToPhysics(localtoworld, push, options);
        }
    }
    status.SetTo(0x80, 0);
}
}

namespace NRadEngine {
void CNode3D::PullTransformFromPhysics(const CTransfQ& worldtoparent) {
    if (!status.True(0x10))
        return;
    CTransfQ parenttolocal(C3Vector(0.0f), CQuaternion(), 1.0f);
    parenttolocal.SetT(scenegraph->ctrs[nodeidx].T());
    parenttolocal.SetR(scenegraph->ctrs[nodeidx].R());
    parenttolocal.SetS(1.0f);
    parenttolocal.Invert();
    parenttolocal.Prepend(worldtoparent);
    for (CNode* iterator = children.Head(); iterator; iterator = static_cast<CNode*>(iterator->Next())) {
        if (iterator->IsA(RAD_SYM("CNode3D"), RAD_SYM("CNode3D")))
            static_cast<CNode3D*>(iterator)->PullTransformFromPhysics(parenttolocal);
    }
}

}

namespace NRadEngine {
void CNode3D::WakeDescendants() {
    if (ChildHasPhysics()) {
        CNode *iterator = children.Head();
        while (iterator) {
            if (iterator->IsType<CNode3D>())
                static_cast<CNode3D *>(iterator)->WakeDescendants();
            iterator = static_cast<CNode *>(iterator->Next());
        }
    }
}
}

namespace NRadEngine {
void CNode3D::ComputeLocalToWorld(CTransfQ &out) const {
    for (const CNode3D *curr = this; curr && curr->Category() == RAD_SYM("CNode3D"); curr = static_cast<const CNode3D *>(curr->Parent())) {
        const CTransfQS &t = curr->scenegraph->ctrs[curr->nodeidx];
        out.Append(CTransfQ(t.T(), t.R(), t.S().x));
    }
}
}

namespace NRadEngine {
void CNode3D::ComputeLocalToWorld(C34Matrix &out) const {
    for (const CNode3D *curr = this; curr; curr = static_cast<const CNode3D *>(curr->Parent())) {
        if (curr->Category() != RAD_SYM("CNode3D"))
            break;
        const CTransfQS &t = curr->scenegraph->ctrs[curr->nodeidx];
        C34Matrix local(t);
        out = out * local;
    }
}
}
namespace NRadEngine {
void CNode3D::ComputeWorldToLocal(CTransfQ &out) const
{
    ComputeLocalToWorld(out);
    out = out.Inverse();
}
}
namespace NRadEngine {
void CNode3D::ComputeWorldToLocal(C34Matrix &out) const
{
    ComputeLocalToWorld(out);
    out = out.Inverse();
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeHigherToLocalTransfQ(const CNode3D *higher, const CNode3D *node)
{
    CTransfQ transf = ComputeLocalToHigherTransfQ(higher, node);
    transf.Invert();
    return transf;
}
}
namespace NRadEngine {
CTransfQ CNode3D::ComputeLocalToHigherTransfQ(const CNode3D *higher, const CNode3D *start)
{
    CTransfQ result(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!higher || !start)
        return result;
    CNode3D *curr = const_cast<CNode3D *>(start);
    while (curr && curr != higher && curr->Category() == CNode3D::Category_()) {
        const CTransfQS &transf = curr->ToLocal();
        RAD_ASSERT(CMath::FuzzyCmpEQ(transf.S().x, transf.S().y) && CMath::FuzzyCmpEQ(transf.S().x, transf.S().z));
        CTransfQ toappend(transf.T(), transf.Q(), transf.S().x);
        result.Append(toappend);
        curr = static_cast<CNode3D *>(curr->Parent());
    }
    RAD_ASSERT(curr == higher);
    return result;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeHigherToParentTransfQ(const CNode3D *higher, const CNode3D *node)
{
    CTransfQ transf = ComputeParentToHigherTransfQ(higher, node);
    transf.Invert();
    return transf;
}
}
namespace NRadEngine {
CTransfQ CNode3D::ComputeParentToHigherTransfQ(const CNode3D *higher, const CNode3D *start)
{
    CTransfQ result(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!higher || !start)
        return result;
    CNode3D *curr = static_cast<CNode3D *>(start->Parent());
    while (curr && curr != higher && curr->Category() == CNode3D::Category_()) {
        const CTransfQS &transf = curr->ToLocal();
        RAD_ASSERT(CMath::FuzzyCmpEQ(transf.S().x, transf.S().y) && CMath::FuzzyCmpEQ(transf.S().x, transf.S().z));
        CTransfQ toappend(transf.T(), transf.Q(), transf.S().x);
        result.Append(toappend);
        curr = static_cast<CNode3D *>(curr->Parent());
    }
    RAD_ASSERT(curr == higher);
    return result;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeLevelToLocalTransfQ(const CNode3D *node)
{
    CTransfQ transf = ComputeLocalToLevelTransfQ(node);
    transf.Invert();
    return transf;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeLocalToLevelTransfQ(const CNode3D* start) {
    CTransfQ result(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!start)
        return result;
    for (CNode3D* curr = const_cast<CNode3D*>(start); curr && !curr->IsA(RAD_SYM("CNode3D"), RAD_SYM("CLevel")) && curr->Category() == RAD_SYM("CNode3D"); curr = static_cast<CNode3D*>(curr->Parent())) {
        const CTransfQS& transf = curr->scenegraph->ctrs[curr->nodeidx];
        CTransfQ toappend(transf.T(), transf.R(), transf.S().x);
        result.Append(toappend);
    }
    return result;
}
}

namespace NRadEngine {
C34Matrix CNode3D::ComputeParentToWorldTransform(const CNode3D* start) {
    C34Matrix result(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    if (!start)
        return result;
    CNode3D* curr = static_cast<CNode3D*>(start->Parent());
    while (curr) {
        if (curr->Category() != RAD_SYM("CNode3D"))
            break;
        C34Matrix currtransmatrix(curr->scenegraph->ctrs[curr->nodeidx]);
        result = result * currtransmatrix;
        curr = static_cast<CNode3D*>(curr->Parent());
    }
    return result;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeWorldToLocalTransfQ(const CNode3D *node)
{
    CTransfQ transf = ComputeLocalToWorldTransfQ(node);
    transf.Invert();
    return transf;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeLocalToWorldTransfQ(const CNode3D* start) {
    if (!start)
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    CTransfQS transf = start->scenegraph->ctrs[start->nodeidx];
    CNode3D* curr = static_cast<CNode3D*>(start->Parent());
    while (curr) {
        if (curr->Category() != RAD_SYM("CNode3D"))
            break;
        transf.Append(curr->scenegraph->ctrs[curr->nodeidx]);
        curr = static_cast<CNode3D*>(curr->Parent());
    }
    return CTransfQ(transf.T(), transf.R(), transf.S().x);
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeWorldToParentTransfQ(const CNode3D *node)
{
    CTransfQ transf = ComputeParentToWorldTransfQ(node);
    transf.Invert();
    return transf;
}
}

namespace NRadEngine {
CTransfQ CNode3D::ComputeParentToWorldTransfQ(const CNode3D *start) {
    if (!start)
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    const CNode3D *parentnode = static_cast<const CNode3D *>(start->Parent());
    if (!parentnode || parentnode->Category() != CNode3D::Category_())
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    return ComputeLocalToWorldTransfQ(parentnode);
}
}
