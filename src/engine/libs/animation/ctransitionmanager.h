#pragma once

#include "engine/libs/animation/cattachment.h"
#include "engine/libs/animation/cevaluator.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { class CTarget; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CAttachment; }
namespace NRadEngine {
class CTransitionManager {
public:
    struct SResumeCache {
    public:
        ::NRadEngine::CSymbol64 name;
        ::NRadEngine::CSymbol64 animset;
        ::NRadEngine::CSymbol64 parentnode;
        float lastprogress;
        ::NRadEngine::SPad<4> padding;
        unsigned __int64 timestamp;
        SResumeCache();
        SResumeCache(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        SResumeCache(const ::NRadEngine::SPlayAnimSpec &);
        static __int64 Compare(const ::NRadEngine::CTransitionManager::SResumeCache &, const ::NRadEngine::CTransitionManager::SResumeCache &);
        static __int64 Compare(const ::NRadEngine::CTransitionManager::SResumeCache &, const ::NRadEngine::SPlayAnimSpec &);
    };
    ::NRadEngine::SEvaluatorEnvironment environment;
    ::NRadEngine::SAnimUpdateContext updatecontext;
    ::NRadEngine::CPool<::NRadEngine::CAnimTree *,0,0> trees;
    ::NRadEngine::CAttachment root;
    ::NRadEngine::CTable<::NRadEngine::CTransitionManager::SResumeCache> resumecaches;
protected:
    unsigned int CheckResumeCache(const ::NRadEngine::SPlayAnimSpec &, float &);
public:
    CTransitionManager();
    ~CTransitionManager();
    void Initialize(unsigned int);
    int PlayAnimation(::NRadEngine::SPlayAnimSpec &, const ::NRadEngine::CSkeletonData &, ::NRadEngine::CAnimBindings &);
    void KillAnim(::NRadEngine::CTarget, ::NRadEngine::CSymbol64);
    void KillRoot();
    unsigned int AdvanceUTime(__int64);
    void FinalizeAdvanceUTime();
    void ShutdownAnimationTriggers();
    void Shutdown();
    ::NRadEngine::CEvaluator * Root();
    const ::NRadEngine::CEvaluator * Root() const;
    ::NRadEngine::CAnimTree * AnimTree(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    const ::NRadEngine::CPool<::NRadEngine::CAnimTree *,0,0> & AnimTrees() const;
    void CleanUp();
    unsigned int UpdateResumeCache(::NRadEngine::CAttachment &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CTransitionManager) == 272, "sizeof NRadEngine::CTransitionManager");
static_assert(offsetof(::NRadEngine::CTransitionManager, environment) == 0, "offsetof NRadEngine::CTransitionManager::environment");
static_assert(offsetof(::NRadEngine::CTransitionManager, updatecontext) == 40, "offsetof NRadEngine::CTransitionManager::updatecontext");
static_assert(offsetof(::NRadEngine::CTransitionManager, trees) == 56, "offsetof NRadEngine::CTransitionManager::trees");
static_assert(offsetof(::NRadEngine::CTransitionManager, root) == 176, "offsetof NRadEngine::CTransitionManager::root");
static_assert(offsetof(::NRadEngine::CTransitionManager, resumecaches) == 216, "offsetof NRadEngine::CTransitionManager::resumecaches");
static_assert(sizeof(::NRadEngine::CTransitionManager::SResumeCache) == 40, "sizeof NRadEngine::CTransitionManager::SResumeCache");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, name) == 0, "offsetof NRadEngine::CTransitionManager::SResumeCache::name");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, animset) == 8, "offsetof NRadEngine::CTransitionManager::SResumeCache::animset");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, parentnode) == 16, "offsetof NRadEngine::CTransitionManager::SResumeCache::parentnode");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, lastprogress) == 24, "offsetof NRadEngine::CTransitionManager::SResumeCache::lastprogress");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, padding) == 28, "offsetof NRadEngine::CTransitionManager::SResumeCache::padding");
static_assert(offsetof(::NRadEngine::CTransitionManager::SResumeCache, timestamp) == 32, "offsetof NRadEngine::CTransitionManager::SResumeCache::timestamp");

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/crootevaluator.h"
namespace NRadEngine {
inline CRootEvaluator *CAnimTree::Root() const { return root; }
inline CEvaluator *CTransitionManager::Root() {
    CAnimTree *t = root.GetTree();
    return t ? t->Root() : 0;
}
inline const CEvaluator *CTransitionManager::Root() const {
    CAnimTree *t = root.GetTree();
    return t ? t->Root() : 0;
}
}

namespace NRadEngine {
inline void CAnimTree::Kill() { flags.Set(0x1); }
inline CResourceInstanceT<CAnimSetResource> &CAnimTree::ResourceInstance() { return animset; }
inline CSymbol64 CAnimTree::ParentNode() const { return parentnode; }
}

namespace NRadEngine {
inline unsigned int CAnimTree::IsDead() const { return flags.True(1) || (mode == ePlayOnceAndKill && root && root->IsFinished()); }
}

#include "engine/libs/animation/splayanimspec.h"
namespace NRadEngine {
inline CTransitionManager::SResumeCache::SResumeCache(CSymbol64 name_, CSymbol64 animset_, CSymbol64 parentnode_)
    : name(name_), animset(animset_), parentnode(parentnode_), lastprogress(0.0f), padding(0), timestamp(0) {}
inline CTransitionManager::SResumeCache::SResumeCache(const SPlayAnimSpec &spec)
    : name(spec.name), animset(spec.animset), parentnode(spec.parentnode), lastprogress(0.0f), padding(0), timestamp(0) {}
inline __int64 CTransitionManager::SResumeCache::Compare(const SResumeCache &a, const SResumeCache &b) {
    __int64 c = CSymbol64::Compare(a.name, b.name);
    if (c != 0)
        return c;
    c = CSymbol64::Compare(a.parentnode, b.parentnode);
    if (c != 0)
        return c;
    return CSymbol64::Compare(a.animset, b.animset);
}
inline __int64 CTransitionManager::SResumeCache::Compare(const SResumeCache &a, const SPlayAnimSpec &b) {
    __int64 c = CSymbol64::Compare(a.name, b.name);
    if (c != 0)
        return c;
    c = CSymbol64::Compare(a.parentnode, b.parentnode);
    if (c != 0)
        return c;
    return CSymbol64::Compare(a.animset, b.animset);
}
}
