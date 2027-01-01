#pragma once
#include "containers/cpool.h"
#include "containers/cstack.h"
#include "containers/ctable.h"
#include "containers/cbitmap.h"
#include "containers/csimpletable.h"
#include "essentials/cstream.h"
#include "essentials/csymbol64.h"
#include "essentials/cnullstream.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine { template <class T0, template <class> class C0> class CSet; template <class T> class CTable; }
namespace NRadEngine {
template <class T0> class CSimpleQueue;
template <class T0, __int64 N1> class CFixedTable;
class CBitMap;
class CGameSaveStream {
public:
    enum EStreamMode : int { eLoading = 0, eSaving = 1, eNone = 2 };
    struct SBlock {
        CSymbol64 name;
        unsigned __int64 version;
        unsigned __int64 startpos;
        unsigned __int64 endpos;
    };
    CNullStream nullstream;
    CStream *stream;
    EStreamMode mode;
    unsigned int saveerror;
    CStack<SBlock, CTable> blocks;
    CGameSaveStream();
    virtual ~CGameSaveStream();
    void BeginSave(CStream &);
    void BeginLoad(CStream &);
    void End();
    void BeginBlock(CSymbol64, unsigned __int64);
    void EndBlock(CSymbol64);
    unsigned int Saving() const;
    unsigned int Loading() const;
    CSymbol64 BlockName() const;
    unsigned __int64 Version() const;
    unsigned int Error() const;
    void SetError(int);
    void CopyBuffer(void *, unsigned __int64);
    void Copy(CBitMap &);
    void Skip(unsigned __int64);
    CStream *const Stream() const;
    template <class T0> void Copy(T0 &);
    template <class T0> void Copy(CSimpleQueue<T0> &);
    template <class T0, __int64 N1> void Copy(CFixedTable<T0, N1> &table) { CopyTable(table); }
    template <class T0, __int64 N1, __int64 N2> void Copy(CPool<T0, N1, N2> &pool) {
        if (mode == eSaving)
            SetError(pool.WriteToStream(*stream));
        else
            SetError(pool.ReadFromStream(*stream));
    }
    template <class T0> void CopyTable(T0 &);
    template <class T0> void SkipTable(T0 &);
    template <class T0> void Copy(CTable<T0> &table) { CopyTable(table); }
    template <class T0> void Copy(CSet<T0, CTable> &set) { CopyTable(set); }
    template <class T0> void Copy(CSimpleTable<T0> &table) { CopyTable(table); }
};
static_assert(sizeof(::NRadEngine::CGameSaveStream) == 96, "sizeof NRadEngine::CGameSaveStream");

inline unsigned int CGameSaveStream::Saving() const { return mode == eSaving; }
inline CStream *const CGameSaveStream::Stream() const { return stream; }

inline void CGameSaveStream::SetError(int err) {
    if (OutputError(err, NWriteLog::eError)) {
        saveerror = 1;
        stream = &nullstream;
    }
}
inline void CGameSaveStream::CopyBuffer(void *buf, unsigned __int64 n) {
    switch (mode) {
    case eLoading: SetError(stream->Read(n, (char *)buf, 1)); break;
    case eSaving: SetError(stream->Write(n, (const char *)buf)); break;
    default: RAD_ASSERT(false); break;
    }
}
template <class T0> inline void CGameSaveStream::Copy(T0 &v) { CopyBuffer(&v, sizeof(T0)); }
template <class T0> void CGameSaveStream::Copy(CSimpleQueue<T0> &queue) {
    unsigned __int64 count = queue.Used();
    if (Saving()) {
        count = 0;
        if (!queue.IsEmpty()) {
            for (unsigned int i = queue.GetFirstIndex(); i != 0xffffffff; i = queue.GetNextIndex(i))
                ++count;
        }
    }
    Copy(count);
    if (count > 0) {
        if (Saving()) {
            for (unsigned int i = queue.GetFirstIndex(); i != 0xffffffff; i = queue.GetNextIndex(i))
                Copy(queue[i]);
        } else if (Loading()) {
            queue.RemoveAll();
            for (unsigned __int64 i = 0; i < count; ++i)
                Copy(queue.Enqueue());
        }
    }
}
}
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CScopedGameSaveBlock {
public:
    ::NRadEngine::CGameSaveStream * s;
    ::NRadEngine::CSymbol64 name;
    CScopedGameSaveBlock(::NRadEngine::CGameSaveStream &, ::NRadEngine::CSymbol64, unsigned __int64);
    ~CScopedGameSaveBlock();
};
}
static_assert(sizeof(::NRadEngine::CScopedGameSaveBlock) == 16, "sizeof NRadEngine::CScopedGameSaveBlock");
static_assert(offsetof(::NRadEngine::CScopedGameSaveBlock, s) == 0, "offsetof NRadEngine::CScopedGameSaveBlock::s");
static_assert(offsetof(::NRadEngine::CScopedGameSaveBlock, name) == 8, "offsetof NRadEngine::CScopedGameSaveBlock::name");
namespace NRadEngine {
inline unsigned int CGameSaveStream::Loading() const { return mode == eLoading; }
}
namespace NRadEngine {
template <class T0> void CGameSaveStream::SkipTable(T0 &t) {
    RAD_ASSERT(Loading());
    unsigned __int64 used;
    Copy(used);
    if (used > 0)
        Skip(used * sizeof(t[0]));
}
}

