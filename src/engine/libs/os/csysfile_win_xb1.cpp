#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "containers/cfixedstring.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "os/csysos.h"
#include "os/csysfile.h"
#include "os/csysstring.h"
#include <windows.h>

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysfile_win_xb1.cpp"

namespace NRadEngine {

enum {
    kFileRead = 0x1,
    kFileWrite = 0x2,
    kFileCreate = 0x4,
    kFileExclusive = 0x8,
    kFileAppend = 0x10,
    kFileUnbuffered = 0x20,
};

static inline unsigned int MakeSysOpenFlags(unsigned int flags) {
    unsigned int hwmask = 0;
    if (flags & kFileRead)
        hwmask = ((flags & kFileWrite) > 0) ? GENERIC_ALL : GENERIC_READ;
    else if (flags & (kFileWrite | kFileAppend))
        hwmask = GENERIC_WRITE;
    return hwmask;
}

static inline unsigned int MakeSysShareFlags(unsigned int flags) {
    if ((flags & kFileRead) && !(flags & (kFileWrite | kFileCreate | kFileExclusive | kFileAppend))) {
        return FILE_SHARE_READ | FILE_SHARE_WRITE;
    } else if (flags & (kFileWrite | kFileAppend)) {
        if (flags & kFileExclusive)
            return 0;
        else
            return FILE_SHARE_READ;
    }
    return 0;
}

static inline unsigned int MakeSysCreateFlags(unsigned int flags, const CFixedStringT<512> &path) {
    if ((flags & (kFileCreate | kFileAppend)) == (kFileCreate | kFileAppend)) {
        if (CSysFile::FileExists(path, NULL))
            return OPEN_EXISTING;
        return CREATE_NEW;
    }
    if (flags & kFileCreate)
        return ((flags & kFileExclusive) > 0) ? CREATE_NEW : CREATE_ALWAYS;
    if (!(flags & kFileAppend) && (flags & kFileWrite) > 0)
        return TRUNCATE_EXISTING;
    return ((flags & kFileExclusive) > 0) ? OPEN_ALWAYS : OPEN_EXISTING;
}

static inline unsigned int MakeSysAttributes(unsigned int flags) {
    if (flags & kFileUnbuffered)
        return FILE_FLAG_NO_BUFFERING | ((flags & kFileWrite) ? FILE_FLAG_WRITE_THROUGH : 0);
    return FILE_ATTRIBUTE_NORMAL;
}

static int FilesystemError(const char *filename, int winerr) {
    CSymbol64 errsymbol = kEmptySymbol;
    switch (winerr) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:
        errsymbol = RAD_SYM("FS: Path not found");
        break;
    case ERROR_ACCESS_DENIED:
        errsymbol = RAD_SYM("FS: Access Denied");
        break;
    case ERROR_INVALID_HANDLE:
        errsymbol = RAD_SYM("FS: Invalid handle");
        break;
    case ERROR_NOT_ENOUGH_MEMORY:
        errsymbol = RAD_SYM("FS: Not enough memory");
        break;
    case ERROR_SHARING_VIOLATION:
        errsymbol = RAD_SYM("FS: Sharing violation");
        break;
    case ERROR_HANDLE_EOF:
        errsymbol = RAD_SYM("FS: Handle past EOF");
        break;
    case ERROR_BROKEN_PIPE:
        errsymbol = RAD_SYM("FS: Broken pipe");
        break;
    case ERROR_INSUFFICIENT_BUFFER:
        errsymbol = RAD_SYM("FS: Insufficient buffer");
        break;
    case ERROR_NEGATIVE_SEEK:
        errsymbol = RAD_SYM("FS: Negative seek");
        break;
    case ERROR_ALREADY_EXISTS:
        errsymbol = RAD_SYM("FS: File already exists");
        break;
    case ERROR_MORE_DATA:
        errsymbol = RAD_SYM("FS: More data");
        break;
    case ERROR_OPERATION_ABORTED:
        errsymbol = RAD_SYM("FS: Operation aborted");
        break;
    case ERROR_IO_PENDING:
        errsymbol = RAD_SYM("FS: IO pending");
        break;
    case ERROR_INVALID_USER_BUFFER:
        errsymbol = RAD_SYM("FS: Invalid user buffer");
        break;
    }

