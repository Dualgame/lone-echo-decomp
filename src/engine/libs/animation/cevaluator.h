#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cqueue.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
namespace NRadEngine { class CSkeletonData; }
namespace NRadEngine { class CAnimCommandBuffer; }
namespace NRadEngine { class CAnimSampleMaskStack; }
namespace NRadEngine { class CEvaluatorLookups; }
namespace NRadEngine { class CHintPool; }
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine { struct SPendingTriggerList; }
namespace NRadEngine { struct SEvaluatorEnvironment; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CEvaluatorInit; }
namespace NRadEngine { struct SAnimUpdateContext; }
namespace NRadEngine { struct CAnimEvalContext; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimEvaluator; }
namespace NRadEngine { class CEvaluatorIterator; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CEvaluatorBreadthIterator; }
namespace NRadEngine {
struct CAnimEvalContext {
public:
    const ::NRadEngine::CSkeletonData & skeleton;
    ::NRadEngine::CAnimCommandBuffer & cmdbuffer;
    ::NRadEngine::CAnimSampleMaskStack & maskstack;
    CAnimEvalContext(const ::NRadEngine::CSkeletonData &, ::NRadEngine::CAnimCommandBuffer &, ::NRadEngine::CAnimSampleMaskStack &);
    ~CAnimEvalContext();
};
}
static_assert(sizeof(::NRadEngine::CAnimEvalContext) == 24, "sizeof NRadEngine::CAnimEvalContext");
namespace NRadEngine {
class CHintPool {
public:
    struct SBucketEntry {
    public:
        unsigned int next;
        unsigned int _pad;
    };
    ::NRadEngine::CHintPool::SBucketEntry * entries;
    unsigned short *framehints;
    unsigned int deadt;
    unsigned int usedc;
    CHintPool();
    ~CHintPool();
    unsigned short *GetPool();
    void FreePool(unsigned short *);
};
}
static_assert(sizeof(::NRadEngine::CHintPool) == 24, "sizeof NRadEngine::CHintPool");
static_assert(offsetof(::NRadEngine::CHintPool, entries) == 0, "offsetof NRadEngine::CHintPool::entries");
static_assert(offsetof(::NRadEngine::CHintPool, framehints) == 8, "offsetof NRadEngine::CHintPool::framehints");
static_assert(offsetof(::NRadEngine::CHintPool, deadt) == 16, "offsetof NRadEngine::CHintPool::deadt");
static_assert(offsetof(::NRadEngine::CHintPool, usedc) == 20, "offsetof NRadEngine::CHintPool::usedc");
static_assert(sizeof(::NRadEngine::CHintPool::SBucketEntry) == 8, "sizeof NRadEngine::CHintPool::SBucketEntry");
static_assert(offsetof(::NRadEngine::CHintPool::SBucketEntry, next) == 0, "offsetof NRadEngine::CHintPool::SBucketEntry::next");
static_assert(offsetof(::NRadEngine::CHintPool::SBucketEntry, _pad) == 4, "offsetof NRadEngine::CHintPool::SBucketEntry::_pad");
namespace NRadEngine {
struct SEvaluatorEnvironment {
public:
    float randreal;
    unsigned int randint;
    unsigned __int64 lastrealcache;
    unsigned __int64 lastintcache;
    ::NRadEngine::CEvaluatorLookups * evallookups;
    ::NRadEngine::CHintPool * hintpool;
    unsigned int GetRandomInt();
    float GetRandomReal();
    SEvaluatorEnvironment();
};
}
static_assert(sizeof(::NRadEngine::SEvaluatorEnvironment) == 40, "sizeof NRadEngine::SEvaluatorEnvironment");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, randreal) == 0, "offsetof NRadEngine::SEvaluatorEnvironment::randreal");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, randint) == 4, "offsetof NRadEngine::SEvaluatorEnvironment::randint");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, lastrealcache) == 8, "offsetof NRadEngine::SEvaluatorEnvironment::lastrealcache");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, lastintcache) == 16, "offsetof NRadEngine::SEvaluatorEnvironment::lastintcache");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, evallookups) == 24, "offsetof NRadEngine::SEvaluatorEnvironment::evallookups");
static_assert(offsetof(::NRadEngine::SEvaluatorEnvironment, hintpool) == 32, "offsetof NRadEngine::SEvaluatorEnvironment::hintpool");
namespace NRadEngine {
struct SPendingTriggerList {
public:
    ::NRadEngine::CAnimTrigger * first;
    __int64 utime;
    unsigned int wrap;
    unsigned int _pad;
};
}
static_assert(sizeof(::NRadEngine::SPendingTriggerList) == 24, "sizeof NRadEngine::SPendingTriggerList");
static_assert(offsetof(::NRadEngine::SPendingTriggerList, first) == 0, "offsetof NRadEngine::SPendingTriggerList::first");
static_assert(offsetof(::NRadEngine::SPendingTriggerList, utime) == 8, "offsetof NRadEngine::SPendingTriggerList::utime");
static_assert(offsetof(::NRadEngine::SPendingTriggerList, wrap) == 16, "offsetof NRadEngine::SPendingTriggerList::wrap");
static_assert(offsetof(::NRadEngine::SPendingTriggerList, _pad) == 20, "offsetof NRadEngine::SPendingTriggerList::_pad");
namespace NRadEngine {
struct SAnimUpdateContext {
public:
    ::NRadEngine::CLockFreeQueue<::NRadEngine::SPendingTriggerList> * triggers;
    __int64 realelapsed;
    SAnimUpdateContext();
};
}
static_assert(sizeof(::NRadEngine::SAnimUpdateContext) == 16, "sizeof NRadEngine::SAnimUpdateContext");
static_assert(offsetof(::NRadEngine::SAnimUpdateContext, triggers) == 0, "offsetof NRadEngine::SAnimUpdateContext::triggers");
static_assert(offsetof(::NRadEngine::SAnimUpdateContext, realelapsed) == 8, "offsetof NRadEngine::SAnimUpdateContext::realelapsed");
namespace NRadEngine {
class CEvaluatorInit {
public:
    ::NRadEngine::SEvaluatorEnvironment * shareddata;
    ::NRadEngine::CAnimTree * parenttree;
    CEvaluatorInit();
    CEvaluatorInit(::NRadEngine::SEvaluatorEnvironment *, ::NRadEngine::CAnimTree *);
};
}
static_assert(sizeof(::NRadEngine::CEvaluatorInit) == 16, "sizeof NRadEngine::CEvaluatorInit");
static_assert(offsetof(::NRadEngine::CEvaluatorInit, shareddata) == 0, "offsetof NRadEngine::CEvaluatorInit::shareddata");
static_assert(offsetof(::NRadEngine::CEvaluatorInit, parenttree) == 8, "offsetof NRadEngine::CEvaluatorInit::parenttree");
namespace NRadEngine {
class CEvaluator {
public:
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CEvaluatorInit init;
    unsigned __int64 effectiveuduration;
    __int64 uoverflow;
    ::NRadEngine::CTransfQ deltatransform;
protected:
    static void SetDeltaIdentity(::NRadEngine::CTransfQ &);
public:
    CEvaluator(const ::NRadEngine::CEvaluatorInit &);
    virtual ~CEvaluator();
    virtual unsigned int AdvanceUTime(__int64, ::NRadEngine::SAnimUpdateContext &) = 0;
    virtual void UpdateDeltaTransform(unsigned int) = 0;
    virtual unsigned int Evaluate(::NRadEngine::CAnimEvalContext &) = 0;
    virtual unsigned int SetProgress(float, ::NRadEngine::SAnimUpdateContext &) = 0;
    virtual float GetProgress() = 0;
    virtual unsigned int SetOverrideEndTime(__int64);
    virtual unsigned __int64 GetEffectiveUDuration();
    virtual __int64 GetUOverflow();
    virtual void SetUOverflow(__int64);
    virtual unsigned __int64 UpdateBlendedUDuration(unsigned int &) = 0;
    static unsigned int IsType(::NRadEngine::CEvaluator *);
    virtual ::NRadEngine::EEvalType EvaluatorType() const = 0;
    virtual ::NRadEngine::CEvaluator * GetEvaluatorByName(::NRadEngine::CSymbol64, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *);
    virtual ::NRadEngine::CAnimEvaluator * GetPrimary() = 0;
    static unsigned int AddEvaluatorToLookupOnInit(::NRadEngine::EEvalType);
    virtual float GetBlendedPhaseLength(unsigned __int64);
    virtual void ShutdownAnimationTriggers() = 0;
    virtual ::NRadEngine::CEvaluator * Child(unsigned __int64) = 0;
    const ::NRadEngine::CFlagsT<unsigned int,1> & Flags() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & Flags();
    unsigned int IsFinished() const;
    unsigned int IsAlmostFinished() const;
    unsigned int BlendersFrozen() const;
    unsigned int InitialFrameLocked() const;
    unsigned int HasUpdated() const;
    virtual unsigned int Looping() const;
    const ::NRadEngine::CTransfQ & DeltaTransform() const;
    virtual void AdjustDeltaTransform(const ::NRadEngine::CTransfQ &) = 0;
    virtual void SetCurrentUTime(__int64) = 0;
    virtual void SetLooping(unsigned int) = 0;
    virtual void ResetDeltaTransform() = 0;
    virtual void SetFlag(unsigned int, unsigned int);
    void SetUpdated();
    void FreezeBlenders(unsigned int);
    void LockInitialFrame(unsigned int);
    virtual unsigned int IsActive() const;
    ::NRadEngine::CAnimTree * ParentTree() const;
    virtual void AddToLookup();
    virtual void RemoveFromLookup();
    virtual ::NRadEngine::CSymbol64 Name() const;
};
}
static_assert(sizeof(::NRadEngine::CEvaluator) == 80, "sizeof NRadEngine::CEvaluator");
static_assert(offsetof(::NRadEngine::CEvaluator, pad) == 8, "offsetof NRadEngine::CEvaluator::pad");
static_assert(offsetof(::NRadEngine::CEvaluator, flags) == 12, "offsetof NRadEngine::CEvaluator::flags");
static_assert(offsetof(::NRadEngine::CEvaluator, init) == 16, "offsetof NRadEngine::CEvaluator::init");
static_assert(offsetof(::NRadEngine::CEvaluator, effectiveuduration) == 32, "offsetof NRadEngine::CEvaluator::effectiveuduration");
static_assert(offsetof(::NRadEngine::CEvaluator, uoverflow) == 40, "offsetof NRadEngine::CEvaluator::uoverflow");
static_assert(offsetof(::NRadEngine::CEvaluator, deltatransform) == 48, "offsetof NRadEngine::CEvaluator::deltatransform");
namespace NRadEngine {
class CEvaluatorIterator {
public:
    struct SEvaluatorFork {
    public:
        ::NRadEngine::CEvaluator * parent;
        unsigned __int64 childidx;
        SEvaluatorFork(::NRadEngine::CEvaluator *);
    };
    ::NRadEngine::CStack<::NRadEngine::CEvaluatorIterator::SEvaluatorFork,::NRadEngine::CTable> forks;
    CEvaluatorIterator(::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluatorIterator & operator=(::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluatorIterator & operator++();
    ::NRadEngine::CEvaluator * Instance() const;
    unsigned __int64 Depth() const;
    void NextBranch();
    void NextSibling();
};
}
static_assert(sizeof(::NRadEngine::CEvaluatorIterator) == 56, "sizeof NRadEngine::CEvaluatorIterator");
static_assert(offsetof(::NRadEngine::CEvaluatorIterator, forks) == 0, "offsetof NRadEngine::CEvaluatorIterator::forks");
static_assert(sizeof(::NRadEngine::CEvaluatorIterator::SEvaluatorFork) == 16, "sizeof NRadEngine::CEvaluatorIterator::SEvaluatorFork");
static_assert(offsetof(::NRadEngine::CEvaluatorIterator::SEvaluatorFork, parent) == 0, "offsetof NRadEngine::CEvaluatorIterator::SEvaluatorFork::parent");
static_assert(offsetof(::NRadEngine::CEvaluatorIterator::SEvaluatorFork, childidx) == 8, "offsetof NRadEngine::CEvaluatorIterator::SEvaluatorFork::childidx");
namespace NRadEngine {
class CEvaluatorBreadthIterator {
public:
    struct SEvaluatorFork {
    public:
        ::NRadEngine::CEvaluator * parent;
        unsigned __int64 childidx;
        SEvaluatorFork(::NRadEngine::CEvaluator *);
    };
    unsigned __int64 depth;
    ::NRadEngine::CQueue<::NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork> forks;
    CEvaluatorBreadthIterator(CEvaluator *eval, CAllocator &alloc) : depth(0) {
        forks.SetAllocator(alloc);
        forks.Push(SEvaluatorFork(eval));
    }
    CEvaluatorBreadthIterator &operator=(CEvaluator *eval) {
        forks.Reset();
        forks.Push(SEvaluatorFork(eval));
        depth = 0;
        return *this;
    }
    CEvaluatorBreadthIterator &operator++() {
        CEvaluator *child = 0;
        while (forks.Used() > 0) {
            SEvaluatorFork &fork = forks.Front();
            child = fork.parent->Child(fork.childidx);
            if (child) {
                forks.Push(SEvaluatorFork(child));
                ++forks.Front().childidx;
                break;
            }
            forks.Pop();
            ++depth;
        }
        return *this;
    }
    ::NRadEngine::CEvaluator * Instance() const;
    unsigned __int64 Depth() const;
};
}
static_assert(sizeof(::NRadEngine::CEvaluatorBreadthIterator) == 64, "sizeof NRadEngine::CEvaluatorBreadthIterator");
static_assert(offsetof(::NRadEngine::CEvaluatorBreadthIterator, depth) == 0, "offsetof NRadEngine::CEvaluatorBreadthIterator::depth");
static_assert(offsetof(::NRadEngine::CEvaluatorBreadthIterator, forks) == 8, "offsetof NRadEngine::CEvaluatorBreadthIterator::forks");
static_assert(sizeof(::NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork) == 16, "sizeof NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork");
static_assert(offsetof(::NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork, parent) == 0, "offsetof NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork::parent");
static_assert(offsetof(::NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork, childidx) == 8, "offsetof NRadEngine::CEvaluatorBreadthIterator::SEvaluatorFork::childidx");
namespace NRadEngine {
inline unsigned int CEvaluator::IsFinished() const { return flags.True(1); }
inline unsigned int CEvaluator::IsAlmostFinished() const { return flags.True(2); }
inline void CEvaluator::SetFlag(unsigned int flag, unsigned int on) { flags.SetTo(flag, on); }
}

namespace NRadEngine {
inline void CEvaluator::FreezeBlenders(unsigned int on) { SetFlag(4, on); }
}

inline void NRadEngine::CEvaluator::RemoveFromLookup() {}

namespace NRadEngine {
inline CAnimEvalContext::CAnimEvalContext(const CSkeletonData &skel, CAnimCommandBuffer &buffer, CAnimSampleMaskStack &masks) : skeleton(skel), cmdbuffer(buffer), maskstack(masks) {}
inline CAnimEvalContext::~CAnimEvalContext() { RAD_ASSERT(maskstack.NumMasks() == 0); }
inline SAnimUpdateContext::SAnimUpdateContext() : triggers(0), realelapsed(0) {}
inline CAnimTree *CEvaluator::ParentTree() const { return init.parenttree; }
inline void CEvaluator::SetUpdated() { SetFlag(0x10, 1); }
}

namespace NRadEngine {
class CAnimSampleMask;
inline const CTransfQ &CEvaluator::DeltaTransform() const { return deltatransform; }
unsigned int BlendEvaluators(CEvaluator &, CEvaluator &, float, CAnimEvalContext &, const CAnimSampleMask *, CAnimSampleMask *);
unsigned int AddEvaluators(CEvaluator &, CEvaluator &, float, CAnimEvalContext &, const CAnimSampleMask *, CAnimSampleMask *);
}

#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
namespace NRadEngine {
inline CEvaluatorIterator::SEvaluatorFork::SEvaluatorFork(CEvaluator *eval) : parent(eval), childidx(0) {}
inline CEvaluatorIterator::CEvaluatorIterator(CEvaluator *eval) {
    RAD_ASSERT(forks.Allocated() == 0);
    CThreadData<CStackAllocator, 0> stackalloc;
    forks.SetAllocator(*stackalloc.Instance());
    forks.Push(SEvaluatorFork(eval));
}
}

namespace NRadEngine {
inline CEvaluatorIterator &CEvaluatorIterator::operator++() {
    CEvaluator *child = 0;
    while (forks.Used() > 0) {
        SEvaluatorFork &fork = forks.Top();
        child = fork.parent->Child(fork.childidx);
        if (child) {
            forks.Push(SEvaluatorFork(child));
            break;
        }
        forks.Pop();
        if (forks.Used() > 0)
            ++forks.Top().childidx;
    }
    return *this;
}
inline CEvaluator *CEvaluatorIterator::Instance() const { return forks.Used() ? forks.Top().parent : 0; }
}

#include "engine/libs/containers/cqueue.h"
namespace NRadEngine {
inline CEvaluatorBreadthIterator::SEvaluatorFork::SEvaluatorFork(CEvaluator *eval) : parent(eval), childidx(0) {}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CEvaluator *CEvaluatorBreadthIterator::Instance() const { return forks.Used() ? forks.Back().parent : 0; }
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
inline CHintPool::CHintPool() : entries(0), framehints(0), deadt((unsigned int)-1), usedc(0) {
    framehints = static_cast<unsigned short *>(CMemoryContext::Current().Alloc(40000 * sizeof(unsigned short)));
    entries = static_cast<SBucketEntry *>(CMemoryContext::Current().Alloc(100 * sizeof(SBucketEntry)));
}
inline CHintPool::~CHintPool() {
    CMemoryContext::Current().Free(framehints);
    CMemoryContext::Current().Free(entries);
}
}

inline NRadEngine::CEvaluatorInit::CEvaluatorInit(NRadEngine::SEvaluatorEnvironment *shareddata_, NRadEngine::CAnimTree *parenttree_) : shareddata(shareddata_), parenttree(parenttree_) {}

namespace NRadEngine {
inline unsigned int CEvaluator::Looping() const { return 0; }
inline unsigned int CEvaluator::SetOverrideEndTime(__int64) { return 0; }
inline void CEvaluator::AddToLookup() {}
inline unsigned __int64 CEvaluator::GetEffectiveUDuration() { return effectiveuduration; }
inline float CEvaluator::GetBlendedPhaseLength(unsigned __int64) { return 0.0f; }
}

namespace NRadEngine {
inline unsigned int CEvaluator::BlendersFrozen() const { return flags.True(4); }
}

namespace NRadEngine {
inline CSymbol64 CEvaluator::Name() const {
    return kEmptySymbol;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SEvaluatorEnvironment::SEvaluatorEnvironment() : randreal(0.0f), randint(0), lastrealcache(0), lastintcache(0), evallookups(nullptr), hintpool(nullptr) {}

inline unsigned int NRadEngine::CEvaluator::IsType(::NRadEngine::CEvaluator *) { return 1; }

namespace NRadEngine {
inline __int64 CEvaluator::GetUOverflow() { return uoverflow; }
inline void CEvaluator::SetUOverflow(__int64 a) { uoverflow = a; }
}
