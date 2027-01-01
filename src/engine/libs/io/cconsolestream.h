#pragma once

#include "engine/libs/containers/cstring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine { class CConsoleStream; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CConsoleStream : public ::NRadEngine::CStream {
    CConsoleStream(const ::NRadEngine::CConsoleStream &);
public:
    CConsoleStream(::NRadEngine::NWriteLog::ELogLevel, ::NRadEngine::CAllocator *);
private:
    ::NRadEngine::CConsoleStream & operator=(const ::NRadEngine::CConsoleStream &);
public:
    ::NRadEngine::CString buffer;
    ::NRadEngine::NWriteLog::ELogLevel level;
    unsigned int padding;
    virtual ~CConsoleStream();
    const ::NRadEngine::CString & Buffer() const;
    ::NRadEngine::CString & Buffer();
    virtual int Close();
    virtual int Flush() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(::NRadEngine::CStream::EPosMode, __int64);
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
};
}
static_assert(sizeof(::NRadEngine::CConsoleStream) == 80, "sizeof NRadEngine::CConsoleStream");
static_assert(offsetof(::NRadEngine::CConsoleStream, buffer) == 16, "offsetof NRadEngine::CConsoleStream::buffer");
static_assert(offsetof(::NRadEngine::CConsoleStream, level) == 72, "offsetof NRadEngine::CConsoleStream::level");
static_assert(offsetof(::NRadEngine::CConsoleStream, padding) == 76, "offsetof NRadEngine::CConsoleStream::padding");
