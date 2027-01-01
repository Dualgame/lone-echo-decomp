#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c4vector.h"
#include <stddef.h>
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { struct SSkeletonRig; }
namespace NRadEngine { struct SSkeletonJoint; }
namespace NRadEngine { struct SSkeletonGroup; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SFootPredict; }
namespace NRadEngine { struct SSkeletonWeightedMask; }
namespace NRadEngine { struct SSkeletonMaterialProperty; }
namespace NRadEngine { struct SSkeletonWeightedMaskProperty; }
namespace NRadEngine { struct SSkeletonPhysicsCluster; }
namespace NRadEngine { struct SSkeletonBlendShape; }
namespace NRadEngine { struct SChannelAliasGroup; }
namespace NRadEngine { struct SSkeletonChannelLink; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { struct SAnimPoseData; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CMemBlockAttach; }
namespace NRadEngine {
struct SSkeletonWeightedMask {
public:
    ::NRadEngine::CSymbol64 alias;
    unsigned __int64 count;
    ::NRadEngine::C4Vector tmul;
    ::NRadEngine::C4Vector tadd;
    ::NRadEngine::CSymbol64 textureasset;
    SSkeletonWeightedMask();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonWeightedMask) == 56, "sizeof NRadEngine::SSkeletonWeightedMask");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMask, alias) == 0, "offsetof NRadEngine::SSkeletonWeightedMask::alias");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMask, count) == 8, "offsetof NRadEngine::SSkeletonWeightedMask::count");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMask, tmul) == 16, "offsetof NRadEngine::SSkeletonWeightedMask::tmul");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMask, tadd) == 32, "offsetof NRadEngine::SSkeletonWeightedMask::tadd");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMask, textureasset) == 48, "offsetof NRadEngine::SSkeletonWeightedMask::textureasset");
namespace NRadEngine {
struct SSkeletonMaterialProperty {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int meshidx;
    unsigned int primsetidx;
    unsigned int channeltype;
    unsigned int channelidx;
    SSkeletonMaterialProperty();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonMaterialProperty) == 24, "sizeof NRadEngine::SSkeletonMaterialProperty");
static_assert(offsetof(::NRadEngine::SSkeletonMaterialProperty, name) == 0, "offsetof NRadEngine::SSkeletonMaterialProperty::name");
static_assert(offsetof(::NRadEngine::SSkeletonMaterialProperty, meshidx) == 8, "offsetof NRadEngine::SSkeletonMaterialProperty::meshidx");
static_assert(offsetof(::NRadEngine::SSkeletonMaterialProperty, primsetidx) == 12, "offsetof NRadEngine::SSkeletonMaterialProperty::primsetidx");
static_assert(offsetof(::NRadEngine::SSkeletonMaterialProperty, channeltype) == 16, "offsetof NRadEngine::SSkeletonMaterialProperty::channeltype");
static_assert(offsetof(::NRadEngine::SSkeletonMaterialProperty, channelidx) == 20, "offsetof NRadEngine::SSkeletonMaterialProperty::channelidx");
namespace NRadEngine {
struct SSkeletonWeightedMaskProperty {
public:
    unsigned int meshidx;
    unsigned int primsetidx;
    unsigned int weightedmaskidx;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::CSymbol64 textureinput;
    SSkeletonWeightedMaskProperty();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonWeightedMaskProperty) == 24, "sizeof NRadEngine::SSkeletonWeightedMaskProperty");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMaskProperty, meshidx) == 0, "offsetof NRadEngine::SSkeletonWeightedMaskProperty::meshidx");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMaskProperty, primsetidx) == 4, "offsetof NRadEngine::SSkeletonWeightedMaskProperty::primsetidx");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMaskProperty, weightedmaskidx) == 8, "offsetof NRadEngine::SSkeletonWeightedMaskProperty::weightedmaskidx");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMaskProperty, _pad) == 12, "offsetof NRadEngine::SSkeletonWeightedMaskProperty::_pad");
