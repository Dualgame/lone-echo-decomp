#pragma once

#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cmodelfeature.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CNode3D; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CAttachmentFeature : public ::NRadEngine::CModelFeature {
public:
    struct SBodyAttachment {
    public:
        unsigned int nodeidx;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CPhTarget body;
        SBodyAttachment();
        static __int64 Compare(const ::NRadEngine::CAttachmentFeature::SBodyAttachment &, const ::NRadEngine::CPhTarget &);
    };
    struct SJointAttachment {
    public:
        unsigned int nodeidx;
        unsigned int jointidx;
        SJointAttachment();
        static __int64 Compare(const ::NRadEngine::CAttachmentFeature::SJointAttachment &, unsigned int);
    };
    ::NRadEngine::CTable<::NRadEngine::CAttachmentFeature::SJointAttachment> joints;
    ::NRadEngine::CTable<::NRadEngine::CAttachmentFeature::SBodyAttachment> bodies;
    ::NRadEngine::CSimplePool<::NRadEngine::CNode3D,unsigned int> nodepool;
protected:
    ::NRadEngine::CNode3D * AttachToJoint(unsigned int, ::NRadEngine::CNode3D &, unsigned int);
public:
    ::NRadEngine::CNode3D * AttachToJoint(unsigned int, ::NRadEngine::CNode3D &);
protected:
    ::NRadEngine::CNode3D * AttachToBody(const ::NRadEngine::CPhTarget &, ::NRadEngine::CNode3D &, unsigned int);
public:
    ::NRadEngine::CNode3D * AttachToBody(const ::NRadEngine::CPhTarget &, ::NRadEngine::CNode3D &);
    static int InstallIfRequired(::NRadEngine::CModel &, const ::NRadEngine::CModelLoadOptions &);
    CAttachmentFeature();
    virtual ~CAttachmentFeature();
    virtual int InitializeHeartbeat(const ::NRadEngine::CModelLoadOptions &);
    virtual int Shutdown();
    void OnSimulationAfter(float);
    void UpdateAttachments();
    unsigned int HasAttachments() const;
    ::NRadEngine::CNode3D * FindJointAttachment(unsigned int, unsigned int);
    void DetachFromJoint(::NRadEngine::CNode3D &);
    ::NRadEngine::CNode3D * FindBodyAttachment(const ::NRadEngine::CPhTarget &, unsigned int);
    void DetachFromBody(::NRadEngine::CNode3D &);
    const ::NRadEngine::CTable<::NRadEngine::CTransfQ> & SceneAttachments() const;
};
}
static_assert(sizeof(::NRadEngine::CAttachmentFeature) == 248, "sizeof NRadEngine::CAttachmentFeature");
static_assert(offsetof(::NRadEngine::CAttachmentFeature, joints) == 24, "offsetof NRadEngine::CAttachmentFeature::joints");
static_assert(offsetof(::NRadEngine::CAttachmentFeature, bodies) == 80, "offsetof NRadEngine::CAttachmentFeature::bodies");
static_assert(offsetof(::NRadEngine::CAttachmentFeature, nodepool) == 136, "offsetof NRadEngine::CAttachmentFeature::nodepool");
static_assert(sizeof(::NRadEngine::CAttachmentFeature::SJointAttachment) == 8, "sizeof NRadEngine::CAttachmentFeature::SJointAttachment");
static_assert(offsetof(::NRadEngine::CAttachmentFeature::SJointAttachment, nodeidx) == 0, "offsetof NRadEngine::CAttachmentFeature::SJointAttachment::nodeidx");
static_assert(offsetof(::NRadEngine::CAttachmentFeature::SJointAttachment, jointidx) == 4, "offsetof NRadEngine::CAttachmentFeature::SJointAttachment::jointidx");
static_assert(sizeof(::NRadEngine::CAttachmentFeature::SBodyAttachment) == 32, "sizeof NRadEngine::CAttachmentFeature::SBodyAttachment");
static_assert(offsetof(::NRadEngine::CAttachmentFeature::SBodyAttachment, nodeidx) == 0, "offsetof NRadEngine::CAttachmentFeature::SBodyAttachment::nodeidx");
static_assert(offsetof(::NRadEngine::CAttachmentFeature::SBodyAttachment, pad_) == 4, "offsetof NRadEngine::CAttachmentFeature::SBodyAttachment::pad_");
static_assert(offsetof(::NRadEngine::CAttachmentFeature::SBodyAttachment, body) == 8, "offsetof NRadEngine::CAttachmentFeature::SBodyAttachment::body");

inline unsigned int NRadEngine::CAttachmentFeature::HasAttachments() const { return nodepool.Used() > 0; }
#include "engine/libs/essentials/utils.h"
inline __int64 NRadEngine::CAttachmentFeature::SJointAttachment::Compare(const ::NRadEngine::CAttachmentFeature::SJointAttachment &a, unsigned int b) { return ::NRadEngine::CompareSimpleTypes<unsigned int, unsigned int>::Compare(a.jointidx, b); }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CAttachmentFeature::SBodyAttachment::SBodyAttachment() : nodeidx(0xffffffff) {}
inline NRadEngine::CAttachmentFeature::SJointAttachment::SJointAttachment() : nodeidx(0xffffffff), jointidx(0xffffffff) {}