    if (winerr != 0) {
        CFixedStringT<128> buffer;
        CSysOS::GetOSErrorMessage(buffer, winerr);
        if (errsymbol == kEmptySymbol)
            errsymbol = RAD_SYM("FS: Unhandled system error");
        if (filename)
            return CErrMsg::CreateAndAddError(RAD_SRC, RAD_BUILD_LINE(179, 178), errsymbol,
                                              "While operating on file '%s'\n    Windows Error (%d): %s", filename,
                                              winerr, buffer.data);
        return CErrMsg::CreateAndAddError(RAD_SRC, RAD_BUILD_LINE(181, 180), errsymbol, "Windows Error (%d): '%s'", winerr, buffer.data);
    }

    return AddErrorImpl(CBasicErr(RAD_SRC, RAD_BUILD_LINE(184, 183), RAD_SYM("ER: Unknown")));
}

static inline int FilesystemError(const char *filename) {
    int winerr = GetLastError();
    return FilesystemError(filename, winerr);
}

static void MakeUnicodePath(const char *inpath, wchar_t *outpath, unsigned __int64 dstsize) {
    CFixedStringT<512> unipath = CFixedStringT<512>(inpath).ToLower();
    unipath.ReplaceAll('/', '\\');

    if (!unipath.StartsWith("\\\\?\\")) {
        if (unipath.StartsWith("\\\\"))
            unipath.Prepend("\\\\?\\UNC");
        else
            unipath.Prepend("\\\\?\\");
    }

    wchar_t tmpwide[512];
    CSysString::ToWideChar(tmpwide, unipath.data, dstsize);
    GetFullPathNameW(tmpwide, 512, outpath, NULL);
}