static_assert(offsetof(::NRadEngine::SSkeletonWeightedMaskProperty, textureinput) == 16, "offsetof NRadEngine::SSkeletonWeightedMaskProperty::textureinput");
namespace NRadEngine {
struct SSkeletonPhysicsCluster {
public:
    unsigned int bodyidx;
    unsigned int clusteridx;
    SSkeletonPhysicsCluster();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonPhysicsCluster) == 8, "sizeof NRadEngine::SSkeletonPhysicsCluster");
static_assert(offsetof(::NRadEngine::SSkeletonPhysicsCluster, bodyidx) == 0, "offsetof NRadEngine::SSkeletonPhysicsCluster::bodyidx");
static_assert(offsetof(::NRadEngine::SSkeletonPhysicsCluster, clusteridx) == 4, "offsetof NRadEngine::SSkeletonPhysicsCluster::clusteridx");
namespace NRadEngine {
struct SSkeletonJoint {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int parent;
    unsigned int firstchild;
    unsigned int nextsibling;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    SSkeletonJoint();
    unsigned int IsIk() const;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonJoint) == 24, "sizeof NRadEngine::SSkeletonJoint");
static_assert(offsetof(::NRadEngine::SSkeletonJoint, name) == 0, "offsetof NRadEngine::SSkeletonJoint::name");
static_assert(offsetof(::NRadEngine::SSkeletonJoint, parent) == 8, "offsetof NRadEngine::SSkeletonJoint::parent");
static_assert(offsetof(::NRadEngine::SSkeletonJoint, firstchild) == 12, "offsetof NRadEngine::SSkeletonJoint::firstchild");
static_assert(offsetof(::NRadEngine::SSkeletonJoint, nextsibling) == 16, "offsetof NRadEngine::SSkeletonJoint::nextsibling");
static_assert(offsetof(::NRadEngine::SSkeletonJoint, flags) == 20, "offsetof NRadEngine::SSkeletonJoint::flags");
namespace NRadEngine {
struct SSkeletonGroup {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTable<unsigned int> indices;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonGroup) == 64, "sizeof NRadEngine::SSkeletonGroup");
static_assert(offsetof(::NRadEngine::SSkeletonGroup, name) == 0, "offsetof NRadEngine::SSkeletonGroup::name");
static_assert(offsetof(::NRadEngine::SSkeletonGroup, indices) == 8, "offsetof NRadEngine::SSkeletonGroup::indices");
namespace NRadEngine {
struct SSkeletonRig {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int usagecounts[14];
    SSkeletonRig();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonRig) == 64, "sizeof NRadEngine::SSkeletonRig");
static_assert(offsetof(::NRadEngine::SSkeletonRig, name) == 0, "offsetof NRadEngine::SSkeletonRig::name");
static_assert(offsetof(::NRadEngine::SSkeletonRig, usagecounts) == 8, "offsetof NRadEngine::SSkeletonRig::usagecounts");
namespace NRadEngine {
struct SSkeletonChannelGroupID {
public:
    unsigned int start;
    unsigned int count;
    SSkeletonChannelGroupID();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonChannelGroupID) == 8, "sizeof NRadEngine::SSkeletonChannelGroupID");
static_assert(offsetof(::NRadEngine::SSkeletonChannelGroupID, start) == 0, "offsetof NRadEngine::SSkeletonChannelGroupID::start");
static_assert(offsetof(::NRadEngine::SSkeletonChannelGroupID, count) == 4, "offsetof NRadEngine::SSkeletonChannelGroupID::count");
namespace NRadEngine {
struct SFootPredict {
public:
    ::NRadEngine::CSymbol64 footjoint;
    ::NRadEngine::CSymbol64 ikjoint;
    int plantedphase;
    int pad_;
    SFootPredict();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SFootPredict) == 24, "sizeof NRadEngine::SFootPredict");
