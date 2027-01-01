#include "os/csysstring.h"
#include "containers/cfixedstring.h"
#include "resource/cresource.h"
namespace NRadEngine {
extern const char *kAssetSubTypeSuffixes[];
CSymbol64 CResource::ComputeAssetType(CSymbol64 name, EAssetSubType subtype) {
    static const char *platform = "Win7";
    CFixedStringT<64> suffix(platform);
    suffix += kAssetSubTypeSuffixes[subtype];
    return CSymbol64::Append(name, suffix.Ascii(), 1);
}
}

#include "io/cfiletypes.h"
#include "essentials/cglobal.h"
namespace NRadEngine {
extern const char *kAssetSubTypeNames[];
void CResource::RegisterAssetType(CSymbol64 resourcetype, CSymbol64 assettype, unsigned __int64 version, EAssetSubType subtype) {
    const char *datadir = CGlobal<CFileTypes>::Instance()->GetPlatformDataDirectory();
    const char *cachedir = CGlobal<CFileTypes>::Instance()->GetPlatformCacheDirectory();
    CFixedStringT<512> typedir;
    typedir.SPrintF("%s/%016llx/v%llu", kAssetSubTypeNames[subtype], assettype, version);
    const CSymbol64 cachetype = CSymbol64::Append(assettype, "_cache", 1);
    CGlobal<CFileTypes>::Instance()->RegisterType(assettype, datadir, typedir.Ascii(), version, 0);
    CGlobal<CFileTypes>::Instance()->RegisterType(cachetype, cachedir, typedir.Ascii(), version, 0);
    CGlobal<CFileTypes>::Instance()->RegisterResourceType(assettype, resourcetype);
    CGlobal<CFileTypes>::Instance()->RegisterResourceType(cachetype, resourcetype);
}
}

namespace NRadEngine {
void CResource::RegisterProxyResourceType(CSymbol64 type, EAssetSubType subtype, unsigned __int64 version) {
    const char *datadir = CGlobal<CFileTypes>::Instance()->GetPlatformDataDirectory();
    const char *cachedir = CGlobal<CFileTypes>::Instance()->GetPlatformCacheDirectory();
    const CSymbol64 assettype = ComputeAssetType(type, subtype);
    CFixedStringT<512> typedir;
    typedir.SPrintF("%s/%016llx/v%llu", kAssetSubTypeNames[subtype], assettype, version);
    const CSymbol64 cachetype = CSymbol64::Append(assettype, "_cache", 1);
    CGlobal<CFileTypes>::Instance()->RegisterType(assettype, datadir, typedir.Ascii(), version, 0);
    CGlobal<CFileTypes>::Instance()->RegisterType(cachetype, cachedir, typedir.Ascii(), version, 0);
}
}

namespace NRadEngine {
void CResource::UnregisterProxyResourceType(CSymbol64 type, EAssetSubType subtype) {
    const CSymbol64 assettype = ComputeAssetType(type, subtype);
    CGlobal<CFileTypes>::Instance()->UnregisterType(assettype);
    const CSymbol64 cachetype = CSymbol64::Append(assettype, "_cache", 1);
    CGlobal<CFileTypes>::Instance()->UnregisterType(cachetype);
}
}

namespace NRadEngine {
CResource::~CResource() {}
}
