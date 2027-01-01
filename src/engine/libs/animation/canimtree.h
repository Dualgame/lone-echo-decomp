#pragma once

#include "engine/libs/presence/cpresencetagged.h"
#include "engine/libs/animation/canimsetresource.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine { class CRootEvaluator; }
namespace NRadEngine { class CSmallBlockAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimBindings; }
namespace NRadEngine { struct SEvaluatorEnvironment; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CAnimSetResource; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine {
class CAnimTree : public ::NRadEngine::CPresenceTagged {
public:
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CAnimSetResource> animset;
    ::NRadEngine::CRootEvaluator * root;
    ::NRadEngine::CSymbol64 parentnode;
    ::NRadEngine::EAnimTreeMode mode;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
protected:
    static ::NRadEngine::CSmallBlockAllocator treeallocator;
public:
    static void InitializeAnimTreeMemory();
    static void ShutdownAnimTreeMemory();
    static int Create(::NRadEngine::CSymbol64, ::NRadEngine::SPlayAnimSpec &, const ::NRadEngine::CSkeletonData &, ::NRadEngine::CAnimBindings &, ::NRadEngine::SEvaluatorEnvironment &, ::NRadEngine::CAnimTree * &);
    static void Delete(::NRadEngine::CAnimTree *);
    void ShutdownAnimationTriggers();
    CAnimTree();
    void PreInitialize(const ::NRadEngine::SPlayAnimSpec &);
    void Initialize(::NRadEngine::CRootEvaluator *);
    void Kill();
    void SetHasAttachments();
    ::NRadEngine::CResourceInstanceT<::NRadEngine::CAnimSetResource> & ResourceInstance();
    ::NRadEngine::CRootEvaluator * Root() const;
    ::NRadEngine::CAnimEvaluator * GetPrimary() const;
    ::NRadEngine::CSymbol64 ParentNode() const;
    unsigned int IsDead() const;
    unsigned int HasAttachments() const;
};
}
static_assert(sizeof(::NRadEngine::CAnimTree) == 112, "sizeof NRadEngine::CAnimTree");
static_assert(offsetof(::NRadEngine::CAnimTree, animset) == 64, "offsetof NRadEngine::CAnimTree::animset");
static_assert(offsetof(::NRadEngine::CAnimTree, root) == 88, "offsetof NRadEngine::CAnimTree::root");
static_assert(offsetof(::NRadEngine::CAnimTree, parentnode) == 96, "offsetof NRadEngine::CAnimTree::parentnode");
static_assert(offsetof(::NRadEngine::CAnimTree, mode) == 104, "offsetof NRadEngine::CAnimTree::mode");
static_assert(offsetof(::NRadEngine::CAnimTree, flags) == 108, "offsetof NRadEngine::CAnimTree::flags");
namespace NRadEngine {
inline unsigned int CAnimTree::HasAttachments() const { return flags.True(2); }
}

#include "engine/libs/animation/crootevaluator.h"
inline ::NRadEngine::CAnimEvaluator *NRadEngine::CAnimTree::GetPrimary() const { return root ? root->GetPrimary() : 0; }

#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/animation/data/animtypes.h"
namespace NRadEngine {
inline void CAnimTree::PreInitialize(const SPlayAnimSpec &spec) {
    mode = spec.treemode;
    parentnode = spec.parentnode;
}
inline void CAnimTree::Initialize(CRootEvaluator *evaluator) {
    RAD_ASSERT(root == 0);
    RAD_ASSERT(evaluator != 0);
    root = evaluator;
    if (mode != ePlayDefault && mode != ePlayOnceAndKill)
        root->SetLooping(mode == ePlayLooping ? 1 : 0);
}
}

namespace NRadEngine {
inline CAnimTree::CAnimTree() : CPresenceTagged(CPresenceTagged::DefaultInit()), root(0), flags(0)
{
}
}
