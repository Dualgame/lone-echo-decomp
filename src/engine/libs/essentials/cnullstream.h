#pragma once
#include "essentials/cstream.h"

namespace NRadEngine {
class CNullStream : public CStream {
public:
    virtual int Close();
    virtual int Flush() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(CStream::EPosMode, __int64);
    virtual int Attach(char *&, __int64);
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
};
}
static_assert(sizeof(::NRadEngine::CNullStream) == 16, "sizeof NRadEngine::CNullStream");

#include "engine/libs/essentials/cmemory.h"

namespace NRadEngine {
inline int CNullStream::Read(unsigned __int64 *bytes, char *data, unsigned int flags) {
    if (bytes && data) CMemory::Fill(data, 0, *bytes);
    return 0;
}
}

namespace NRadEngine {
inline int CNullStream::Close() { return 0; }
inline int CNullStream::Flush() const { return 0; }
inline unsigned __int64 CNullStream::GetPos() const { return 0; }
inline unsigned __int64 CNullStream::GetSize() const { return 0; }
inline int CNullStream::SetPos(EPosMode, __int64) { return 0; }
inline int CNullStream::SetSize(unsigned __int64) { return 0; }
}

namespace NRadEngine {
inline int CNullStream::Attach(char * &, __int64) { return 0; }
inline int CNullStream::Write(unsigned __int64, const char *) { return 0; }
}
