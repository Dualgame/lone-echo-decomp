#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "containers/cfixedstring.h"
#include "io/cfiletypes.h"
#include "essentials/cglobal.h"
#include "os/csysfile.h"
#include "io/cfilesp.h"

namespace NRadEngine {

void CFileSp::ResolveSeparator() {
    ResolvePathSeparator(path, 0);
}
}

namespace NRadEngine {
CFileSp::CFileSp(const char *name, CSymbol64 type) {
    CGlobal<CFileTypes, 0>::Instance()->BuildPath(type, name, path);
    ResolveSeparator();
}
}
namespace NRadEngine {
void CFileSp::ResolvePathSeparator(CFixedStringT<512> &path, char separator) {
    if (!separator)
        separator = PathSeparator();
    unsigned __int64 index = 0;
    if (IsNetworkPath(path)) {
        separator = '\\';
        index = 2;
    }
    path.ReplaceAll('\\', separator, index, (unsigned __int64)-1);
    path.ReplaceAll('/', separator, index, (unsigned __int64)-1);
    path.ReplaceAll('|', separator, index, (unsigned __int64)-1);
    path.ReplaceAll('~', separator, index, (unsigned __int64)-1);
    const char doublesep[3] = { separator, separator, 0 };
    while ((index = path.IndexOf(doublesep, 1, index)) != (unsigned __int64)-1)
        path.Remove(index);
}
}
namespace NRadEngine {

CFixedStringT<512> CFileSp::PathExtension(const CFixedStringT<512> &path) {
    const unsigned __int64 location = path.LastIndexOf('.');
    if (location == (unsigned __int64)-1)
        return CFixedStringT<512>("");
    return CFixedStringT<512>(path.Ascii() + location + 1);
}

CFixedStringT<512> CFileSp::PathFileName(const CFixedStringT<512> &path) {
    const unsigned __int64 location = path.LastIndexOf('\\');
    if (location == (unsigned __int64)-1)
        return path;
    return CFixedStringT<512>(path.Ascii() + location + 1);
}

CFixedStringT<512> CFileSp::PathFilePath(const CFixedStringT<512> &path) {
    const unsigned __int64 location = path.LastIndexOf('\\');
    if (location == (unsigned __int64)-1)
        return CFixedStringT<512>("");
    CFixedStringT<512> result = path;
    result[location] = 0;
    return result;
}

CFixedStringT<512> CFileSp::PathFileBase(const CFixedStringT<512> &path) {
    CFixedStringT<512> filename = PathFileName(path);
    const unsigned __int64 location = filename.LastIndexOf('.');
    if (location == (unsigned __int64)-1 || CSysFile::DirectoryExists(path, nullptr))
        return filename;
    filename[location] = 0;
    return filename;
}

void CFileSp::PathAppend(CFixedStringT<512> &path, const char *dir) {
    path.Append('\\');
    path.Append(dir);
}

char CFileSp::PathSeparator() {
    return '\\';
}

}

namespace NRadEngine {
unsigned int CFileSp::IsNetworkPath(const CFixedStringT<512> &path) {
    return path[0] == '\\' && path[1] == '\\';
}
}

namespace NRadEngine {
static const char kReservedTokens[] = {'.', '_'};

unsigned int CFileSp::IsReserved(const CFixedStringT<512> &path) { return IsReserved(path.Ascii()); }

unsigned int CFileSp::IsReserved(const char *path) {
    for (unsigned __int64 i = 0; i < sizeof(kReservedTokens); ++i) {
        const char token[3] = {'\\', kReservedTokens[i], 0};
        if (CSysString::IndexOf(path, token, 1, 0) != (unsigned __int64)-1)
            return 1;
    }
    return 0;
}
}
