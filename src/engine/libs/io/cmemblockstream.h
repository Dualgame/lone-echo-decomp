#pragma once

#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
class CMemBlockStream : public ::NRadEngine::CStream {
public:
    ::NRadEngine::CMemBlock * block;
    char *blockmem;
    unsigned __int64 blocksize;
    unsigned __int64 pos;
    CMemBlockStream();
    virtual int Close() {
        block = nullptr;
        blockmem = nullptr;
        blocksize = 0;
        pos = 0;
        return 0;
    }
    virtual int Flush() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(EPosMode m, __int64 off) {
        if (m == eFromStart) {
            pos = off;
            return 0;
        }
        if (m == eFromCurrent) {
            pos += off;
            return 0;
        }
        pos = off - 1 + blocksize;
        return 0;
    }
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
    virtual int Attach(char *&, __int64);
    void SetMemBlock(::NRadEngine::CMemBlock &);
};
}
static_assert(sizeof(::NRadEngine::CMemBlockStream) == 48, "sizeof NRadEngine::CMemBlockStream");
static_assert(offsetof(::NRadEngine::CMemBlockStream, block) == 16, "offsetof NRadEngine::CMemBlockStream::block");
static_assert(offsetof(::NRadEngine::CMemBlockStream, blockmem) == 24, "offsetof NRadEngine::CMemBlockStream::blockmem");
static_assert(offsetof(::NRadEngine::CMemBlockStream, blocksize) == 32, "offsetof NRadEngine::CMemBlockStream::blocksize");
static_assert(offsetof(::NRadEngine::CMemBlockStream, pos) == 40, "offsetof NRadEngine::CMemBlockStream::pos");

inline unsigned __int64 NRadEngine::CMemBlockStream::GetPos() const { return pos; }

namespace NRadEngine {
inline int CMemBlockStream::Flush() const { return 0; }
}

namespace NRadEngine {
inline unsigned __int64 CMemBlockStream::GetSize() const { return blocksize; }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CMemBlockStream::CMemBlockStream() : block(nullptr), blockmem(nullptr), blocksize(0), pos(0) {}
