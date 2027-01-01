#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTreeData; }
namespace NRadEngine { struct SAnimTreeSize; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { class CAnimTriggerDataList; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { struct SAnimSetData; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CAnimTreeDef; }
namespace NRadEngine { struct CAnimData; }
namespace NRadEngine {
class CAnimTreeDef {
public:
    struct SUnpackParams;
    const ::NRadEngine::CAnimTreeData * data;
protected:
    static unsigned int CalcSize(const ::NRadEngine::SAnimTreeSize &, unsigned __int64);
    static void UnpackTriggers(::NRadEngine::CAnimTreeDef::SUnpackParams &, unsigned int, ::NRadEngine::CAnimEvaluator *);
    int UnpackEvalEmpty(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAnim(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalPhysics(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalSpeed(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalScale(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalDelay(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalBlenderClock(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalBlend2(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalBlend3(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAdd2(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAdd3(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalMultiplex(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAnimClock(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAttachment(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalTwoBoneIK(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalJointOffset(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalTwistJoint(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAimConstraint(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalLayer(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalAutoLayer(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalCurve(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalDurationBlend(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalRoot(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalPhaseAnim(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalPhaseAnimClock(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int UnpackEvalSync(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
    int RecursiveUnpackTree(::NRadEngine::CAnimTreeDef::SUnpackParams &) const;
public:
    CAnimTreeDef();
    int Load(const ::NRadEngine::CAnimTreeData &);
    unsigned __int64 LookupTree(::NRadEngine::CSymbol64) const;
    unsigned __int64 TreeSize(unsigned __int64, unsigned __int64) const;
    unsigned __int64 TreeCount() const;
    ::NRadEngine::CSymbol64 TreeName(unsigned __int64) const;
    int UnpackTree(unsigned __int64, char *, ::NRadEngine::CAnimBindings &, const ::NRadEngine::CAnimTriggerDataList *, ::NRadEngine::CGScene *, ::NRadEngine::CEvaluator * &, const ::NRadEngine::CSkeletonData &, const ::NRadEngine::CEvaluatorInit &, unsigned __int64, unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CAnimTreeDef) == 8, "sizeof NRadEngine::CAnimTreeDef");
static_assert(offsetof(::NRadEngine::CAnimTreeDef, data) == 0, "offsetof NRadEngine::CAnimTreeDef::data");
struct NRadEngine::CAnimTreeDef::SUnpackParams {
public:
    char *mem;
    const char * def;
    unsigned int & bytesleft;
    ::NRadEngine::CAnimBindings & bindings;
    const ::NRadEngine::CAnimTriggerDataList * animtriggerdatalist;
    ::NRadEngine::CGScene * scene;
    ::NRadEngine::CEvaluator * & result;
    const ::NRadEngine::CSkeletonData & skeleton;
    const ::NRadEngine::CEvaluatorInit & evalinit;
    unsigned int masksize;
    ::NRadEngine::SPad<4> _pad;
    SUnpackParams(char *, const char *, unsigned int &, ::NRadEngine::CAnimBindings &, const ::NRadEngine::CAnimTriggerDataList *, ::NRadEngine::CGScene *, ::NRadEngine::CEvaluator * &, const ::NRadEngine::CSkeletonData &, const ::NRadEngine::CEvaluatorInit &, unsigned int);
};
static_assert(sizeof(::NRadEngine::CAnimTreeDef::SUnpackParams) == 80, "sizeof NRadEngine::CAnimTreeDef::SUnpackParams");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, mem) == 0, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::mem");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, def) == 8, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::def");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, animtriggerdatalist) == 32, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::animtriggerdatalist");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, scene) == 40, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::scene");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, masksize) == 72, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::masksize");
static_assert(offsetof(::NRadEngine::CAnimTreeDef::SUnpackParams, _pad) == 76, "offsetof NRadEngine::CAnimTreeDef::SUnpackParams::_pad");
namespace NRadEngine {
class CAnimSetResource : public ::NRadEngine::CResource {
public:
    ::NRadEngine::SAnimSetData * data;
    ::NRadEngine::CAnimTreeDef trees;
    static const unsigned __int64 kDataVersion;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit & DefaultInit();
    static ::NRadEngine::CSymbol64 AssetType_(::NRadEngine::EAssetSubType);
    static void RegisterResourceType();
    static unsigned __int64 Version_();
    virtual ::NRadEngine::CSymbol64 AssetType(::NRadEngine::EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    CAnimSetResource(const ::NRadEngine::CPresenceInit &);
    virtual ~CAnimSetResource();
    virtual void Reset();
    virtual int Load(::NRadEngine::SResourceLoadContext &);
    const ::NRadEngine::CAnimTreeDef & TreeData() const;
    const ::NRadEngine::CAnimTriggerDataList * AnimTriggerDataList() const;
    const ::NRadEngine::CAnimData * FindAnimData(::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CAnimData * FindDebugAnimData(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CAnimSetResource) == 104, "sizeof NRadEngine::CAnimSetResource");
static_assert(offsetof(::NRadEngine::CAnimSetResource, data) == 88, "offsetof NRadEngine::CAnimSetResource::data");
static_assert(offsetof(::NRadEngine::CAnimSetResource, trees) == 96, "offsetof NRadEngine::CAnimSetResource::trees");

namespace NRadEngine {
inline CAnimSetResource::~CAnimSetResource() { Reset(); }
}

#include "engine/libs/animation/data/sanimsetdata.h"
namespace NRadEngine {
inline void CAnimSetResource::Reset() {
    if (data) {
        data->triggers.Detach();
        data = 0;
    }
}
}

#include "engine/libs/animation/data/canimtreedata.h"
#include "engine/libs/animation/data/animtreetypes.h"
namespace NRadEngine {
inline unsigned __int64 CAnimTreeDef::LookupTree(CSymbol64 name) const {
    RAD_ASSERT(data != 0);
    for (unsigned __int64 i = 0, iused = data->trees.Used(); i < iused; ++i) {
        if (data->trees[i] == name)
            return i;
    }
    return (unsigned __int64)-1;
}
inline unsigned __int64 CAnimTreeDef::TreeSize(unsigned __int64 idx, unsigned __int64 masksize) const {
    RAD_ASSERT(data != 0);
    return CalcSize(data->treesizes[idx], masksize);
}
}

#include "engine/libs/animation/data/canimdata.h"
#include "engine/libs/animation/data/sanimsetdata.h"
namespace NRadEngine {
inline const CAnimData *CAnimSetResource::FindAnimData(CSymbol64 animname) const
{
    RAD_ASSERT(data != nullptr);
    unsigned __int64 idx = (unsigned __int64)-1;
    if (data->animlookup.FindKey(animname, idx))
        return data->animdata.GetEntry(data->animlookup.GetValue(idx));
    else
        return nullptr;
}
}

#include "engine/libs/animation/data/canimtriggerdata.h"
namespace NRadEngine {
inline const CAnimTriggerDataList *CAnimSetResource::AnimTriggerDataList() const
{
    RAD_ASSERT(data != nullptr);
    if (data->triggers.Size() == 0)
        return nullptr;
    const CAnimTriggerDataRoot *triggerroot = (const CAnimTriggerDataRoot *)data->triggers.Get();
    if (!triggerroot->AnimTriggerListValid())
        return nullptr;
    return &triggerroot->AnimTriggerList();
}
}

namespace NRadEngine {
inline CAnimTreeDef::SUnpackParams::SUnpackParams(char *mem_, const char *def_, unsigned int &bytesleft_, CAnimBindings &bindings_,
                                                  const CAnimTriggerDataList *animtriggerdatalist_, CGScene *scene_, CEvaluator *&result_,
                                                  const CSkeletonData &skeleton_, const CEvaluatorInit &evalinit_, unsigned int masksize_)
    : mem(mem_), def(def_), bytesleft(bytesleft_), bindings(bindings_), animtriggerdatalist(animtriggerdatalist_), scene(scene_), result(result_),
      skeleton(skeleton_), evalinit(evalinit_), masksize(masksize_), _pad(0) {}
}

namespace NRadEngine {
inline unsigned int CAnimSetResource::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CAnimSetResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline void CAnimSetResource::RegisterResourceType() {
    for (unsigned int i = 0; i < 2; i++) {
        CSymbol64 assettype = AssetType_((EAssetSubType)i);
        if (assettype != kEmptySymbol)
            RegisterAssetType(Identity_(), assettype, 0xaffc1787, (EAssetSubType)i);
    }
}
}

namespace NRadEngine {
inline CAnimSetResource::CAnimSetResource(const CPresenceInit &init) : CResource(init), data(nullptr) {}
inline CSymbol64 CAnimSetResource::AssetType(EAssetSubType subtype) const { return AssetType_(subtype); }
inline unsigned __int64 CAnimSetResource::Version() const { return 0xaffc1787; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CAnimTreeDef::CAnimTreeDef() : data(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimSetResource::Category_() { return ::NRadEngine::CResource::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimSetResource::Identity_() { return RAD_SYM("CAnimSetResource"); }
inline unsigned int NRadEngine::CAnimSetResource::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAnimSetResource::Category_() && a1 == ::NRadEngine::CAnimSetResource::Identity_()) return 1; return ::NRadEngine::CResource::StaticIsA(a0, a1); }
inline void NRadEngine::CAnimSetResource::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CResource::Category_(); a1 = ::NRadEngine::CResource::Identity_(); } else ::NRadEngine::CResource::StaticParentInfo(a0, a1, a2 - 1); }
inline unsigned __int64 NRadEngine::CAnimSetResource::Version_() { return 2952533895; }

inline const ::NRadEngine::CPresenceInit &NRadEngine::CAnimSetResource::DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }

#include "engine/libs/essentials/utils.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
inline CSymbol64 CAnimSetResource::AssetType_(EAssetSubType subtype) {
    static unsigned int subtypes = 1 << ePrimarySubType;
    static unsigned int computed = 0;
    static CSymbol64 assettypes[kNumAssetSubTypes];
    if (!computed) {
        for (unsigned int i = 0; i < kNumAssetSubTypes; ++i) {
            if (subtypes & (1 << i))
                assettypes[i] = ComputeAssetType(Identity_(), (EAssetSubType)i);
        }
        computed = 1;
    }
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    return assettypes[subtype];
}
}
