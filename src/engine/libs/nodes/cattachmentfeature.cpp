#include "nodes/cattachmentfeature.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("Model attachments: ");
}
#include "nodes/cmodel.h"
#include "essentials/cmemorycontext.h"
#include <new>
#include "nodes/cnode3d.h"
#include "essentials/safecast.h"
#include "essentials/cmemory.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/logging/writelog.h"
#include "animation/data/skeletontypes.h"
#include "numerics/ctransf.h"
#include "physics/cphbody.h"

namespace NRadEngine {
int CAttachmentFeature::InstallIfRequired(CModel &model, const CModelLoadOptions &)
{
    CAnimationFeature *animation = model.Animation();
    CPhysicsFeature *physics = model.Physics();
    if (animation || physics) {
        if (int erval = model.InstallFeature(eAttachmentFeature, RAD_NEW(CAttachmentFeature)))
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
CAttachmentFeature::CAttachmentFeature() {}
}

namespace NRadEngine {
CAttachmentFeature::~CAttachmentFeature() {}
}

namespace NRadEngine {
int CAttachmentFeature::InitializeHeartbeat(const CModelLoadOptions &options)
{
    joints.Setup(CMemParmsT<unsigned __int64>(options.MaxAttachments(), 0, CMemoryContext::CurrentPtr()));
    bodies.Setup(CMemParmsT<unsigned __int64>(options.MaxAttachments(), 0, CMemoryContext::CurrentPtr()));
    nodepool.Initialize(options.MaxAttachments(), CMemoryContext::CurrentPtr());
    return CModelFeature::InitializeHeartbeat(options);
}
}

namespace NRadEngine {
int CAttachmentFeature::Shutdown()
{
    joints.Reset();
    bodies.Reset();
    const unsigned int numnodes = uint32_(static_cast<unsigned __int64>(nodepool.Max()));
    for (unsigned int i = 0; i < numnodes; ++i) {
        if (nodepool.InUse(i)) {
            CNode3D &node = nodepool[i];
            node.LinkToParent(0);
            CMemory::Destruct(&node);
        }
    }
    nodepool.Shutdown();
    return 0;
}
}

namespace NRadEngine {
void CAttachmentFeature::UpdateAttachments()
{
    const CAnimationFeature *anim = model->Animation();
    if (anim) {
        const unsigned int zerojntidx = anim->Skeleton().ZeroJoint();
        for (unsigned __int64 i = 0; i < joints.Used(); ++i) {
            const SJointAttachment &attach = joints[i];
            RAD_ASSERT(nodepool.InUse(attach.nodeidx));
            CNode3D &attachnode = nodepool[attach.nodeidx];
            if (attachnode.HasChildren()) {
                const unsigned int jointidx = attach.jointidx;
                CTransfQ jointtrs(C3Vector(0.0f), CQuaternion(), 1.0f);
                if (jointidx != zerojntidx)
                    anim->Joint(jointidx, jointtrs);
                else
                    jointtrs = CTransfQ::identity;
                const unsigned int change = attachnode.ToLocal().T() != jointtrs.T() || attachnode.ToLocal().R() != jointtrs.R();
                attachnode.SetT(jointtrs.T());
                attachnode.SetQ(jointtrs.R());
                if (change)
                    attachnode.SetTransformDirty();
            } else {
                {
                    CAllocatorSelect s_(nodepool.Allocator());
                    CMemory::Destruct(&attachnode);
                }
                nodepool.Free(attach.nodeidx);
                joints.Remove(i--);
            }
        }
    }
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i) {
        const SBodyAttachment &attach = bodies[i];
        RAD_ASSERT(nodepool.InUse(attach.nodeidx));
        CNode3D &attachnode = nodepool[attach.nodeidx];
        if (attachnode.HasChildren()) {
            const CPhBody *body = attach.body.ResolveBody();
            if (body) {
                CTransfQ t(C3Vector(0.0f), CQuaternion(), 1.0f);
                t.SetT(body->COMImmediate());
                t.SetR(body->OrientImmediate());
                t.Append(CNode3D::ComputeWorldToParentTransfQ(&attachnode));
                attachnode.SetT(t.T());
                attachnode.SetQ(t.R());
            }
        } else {
            {
                CAllocatorSelect s_(nodepool.Allocator());
                CMemory::Destruct(&attachnode);
            }
            nodepool.Free(attach.nodeidx);
            bodies.Remove(i--);
        }
    }
}
}

namespace NRadEngine {
CNode3D *CAttachmentFeature::AttachToJoint(unsigned int jointidx, CNode3D &node)
{
    CNode3D *parent = FindJointAttachment(jointidx, 1);
    node.LinkToParent(parent);
    node.SetCurrentLevel(model->CurrentLevel());
    return parent;
}
}

namespace NRadEngine {
CNode3D *CAttachmentFeature::FindJointAttachment(unsigned int jointidx, unsigned int create)
{
    const CAnimationFeature *anim = model->Animation();
    unsigned __int64 attachidx = (unsigned __int64)-1;
    if (joints.BinarySearch<SJointAttachment>(jointidx, attachidx)) {
        const SJointAttachment &attach = joints[attachidx];
        RAD_ASSERT(nodepool.InUse(attach.nodeidx));
        return &nodepool[attach.nodeidx];
    } else if (!create) {
        return 0;
    }
    if (joints.Full() || nodepool.Free() == 0) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Attempting to attach to joint '%s' on '%s' but the model's MaxAttachments value is %llu.", anim->Skeleton().JointTree()[jointidx].name.String(), model->AssetName().String(), joints.Allocated());
        } while (0);
        return 0;
    }
    unsigned int nodeidx = nodepool.Grow();
    CNode3D *newnode = &nodepool[nodeidx];
    {
        CAllocatorSelect select_(nodepool.Allocator());
        CMemory::Construct<CNode3D>(newnode);
    }
    CTransfQ joint = CTransfQ::identity;
    if (jointidx != anim->Skeleton().ZeroJoint())
        anim->Joint(jointidx, joint);
    newnode->SetT(joint.T());
    newnode->SetQ(joint.R());
    SJointAttachment attach;
    attach.jointidx = jointidx;
    attach.nodeidx = nodeidx;
    newnode->LinkToParent(model);
    joints.Insert(attachidx, attach, 1);
    return newnode;
}
}

namespace NRadEngine {
void CAttachmentFeature::DetachFromJoint(CNode3D &node)
{
    for (unsigned __int64 i = 0, used = joints.Used(); i < used; ++i) {
        const SJointAttachment &attach = joints[i];
        RAD_ASSERT(nodepool.InUse(attach.nodeidx));
        CNode3D *attachnode = &nodepool[attach.nodeidx];
        if (attachnode == node.Parent()) {
            node.LinkToParent(0);
            if (!attachnode->HasChildren()) {
                {
                    CAllocatorSelect select_(nodepool.Allocator());
                    CMemory::Destruct(attachnode);
                }
                nodepool.Free(attach.nodeidx);
                joints.Remove(i, 1);
            }
            break;
        }
    }
}
}