namespace NRadEngine {
static_assert(sizeof(CGameSaveStream::SBlock) == 32, "sizeof CGameSaveStream::SBlock");
inline unsigned __int64 CGameSaveStream::Version() const {
    if (blocks.Used() == 0)
        return (unsigned __int64)-1;
    SBlock block;
    blocks.Top(block);
    return block.version;
}
}

namespace NRadEngine {
inline CGameSaveStream::~CGameSaveStream() {}
}

namespace NRadEngine {
inline void CGameSaveStream::BeginLoad(CStream &s) {
    stream = &s;
    mode = eLoading;
    saveerror = 0;
    BeginBlock(RAD_SYM("root"), 0);
}
inline void CGameSaveStream::BeginSave(CStream &s) {
    stream = &s;
    mode = eSaving;
    saveerror = 0;
    BeginBlock(RAD_SYM("root"), 0);
}
inline void CGameSaveStream::End() {
    EndBlock(RAD_SYM("root"));
    blocks.RemoveAll();
    stream = 0;
    mode = eNone;
}
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
template <class T0> void CGameSaveStream::CopyTable(T0 &t) {
    unsigned __int64 used = t.Used();
    Copy(used);
    if (used > 0) {
        if (Saving()) {
            CopyBuffer(t.Get(), used * sizeof(*t.Get()));
        } else {
            const unsigned __int64 usedsize = used * sizeof(*t.Get());
            const unsigned __int64 maxsize = t.Size();
            if (usedsize <= maxsize) {
                CopyBuffer(t.Get(), usedsize);
            } else {
                CopyBuffer(t.Get(), maxsize);
                Skip(usedsize - maxsize);
            }
        }
    }
    if (Loading()) {
        const unsigned __int64 maxused = t.Size() / sizeof(*t.Get());
        t.SetUsed(CMath::Min(used, maxused));
    }
}
}

namespace NRadEngine {
inline void CGameSaveStream::Skip(unsigned __int64 bytes) { SetError(stream->SetPos(CStream::eFromCurrent, bytes)); }
}

namespace NRadEngine {
inline CGameSaveStream::CGameSaveStream() : stream(nullptr), mode(eNone), blocks() {}
}

namespace NRadEngine {
inline void CGameSaveStream::Copy(CBitMap &bitmap) {
    CopyTable(bitmap.bits);
    Copy(bitmap.bitcnt);
}
}

inline unsigned int NRadEngine::CGameSaveStream::Error() const { return saveerror; }