static_assert(offsetof(::NRadEngine::SFootPredict, footjoint) == 0, "offsetof NRadEngine::SFootPredict::footjoint");
static_assert(offsetof(::NRadEngine::SFootPredict, ikjoint) == 8, "offsetof NRadEngine::SFootPredict::ikjoint");
static_assert(offsetof(::NRadEngine::SFootPredict, plantedphase) == 16, "offsetof NRadEngine::SFootPredict::plantedphase");
static_assert(offsetof(::NRadEngine::SFootPredict, pad_) == 20, "offsetof NRadEngine::SFootPredict::pad_");
namespace NRadEngine {
struct SChannelAliasGroup {
public:
    unsigned int start;
    unsigned int count;
    SChannelAliasGroup();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SChannelAliasGroup) == 8, "sizeof NRadEngine::SChannelAliasGroup");
static_assert(offsetof(::NRadEngine::SChannelAliasGroup, start) == 0, "offsetof NRadEngine::SChannelAliasGroup::start");
static_assert(offsetof(::NRadEngine::SChannelAliasGroup, count) == 4, "offsetof NRadEngine::SChannelAliasGroup::count");
namespace NRadEngine {
struct SSkeletonChannelLinkPoint {
public:
    unsigned int type;
    unsigned int index;
    unsigned int jointcmp;
    SSkeletonChannelLinkPoint();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonChannelLinkPoint) == 12, "sizeof NRadEngine::SSkeletonChannelLinkPoint");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLinkPoint, type) == 0, "offsetof NRadEngine::SSkeletonChannelLinkPoint::type");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLinkPoint, index) == 4, "offsetof NRadEngine::SSkeletonChannelLinkPoint::index");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLinkPoint, jointcmp) == 8, "offsetof NRadEngine::SSkeletonChannelLinkPoint::jointcmp");
namespace NRadEngine {
struct SSkeletonChannelLink {
public:
    ::NRadEngine::SSkeletonChannelLinkPoint source;
    ::NRadEngine::SSkeletonChannelLinkPoint target;
    unsigned int quantizer;
    unsigned int additive;
    SSkeletonChannelLink();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonChannelLink) == 32, "sizeof NRadEngine::SSkeletonChannelLink");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLink, source) == 0, "offsetof NRadEngine::SSkeletonChannelLink::source");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLink, target) == 12, "offsetof NRadEngine::SSkeletonChannelLink::target");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLink, quantizer) == 24, "offsetof NRadEngine::SSkeletonChannelLink::quantizer");
