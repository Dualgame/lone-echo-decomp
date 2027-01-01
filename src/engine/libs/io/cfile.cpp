#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "containers/cflags.h"
#include "containers/cfixedstring.h"
#include "containers/ctable.h"
#include "containers/cstring.h"
#include "os/csysfile.h"
#include "error/errormacros.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "essentials/centity.h"
#include "essentials/cstream.h"
#include "io/cfile.h"
#include "error/errormacros.h"
#include "engine/libs/io/cfilesp.h"
#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/io/cfile.cpp"

namespace NRadEngine {

CFile::CFile(const CFixedStringT<512> &fpath) : file(-1), path(fpath), permissions(0), attached(0) {
}

}
namespace NRadEngine {
CFile::~CFile() {
    if (IsOpen())
        RAD_CHECK_NOBREAK(Close());
}
}
namespace NRadEngine {

int CFile::Reload() {
    RAD_CHECK(Close());
    return Open(permissions);
}

int CFile::Flush() const {
    return CSysFile::Flush(file);
}

int CFile::Delete() {
    RAD_CHECK(CSysFile::Delete(path));
    return 0;
}

}
namespace NRadEngine {
int CFile::Close() {
    if (attached)
        return Detach();

    if (!IsOpen())
        return 0;

    RAD_CHECK(CSysFile::Close(file));

    file = -1;
    return 0;
}
}

namespace NRadEngine {

int CFile::Open(const CFlagsT<unsigned int, 1> &fperm) {
    RAD_CHECK(Close());

    if (path.Length() == 0)
        return AddErrorImpl(CBasicErr(RAD_SRC, 111, RAD_SYM("IO: Invalid file path")));

    permissions = fperm;

    return CSysFile::Open(path.data, fperm.flags[0], &file);
}
}

namespace NRadEngine {
int CFile::Open(const CFileSp &fpath, const CFlagsT<unsigned int, 1> &fperm) {
    path = fpath.Path();
    return Open(fperm);
}
}
namespace NRadEngine {

int CFile::Open(const CFixedStringT<512> &fpath, const CFlagsT<unsigned int, 1> &fperm) {
    path = fpath;
    return Open(fperm);
}

int CFile::Detach() {
    path = "";
    permissions = 0;
    file = -1;
    attached = 0;
    return 0;
}

}

namespace NRadEngine {
unsigned __int64 CFile::GetSize() const {
    unsigned __int64 totalsize;
    int res = CSysFile::Size(file, &totalsize);
    if (res != 0) {
        ProxyHandleError(res);
        return 0;
    }
    return totalsize;
}
}

namespace NRadEngine {
int CFile::SetSize(unsigned __int64 totalsize) {
    return CSysFile::SetSize(file, totalsize);
}
}

namespace NRadEngine {
unsigned __int64 CFile::GetPos() const {
    __int64 offset;
    int res = CSysFile::CurPos(file, offset);
    if (res != 0) {
        ProxyHandleError(res);
        return 0;
    }
    return offset;
}
}

namespace NRadEngine {
int CFile::SetPos(EPosMode mode, __int64 offset) {
    CSysFile::EMoveMethods movemethod = CSysFile::eFileBegin;
    if (mode == eFromEnd)
        movemethod = CSysFile::eFileEnd;
    else if (mode == eFromCurrent)
        movemethod = CSysFile::eFileCurrent;
    return CSysFile::Seek(file, offset, movemethod);
}
}
namespace NRadEngine {

int CFile::Read(unsigned __int64 *size, char *buffer, unsigned int reportEOF) {
    (void)reportEOF;
    return CSysFile::Read(file, buffer, *size, size);
}
}
namespace NRadEngine {

int CFile::Read(unsigned __int64 size, char *buffer, unsigned int reportEOF) {
    return Read(&size, buffer, reportEOF);
}
}

namespace NRadEngine {
int CFile::Write(unsigned __int64 size, const char *buffer) {
    return CSysFile::Write(file, buffer, size);
}
}

namespace NRadEngine {
int ReadFileIntoString(CString &str, const CFixedStringT<512> &filename) {
    CFile file((CFixedStringT<512>()));
    RAD_RETURN_ON_ERROR(file.Open(filename, CFlagsT<unsigned int, 1>(1)));
    if (!file.IsOpen())
        return AddErrorImpl(CErrMsg(RAD_SRC, 271, RAD_SYM("IO: Stream is empty"), "File '%s' could not be read", filename.data));

    unsigned __int64 size = file.GetSize();
    if (size == 0) {
        str = "";
        return 0;
    }
    str.Grow((const char *)0, size + 1);

    RAD_RETURN_ON_ERROR(file.Read(size, &str[0], 1));

    str.GetLast() = 0;

    RAD_RETURN_ON_ERROR(file.Close());
    return 0;
}
}

namespace NRadEngine {
int ReadFileIntoMemBlock(CMemBlock &memblock, const CFixedStringT<512> &filename, unsigned int resize) { return ReadFileIntoMemBlock<0>(memblock, filename, resize); }
}

namespace NRadEngine {
int WriteFileFromString(const CString &str, const CFixedStringT<512> &filename) {
    CFile file((CFixedStringT<512>()));
    RAD_RETURN_ON_ERROR(file.Open(filename, CFlagsT<unsigned int, 1>(6)));
    int res = file.Write(str.Length(), str.Ascii());
    if (res != 0) {
        RAD_CHECK_NOBREAK(file.Close());
        RAD_CHECK_NOBREAK(CSysFile::Delete(filename));
        return res;
    }
    do { if (res != 0) ProxyHandleError(res); } while (0);

    RAD_RETURN_ON_ERROR(file.Close());

    return 0;
}
}

namespace NRadEngine {
int WriteFileFromMemBlock(const CMemBlock &memblock, const CFixedStringT<512> &filename, unsigned __int64 size) { return WriteFileFromMemBlock<0>(memblock, filename, size); }
}
