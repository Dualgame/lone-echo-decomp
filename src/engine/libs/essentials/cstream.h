#pragma once
#include "essentials/centity.h"

namespace NRadEngine {

class CStream : public CEntity {
public:
    enum EPosMode : int { eFromStart = 0, eFromEnd = 1, eFromCurrent = 2 };
    unsigned int flags;
    unsigned int padding;
    CStream() : flags(0) {}
    virtual ~CStream() {}
    unsigned int IsPersistent() const { return flags & 1; }
    void SetPersistent() { flags |= 1; }
    virtual int Close() = 0;
    virtual int Flush() const = 0;
    virtual unsigned __int64 GetSize() const = 0;
    virtual int SetSize(unsigned __int64) = 0;
    virtual unsigned __int64 GetPos() const = 0;
    virtual int SetPos(EPosMode, __int64) = 0;
    virtual int Read(unsigned __int64 *, char *, unsigned int) = 0;
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *) = 0;
    virtual int Attach(char *&, __int64);
    template <class T> int Read(unsigned __int64 count, T *items) { return Read(count * sizeof(T), (char *)items, 1); }
    template <class T> int Write(unsigned __int64 count, const T *items) { return Write(count * sizeof(T), (const char *)items); }
    template <class T> int Read(T &item, unsigned int persistent = 1) { return Read(sizeof(T), (char *)&item, persistent); }
    template <class T> int Write(const T &item) { return Write(sizeof(T), (const char *)&item); }
    template <class T> int Attach(unsigned __int64 count, T *&items) { return Attach((char *&)items, count * sizeof(T)); }
};

}

namespace NRadEngine {
inline int CStream::Read(unsigned __int64 size, char *buf, unsigned int persistent) { return Read(&size, buf, persistent); }
}

namespace NRadEngine {
inline int CStream::Attach(char * &, __int64) { return 0; }
}