static_assert(offsetof(::NRadEngine::SSkeletonChannelLink, additive) == 28, "offsetof NRadEngine::SSkeletonChannelLink::additive");
namespace NRadEngine {
struct SSkeletonBlendShape {
public:
    ::NRadEngine::CSymbol64 blendshapename;
    ::NRadEngine::CSymbol64 targetweightname;
    unsigned int index;
    unsigned int pad_;
    SSkeletonBlendShape();
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SSkeletonBlendShape) == 24, "sizeof NRadEngine::SSkeletonBlendShape");
static_assert(offsetof(::NRadEngine::SSkeletonBlendShape, blendshapename) == 0, "offsetof NRadEngine::SSkeletonBlendShape::blendshapename");
static_assert(offsetof(::NRadEngine::SSkeletonBlendShape, targetweightname) == 8, "offsetof NRadEngine::SSkeletonBlendShape::targetweightname");
static_assert(offsetof(::NRadEngine::SSkeletonBlendShape, index) == 16, "offsetof NRadEngine::SSkeletonBlendShape::index");
static_assert(offsetof(::NRadEngine::SSkeletonBlendShape, pad_) == 20, "offsetof NRadEngine::SSkeletonBlendShape::pad_");
namespace NRadEngine {
class CSkeletonData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTable<unsigned int> usageoffsets;
    ::NRadEngine::SAnimPoseData bindpose;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonRig> rigs;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonJoint> jointhierarchy;
    ::NRadEngine::CTableXT<::NRadEngine::SSkeletonGroup> jointgroups;
    unsigned int zerojointidx;
    unsigned int synchjointidx;
    unsigned int nonuniformjointscale;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::CMemBlockAttach objectjoints;
    ::NRadEngine::CMemBlockAttach invobjectjoints;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> cameranames;
    ::NRadEngine::CTable<::NRadEngine::SFootPredict> footpredicts;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMask> weightedmasks;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonMaterialProperty> materialprops;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMaskProperty> weightedmaskprops;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonPhysicsCluster> skinclusters;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonBlendShape> blendshapes;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> jointlookup;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> jointgrouplookup;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> cameralookup;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> footpredictlookup;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> riglookup;
    ::NRadEngine::CMap<::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64>,unsigned int> simpleanimationlookup;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> channelids;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> aliasids;
    ::NRadEngine::CTable<::NRadEngine::SChannelAliasGroup> aliasgroups;
    ::NRadEngine::CTable<unsigned int> aliasindices;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonChannelLink> channellinks;
    ::NRadEngine::CTableXT<::NRadEngine::CQuantizer> quantizers;
    ::NRadEngine::CSymbol64 Name() const;
    void SetName(::NRadEngine::CSymbol64);
    unsigned __int64 UsageOffset(unsigned __int64) const;
    unsigned __int64 CountUsage(unsigned __int64, unsigned __int64) const;
    unsigned __int64 CountUsage(unsigned __int64) const;
    ::NRadEngine::CTable<unsigned int> & UsageOffsets();
    const ::NRadEngine::SAnimPoseData & BindPoseData() const;
    ::NRadEngine::SAnimPoseData & BindPoseData();
    ::NRadEngine::CTransfQ * BindPoseUsage(unsigned __int64);
    const ::NRadEngine::CTransfQ * BindPoseUsage(unsigned __int64) const;
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonRig> & Rigs() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonRig> & Rigs();
    unsigned __int64 NumJoints() const;
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonJoint> & JointTree() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonJoint> & JointTree();
    const ::NRadEngine::CTableXT<::NRadEngine::SSkeletonGroup> & JointGroups() const;
    ::NRadEngine::CTableXT<::NRadEngine::SSkeletonGroup> & JointGroups();
    unsigned int ZeroJoint() const;
    void SetZeroJoint(unsigned int);
    unsigned int SynchJoint() const;
    void SetSynchJoint(unsigned int);
    const ::NRadEngine::CMemBlockAttach & ObjectJoints() const;
    ::NRadEngine::CMemBlockAttach & ObjectJoints();
    const ::NRadEngine::CMemBlockAttach & InverseObjectJoints() const;
    ::NRadEngine::CMemBlockAttach & InverseObjectJoints();
    void SetNonUniformJointScale(unsigned int);
    unsigned int NonUniformJointScale() const;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & CameraNames() const;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> & CameraNames();
    const ::NRadEngine::CTable<::NRadEngine::SFootPredict> & FootPredicts() const;
    ::NRadEngine::CTable<::NRadEngine::SFootPredict> & FootPredicts();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMask> & WeightedMasks() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMask> & WeightedMasks();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonMaterialProperty> & MaterialProperties() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonMaterialProperty> & MaterialProperties();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMaskProperty> & WeightedMaskProperties() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMaskProperty> & WeightedMaskProperties();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonPhysicsCluster> & SkinClusters() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonPhysicsCluster> & SkinClusters();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonBlendShape> & BlendShapes() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonBlendShape> & BlendShapes();
    unsigned int JointLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & JointLookup();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & JointLookup() const;
    unsigned int JointGroupLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & JointGroupLookup();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & JointGroupLookup() const;
    unsigned int CameraLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & CameraLookup();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & CameraLookup() const;
    unsigned int FootPredictLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & FootPredictLookup();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & FootPredictLookup() const;
    unsigned int RigLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & RigLookup();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & RigLookup() const;
    unsigned int SimpleAnimationLookup(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64>,unsigned int> & SimpleAnimationLookup();
    const ::NRadEngine::CMap<::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64>,unsigned int> & SimpleAnimationLookup() const;
    unsigned int ChannelIDLookup(::NRadEngine::CSymbol64) const;
    unsigned int ChannelAliasLookup(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & ChannelIDs();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & ChannelIDs() const;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & ChannelAliasIDs();
    const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & ChannelAliasIDs() const;
    ::NRadEngine::CTable<::NRadEngine::SChannelAliasGroup> & ChannelAliasGroups();
    const ::NRadEngine::CTable<::NRadEngine::SChannelAliasGroup> & ChannelAliasGroups() const;
    ::NRadEngine::CTable<unsigned int> & ChannelAliasIndices();
    const ::NRadEngine::CTable<unsigned int> & ChannelAliasIndices() const;
    ::NRadEngine::CTable<::NRadEngine::SSkeletonChannelLink> & ChannelLinks();
    const ::NRadEngine::CTable<::NRadEngine::SSkeletonChannelLink> & ChannelLinks() const;
    ::NRadEngine::CTableXT<::NRadEngine::CQuantizer> & Quantizers();
    const ::NRadEngine::CTableXT<::NRadEngine::CQuantizer> & Quantizers() const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::CSkeletonData) == 1672, "sizeof NRadEngine::CSkeletonData");
static_assert(offsetof(::NRadEngine::CSkeletonData, name) == 0, "offsetof NRadEngine::CSkeletonData::name");
static_assert(offsetof(::NRadEngine::CSkeletonData, usageoffsets) == 8, "offsetof NRadEngine::CSkeletonData::usageoffsets");
static_assert(offsetof(::NRadEngine::CSkeletonData, bindpose) == 64, "offsetof NRadEngine::CSkeletonData::bindpose");
static_assert(offsetof(::NRadEngine::CSkeletonData, rigs) == 296, "offsetof NRadEngine::CSkeletonData::rigs");
static_assert(offsetof(::NRadEngine::CSkeletonData, jointhierarchy) == 352, "offsetof NRadEngine::CSkeletonData::jointhierarchy");
static_assert(offsetof(::NRadEngine::CSkeletonData, jointgroups) == 408, "offsetof NRadEngine::CSkeletonData::jointgroups");
static_assert(offsetof(::NRadEngine::CSkeletonData, zerojointidx) == 464, "offsetof NRadEngine::CSkeletonData::zerojointidx");
static_assert(offsetof(::NRadEngine::CSkeletonData, synchjointidx) == 468, "offsetof NRadEngine::CSkeletonData::synchjointidx");
static_assert(offsetof(::NRadEngine::CSkeletonData, nonuniformjointscale) == 472, "offsetof NRadEngine::CSkeletonData::nonuniformjointscale");
static_assert(offsetof(::NRadEngine::CSkeletonData, _pad) == 476, "offsetof NRadEngine::CSkeletonData::_pad");
static_assert(offsetof(::NRadEngine::CSkeletonData, objectjoints) == 480, "offsetof NRadEngine::CSkeletonData::objectjoints");
static_assert(offsetof(::NRadEngine::CSkeletonData, invobjectjoints) == 512, "offsetof NRadEngine::CSkeletonData::invobjectjoints");
static_assert(offsetof(::NRadEngine::CSkeletonData, cameranames) == 544, "offsetof NRadEngine::CSkeletonData::cameranames");
static_assert(offsetof(::NRadEngine::CSkeletonData, footpredicts) == 600, "offsetof NRadEngine::CSkeletonData::footpredicts");
static_assert(offsetof(::NRadEngine::CSkeletonData, weightedmasks) == 656, "offsetof NRadEngine::CSkeletonData::weightedmasks");
static_assert(offsetof(::NRadEngine::CSkeletonData, materialprops) == 712, "offsetof NRadEngine::CSkeletonData::materialprops");
static_assert(offsetof(::NRadEngine::CSkeletonData, weightedmaskprops) == 768, "offsetof NRadEngine::CSkeletonData::weightedmaskprops");
static_assert(offsetof(::NRadEngine::CSkeletonData, skinclusters) == 824, "offsetof NRadEngine::CSkeletonData::skinclusters");
static_assert(offsetof(::NRadEngine::CSkeletonData, blendshapes) == 880, "offsetof NRadEngine::CSkeletonData::blendshapes");
static_assert(offsetof(::NRadEngine::CSkeletonData, jointlookup) == 936, "offsetof NRadEngine::CSkeletonData::jointlookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, jointgrouplookup) == 1000, "offsetof NRadEngine::CSkeletonData::jointgrouplookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, cameralookup) == 1064, "offsetof NRadEngine::CSkeletonData::cameralookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, footpredictlookup) == 1128, "offsetof NRadEngine::CSkeletonData::footpredictlookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, riglookup) == 1192, "offsetof NRadEngine::CSkeletonData::riglookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, simpleanimationlookup) == 1256, "offsetof NRadEngine::CSkeletonData::simpleanimationlookup");
static_assert(offsetof(::NRadEngine::CSkeletonData, channelids) == 1320, "offsetof NRadEngine::CSkeletonData::channelids");
static_assert(offsetof(::NRadEngine::CSkeletonData, aliasids) == 1384, "offsetof NRadEngine::CSkeletonData::aliasids");
static_assert(offsetof(::NRadEngine::CSkeletonData, aliasgroups) == 1448, "offsetof NRadEngine::CSkeletonData::aliasgroups");
static_assert(offsetof(::NRadEngine::CSkeletonData, aliasindices) == 1504, "offsetof NRadEngine::CSkeletonData::aliasindices");
static_assert(offsetof(::NRadEngine::CSkeletonData, channellinks) == 1560, "offsetof NRadEngine::CSkeletonData::channellinks");
static_assert(offsetof(::NRadEngine::CSkeletonData, quantizers) == 1616, "offsetof NRadEngine::CSkeletonData::quantizers");
namespace NRadEngine {
inline unsigned __int64 CSkeletonData::UsageOffset(unsigned __int64 usage) const {
    RAD_ASSERT(usage < usageoffsets.Used());
    return usageoffsets[usage];
}
inline const CTransfQ *CSkeletonData::BindPoseUsage(unsigned __int64 usage) const { return &bindpose.transforms[UsageOffset(usage)]; }
}

