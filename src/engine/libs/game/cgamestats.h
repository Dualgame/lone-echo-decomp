#pragma once

#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct CGameStats; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CJson; }
namespace NRadEngine {
struct CGameStats {
public:
    enum EType : unsigned int { eNull = 0, eInt = 1, eReal = 2 };
    struct SRec;
    struct SBin;
    struct SRec {
        enum EOp : unsigned int { eNop = 0, eAdd = 1, eRep = 2, eMin = 3, eMax = 4, eAvg = 5, eNumOps = 6 };
        static const char * const kOpNames[6];
        ::NRadEngine::CGameStats::SRec * next;
        const char * name;
        ::NRadEngine::CSymbol64 key;
        ::NRadEngine::CGameStats::EType type;
        ::NRadEngine::CGameStats::SRec::EOp op;
        union {
            int intval;
            float realval;
        };
        unsigned int cnt;
        SRec();
        SRec(::NRadEngine::CGameStats &, const char *, ::NRadEngine::CGameStats::EType, ::NRadEngine::CGameStats::SRec::EOp);
        int Int() const;
        float Real() const;
        int AsInt() const;
        float AsReal() const;
        void SetInt(int);
        void SetReal(float);
        void Set(int);
        void Set(float);
        void Reset();
        void Accumulate(int);
        void Accumulate(float);
    };
    ::NRadEngine::CGameStats::SRec head;
    ::NRadEngine::CGameStats::SRec * tail;
    ::NRadEngine::CHashTable<::NRadEngine::CGameStats::SRec*,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> db;
protected:
    SRec *CGameStats::Resolve(CSymbol64 key) const {
        const unsigned __int64 idx = db.Find((unsigned __int64)key);
        return idx != (unsigned __int64)-1 ? db.ItemAtIndex(idx) : 0;
    }
public:
    CGameStats();
    CGameStats(const ::NRadEngine::CGameStats &);
    ::NRadEngine::CGameStats & operator=(const ::NRadEngine::CGameStats &);
    unsigned int Exists(CSymbol64 key) const { return db.Exists((unsigned __int64)key); }
    const char * Name(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CGameStats::EType TypeOf(::NRadEngine::CSymbol64) const;
    int AsInt(::NRadEngine::CSymbol64, int) const;
    float AsReal(::NRadEngine::CSymbol64, float) const;
    void Reset();
    void Accumulate(const ::NRadEngine::CGameStats &);
    void From(const ::NRadEngine::CJson &, const char *);
    void From(const void *, unsigned __int64);
    void To(::NRadEngine::CJson &, const char *) const;
    void To(::NRadEngine::CJson &, const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, const char *) const;
    unsigned int To(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, void *, unsigned __int64 &) const;
    const ::NRadEngine::CHashTable<::NRadEngine::CGameStats::SRec*,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> & DB() const;
};
}
static_assert(sizeof(::NRadEngine::CGameStats) == 176, "sizeof NRadEngine::CGameStats");
static_assert(offsetof(::NRadEngine::CGameStats, head) == 0, "offsetof NRadEngine::CGameStats::head");
static_assert(offsetof(::NRadEngine::CGameStats, tail) == 40, "offsetof NRadEngine::CGameStats::tail");
static_assert(offsetof(::NRadEngine::CGameStats, db) == 48, "offsetof NRadEngine::CGameStats::db");
static_assert(sizeof(::NRadEngine::CGameStats::SRec) == 40, "sizeof NRadEngine::CGameStats::SRec");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, next) == 0, "offsetof NRadEngine::CGameStats::SRec::next");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, name) == 8, "offsetof NRadEngine::CGameStats::SRec::name");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, key) == 16, "offsetof NRadEngine::CGameStats::SRec::key");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, type) == 24, "offsetof NRadEngine::CGameStats::SRec::type");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, op) == 28, "offsetof NRadEngine::CGameStats::SRec::op");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, intval) == 32, "offsetof NRadEngine::CGameStats::SRec::intval");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, realval) == 32, "offsetof NRadEngine::CGameStats::SRec::realval");
static_assert(offsetof(::NRadEngine::CGameStats::SRec, cnt) == 36, "offsetof NRadEngine::CGameStats::SRec::cnt");
#pragma pack(push, 4)
struct NRadEngine::CGameStats::SBin {
public:
    ::NRadEngine::CSymbol64 name;
    int val;
    int shift;
    unsigned int cnt;
};
#pragma pack(pop)
static_assert(sizeof(::NRadEngine::CGameStats::SBin) == 20, "sizeof NRadEngine::CGameStats::SBin");
static_assert(offsetof(::NRadEngine::CGameStats::SBin, name) == 0, "offsetof NRadEngine::CGameStats::SBin::name");
static_assert(offsetof(::NRadEngine::CGameStats::SBin, val) == 8, "offsetof NRadEngine::CGameStats::SBin::val");
static_assert(offsetof(::NRadEngine::CGameStats::SBin, shift) == 12, "offsetof NRadEngine::CGameStats::SBin::shift");
static_assert(offsetof(::NRadEngine::CGameStats::SBin, cnt) == 16, "offsetof NRadEngine::CGameStats::SBin::cnt");

