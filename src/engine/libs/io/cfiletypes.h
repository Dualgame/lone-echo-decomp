#pragma once
#include "containers/cfixedstring.h"
#include "essentials/csymbol64.h"
#include "containers/cmap.h"
#include "essentials/padding.h"

namespace NRadEngine {

class CFileTypes {
public:
    struct SFileType {
        CFixedStringT<512> fullpath;
        CFixedStringT<512> root;
        CFixedStringT<512> subdir;
        CFixedStringT<512> suffix;
        unsigned __int64 version;
        unsigned int refct;
        unsigned int padding;
        SFileType(const char *, const char *, const char *, unsigned __int64);
    };
    CMap<CSymbol64, SFileType> types;
    CMap<CSymbol64,CSymbol64> resourcetypes;
    CFixedStringT<512> root;
    CFixedStringT<512> content;
    CFixedStringT<512> scripts;
    CFixedStringT<512> sourcedb;
    CFixedStringT<512> data;
    CFixedStringT<512> datadir;
    CFixedStringT<512> local;
    CFixedStringT<512> rootcache;
    CFixedStringT<512> cache;
    CFixedStringT<512> platform;
    CFixedStringT<512> archives;
    CFixedStringT<512> radattr;
    CFixedStringT<512> ps4bin;
    unsigned int scanfolder;
    SPad<4> pad_;
    void InitializeDirectories(const CFixedStringT<512> &);
    void RegisterType(CSymbol64, const char *, const char *, unsigned __int64, const char *);
    void UnregisterType(CSymbol64);
    void RegisterResourceType(CSymbol64, CSymbol64);
    unsigned int BuildPath(CSymbol64, CSymbol64, CFixedStringT<512> &);
    unsigned int BuildPath(CSymbol64, const char *, CFixedStringT<512> &);
    unsigned int FindArchivePath(CSymbol64, CFixedStringT<512> &) const;
    unsigned int FindResourceType(CSymbol64, CSymbol64 &) const;
    unsigned int FindType(const CFixedStringT<512> &, CSymbol64 &, CSymbol64 &);
    unsigned int TypeExists(CSymbol64);
    unsigned int GetVersion(CSymbol64, unsigned __int64 &);
    const char * GetRootDirectory() const;
    const char * GetArtDirectory() const;
    const char * GetLocalDirectory() const;
    const char * GetOutputDirectory() const;
    const char * GetDataDirectory() const;
    const char * GetOutputCacheDirectory() const;
    const char * GetSourceDbDirectory() const;
    const char * GetScriptDirectory() const;
    const char * GetPlatformDataDirectory() const;
    const char * GetPlatformCacheDirectory() const;
    const char * GetArchiveRootDirectory() const;
    const char * GetRadAttrIncludeDirectory() const;
    const char * GetPS4BinDirectory() const;
    CFixedStringT<512> GetResolvedRelativePath(const CFixedStringT<512> &, const char *);
    CFixedStringT<512> GetResolvedFullPath(const CFixedStringT<512> &);
    void SetFolderScan(unsigned int);
    unsigned int GetFolderScan();
};
static_assert(sizeof(CFileTypes) == 6792, "sizeof NRadEngine::CFileTypes");

}
