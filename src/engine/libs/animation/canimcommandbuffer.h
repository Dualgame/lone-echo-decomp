#pragma once

#include "engine/libs/animation/canimik.h"
#include "engine/libs/animation/canimphysics.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { template <class T0> struct SPerAnimTypeTRS; }
namespace NRadEngine { class CAnimPoseFlags; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { struct SAnimCmdEntry; }
namespace NRadEngine { struct SAnimBlendCmd; }
namespace NRadEngine { struct SAnimSampleCmd; }
namespace NRadEngine { struct SAnimScaleTransformsCmd; }
namespace NRadEngine { struct SAnimJointOffsetCmd; }
namespace NRadEngine { struct SAnimTwoBoneIKCmd; }
namespace NRadEngine { struct SAnimOneBoneIKCmd; }
namespace NRadEngine { struct SAnimTwistJointCmd; }
namespace NRadEngine { struct SAnimAimConstraintCmd; }
namespace NRadEngine { struct SAnimCallbackCmd; }
namespace NRadEngine { struct SAnimAppendTransformCmd; }
namespace NRadEngine { struct SAnimPhysicsCmd; }
namespace NRadEngine { struct SAnimJointSpaceCmd; }
namespace NRadEngine { class CAnimPoseStack; }
namespace NRadEngine { struct SAnimComputePoseContext; }
namespace NRadEngine {
struct SAnimSampleCmd {
public:
    ::NRadEngine::SAnimSampleContext context;
    const ::NRadEngine::CAnimData * anim;
    const ::NRadEngine::CAnimSampleMask * samplemask;
    SAnimSampleCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimSampleCmd) == 88, "sizeof NRadEngine::SAnimSampleCmd");
static_assert(offsetof(::NRadEngine::SAnimSampleCmd, context) == 0, "offsetof NRadEngine::SAnimSampleCmd::context");
static_assert(offsetof(::NRadEngine::SAnimSampleCmd, anim) == 72, "offsetof NRadEngine::SAnimSampleCmd::anim");
static_assert(offsetof(::NRadEngine::SAnimSampleCmd, samplemask) == 80, "offsetof NRadEngine::SAnimSampleCmd::samplemask");
namespace NRadEngine {
struct SAnimBlendCmd {
public:
    float blend;
    int squadleft;
    int right;
    unsigned int pop;
    unsigned int complexchildren;
    ::NRadEngine::SPad<4> pad_;
    SAnimBlendCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimBlendCmd) == 24, "sizeof NRadEngine::SAnimBlendCmd");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, blend) == 0, "offsetof NRadEngine::SAnimBlendCmd::blend");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, squadleft) == 4, "offsetof NRadEngine::SAnimBlendCmd::squadleft");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, right) == 8, "offsetof NRadEngine::SAnimBlendCmd::right");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, pop) == 12, "offsetof NRadEngine::SAnimBlendCmd::pop");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, complexchildren) == 16, "offsetof NRadEngine::SAnimBlendCmd::complexchildren");
static_assert(offsetof(::NRadEngine::SAnimBlendCmd, pad_) == 20, "offsetof NRadEngine::SAnimBlendCmd::pad_");
namespace NRadEngine {
struct SAnimScaleTransformsCmd {
public:
    float scale;
    SAnimScaleTransformsCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimScaleTransformsCmd) == 4, "sizeof NRadEngine::SAnimScaleTransformsCmd");
static_assert(offsetof(::NRadEngine::SAnimScaleTransformsCmd, scale) == 0, "offsetof NRadEngine::SAnimScaleTransformsCmd::scale");
namespace NRadEngine {
struct SAnimJointOffsetCmd {
public:
    ::NRadEngine::SAnimJointOffsetParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimJointOffsetCmd) == 64, "sizeof NRadEngine::SAnimJointOffsetCmd");
static_assert(offsetof(::NRadEngine::SAnimJointOffsetCmd, params) == 0, "offsetof NRadEngine::SAnimJointOffsetCmd::params");
namespace NRadEngine {
struct SAnimTwoBoneIKCmd {
public:
    ::NRadEngine::SAnimTwoBoneIKParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimTwoBoneIKCmd) == 40, "sizeof NRadEngine::SAnimTwoBoneIKCmd");
