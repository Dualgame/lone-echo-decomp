#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/gs/cgbonecache.h"
#include "engine/libs/nodes/cmodelfeature.h"
#include "engine/libs/numerics/c34matrix.h"
#include <stddef.h>
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SComputeWeightedMaskData; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine { class CModel; }
namespace NRadEngine { class CModelLoadOptions; }
namespace NRadEngine {
class CSkinningFeature : public ::NRadEngine::CModelFeature {
public:
    struct SMaterialPropertyData {
    public:
        unsigned int matidx;
        unsigned int offset;
        unsigned int channeltype;
        unsigned int channelidx;
    };
    ::NRadEngine::CGBoneCache bonecache;
    ::NRadEngine::CTable<::NRadEngine::C4Vector> skinning;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> invvects;
    unsigned __int64 animcount;
    unsigned __int64 physcount;
    unsigned __int64 bonecount;
    ::NRadEngine::C34Matrix phtransform;
    ::NRadEngine::CTable<::NRadEngine::CSkinningFeature::SMaterialPropertyData> materialprops;
    ::NRadEngine::CTableXT<::NRadEngine::SComputeWeightedMaskData> weightedmasks;
    unsigned __int64 activeweightedmasks;
    ::NRadEngine::TTaskGroup * externtask;
protected:
    void OverrideWeightedMaskProperty(unsigned __int64);
    int InitializeWeightedMaskMaterials();
    int InitializeMaterials();
    void UpdateDeltaBindPose();
    void UpdateSkinning();
    void UpdateBlendShapes();
    void UpdateMaterials();
    void UpdateWeightedMasks();
    void UpdateLights();
    void UpdatePhysics();
    static ::NRadEngine::TTaskGroup * computebonecachegroup;
    static void Task_UpdateSkinning(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
public:
    static int InstallIfRequired(::NRadEngine::CModel &, const ::NRadEngine::CModelLoadOptions &);
    CSkinningFeature();
    virtual ~CSkinningFeature();
    virtual int InitializeHeartbeat(const ::NRadEngine::CModelLoadOptions &);
    static void InitializeTaskGroup();
    static void ShutdownTaskGroup();
    int PostInitialize();
    void OnSimulationAfter(float);
    virtual int Shutdown();
    static ::NRadEngine::TTaskGroup * ComputeBoneCacheTaskGroup();
    void SetExternalTaskGroup(::NRadEngine::TTaskGroup *);
    void ApplyPhysics();
    unsigned int HasJointBones() const;
    unsigned int HasPhysicsBones() const;
    unsigned int HasBlendShapes() const;
    unsigned int HasMaterials() const;
    unsigned __int64 PhysicsJointCount() const;
    unsigned __int64 ActiveWeightedMasks() const;
    void EnableMaterialAnimations(unsigned int);
    void UpdateBoneCache();
    unsigned int NeedsBoneCacheUpdate() const;
};
}
static_assert(sizeof(::NRadEngine::CSkinningFeature) == 424, "sizeof NRadEngine::CSkinningFeature");
static_assert(offsetof(::NRadEngine::CSkinningFeature, bonecache) == 24, "offsetof NRadEngine::CSkinningFeature::bonecache");
static_assert(offsetof(::NRadEngine::CSkinningFeature, skinning) == 112, "offsetof NRadEngine::CSkinningFeature::skinning");
static_assert(offsetof(::NRadEngine::CSkinningFeature, invvects) == 168, "offsetof NRadEngine::CSkinningFeature::invvects");
static_assert(offsetof(::NRadEngine::CSkinningFeature, animcount) == 224, "offsetof NRadEngine::CSkinningFeature::animcount");
static_assert(offsetof(::NRadEngine::CSkinningFeature, physcount) == 232, "offsetof NRadEngine::CSkinningFeature::physcount");
static_assert(offsetof(::NRadEngine::CSkinningFeature, bonecount) == 240, "offsetof NRadEngine::CSkinningFeature::bonecount");
static_assert(offsetof(::NRadEngine::CSkinningFeature, phtransform) == 248, "offsetof NRadEngine::CSkinningFeature::phtransform");
static_assert(offsetof(::NRadEngine::CSkinningFeature, materialprops) == 296, "offsetof NRadEngine::CSkinningFeature::materialprops");
static_assert(offsetof(::NRadEngine::CSkinningFeature, weightedmasks) == 352, "offsetof NRadEngine::CSkinningFeature::weightedmasks");
static_assert(offsetof(::NRadEngine::CSkinningFeature, activeweightedmasks) == 408, "offsetof NRadEngine::CSkinningFeature::activeweightedmasks");
static_assert(offsetof(::NRadEngine::CSkinningFeature, externtask) == 416, "offsetof NRadEngine::CSkinningFeature::externtask");
static_assert(sizeof(::NRadEngine::CSkinningFeature::SMaterialPropertyData) == 16, "sizeof NRadEngine::CSkinningFeature::SMaterialPropertyData");
static_assert(offsetof(::NRadEngine::CSkinningFeature::SMaterialPropertyData, matidx) == 0, "offsetof NRadEngine::CSkinningFeature::SMaterialPropertyData::matidx");
static_assert(offsetof(::NRadEngine::CSkinningFeature::SMaterialPropertyData, offset) == 4, "offsetof NRadEngine::CSkinningFeature::SMaterialPropertyData::offset");
static_assert(offsetof(::NRadEngine::CSkinningFeature::SMaterialPropertyData, channeltype) == 8, "offsetof NRadEngine::CSkinningFeature::SMaterialPropertyData::channeltype");
static_assert(offsetof(::NRadEngine::CSkinningFeature::SMaterialPropertyData, channelidx) == 12, "offsetof NRadEngine::CSkinningFeature::SMaterialPropertyData::channelidx");

inline unsigned int NRadEngine::CSkinningFeature::NeedsBoneCacheUpdate() const { return bonecache.Initialized() && skinning.Used() > 0; }
inline ::NRadEngine::TTaskGroup * NRadEngine::CSkinningFeature::ComputeBoneCacheTaskGroup() { return computebonecachegroup; }

inline unsigned __int64 NRadEngine::CSkinningFeature::ActiveWeightedMasks() const { return activeweightedmasks; }
inline unsigned __int64 NRadEngine::CSkinningFeature::PhysicsJointCount() const { return physcount; }
