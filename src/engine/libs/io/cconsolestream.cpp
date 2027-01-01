#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/padding.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "numerics/cmath.h"
#include "os/csysstring.h"
#include "containers/cflags.h"
#include "containers/cstring.h"
#include "essentials/centity.h"
#include "essentials/cstream.h"
#include "io/cconsolestream.h"
#include "essentials/callocator.h"

namespace NRadEngine {

CConsoleStream::CConsoleStream(NWriteLog::ELogLevel level_, CAllocator *allocator)
    : buffer(CMemParmsT<unsigned __int64>(0x80, 0x400, allocator)), level(level_) {}

CConsoleStream::~CConsoleStream() {
    NWriteLog::WriteLog(level, "%s", buffer.Ascii());
}

int CConsoleStream::Close() { return 0; }
int CConsoleStream::Flush() const { return 0; }
unsigned __int64 CConsoleStream::GetPos() const { return 0; }
unsigned __int64 CConsoleStream::GetSize() const { return 0; }
int CConsoleStream::Read(unsigned __int64 *, char *, unsigned int) { return 0; }
int CConsoleStream::Read(unsigned __int64, char *, unsigned int) { return 0; }
int CConsoleStream::SetPos(EPosMode, __int64) { return 0; }
int CConsoleStream::SetSize(unsigned __int64) { return 0; }

int CConsoleStream::Write(unsigned __int64, const char *str) {
    buffer.Append(str, (unsigned __int64)-1);
    return 0;
}

}