int CSysFile::Init() {
    return 0;
}

}
namespace NRadEngine {
int CSysFile::Open(const char *path, unsigned int flags, __int64 *file) {
    *file = (__int64)INVALID_HANDLE_VALUE;

    CFixedStringT<512> pathstr;
    pathstr.Append(path);

    const unsigned int access = MakeSysOpenFlags(flags);
    const unsigned int sharetype = MakeSysShareFlags(flags);
    const unsigned int createtype = MakeSysCreateFlags(flags, pathstr);
    const unsigned int attributes = MakeSysAttributes(flags);

    if (!(flags & kFileRead))
        RAD_CHECK(EnsureParentDirsExist(pathstr));

    wchar_t wpath[512];
    MakeUnicodePath(pathstr.data, wpath, 512);

    HANDLE f = CreateFileW(wpath, access, sharetype, NULL, createtype, attributes, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        RAD_CHECK(FilesystemError(path));
    } else if ((flags & kFileExclusive) > 0) {
        const int winerr = GetLastError();
        if (winerr == ERROR_ALREADY_EXISTS) {
            RAD_CHECK_RETURN(Close((__int64)f));
            return FilesystemError(path, winerr);
        }
    }

    if (flags & kFileAppend)
        RAD_CHECK(Seek((__int64)f, 0, eFileEnd));

    *file = (__int64)f;
    return 0;
}
}
namespace NRadEngine {

int CSysFile::AttemptOpen(const char *path, unsigned int flags, __int64 *file, unsigned int *opened) {
    RAD_ASSERT(flags && path && file && opened);
    *file = (__int64)INVALID_HANDLE_VALUE;
    *opened = 0;

    CFixedStringT<512> pathstr;
    pathstr.Append(path);

    const unsigned int access = MakeSysOpenFlags(flags);
    unsigned int sharetype = MakeSysShareFlags(flags);
    unsigned int createtype = MakeSysCreateFlags(flags, pathstr);
    unsigned int attributes = MakeSysAttributes(flags);

    if (!(flags & kFileRead))
        RAD_RETURN_ON_ERROR(EnsureParentDirsExist(pathstr));

    wchar_t wpath[512];
    MakeUnicodePath(path, wpath, 512);

    HANDLE f = CreateFileW(wpath, access, sharetype, NULL, createtype, attributes, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        int winerr = GetLastError();
        if (winerr == ERROR_SHARING_VIOLATION)
            return 0;
        return FilesystemError(path, winerr);
    } else if ((flags & kFileExclusive) > 0) {
        int winerr = GetLastError();
        if (winerr == ERROR_ALREADY_EXISTS) {
            RAD_RETURN_ON_ERROR(Close((__int64)f));
            return FilesystemError(path, winerr);
        }
    }

    *file = (__int64)f;

    if (flags & kFileAppend)
        RAD_RETURN_ON_ERROR(Seek((__int64)f, 0, eFileEnd));

    *file = (__int64)f;
    *opened = 1;
    return 0;
}

}
namespace NRadEngine {
int CSysFile::OpenRead(const char *path, __int64 *file, unsigned int *exists, __int64 *time) {
    RAD_ASSERT_LOG(path && file);
    if (!FileExists(path, NULL)) {
        *exists = 0;
        return 0;
    }

    wchar_t wpath[512];
    MakeUnicodePath(path, wpath, 512);

    HANDLE f = CreateFileW(wpath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) {
        *file = (__int64)f;
        RAD_CHECK_RETURN(FilesystemError(path));
    }

    *file = (__int64)f;
    *exists = 1;
    if (time)
        RAD_CHECK_RETURN(TimeStamp(path, *time, NULL));
    return 0;
}
}
namespace NRadEngine {
int CSysFile::Close(__int64 file) {
    if (!file)
        return CErrMsg::CreateAndAddError(RAD_SRC, RAD_BUILD_LINE(431, 430), RAD_SYM("RAD:CODE ERROR"), "Invalid file for close call.");
    if (CloseHandle((HANDLE)file))
        return 0;
    return FilesystemError(NULL);
}
}
namespace NRadEngine {

int CSysFile::Size(__int64 file, unsigned __int64 *size) {
    LARGE_INTEGER filesize;
    if (GetFileSizeEx((HANDLE)file, &filesize)) {
        *size = uint64_(filesize.QuadPart);
        return 0;
    }
    *size = 0;
    return FilesystemError(NULL);
}

int CSysFile::Read(__int64 file, void *dst, unsigned __int64 bytes, unsigned __int64 *nread) {
    if (!bytes) {
        *nread = 0;
        return 0;
    }

    int ret;
    DWORD dwread = 0;
    unsigned __int64 totalread = 0;
    if (bytes <= 0xffffffff) {
        ret = ReadFile((HANDLE)file, dst, (DWORD)bytes, &dwread, NULL);
        totalread = dwread;
    } else {
        *nread = 0;
        ret = 1;
        char *buffer = (char *)dst;
        unsigned __int64 remaining = bytes;
        while (remaining > 0) {
            DWORD dwbytes;
            if (remaining > 0xffffffff) {
                dwbytes = 0xffffffff;
                remaining -= 0xffffffff;
            } else {
                dwbytes = (DWORD)remaining;
                remaining = 0;
            }
            int rv = ReadFile((HANDLE)file, buffer, dwbytes, &dwread, NULL);
            ret &= rv;
            buffer += dwbytes;
            totalread += dwread;
        }
    }

    *nread = totalread;
    if (ret && totalread)
        return 0;
    return FilesystemError(NULL);
}

int CSysFile::Read(__int64 file, __int64 offset, void *dst, unsigned __int64 bytes, unsigned __int64 *nread) {
    if (!bytes) {
        *nread = 0;
        return 0;
    }

    int ret;
    DWORD dwread = 0;
    unsigned __int64 totalread = 0;
    if (bytes <= 0xffffffff) {
        OVERLAPPED overlapped;
        overlapped.Offset = (DWORD)offset;
        overlapped.OffsetHigh = (DWORD)(offset >> 32);
        overlapped.hEvent = NULL;
        ret = ReadFile((HANDLE)file, dst, (DWORD)bytes, &dwread, &overlapped);
        totalread = dwread;
    } else {
        *nread = 0;
        ret = 1;
        unsigned __int64 remaining = bytes;
        while (remaining > 0) {
            DWORD dwbytes;
            if (remaining > 0xffffffff) {
                dwbytes = 0xffffffff;
                remaining -= 0xffffffff;
            } else {
                dwbytes = (DWORD)remaining;
                remaining = 0;
            }
            OVERLAPPED overlapped;
            overlapped.Offset = (DWORD)offset;
            overlapped.OffsetHigh = (DWORD)(offset >> 32);
            overlapped.hEvent = NULL;
            int rv = ReadFile((HANDLE)file, dst, dwbytes, &dwread, &overlapped);
            ret &= rv;
            offset += dwbytes;
            totalread += dwread;
        }
    }

    *nread = totalread;
    if (ret && totalread)
        return 0;
    return FilesystemError(NULL);
}

}
namespace NRadEngine {
int CSysFile::Write(__int64 file, const void *src, unsigned __int64 bytes) {
    if (!bytes)
        return 0;

    int ret;
    DWORD dwwrote = 0;
    unsigned __int64 totalwrote = 0;
    if (bytes <= 0xffffffff) {
        ret = WriteFile((HANDLE)file, src, (DWORD)bytes, &dwwrote, NULL);
        totalwrote = dwwrote;
    } else {
        ret = 1;
        const char *buffer = (const char *)src;
        unsigned __int64 remaining = bytes;
        while (remaining > 0) {
            DWORD dwbytes;
            if (remaining > 0xffffffff) {
                dwbytes = 0xffffffff;
                remaining -= 0xffffffff;
            } else {
                dwbytes = (DWORD)remaining;
                remaining = 0;
            }
            int rv = WriteFile((HANDLE)file, buffer, dwbytes, &dwwrote, NULL);
            ret &= rv;
            buffer += dwbytes;
            totalwrote += dwwrote;
        }
    }

    if (ret && totalwrote == bytes)
        return 0;
    return FilesystemError(NULL);
}
}
namespace NRadEngine {

int CSysFile::Seek(__int64 file, __int64 offset, EMoveMethods movemethod) {
    LARGE_INTEGER distance;
    distance.QuadPart = offset;

    if (SetFilePointerEx((HANDLE)file, distance, NULL, movemethod))
        return 0;
    return FilesystemError(NULL);
}

int CSysFile::CurPos(__int64 file, __int64 &pos) {
    LARGE_INTEGER distance;
    distance.QuadPart = 0;
    LARGE_INTEGER res;
    res.QuadPart = 0;

    if (SetFilePointerEx((HANDLE)file, distance, &res, FILE_CURRENT)) {
        pos = res.QuadPart;
        return 0;
    }
    return FilesystemError(NULL);
}

}
namespace NRadEngine {
int CSysFile::SetSize(__int64 file, unsigned __int64 size) {
    __int64 curpos = 0;
    RAD_CHECK(CurPos(file, curpos));
    RAD_CHECK(Seek(file, size, eFileBegin));
    if ((unsigned __int64)curpos > size)
        curpos = size;
    if (SetEndOfFile((HANDLE)file)) {
        RAD_CHECK(Seek(file, curpos, eFileBegin));
        return 0;
    }
    return FilesystemError(NULL);
}
}
namespace NRadEngine {

int CSysFile::Flush(__int64 file) {
    if (FlushFileBuffers((HANDLE)file))
        return 0;
    return FilesystemError(NULL);
}

int CSysFile::Resolve(CFixedStringT<512> &path) {
    path.ReplaceAll('|', '\\');
    return 0;
}

unsigned int CSysFile::FileExists(const CFixedStringT<512> &filename, __int64 *file) {
    (void)file;
    wchar_t wpath[512];
    MakeUnicodePath(filename.data, wpath, 512);
    const unsigned int attrs = GetFileAttributesW(wpath);
    if (attrs == INVALID_FILE_ATTRIBUTES)
        return 0;
    return (attrs & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

}
namespace NRadEngine {
unsigned int CSysFile::DirectoryExists(const CFixedStringT<512> &pathname, __int64 *file) {
    (void)file;
    if (!pathname.Length())
        return 1;

    CFixedStringT<512> temppath = pathname;
    if (!temppath.EndsWith('\\'))
        temppath.Append('\\');

    wchar_t wpath[512];
    MakeUnicodePath(temppath.data, wpath, 512);
    const unsigned int attrs = GetFileAttributesW(wpath);
    return attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY);
}
}
namespace NRadEngine {

int CSysFile::CreateDir(const CFixedStringT<512> &path) {
    RAD_CHECK(EnsureParentDirsExist(path));

    wchar_t wpath[512];
    MakeUnicodePath(path.data, wpath, 512);
    if (CreateDirectoryW(wpath, NULL))
        return 0;

    const int winerr = GetLastError();
    if (winerr == ERROR_ALREADY_EXISTS)
        return 0;
    return FilesystemError(path.data, winerr);
}

int CSysFile::TimeStamp(const CFixedStringT<512> &path, __int64 &lastmodified, __int64 *file) {
    (void)file;
    wchar_t wpath[512];
    MakeUnicodePath(path.data, wpath, 512);

    WIN32_FILE_ATTRIBUTE_DATA attributes;
    if (GetFileAttributesExW(wpath, GetFileExInfoStandard, &attributes)) {
        const __int64 hi = attributes.ftLastWriteTime.dwHighDateTime;
        const __int64 lo = attributes.ftLastWriteTime.dwLowDateTime;
        lastmodified = (hi << 32) | lo;
        return 0;
    }
    return FilesystemError(path.data);
}

int CSysFile::RemoveDir(const CFixedStringT<512> &dirname) {
    RAD_RETURN_ON_ERROR(EnsureParentDirsExist(dirname));
    wchar_t wpath[512];
    MakeUnicodePath(dirname.data, wpath, 512);
    if (RemoveDirectoryW(wpath))
        return 0;
    return FilesystemError(dirname.data);
}

int CSysFile::Delete(const CFixedStringT<512> &filename) {
    wchar_t wpath[512];
    MakeUnicodePath(filename.data, wpath, 512);
    if (DeleteFileW(wpath))
        return 0;
    return FilesystemError(filename.data);
}

}
namespace NRadEngine {
int CSysFile::EnumerateDirectory(const CFixedStringT<512> &path, CTable<CFixedStringT<512> > *files,
                                 CTable<CFixedStringT<512> > *directories, const char *wildcard) {
    CFixedStringT<512> fixedpath = path;
    Resolve(fixedpath);

    if (!DirectoryExists(fixedpath, NULL))
        return CErrMsg::CreateAndAddError(RAD_SRC, RAD_BUILD_LINE(875, 874), RAD_SYM("FS: Path not found"), "Path doesn't exist for %s",
                                          fixedpath.data);

    if (fixedpath.Last() != '\\')
        fixedpath.Append("\\");

    CFixedStringT<512> searchpath = fixedpath;
    searchpath.Append(wildcard);

    wchar_t wsearchpath[512];
    MakeUnicodePath(searchpath.data, wsearchpath, 512);

    WIN32_FIND_DATAW result;
    unsigned int winerr;
    HANDLE handle = FindFirstFileW(wsearchpath, &result);
    if (handle == INVALID_HANDLE_VALUE) {
        if (GetLastError() == ERROR_FILE_NOT_FOUND)
            return 0;
        winerr = GetLastError();
    } else {
        do {
        CFixedStringT<512> filepath = fixedpath;
        CFixedStringT<512> filename;
        CSysString::FromWideChar(filename.data, result.cFileName, 512);
        filepath.Append(filename);

        if (result.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (!filename.Equal(".") && !filename.Equal("..") && directories)
                directories->Grow(filepath);
        } else if (files) {
            files->Grow(filepath);
        }
        } while (FindNextFileW(handle, &result));

        winerr = GetLastError();
        if (winerr == ERROR_NO_MORE_FILES) {
            FindClose(handle);
            return 0;
        }
    }
    return FilesystemError(path.data, winerr);
}
}
namespace NRadEngine {

int CSysFile::CopySourceFile(const CFixedStringT<512> &src, const CFixedStringT<512> &dst) {
    wchar_t wsrc[512];
    wchar_t wdst[512];
    MakeUnicodePath(src.data, wsrc, 512);
    MakeUnicodePath(dst.data, wdst, 512);

    if (CopyFileW(wsrc, wdst, FALSE)) {
        const DWORD attributes = GetFileAttributesW(wdst) & ~FILE_ATTRIBUTE_READONLY;
        SetFileAttributesW(wdst, attributes);
        return 0;
    }

    CFixedStringT<1024> bothnames;
    bothnames.SPrintF("%s or %s", src.data, dst.data);
    return FilesystemError(bothnames.data);
}

int CSysFile::RenameFile(const CFixedStringT<512> &oldname, const CFixedStringT<512> &newname) {
    wchar_t woldname[512];
    MakeUnicodePath(oldname.data, woldname, 512);
    wchar_t wnewname[512];
    MakeUnicodePath(newname.data, wnewname, 512);

    if (!MoveFileExW(woldname, wnewname, MOVEFILE_REPLACE_EXISTING)) {
        CFixedStringT<1024> errormessage;
        errormessage.SPrintF("Could not move %s to %s.", oldname.data, newname.data);
        return FilesystemError(errormessage.data);
    }
    return 0;
}

}

namespace NRadEngine {
const char CSysFile::kPathSeparator = '\\';
}

namespace NRadEngine {
static const char *const kHashInfoStream = ":radhash";
static const unsigned __int64 kHashInfoVersion = 0x5307aeb0;

int CSysFile::GetFileHashInfo(const CFixedStringT<512> &path, unsigned __int64 &hasha, unsigned __int64 &hashb)
{
    hasha = (unsigned __int64)-1;
    hashb = (unsigned __int64)-1;
    wchar_t wpath[512];
    MakeUnicodePath(path.Ascii(), wpath, 512);
    WIN32_FILE_ATTRIBUTE_DATA attr;
    if (GetFileAttributesExW(wpath, GetFileExInfoStandard, &attr)) {
        CFixedStringT<512> hashpath;
        hashpath = path + kHashInfoStream;
        wchar_t whashpath[512];
        MakeUnicodePath(hashpath.Ascii(), whashpath, 512);
        HANDLE f = CreateFileW(whashpath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_ALWAYS, 0, NULL);
        if (f == INVALID_HANDLE_VALUE) return 0;
        DWORD bytes = 0;
        SRadHashInfo info;
        const BOOL ok = ReadFile(f, &info, sizeof(info), &bytes, NULL);
        if (!CloseHandle(f)) return FilesystemError(0);
        if (!ok || bytes != sizeof(info)) return 0;
        const DWORD timelo = attr.ftLastWriteTime.dwLowDateTime;
        const DWORD timehi = attr.ftLastWriteTime.dwHighDateTime;
        if (info.timelo == timelo && info.timehi == timehi && info.version == kHashInfoVersion) {
            hasha = info.hasha;
            hashb = info.hashb;
            return 0;
        }
        return 0;
    }
    return FilesystemError(path.Ascii());
}

int CSysFile::SetFileHashInfo(const CFixedStringT<512> &path, unsigned __int64 hasha, unsigned __int64 hashb)
{
    CFixedStringT<512> hashpath;
    hashpath = path + kHashInfoStream;
    wchar_t wpath[512];
    MakeUnicodePath(path.Ascii(), wpath, 512);
    wchar_t whashpath[512];
    MakeUnicodePath(hashpath.Ascii(), whashpath, 512);
    WIN32_FILE_ATTRIBUTE_DATA attr;
    if (GetFileAttributesExW(wpath, GetFileExInfoStandard, &attr)) {
        SetFileAttributesW(wpath, 0);
        HANDLE f = CreateFileW(whashpath, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, 0, NULL);
        if (f != INVALID_HANDLE_VALUE) {
            SRadHashInfo info;
            info.version = kHashInfoVersion;
            info.hasha = hasha;
            info.hashb = hashb;
            info.timelo = attr.ftLastWriteTime.dwLowDateTime;
            info.timehi = attr.ftLastWriteTime.dwHighDateTime;
            DWORD bytes = 0;
            const BOOL ok = WriteFile(f, &info, sizeof(info), &bytes, NULL);
            if (ok && bytes == sizeof(info)) SetFileTime(f, NULL, NULL, &attr.ftLastWriteTime);
            if (!CloseHandle(f)) return FilesystemError(0);
        }
        SetFileAttributesW(wpath, attr.dwFileAttributes);
    }
    return 0;
}
}
