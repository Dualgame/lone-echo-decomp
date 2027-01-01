#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/hash/murmurhash.h"
#include <stddef.h>
namespace NRadEngine { class CAssetID; }
namespace NRadEngine { struct mmhash128; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CAssetInfoTable {
public:
    struct SAssetInfo {
    public:
        ::NRadEngine::mmhash128 hash;
        unsigned __int64 version;
        unsigned __int64 filepathidx;
        unsigned __int64 timestamp;
        SAssetInfo();
        int Serialize(::NRadEngine::CSerializer &);
    };
protected:
    static const unsigned __int64 kDataVersion;
public:
    ::NRadEngine::CMap<::NRadEngine::CAssetID,::NRadEngine::CAssetInfoTable::SAssetInfo> assets;
    ::NRadEngine::CStringTable filepaths;
    ::NRadEngine::CMemBlock tablemem;
    CAssetInfoTable();
    int Load();
    unsigned int GetAssetInfo(::NRadEngine::CAssetID, ::NRadEngine::mmhash128 &, unsigned __int64 &, __int64 &, const char * &) const;
    unsigned int AssetExists(::NRadEngine::CAssetID) const;
    static ::NRadEngine::CFixedStringT<512> GetFilePath();
    static ::NRadEngine::CFixedStringT<512> GetLocalFilePath();
    static ::NRadEngine::CFixedStringT<512> GetFileDir();
    static ::NRadEngine::CFixedStringT<512> GetLocalFileDir();
};
}
static_assert(sizeof(::NRadEngine::CAssetInfoTable) == 208, "sizeof NRadEngine::CAssetInfoTable");
static_assert(offsetof(::NRadEngine::CAssetInfoTable, assets) == 0, "offsetof NRadEngine::CAssetInfoTable::assets");
static_assert(offsetof(::NRadEngine::CAssetInfoTable, filepaths) == 64, "offsetof NRadEngine::CAssetInfoTable::filepaths");
static_assert(offsetof(::NRadEngine::CAssetInfoTable, tablemem) == 184, "offsetof NRadEngine::CAssetInfoTable::tablemem");
static_assert(sizeof(::NRadEngine::CAssetInfoTable::SAssetInfo) == 40, "sizeof NRadEngine::CAssetInfoTable::SAssetInfo");
static_assert(offsetof(::NRadEngine::CAssetInfoTable::SAssetInfo, hash) == 0, "offsetof NRadEngine::CAssetInfoTable::SAssetInfo::hash");
static_assert(offsetof(::NRadEngine::CAssetInfoTable::SAssetInfo, version) == 16, "offsetof NRadEngine::CAssetInfoTable::SAssetInfo::version");
static_assert(offsetof(::NRadEngine::CAssetInfoTable::SAssetInfo, filepathidx) == 24, "offsetof NRadEngine::CAssetInfoTable::SAssetInfo::filepathidx");
static_assert(offsetof(::NRadEngine::CAssetInfoTable::SAssetInfo, timestamp) == 32, "offsetof NRadEngine::CAssetInfoTable::SAssetInfo::timestamp");