static_assert(offsetof(::NRadEngine::SAnimTwoBoneIKCmd, params) == 0, "offsetof NRadEngine::SAnimTwoBoneIKCmd::params");
namespace NRadEngine {
struct SAnimOneBoneIKCmd {
public:
    ::NRadEngine::SAnimOneBoneIKParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimOneBoneIKCmd) == 32, "sizeof NRadEngine::SAnimOneBoneIKCmd");
static_assert(offsetof(::NRadEngine::SAnimOneBoneIKCmd, params) == 0, "offsetof NRadEngine::SAnimOneBoneIKCmd::params");
namespace NRadEngine {
struct SAnimTwistJointCmd {
public:
    ::NRadEngine::SAnimTwistJointParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimTwistJointCmd) == 72, "sizeof NRadEngine::SAnimTwistJointCmd");
static_assert(offsetof(::NRadEngine::SAnimTwistJointCmd, params) == 0, "offsetof NRadEngine::SAnimTwistJointCmd::params");
namespace NRadEngine {
struct SAnimAimConstraintCmd {
public:
    ::NRadEngine::SAnimAimConstraintParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimAimConstraintCmd) == 36, "sizeof NRadEngine::SAnimAimConstraintCmd");
static_assert(offsetof(::NRadEngine::SAnimAimConstraintCmd, params) == 0, "offsetof NRadEngine::SAnimAimConstraintCmd::params");
namespace NRadEngine {
struct SAnimCallbackCmd {
public:
    void (* callback)(const ::NRadEngine::CAnimPose &, ::NRadEngine::SPerAnimTypeTRS<::NRadEngine::CAnimPoseFlags> &, void *, unsigned __int64);
    void *data1;
    unsigned __int64 data2;
    SAnimCallbackCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimCallbackCmd) == 24, "sizeof NRadEngine::SAnimCallbackCmd");
static_assert(offsetof(::NRadEngine::SAnimCallbackCmd, callback) == 0, "offsetof NRadEngine::SAnimCallbackCmd::callback");
static_assert(offsetof(::NRadEngine::SAnimCallbackCmd, data1) == 8, "offsetof NRadEngine::SAnimCallbackCmd::data1");
static_assert(offsetof(::NRadEngine::SAnimCallbackCmd, data2) == 16, "offsetof NRadEngine::SAnimCallbackCmd::data2");
namespace NRadEngine {
struct SAnimAppendTransformCmd {
public:
    ::NRadEngine::CTransfQ transform;
    unsigned __int64 usage;
    unsigned __int64 index;
    SAnimAppendTransformCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimAppendTransformCmd) == 48, "sizeof NRadEngine::SAnimAppendTransformCmd");
