#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEvaluatorHashNode; }
namespace NRadEngine { enum EEvalType : int; }
namespace NRadEngine { template <__int64 N0, __int64 N1> class CEvaluatorHash; }
namespace NRadEngine {
class CEvaluatorHashNode {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CEvaluator * eval;
    ::NRadEngine::CAnimTree * parenttree;
    CEvaluatorHashNode();
    CEvaluatorHashNode(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CAnimTree *);
    static __int64 Compare(const ::NRadEngine::CEvaluatorHashNode &, const ::NRadEngine::CEvaluatorHashNode &);
    static __int64 Compare(const ::NRadEngine::CEvaluatorHashNode &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::CEvaluatorHashNode) == 24, "sizeof NRadEngine::CEvaluatorHashNode");
static_assert(offsetof(::NRadEngine::CEvaluatorHashNode, name) == 0, "offsetof NRadEngine::CEvaluatorHashNode::name");
static_assert(offsetof(::NRadEngine::CEvaluatorHashNode, eval) == 8, "offsetof NRadEngine::CEvaluatorHashNode::eval");
static_assert(offsetof(::NRadEngine::CEvaluatorHashNode, parenttree) == 16, "offsetof NRadEngine::CEvaluatorHashNode::parenttree");
namespace NRadEngine {
class CEvaluatorLookups {
public:
    ::NRadEngine::CSpinLockPtr lookuplock;
    virtual ~CEvaluatorLookups() {}
    virtual void AddEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *) = 0;
    virtual void RemoveEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType) = 0;
    virtual ::NRadEngine::CEvaluator * GetEvaluatorByName(::NRadEngine::CSymbol64, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *) = 0;
};
}
static_assert(sizeof(::NRadEngine::CEvaluatorLookups) == 24, "sizeof NRadEngine::CEvaluatorLookups");
static_assert(offsetof(::NRadEngine::CEvaluatorLookups, lookuplock) == 8, "offsetof NRadEngine::CEvaluatorLookups::lookuplock");
typedef ::NRadEngine::CEvaluatorHash<16,8> NRadEngine_CEvaluatorHash_16_8;
namespace NRadEngine {
template <> class CEvaluatorHash<16,8> {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::CEvaluatorHashNode,8> buckets[16];
protected:
    unsigned __int64 HashFunc(::NRadEngine::CSymbol64) const;
public:
    CEvaluatorHash();
    ~CEvaluatorHash();
    void Add(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CAnimTree *);
    void Remove(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluator * Get(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTree *) const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorHash_16_8) == 3200, "sizeof NRadEngine_CEvaluatorHash_16_8");
static_assert(offsetof(::NRadEngine_CEvaluatorHash_16_8, buckets) == 0, "offsetof NRadEngine_CEvaluatorHash_16_8::buckets");
namespace NRadEngine {
class CAttachOnlyEvaluatorLookups : public ::NRadEngine::CEvaluatorLookups {
public:
    ::NRadEngine::CEvaluatorHash<16,8> CAttachmentEvaluatorhash;
    virtual void AddEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *);
    virtual void RemoveEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType);
    virtual ::NRadEngine::CEvaluator * GetEvaluatorByName(::NRadEngine::CSymbol64, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *);
};
}
static_assert(sizeof(::NRadEngine::CAttachOnlyEvaluatorLookups) == 3224, "sizeof NRadEngine::CAttachOnlyEvaluatorLookups");
static_assert(offsetof(::NRadEngine::CAttachOnlyEvaluatorLookups, CAttachmentEvaluatorhash) == 24, "offsetof NRadEngine::CAttachOnlyEvaluatorLookups::CAttachmentEvaluatorhash");
typedef ::NRadEngine::CEvaluatorHash<64,8> NRadEngine_CEvaluatorHash_64_8;
namespace NRadEngine {
template <> class CEvaluatorHash<64,8> {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::CEvaluatorHashNode,8> buckets[64];
protected:
    unsigned __int64 HashFunc(::NRadEngine::CSymbol64) const;
public:
    CEvaluatorHash();
    ~CEvaluatorHash();
    void Add(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CAnimTree *);
    void Remove(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluator * Get(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTree *) const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorHash_64_8) == 12800, "sizeof NRadEngine_CEvaluatorHash_64_8");
static_assert(offsetof(::NRadEngine_CEvaluatorHash_64_8, buckets) == 0, "offsetof NRadEngine_CEvaluatorHash_64_8::buckets");
typedef ::NRadEngine::CEvaluatorHash<32,8> NRadEngine_CEvaluatorHash_32_8;
namespace NRadEngine {
template <> class CEvaluatorHash<32,8> {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::CEvaluatorHashNode,8> buckets[32];
protected:
    unsigned __int64 HashFunc(::NRadEngine::CSymbol64) const;
public:
    CEvaluatorHash();
    ~CEvaluatorHash();
    void Add(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CAnimTree *);
    void Remove(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluator * Get(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTree *) const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorHash_32_8) == 6400, "sizeof NRadEngine_CEvaluatorHash_32_8");
static_assert(offsetof(::NRadEngine_CEvaluatorHash_32_8, buckets) == 0, "offsetof NRadEngine_CEvaluatorHash_32_8::buckets");
typedef ::NRadEngine::CEvaluatorHash<16,10> NRadEngine_CEvaluatorHash_16_10;
namespace NRadEngine {
template <> class CEvaluatorHash<16,10> {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::CEvaluatorHashNode,10> buckets[16];
protected:
    unsigned __int64 HashFunc(::NRadEngine::CSymbol64) const;
public:
    CEvaluatorHash();
    ~CEvaluatorHash();
    void Add(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::CAnimTree *);
    void Remove(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluator * Get(::NRadEngine::CSymbol64, ::NRadEngine::CAnimTree *) const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorHash_16_10) == 3968, "sizeof NRadEngine_CEvaluatorHash_16_10");
static_assert(offsetof(::NRadEngine_CEvaluatorHash_16_10, buckets) == 0, "offsetof NRadEngine_CEvaluatorHash_16_10::buckets");
namespace NRadEngine {
class CCharacterEvaluatorLookups : public ::NRadEngine::CEvaluatorLookups {
public:
    ::NRadEngine::CEvaluatorHash<64,8> CAttachmentEvaluatorhash;
    ::NRadEngine::CEvaluatorHash<32,8> CJointOffsetEvaluatorhash;
    ::NRadEngine::CEvaluatorHash<32,8> CAnimEvaluatorhash;
    ::NRadEngine::CEvaluatorHash<16,10> CPhaseAnimEvaluatorhash;
    virtual void AddEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *);
    virtual void RemoveEvaluator(::NRadEngine::CSymbol64, ::NRadEngine::CEvaluator *, ::NRadEngine::EEvalType);
    virtual ::NRadEngine::CEvaluator * GetEvaluatorByName(::NRadEngine::CSymbol64, ::NRadEngine::EEvalType, ::NRadEngine::CAnimTree *);
};
}
static_assert(sizeof(::NRadEngine::CCharacterEvaluatorLookups) == 29592, "sizeof NRadEngine::CCharacterEvaluatorLookups");
static_assert(offsetof(::NRadEngine::CCharacterEvaluatorLookups, CAttachmentEvaluatorhash) == 24, "offsetof NRadEngine::CCharacterEvaluatorLookups::CAttachmentEvaluatorhash");
static_assert(offsetof(::NRadEngine::CCharacterEvaluatorLookups, CJointOffsetEvaluatorhash) == 12824, "offsetof NRadEngine::CCharacterEvaluatorLookups::CJointOffsetEvaluatorhash");
static_assert(offsetof(::NRadEngine::CCharacterEvaluatorLookups, CAnimEvaluatorhash) == 19224, "offsetof NRadEngine::CCharacterEvaluatorLookups::CAnimEvaluatorhash");
static_assert(offsetof(::NRadEngine::CCharacterEvaluatorLookups, CPhaseAnimEvaluatorhash) == 25624, "offsetof NRadEngine::CCharacterEvaluatorLookups::CPhaseAnimEvaluatorhash");

namespace NRadEngine {
inline CEvaluatorHash<16, 8>::CEvaluatorHash() {}
inline CEvaluatorHash<64, 8>::CEvaluatorHash() {}
inline CEvaluatorHash<32, 8>::CEvaluatorHash() {}
inline CEvaluatorHash<16, 10>::CEvaluatorHash() {}
}

namespace NRadEngine {
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline unsigned __int64 CEvaluatorHash<16, 8>::HashFunc(CSymbol64 name) const { return (unsigned __int64)CMath::Abs((__int64)name) % 16; }
inline void CEvaluatorHash<16, 8>::Add(CSymbol64 name, CEvaluator *eval, CAnimTree *parenttree) {
    RAD_ASSERT(eval != 0);
    const unsigned __int64 bucket = HashFunc(name);
    buckets[bucket].Grow(CEvaluatorHashNode(name, eval, parenttree));
}
inline unsigned __int64 CEvaluatorHash<64, 8>::HashFunc(CSymbol64 name) const { return (unsigned __int64)CMath::Abs((__int64)name) % 64; }
inline void CEvaluatorHash<64, 8>::Add(CSymbol64 name, CEvaluator *eval, CAnimTree *parenttree) {
    RAD_ASSERT(eval != 0);
    const unsigned __int64 bucket = HashFunc(name);
    buckets[bucket].Grow(CEvaluatorHashNode(name, eval, parenttree));
}
inline unsigned __int64 CEvaluatorHash<32, 8>::HashFunc(CSymbol64 name) const { return (unsigned __int64)CMath::Abs((__int64)name) % 32; }
inline void CEvaluatorHash<32, 8>::Add(CSymbol64 name, CEvaluator *eval, CAnimTree *parenttree) {
    RAD_ASSERT(eval != 0);
    const unsigned __int64 bucket = HashFunc(name);
    buckets[bucket].Grow(CEvaluatorHashNode(name, eval, parenttree));
}
inline unsigned __int64 CEvaluatorHash<16, 10>::HashFunc(CSymbol64 name) const { return (unsigned __int64)CMath::Abs((__int64)name) % 16; }
inline void CEvaluatorHash<16, 10>::Add(CSymbol64 name, CEvaluator *eval, CAnimTree *parenttree) {
    RAD_ASSERT(eval != 0);
    const unsigned __int64 bucket = HashFunc(name);
    buckets[bucket].Grow(CEvaluatorHashNode(name, eval, parenttree));
}
}

inline NRadEngine::CEvaluatorHashNode::CEvaluatorHashNode(CSymbol64 n, CEvaluator *e, CAnimTree *tree) : name(n), eval(e), parenttree(tree) {}

#include "engine/libs/containers/cfixedtable.h"
namespace NRadEngine {
inline void CEvaluatorHash<16, 8>::Remove(CSymbol64 name, CEvaluator *eval)
{
    unsigned __int64 bucketidx = HashFunc(name);
    CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (unsigned __int64 i = 0, n = bucket.Used(); i < n; i++) {
        if (bucket[i].eval == eval) {
            bucket.Remove(i);
            break;
        }
    }
}
inline CEvaluator *CEvaluatorHash<16, 8>::Get(CSymbol64 name, CAnimTree *tree) const
{
    unsigned __int64 bucketidx = HashFunc(name);
    const CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (__int64 i = bucket.Used() - 1; i >= 0; i--) {
        if (bucket[i].name == name) {
            if (!tree || bucket[i].parenttree == tree)
                return bucket[i].eval;
        }
    }
    return NULL;
}
inline CEvaluatorHash<16, 8>::~CEvaluatorHash()
{
    for (unsigned __int64 i = 0; i < 16; i++)
        buckets[i].RemoveAll();
}
inline void CEvaluatorHash<64, 8>::Remove(CSymbol64 name, CEvaluator *eval)
{
    unsigned __int64 bucketidx = HashFunc(name);
    CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (unsigned __int64 i = 0, n = bucket.Used(); i < n; i++) {
        if (bucket[i].eval == eval) {
            bucket.Remove(i);
            break;
        }
    }
}
inline CEvaluator *CEvaluatorHash<64, 8>::Get(CSymbol64 name, CAnimTree *tree) const
{
    unsigned __int64 bucketidx = HashFunc(name);
    const CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (__int64 i = bucket.Used() - 1; i >= 0; i--) {
        if (bucket[i].name == name) {
            if (!tree || bucket[i].parenttree == tree)
                return bucket[i].eval;
        }
    }
    return NULL;
}
inline CEvaluatorHash<64, 8>::~CEvaluatorHash()
{
    for (unsigned __int64 i = 0; i < 64; i++)
        buckets[i].RemoveAll();
}
inline void CEvaluatorHash<32, 8>::Remove(CSymbol64 name, CEvaluator *eval)
{
    unsigned __int64 bucketidx = HashFunc(name);
    CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (unsigned __int64 i = 0, n = bucket.Used(); i < n; i++) {
        if (bucket[i].eval == eval) {
            bucket.Remove(i);
            break;
        }
    }
}
inline CEvaluator *CEvaluatorHash<32, 8>::Get(CSymbol64 name, CAnimTree *tree) const
{
    unsigned __int64 bucketidx = HashFunc(name);
    const CFixedTable<CEvaluatorHashNode, 8> &bucket = buckets[bucketidx];
    for (__int64 i = bucket.Used() - 1; i >= 0; i--) {
        if (bucket[i].name == name) {
            if (!tree || bucket[i].parenttree == tree)
                return bucket[i].eval;
        }
    }
    return NULL;
}
inline CEvaluatorHash<32, 8>::~CEvaluatorHash()
{
    for (unsigned __int64 i = 0; i < 32; i++)
        buckets[i].RemoveAll();
}
inline void CEvaluatorHash<16, 10>::Remove(CSymbol64 name, CEvaluator *eval)
{
    unsigned __int64 bucketidx = HashFunc(name);
    CFixedTable<CEvaluatorHashNode, 10> &bucket = buckets[bucketidx];
    for (unsigned __int64 i = 0, n = bucket.Used(); i < n; i++) {
        if (bucket[i].eval == eval) {
            bucket.Remove(i);
            break;
        }
    }
}
inline CEvaluator *CEvaluatorHash<16, 10>::Get(CSymbol64 name, CAnimTree *tree) const
{
    unsigned __int64 bucketidx = HashFunc(name);
    const CFixedTable<CEvaluatorHashNode, 10> &bucket = buckets[bucketidx];
    for (__int64 i = bucket.Used() - 1; i >= 0; i--) {
        if (bucket[i].name == name) {
            if (!tree || bucket[i].parenttree == tree)
                return bucket[i].eval;
        }
    }
    return NULL;
}
inline CEvaluatorHash<16, 10>::~CEvaluatorHash()
{
    for (unsigned __int64 i = 0; i < 16; i++)
        buckets[i].RemoveAll();
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CEvaluatorHashNode::CEvaluatorHashNode() : name(::NRadEngine::kEmptySymbol), eval(nullptr), parenttree(nullptr) {}
