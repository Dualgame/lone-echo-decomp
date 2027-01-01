#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine {
class CSysFile {
public:
    static const char kPathSeparator;
    enum EMoveMethods : int { eFileBegin = 0, eFileCurrent = 1, eFileEnd = 2 };
    class CScopedDirectoryChange {
    public:
        ::NRadEngine::CFixedStringT<512> oldpath;
        CScopedDirectoryChange(const ::NRadEngine::CFixedStringT<512> &);
        ~CScopedDirectoryChange();
    };
    struct SRadDirectoryInfoHeader {
    public:
        unsigned int version;
        unsigned int timelo;
        unsigned int timehi;
        unsigned int numfiles;
        unsigned int numdirs;
    };
    struct SRadHashInfo {
    public:
        unsigned __int64 version;
        unsigned __int64 hasha;
        unsigned __int64 hashb;
        unsigned int timelo;
        unsigned int timehi;
        SRadHashInfo();
    };
    static int Init();
    static int Touch(const char *);
    static int Open(const char *, unsigned int, __int64 *);
    static int AttemptOpen(const char *, unsigned int, __int64 *, unsigned int *);
    static int OpenRead(const char *, __int64 *, unsigned int *, __int64 *);
    static int Close(__int64);
    static int Size(__int64, unsigned __int64 *);
    static int Size(const ::NRadEngine::CFixedStringT<512> &, unsigned __int64 &);
    static int Read(__int64, void *, unsigned __int64, unsigned __int64 *);
    static int Read(__int64, __int64, void *, unsigned __int64, unsigned __int64 *);
    static int Write(__int64, const void *, unsigned __int64);
    static int Seek(__int64, __int64, ::NRadEngine::CSysFile::EMoveMethods);
    static int CurPos(__int64, __int64 &);
    static int SetSize(__int64, unsigned __int64);
    static int Flush(__int64);
    static unsigned int IsDiscValid();
    static int LoadFile(const char *, char *&, unsigned __int64 &, unsigned __int64, unsigned int);
    static int CopySourceFile(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static int Resolve(::NRadEngine::CFixedStringT<512> &);
    static unsigned int FileExists(const ::NRadEngine::CFixedStringT<512> &, __int64 *);
    static int EnsureParentDirsExist(const ::NRadEngine::CFixedStringT<512> &);
    static int EnsureDirsExist(const ::NRadEngine::CFixedStringT<512> &);
    static unsigned int DirectoryExists(const ::NRadEngine::CFixedStringT<512> &, __int64 *);
    static int CreateDir(const ::NRadEngine::CFixedStringT<512> &);
    static int RemoveDir(const ::NRadEngine::CFixedStringT<512> &);
    static int GetAbsolutePath(::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static void GetParentDirName(::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static void GetBaseName(::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static unsigned int StripExtension(::NRadEngine::CFixedStringT<512> &, const char *);
    static int TimeStamp(const ::NRadEngine::CFixedStringT<512> &, __int64 &, __int64 *);
    static int Delete(const ::NRadEngine::CFixedStringT<512> &);
    static int DeleteTree(const ::NRadEngine::CFixedStringT<512> &);
    static int EnumerateDirectory(const ::NRadEngine::CFixedStringT<512> &, ::NRadEngine::CTable<::NRadEngine::CFixedStringT<512> > *, ::NRadEngine::CTable<::NRadEngine::CFixedStringT<512> > *, const char *);
    static int RenameFile(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static int GetFileHashInfo(const ::NRadEngine::CFixedStringT<512> &, unsigned __int64 &, unsigned __int64 &);
    static int SetFileHashInfo(const ::NRadEngine::CFixedStringT<512> &, unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CSysFile) == 1, "sizeof NRadEngine::CSysFile");
static_assert(sizeof(::NRadEngine::CSysFile::SRadHashInfo) == 32, "sizeof NRadEngine::CSysFile::SRadHashInfo");
static_assert(offsetof(::NRadEngine::CSysFile::SRadHashInfo, version) == 0, "offsetof NRadEngine::CSysFile::SRadHashInfo::version");
static_assert(offsetof(::NRadEngine::CSysFile::SRadHashInfo, hasha) == 8, "offsetof NRadEngine::CSysFile::SRadHashInfo::hasha");
static_assert(offsetof(::NRadEngine::CSysFile::SRadHashInfo, hashb) == 16, "offsetof NRadEngine::CSysFile::SRadHashInfo::hashb");
static_assert(offsetof(::NRadEngine::CSysFile::SRadHashInfo, timelo) == 24, "offsetof NRadEngine::CSysFile::SRadHashInfo::timelo");
static_assert(offsetof(::NRadEngine::CSysFile::SRadHashInfo, timehi) == 28, "offsetof NRadEngine::CSysFile::SRadHashInfo::timehi");
static_assert(sizeof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader) == 20, "sizeof NRadEngine::CSysFile::SRadDirectoryInfoHeader");
static_assert(offsetof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader, version) == 0, "offsetof NRadEngine::CSysFile::SRadDirectoryInfoHeader::version");
static_assert(offsetof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader, timelo) == 4, "offsetof NRadEngine::CSysFile::SRadDirectoryInfoHeader::timelo");
static_assert(offsetof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader, timehi) == 8, "offsetof NRadEngine::CSysFile::SRadDirectoryInfoHeader::timehi");
static_assert(offsetof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader, numfiles) == 12, "offsetof NRadEngine::CSysFile::SRadDirectoryInfoHeader::numfiles");
static_assert(offsetof(::NRadEngine::CSysFile::SRadDirectoryInfoHeader, numdirs) == 16, "offsetof NRadEngine::CSysFile::SRadDirectoryInfoHeader::numdirs");
static_assert(sizeof(::NRadEngine::CSysFile::CScopedDirectoryChange) == 512, "sizeof NRadEngine::CSysFile::CScopedDirectoryChange");
static_assert(offsetof(::NRadEngine::CSysFile::CScopedDirectoryChange, oldpath) == 0, "offsetof NRadEngine::CSysFile::CScopedDirectoryChange::oldpath");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CSysFile::SRadHashInfo::SRadHashInfo() : version(0xffffffffffffffff), hasha(0xffffffffffffffff), hashb(0xffffffffffffffff), timelo(0), timehi(0) {}

inline unsigned int NRadEngine::CSysFile::IsDiscValid() { return 1; }