static_assert(offsetof(::NRadEngine::SAnimAppendTransformCmd, transform) == 0, "offsetof NRadEngine::SAnimAppendTransformCmd::transform");
static_assert(offsetof(::NRadEngine::SAnimAppendTransformCmd, usage) == 32, "offsetof NRadEngine::SAnimAppendTransformCmd::usage");
static_assert(offsetof(::NRadEngine::SAnimAppendTransformCmd, index) == 40, "offsetof NRadEngine::SAnimAppendTransformCmd::index");
namespace NRadEngine {
struct SAnimPhysicsCmd {
public:
    ::NRadEngine::SAnimPhysicsPoseParams params;
};
}
static_assert(sizeof(::NRadEngine::SAnimPhysicsCmd) == 16, "sizeof NRadEngine::SAnimPhysicsCmd");
static_assert(offsetof(::NRadEngine::SAnimPhysicsCmd, params) == 0, "offsetof NRadEngine::SAnimPhysicsCmd::params");
namespace NRadEngine {
struct SAnimJointSpaceCmd {
public:
    ::NRadEngine::EJointPoseSpace space;
    SAnimJointSpaceCmd();
};
}
static_assert(sizeof(::NRadEngine::SAnimJointSpaceCmd) == 4, "sizeof NRadEngine::SAnimJointSpaceCmd");
static_assert(offsetof(::NRadEngine::SAnimJointSpaceCmd, space) == 0, "offsetof NRadEngine::SAnimJointSpaceCmd::space");
namespace NRadEngine {
struct SAnimCmdEntry {
public:
    unsigned int type;
    unsigned int index;
    int poseidx;
    unsigned int _pad;
};
}
static_assert(sizeof(::NRadEngine::SAnimCmdEntry) == 16, "sizeof NRadEngine::SAnimCmdEntry");
static_assert(offsetof(::NRadEngine::SAnimCmdEntry, type) == 0, "offsetof NRadEngine::SAnimCmdEntry::type");
static_assert(offsetof(::NRadEngine::SAnimCmdEntry, index) == 4, "offsetof NRadEngine::SAnimCmdEntry::index");
static_assert(offsetof(::NRadEngine::SAnimCmdEntry, poseidx) == 8, "offsetof NRadEngine::SAnimCmdEntry::poseidx");
static_assert(offsetof(::NRadEngine::SAnimCmdEntry, _pad) == 12, "offsetof NRadEngine::SAnimCmdEntry::_pad");
namespace NRadEngine {
struct SAnimComputePoseContext {
public:
    ::NRadEngine::TTaskGroup * taskgroup;
    ::NRadEngine::TTaskGroup * syncgroup;
    const ::NRadEngine::CAnimSampleMask * mask;
    unsigned __int64 flags;
    SAnimComputePoseContext();
};
}
static_assert(sizeof(::NRadEngine::SAnimComputePoseContext) == 32, "sizeof NRadEngine::SAnimComputePoseContext");
static_assert(offsetof(::NRadEngine::SAnimComputePoseContext, taskgroup) == 0, "offsetof NRadEngine::SAnimComputePoseContext::taskgroup");
static_assert(offsetof(::NRadEngine::SAnimComputePoseContext, syncgroup) == 8, "offsetof NRadEngine::SAnimComputePoseContext::syncgroup");
static_assert(offsetof(::NRadEngine::SAnimComputePoseContext, mask) == 16, "offsetof NRadEngine::SAnimComputePoseContext::mask");
static_assert(offsetof(::NRadEngine::SAnimComputePoseContext, flags) == 24, "offsetof NRadEngine::SAnimComputePoseContext::flags");
namespace NRadEngine {
class CAnimCommandBuffer {
public:
    ::NRadEngine::CTable<::NRadEngine::SAnimCmdEntry> cmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimBlendCmd> blendcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimSampleCmd> samplecmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimScaleTransformsCmd> scaletransfscmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimJointOffsetCmd> joffsetcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimTwoBoneIKCmd> twoboneikcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimOneBoneIKCmd> oneboneikcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimTwistJointCmd> twistikcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimAimConstraintCmd> aimconstraintikcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimCallbackCmd> callbackcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimAppendTransformCmd> appendtransfcmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimPhysicsCmd> physicscmds;
    ::NRadEngine::CTable<::NRadEngine::SAnimJointSpaceCmd> jointspacecmds;
private:
    void AddEntry(unsigned int type, unsigned __int64 index, int poseidx) {
        if (type == 2 || type == 3 || type == 4) {
            RAD_ASSERT(cmds.Used() > 0);
            RAD_ASSERT(cmds.GetLast().type != 0);
        }
        cmds.Grow();
        SAnimCmdEntry &entry = cmds.GetLast();
        entry.index = uint32_(index);
        entry.type = type;
        entry.poseidx = poseidx;
    }
    void RunCommand(unsigned __int64, ::NRadEngine::CAnimPoseStack &);
    void RunCommands(::NRadEngine::CAnimPoseStack &);
    void OptimizeCommands(::NRadEngine::CAnimPoseStack &, ::NRadEngine::SAnimComputePoseContext &);
public:
    CAnimCommandBuffer() {
        CMemParmsT<unsigned __int64> parms(512, 0);
        cmds.Setup(parms);
        blendcmds.Setup(parms);
        samplecmds.Setup(parms);
        scaletransfscmds.Setup(parms);
        joffsetcmds.Setup(parms);
        twoboneikcmds.Setup(parms);
        oneboneikcmds.Setup(parms);
        twistikcmds.Setup(parms);
        aimconstraintikcmds.Setup(parms);
        callbackcmds.Setup(parms);
        appendtransfcmds.Setup(parms);
        physicscmds.Setup(parms);
        jointspacecmds.Setup(parms);
    }
    void PushPose() { AddEntry(0, 1, -1); }
    ::NRadEngine::SAnimSampleCmd & AnimSample();
    ::NRadEngine::SAnimBlendCmd & PoseBlend();
    ::NRadEngine::SAnimBlendCmd & PoseAdd();
    ::NRadEngine::SAnimBlendCmd & PoseSquadBlend();
    ::NRadEngine::SAnimScaleTransformsCmd & ScaleTransforms();
    ::NRadEngine::SAnimJointOffsetCmd & JointOffset();
    ::NRadEngine::SAnimTwoBoneIKCmd & TwoBoneIK();
    ::NRadEngine::SAnimOneBoneIKCmd & OneBoneIK();
    ::NRadEngine::SAnimTwistJointCmd & TwistJointIK();
    ::NRadEngine::SAnimAimConstraintCmd & AimConstraintIK();
    ::NRadEngine::SAnimCallbackCmd & Callback();
    ::NRadEngine::SAnimAppendTransformCmd & AppendTransform();
    ::NRadEngine::SAnimPhysicsCmd & Physics();
    ::NRadEngine::SAnimJointSpaceCmd & JointSpace();
    void PopPose();
    void Run(::NRadEngine::CAnimPoseStack &, ::NRadEngine::SAnimComputePoseContext &);
    void ClearCommands();
    unsigned int IsEmpty() const;
    unsigned int LastCommandType() const;
private:
    template <class T0> T0 &AddCommand(unsigned int type, CTable<T0> &table, int poseidx) {
        table.Grow();
        AddEntry(type, table.Last(), poseidx);
        return *CMemory::Construct<T0>(&table.GetLast());
    }
};
}
static_assert(sizeof(::NRadEngine::CAnimCommandBuffer) == 728, "sizeof NRadEngine::CAnimCommandBuffer");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, cmds) == 0, "offsetof NRadEngine::CAnimCommandBuffer::cmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, blendcmds) == 56, "offsetof NRadEngine::CAnimCommandBuffer::blendcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, samplecmds) == 112, "offsetof NRadEngine::CAnimCommandBuffer::samplecmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, scaletransfscmds) == 168, "offsetof NRadEngine::CAnimCommandBuffer::scaletransfscmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, joffsetcmds) == 224, "offsetof NRadEngine::CAnimCommandBuffer::joffsetcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, twoboneikcmds) == 280, "offsetof NRadEngine::CAnimCommandBuffer::twoboneikcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, oneboneikcmds) == 336, "offsetof NRadEngine::CAnimCommandBuffer::oneboneikcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, twistikcmds) == 392, "offsetof NRadEngine::CAnimCommandBuffer::twistikcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, aimconstraintikcmds) == 448, "offsetof NRadEngine::CAnimCommandBuffer::aimconstraintikcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, callbackcmds) == 504, "offsetof NRadEngine::CAnimCommandBuffer::callbackcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, appendtransfcmds) == 560, "offsetof NRadEngine::CAnimCommandBuffer::appendtransfcmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, physicscmds) == 616, "offsetof NRadEngine::CAnimCommandBuffer::physicscmds");
static_assert(offsetof(::NRadEngine::CAnimCommandBuffer, jointspacecmds) == 672, "offsetof NRadEngine::CAnimCommandBuffer::jointspacecmds");