#include "engine/libs/numerics/cmath.h"
#include "engine/libs/logging/writelog.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline int CGameStats::SRec::Int() const {
    RAD_ASSERT(type == eInt);
    switch (op) {
    case eAvg:
        return cnt > 0 ? intval / cnt : 0;
    default:
        return intval;
    }
}
inline float CGameStats::SRec::Real() const {
    RAD_ASSERT(type == eReal);
    switch (op) {
    case eAvg:
        return cnt > 0 ? realval / cnt : 0.0f;
    default:
        return realval;
    }
}
inline void CGameStats::SRec::SetInt(int v) { RAD_ASSERT(type == eInt); intval = v; }
inline void CGameStats::SRec::SetReal(float v) { RAD_ASSERT(type == eReal); realval = v; }
inline void CGameStats::SRec::Reset() {
    intval = 0;
    cnt = 0;
}
inline void CGameStats::SRec::Set(int v) {
    switch (type) {
    case eInt:
        SetInt(v);
        break;
    case eReal:
        SetReal((float)v);
        break;
    }
    cnt = 1;
}
inline void CGameStats::SRec::Set(float v) {
    switch (type) {
    case eInt:
        SetInt((int)v);
        if (v != (float)(int)v)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "CGameStats::SRec::Set: Stat %s was truncated", name); } while (0);
        break;
    case eReal:
        SetReal(v);
        break;
    }
    cnt = 1;
}
inline void CGameStats::SRec::Accumulate(int v) {
    RAD_ASSERT(type == eInt);
    switch (op) {
    default:
        break;
    case eAdd:
    case eAvg:
        intval += v;
        break;
    case eRep:
        intval = v;
        break;
    case eMin:
        intval = CMath::Min(intval, v);
        break;
    case eMax:
        intval = CMath::Max(intval, v);
        break;
    case eNumOps:
        RAD_ASSERT(false);
        break;
    }
    ++cnt;
}
inline void CGameStats::SRec::Accumulate(float v) {
    RAD_ASSERT(type == eReal);
    switch (op) {
    default:
        break;
    case eAdd:
    case eAvg:
        realval += v;
        break;
    case eRep:
        realval = v;
        break;
    case eMin:
        realval = CMath::Min(realval, v);
        break;
    case eMax:
        realval = CMath::Max(realval, v);
        break;
    case eNumOps:
        RAD_ASSERT(false);
        break;
    }
    ++cnt;
}
}

namespace NRadEngine {
inline int CGameStats::SRec::AsInt() const
{
    switch (type)
    {
    case eInt:
        return Int();
    case eReal:
        return (int)Real();
    default:
        return 0;
    }
}
}

namespace NRadEngine {
inline float CGameStats::SRec::AsReal() const
{
    switch (type)
    {
    case eInt:
        return (float)Int();
    case eReal:
        return Real();
    default:
        return 0.0f;
    }
}
}

namespace NRadEngine {
}
namespace NRadEngine {
inline CGameStats::EType CGameStats::TypeOf(CSymbol64 key) const {
    const SRec *r = Resolve(key);
    return r ? r->type : eNull;
}
inline int CGameStats::AsInt(CSymbol64 key, int def) const {
    const SRec *r = Resolve(key);
    return r ? r->AsInt() : def;
}
inline float CGameStats::AsReal(CSymbol64 key, float def) const {
    const SRec *r = Resolve(key);
    return r ? r->AsReal() : def;
}
}

namespace NRadEngine {
inline CGameStats::SRec::SRec() : next(0), name(""), key(kEmptySymbol), type(eNull), op(eNop), intval(0), cnt(0) {}
inline CGameStats::CGameStats() : head(), tail(&head), db(CMemParmsT<unsigned __int64>(0, 256)) {}
}

inline const ::NRadEngine::CHashTable<::NRadEngine::CGameStats::SRec*,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> & NRadEngine::CGameStats::DB() const { return db; }
