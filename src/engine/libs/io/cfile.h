#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine { class CFile; }
namespace NRadEngine { class CFileSp; }
namespace NRadEngine {
class CFile : public ::NRadEngine::CStream {
public:
    __int64 file;
    ::NRadEngine::CFixedStringT<512> path;
    ::NRadEngine::CFlagsT<unsigned int,1> permissions;
    unsigned int attached;
private:
    CFile(const ::NRadEngine::CFile &);
public:
    CFile(const ::NRadEngine::CFileSp &);
    CFile(const ::NRadEngine::CFixedStringT<512> &);
private:
    void operator=(const ::NRadEngine::CFile &);
public:
    virtual ~CFile();
    unsigned int Exists() const;
    unsigned int IsOpen() const;
    ::NRadEngine::CFlagsT<unsigned int,1> Permissions() const;
    __int64 FileRef() const;
    const ::NRadEngine::CFixedStringT<512> & Path() const;
    __int64 TimeStamp() const;
    virtual int Reload();
    virtual int Flush() const;
    virtual int Delete();
    virtual int Close();
    virtual int Open(const ::NRadEngine::CFlagsT<unsigned int,1> &);
    virtual int Open(const ::NRadEngine::CFileSp &, const ::NRadEngine::CFlagsT<unsigned int,1> &);
    virtual int Open(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFlagsT<unsigned int,1> &);
    int Attach(__int64, const ::NRadEngine::CFixedStringT<512> &);
    int Detach();
    __int64 FileHandle() const;
    virtual unsigned __int64 GetSize() const;
    virtual int SetSize(unsigned __int64);
    virtual unsigned __int64 GetPos() const;
    virtual int SetPos(::NRadEngine::CStream::EPosMode, __int64);
    virtual int Read(unsigned __int64 *, char *, unsigned int);
    virtual int Read(unsigned __int64, char *, unsigned int);
    virtual int Write(unsigned __int64, const char *);
    template <class T> int Write(unsigned __int64 count, const T *items) { return CFile::Write(count * sizeof(T), (const char *)items); }
};
}
static_assert(sizeof(::NRadEngine::CFile) == 544, "sizeof NRadEngine::CFile");
static_assert(offsetof(::NRadEngine::CFile, file) == 16, "offsetof NRadEngine::CFile::file");
static_assert(offsetof(::NRadEngine::CFile, path) == 24, "offsetof NRadEngine::CFile::path");
static_assert(offsetof(::NRadEngine::CFile, permissions) == 536, "offsetof NRadEngine::CFile::permissions");
static_assert(offsetof(::NRadEngine::CFile, attached) == 540, "offsetof NRadEngine::CFile::attached");

namespace NRadEngine {
class CString;
class CMemBlock;
int ReadFileIntoMemBlock(CMemBlock &, const CFixedStringT<512> &, unsigned int);
int WriteFileFromMemBlock(const CMemBlock &, const CFixedStringT<512> &, unsigned __int64);
int ReadFileIntoString(CString &, const CFixedStringT<512> &);
int WriteFileFromString(const CString &, const CFixedStringT<512> &);
}
inline unsigned int NRadEngine::CFile::IsOpen() const { return file != -1; }

#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/os/csysfile.h"
namespace NRadEngine {
template <__int64 N> int ReadFileIntoMemBlock(CMemBlockA<N> &block, const CFixedStringT<512> &path, unsigned int resize)
{
    CFile file((CFixedStringT<512>()));
    RAD_RETURN_ON_ERROR(file.Open(path, 1));
    const unsigned __int64 size = file.GetSize();
    if (resize)
        block.Resize(size, 0);
    else if (block.Size() < size)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\io/cfile.h", 151, RAD_SYM("RAD:CODE ERROR"), "Supplied memblock is too small to load file into");
    if (size > 0) {
        unsigned __int64 readsize = size;
        do {
            int erval2 = file.Read(&readsize, block.GetString(), 1);
            if (erval2 != 0) {
                RAD_CHECK_NOBREAK(file.Close());
                return erval2;
            } else {
                do { if (erval2 != 0) ProxyHandleError(erval2); } while (0);
            }
        } while (0);
        if (readsize != size)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\io/cfile.h", 158, RAD_SYM("RAD:CODE ERROR"), "Failed to read entire contents of the file %s", path.Ascii());
    }
    RAD_RETURN_ON_ERROR(file.Close());
    return 0;
}
}

namespace NRadEngine {
template <__int64 N> int WriteFileFromMemBlock(const CMemBlockA<N> &memblock, const CFixedStringT<512> &filename, unsigned __int64 size)
{
    CFile file((CFixedStringT<512>()));
    RAD_RETURN_ON_ERROR(file.Open(filename, 6));
    size = CMath::Min(size, memblock.Size());
    int res = file.Write(size, memblock.GetString());
    if (res != 0) {
        RAD_CHECK_NOBREAK(file.Close());
        RAD_CHECK_NOBREAK(CSysFile::Delete(filename));
        return res;
    } else {
        do { if (res != 0) ProxyHandleError(res); } while (0);
    }
    RAD_RETURN_ON_ERROR(file.Close());
    return 0;
}
}

inline __int64 NRadEngine::CFile::FileHandle() const { return file; }