namespace NRadEngine {
}

#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
inline SAnimCallbackCmd::SAnimCallbackCmd() : callback(0), data1(0), data2(0) {}
inline SAnimJointSpaceCmd::SAnimJointSpaceCmd() : space(eJointPoseObjectSpace) {}
inline unsigned int CAnimCommandBuffer::IsEmpty() const { return cmds.Used() == 0; }
inline SAnimCallbackCmd &CAnimCommandBuffer::Callback() { return AddCommand(0xb, callbackcmds, -1); }
inline SAnimJointSpaceCmd &CAnimCommandBuffer::JointSpace() { return AddCommand(0xe, jointspacecmds, -1); }
}

namespace NRadEngine {
inline SAnimSampleCmd &CAnimCommandBuffer::AnimSample() { return AddCommand(1, samplecmds, -1); }
inline SAnimAppendTransformCmd &CAnimCommandBuffer::AppendTransform() { return AddCommand(0xc, appendtransfcmds, -1); }
}

namespace NRadEngine {
inline SAnimTwoBoneIKCmd &CAnimCommandBuffer::TwoBoneIK() { return AddCommand(7, twoboneikcmds, -1); }
inline SAnimOneBoneIKCmd &CAnimCommandBuffer::OneBoneIK() { return AddCommand(8, oneboneikcmds, -1); }
}

