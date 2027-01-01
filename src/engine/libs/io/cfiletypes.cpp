#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "containers/cfixedstring.h"
#include "essentials/padding.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "containers/csimplekeytable.h"
#include "containers/cmap.h"
#include "os/csysinfo.h"
#include "io/cfilesp.h"
#include "os/csysfile.h"
#include "error/errormacros.h"
#include "io/cfiletypes.h"

#define RAD_STR_(x) #x
#define RAD_STR(x) RAD_STR_(x)
#define RAD_PLATFORM_NAME RAD_STR(PlatformName_)

namespace NRadEngine {

static const unsigned __int64 kDataVersion = 0x15b6f3e62;

}
namespace NRadEngine {
void CFileTypes::InitializeDirectories(const CFixedStringT<512> &datadir_) {
    const char *ddir = "_data";
    if (datadir_.Length())
        ddir = datadir_.Ascii();
    datadir = ddir;

    const char *projectdir = CSysInfo::GetProjectDir();
    const char pathsep = CFileSp::PathSeparator();

    root = projectdir;
    content.SPrintF("%s%ccontent", projectdir, pathsep);
    scripts.SPrintF("%s%cscripts", projectdir, pathsep);
    sourcedb.SPrintF("%s%csourcedb", projectdir, pathsep);
    data.SPrintF("%s%c%s%c%llu", projectdir, pathsep, ddir, pathsep, kDataVersion);
    local.SPrintF("%s%c_local", projectdir, pathsep);
    rootcache.SPrintF("%s%c%s%cnetcache%c%llu", projectdir, pathsep, ddir, pathsep, pathsep, kDataVersion);
    cache.SPrintF("%s%c" RAD_PLATFORM_NAME, rootcache.Ascii(), pathsep);
    platform.SPrintF("%s%c" RAD_PLATFORM_NAME, data.Ascii(), pathsep);
    archives.SPrintF("%s%c" RAD_PLATFORM_NAME "%cbin", data.Ascii(), pathsep, pathsep);
    radattr.SPrintF("%s%cradattr", scripts.Ascii(), pathsep);
    ps4bin.SPrintF("%s%cbin%cps4%c", projectdir, pathsep, pathsep, pathsep);

    scanfolder = 1;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CFileTypes::RegisterType(CSymbol64 type, const char *root_, const char *subdir, unsigned __int64 version, const char *suffix) {
    unsigned __int64 idx;
    if (!types.FindKey(type, idx))
        types.AddKeyAtIndex(type, SFileType(root_, subdir, suffix, version), idx);

    SFileType &t = types.GetValue(idx);
    t.refct++;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CFileTypes::UnregisterType(CSymbol64 type) {
    unsigned __int64 idx;
    if (types.FindKey(type, idx)) {
        if (--types.GetValue(idx).refct == 0)
            types.RemoveKeyAt(type, idx);
    }
}
}
namespace NRadEngine {

}
namespace NRadEngine {
void CFileTypes::RegisterResourceType(CSymbol64 assettype, CSymbol64 resourcetype) {
    unsigned __int64 index;
    if (!resourcetypes.FindKey(assettype, index))
        resourcetypes.AddKeyAtIndex(assettype, resourcetype, index);
}
}
namespace NRadEngine {

unsigned int CFileTypes::BuildPath(CSymbol64 type, CSymbol64 name, CFixedStringT<512> &path) {
    unsigned __int64 idx;
    if (!types.FindKey(type, idx))
        return 0;

    const SFileType &t = types[idx].Value();
    path.SPrintF("%s%016llx", t.fullpath.Ascii(), name);

    if (t.suffix[0] != 0)
        path.Append(t.suffix);

    return 1;
}

unsigned int CFileTypes::BuildPath(CSymbol64 type, const char *name, CFixedStringT<512> &path) {
    unsigned __int64 idx;
    if (!types.FindKey(type, idx))
        return 0;

    const SFileType &t = types[idx].Value();
    path.SPrintF("%s%s", t.fullpath.Ascii(), name);

    if (t.suffix[0] != 0)
        path.Append(t.suffix);

    return 1;
}

unsigned int CFileTypes::FindResourceType(CSymbol64 assettype, CSymbol64 &resourcetype) const {
    unsigned __int64 idx;
    if (!resourcetypes.FindKey(assettype, idx))
        return 0;

    resourcetype = resourcetypes[idx].value;
    return 1;
}

unsigned int CFileTypes::FindType(const CFixedStringT<512> &path, CSymbol64 &type, CSymbol64 &name) {
    const unsigned __int64 ntypes = types.Used();
    for (unsigned __int64 i = 0; i < ntypes; ++i) {
        const SFileType &filetype = types[i].Value();
        const unsigned __int64 pathlen = filetype.fullpath.Length();
        const unsigned __int64 suffixlen = filetype.suffix.Length();
        if (path.Length() != pathlen + suffixlen + 16)
            continue;
        if (!path.StartsWith(filetype.fullpath.Ascii(), 0, 0))
            continue;
        if (suffixlen > 0 && !path.EndsWith(filetype.suffix.Ascii(), 0))
            continue;
        CFixedStringT<32> id(path.Ascii() + pathlen);
        id[16] = 0;
        name = CSymbol64(CSysString::ToUInt64(id.Ascii(), 16));
        type = types[i].ID();
        return 1;
    }
    return 0;
}

}
namespace NRadEngine {
unsigned int CFileTypes::GetVersion(CSymbol64 type, unsigned __int64 &version) {
    version = (unsigned __int64)-1;

    unsigned __int64 idx;
    if (!types.FindKey(type, idx))
        return 0;

    version = types[idx].value.version;
    return 1;
}
}
namespace NRadEngine {

const char *CFileTypes::GetRootDirectory() const { return root.Ascii(); }
const char *CFileTypes::GetLocalDirectory() const { return local.Ascii(); }
const char *CFileTypes::GetOutputDirectory() const { return data.Ascii(); }
const char *CFileTypes::GetSourceDbDirectory() const { return sourcedb.Ascii(); }
const char *CFileTypes::GetPlatformDataDirectory() const { return platform.Ascii(); }
const char *CFileTypes::GetPlatformCacheDirectory() const { return cache.Ascii(); }

CFileTypes::SFileType::SFileType(const char *root_, const char *subdir_, const char *suffix_, unsigned __int64 version_)
    : root(root_), subdir(subdir_), suffix(suffix_), version(version_), refct(0), padding(0) {
    fullpath.SPrintF("%s|%s", root.Ascii(), subdir.Ascii());

    if (fullpath.Length() && fullpath.Last() != '|')
        fullpath.Append('|');

    CFileSp::ResolvePathSeparator(subdir, 0);
    CFileSp::ResolvePathSeparator(fullpath, 0);
}

}