namespace NRadEngine {
inline unsigned int CSkeletonData::NonUniformJointScale() const {
    return nonuniformjointscale ? 1 : 0;
}
}

namespace NRadEngine {
inline unsigned int SkeletonLookup(const CMap<CSymbol64, unsigned int> &lookup, CSymbol64 name) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (lookup.FindKey(name, idx))
        return lookup.GetValue(idx);
    else
        return 0xffffffff;
}
inline unsigned int CSkeletonData::JointLookup(CSymbol64 name) const { return SkeletonLookup(jointlookup, name); }
inline unsigned int CSkeletonData::ChannelIDLookup(CSymbol64 name) const { return SkeletonLookup(channelids, name); }
inline unsigned int CSkeletonData::ChannelAliasLookup(CSymbol64 name) const { return SkeletonLookup(aliasids, name); }
inline unsigned int CSkeletonData::ZeroJoint() const { return zerojointidx; }
inline unsigned __int64 CSkeletonData::CountUsage(unsigned __int64 usage) const { RAD_ASSERT(usage < eNumChannelUsages); return rigs.GetLast().usagecounts[usage]; }
}

#include "engine/libs/containers/cpair.h"
namespace NRadEngine {
inline unsigned int SkeletonLookup2(const CMap<CPair<CSymbol64, CSymbol64>, unsigned int> &lookup, CSymbol64 name0, CSymbol64 name1) {
    unsigned __int64 idx = (unsigned __int64)-1;
    if (lookup.FindKey(CPair<CSymbol64, CSymbol64>(name0, name1), idx))
        return lookup.GetValue(idx);
    else
        return 0xffffffff;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SChannelAliasGroup::SChannelAliasGroup() : start(0xffffffff), count(0) {}
inline NRadEngine::SFootPredict::SFootPredict() : footjoint(::NRadEngine::CSymbol64((__int64)-1)), ikjoint(::NRadEngine::CSymbol64((__int64)-1)), pad_(0) {}
inline NRadEngine::SSkeletonBlendShape::SSkeletonBlendShape() : blendshapename(::NRadEngine::CSymbol64((__int64)-1)), targetweightname(::NRadEngine::CSymbol64((__int64)-1)), index(0xffffffff), pad_(0) {}
inline NRadEngine::SSkeletonChannelGroupID::SSkeletonChannelGroupID() : start(0xffffffff), count(0) {}
inline NRadEngine::SSkeletonChannelLink::SSkeletonChannelLink() : quantizer(0xffffffff), additive(0) {}
inline NRadEngine::SSkeletonChannelLinkPoint::SSkeletonChannelLinkPoint() : type(0), index(0), jointcmp(0) {}
inline NRadEngine::SSkeletonJoint::SSkeletonJoint() : name(::NRadEngine::CSymbol64((__int64)-1)), parent(0xffffffff), firstchild(0xffffffff), nextsibling(0xffffffff), flags(0) {}
inline NRadEngine::SSkeletonMaterialProperty::SSkeletonMaterialProperty() : name(::NRadEngine::CSymbol64((__int64)-1)), meshidx(0xffffffff), primsetidx(0xffffffff), channeltype(0xffffffff), channelidx(0xffffffff) {}
inline NRadEngine::SSkeletonPhysicsCluster::SSkeletonPhysicsCluster() : bodyidx(0xffffffff), clusteridx(0xffffffff) {}
inline NRadEngine::SSkeletonWeightedMask::SSkeletonWeightedMask() : alias(::NRadEngine::CSymbol64((__int64)-1)), count(0), tmul(0.0f), tadd(0.0f), textureasset(::NRadEngine::CSymbol64((__int64)-1)) {}
inline NRadEngine::SSkeletonWeightedMaskProperty::SSkeletonWeightedMaskProperty() : meshidx(0xffffffff), primsetidx(0xffffffff), textureinput(::NRadEngine::CSymbol64((__int64)-1)) {}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::SAnimPoseData & NRadEngine::CSkeletonData::BindPoseData() const { return bindpose; }
inline const ::NRadEngine::CTable<::NRadEngine::CSymbol64> & NRadEngine::CSkeletonData::CameraNames() const { return cameranames; }
inline const ::NRadEngine::CTable<::NRadEngine::SChannelAliasGroup> & NRadEngine::CSkeletonData::ChannelAliasGroups() const { return aliasgroups; }
inline const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & NRadEngine::CSkeletonData::ChannelAliasIDs() const { return aliasids; }
inline const ::NRadEngine::CTable<unsigned int> & NRadEngine::CSkeletonData::ChannelAliasIndices() const { return aliasindices; }
inline const ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned int> & NRadEngine::CSkeletonData::ChannelIDs() const { return channelids; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonChannelLink> & NRadEngine::CSkeletonData::ChannelLinks() const { return channellinks; }
inline const ::NRadEngine::CTable<::NRadEngine::SFootPredict> & NRadEngine::CSkeletonData::FootPredicts() const { return footpredicts; }
inline const ::NRadEngine::CMemBlockAttach & NRadEngine::CSkeletonData::InverseObjectJoints() const { return invobjectjoints; }
inline const ::NRadEngine::CTableXT<::NRadEngine::SSkeletonGroup> & NRadEngine::CSkeletonData::JointGroups() const { return jointgroups; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonJoint> & NRadEngine::CSkeletonData::JointTree() const { return jointhierarchy; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonMaterialProperty> & NRadEngine::CSkeletonData::MaterialProperties() const { return materialprops; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSkeletonData::Name() const { return name; }
inline unsigned __int64 NRadEngine::CSkeletonData::NumJoints() const { return jointhierarchy.Used(); }
inline const ::NRadEngine::CMemBlockAttach & NRadEngine::CSkeletonData::ObjectJoints() const { return objectjoints; }
inline const ::NRadEngine::CTableXT<::NRadEngine::CQuantizer> & NRadEngine::CSkeletonData::Quantizers() const { return quantizers; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonRig> & NRadEngine::CSkeletonData::Rigs() const { return rigs; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonPhysicsCluster> & NRadEngine::CSkeletonData::SkinClusters() const { return skinclusters; }
inline unsigned int NRadEngine::CSkeletonData::SynchJoint() const { return synchjointidx; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMaskProperty> & NRadEngine::CSkeletonData::WeightedMaskProperties() const { return weightedmaskprops; }
inline const ::NRadEngine::CTable<::NRadEngine::SSkeletonWeightedMask> & NRadEngine::CSkeletonData::WeightedMasks() const { return weightedmasks; }