#include "engine/libs/containers/ctable.h"
namespace NRadEngine {
inline SAnimBlendCmd &CAnimCommandBuffer::PoseBlend() {
    SAnimBlendCmd &cmd = AddCommand(2, blendcmds, -2);
    cmd.squadleft = -1;
    cmd.right = -1;
    cmd.pop = 1;
    return cmd;
}
inline SAnimBlendCmd &CAnimCommandBuffer::PoseAdd() {
    SAnimBlendCmd &cmd = AddCommand(3, blendcmds, -2);
    cmd.squadleft = -1;
    cmd.right = -1;
    cmd.pop = 1;
    return cmd;
}
inline void CAnimCommandBuffer::PopPose() {
    RAD_ASSERT(cmds.Used() > 0);
    RAD_ASSERT(cmds.GetLast().type == 0);
    cmds.RemoveLast();
}
}

namespace NRadEngine {
inline unsigned int CAnimCommandBuffer::LastCommandType() const { return IsEmpty() ? 0xffffffff : cmds.GetLast().type; }
inline SAnimBlendCmd &CAnimCommandBuffer::PoseSquadBlend() {
    SAnimBlendCmd &cmd = AddCommand(4, blendcmds, -3);
    cmd.squadleft = -2;
    cmd.right = -1;
    cmd.pop = 1;
    return cmd;
}
}

inline NRadEngine::SAnimTwistJointCmd &NRadEngine::CAnimCommandBuffer::TwistJointIK() { return AddCommand(9, twistikcmds, -1); }

inline NRadEngine::SAnimComputePoseContext::SAnimComputePoseContext() : taskgroup(0), syncgroup(0), mask(0), flags(0) {}

#include "engine/libs/containers/cmemparms.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SAnimJointOffsetCmd &CAnimCommandBuffer::JointOffset() { return AddCommand(6, joffsetcmds, -1); }
inline SAnimPhysicsCmd &CAnimCommandBuffer::Physics() { return AddCommand(13, physicscmds, -1); }
}

namespace NRadEngine {
inline SAnimAimConstraintCmd &CAnimCommandBuffer::AimConstraintIK() { return AddCommand(10, aimconstraintikcmds, -1); }
inline SAnimScaleTransformsCmd &CAnimCommandBuffer::ScaleTransforms() { return AddCommand(5, scaletransfscmds, -1); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SAnimAppendTransformCmd::SAnimAppendTransformCmd() : usage(0xffffffffffffffff), index(0xffffffffffffffff) {}
inline NRadEngine::SAnimBlendCmd::SAnimBlendCmd() : blend(0.0f), squadleft(-1), right(-1), pop(1), complexchildren(0) {}
inline NRadEngine::SAnimSampleCmd::SAnimSampleCmd() : anim(nullptr), samplemask(nullptr) {}
inline NRadEngine::SAnimScaleTransformsCmd::SAnimScaleTransformsCmd() : scale(1.0f) {}
