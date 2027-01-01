#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/i18n/slanguageselection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CArchiveKey; }
namespace NRadEngine { class CArchiveEntry; }
namespace NRadEngine { struct mmhash128; }
namespace NRadEngine { struct SArchivePtrPatch; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CArchiveKey {
public:
    ::NRadEngine::CSymbol64 category;
    ::NRadEngine::CSymbol64 name;
    CArchiveKey(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int Serialize(::NRadEngine::CSerializer &);
    __int64 Compare(const ::NRadEngine::CArchiveKey &) const;
    static __int64 Compare(const ::NRadEngine::CArchiveKey &, const ::NRadEngine::CArchiveKey &);
    unsigned int operator==(const ::NRadEngine::CArchiveKey &) const;
    unsigned int operator!=(const ::NRadEngine::CArchiveKey &) const;
    unsigned int operator<(const ::NRadEngine::CArchiveKey &) const;
    unsigned int operator>(const ::NRadEngine::CArchiveKey &) const;
    unsigned int operator<=(const ::NRadEngine::CArchiveKey &) const;
    unsigned int operator>=(const ::NRadEngine::CArchiveKey &) const;
};
}
static_assert(sizeof(::NRadEngine::CArchiveKey) == 16, "sizeof NRadEngine::CArchiveKey");
static_assert(offsetof(::NRadEngine::CArchiveKey, category) == 0, "offsetof NRadEngine::CArchiveKey::category");
static_assert(offsetof(::NRadEngine::CArchiveKey, name) == 8, "offsetof NRadEngine::CArchiveKey::name");
namespace NRadEngine {
class CArchiveEntry {
public:
    unsigned int position;
    unsigned int size;
    CArchiveEntry(unsigned int, unsigned int);
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CArchiveEntry) == 8, "sizeof NRadEngine::CArchiveEntry");
static_assert(offsetof(::NRadEngine::CArchiveEntry, position) == 0, "offsetof NRadEngine::CArchiveEntry::position");
static_assert(offsetof(::NRadEngine::CArchiveEntry, size) == 4, "offsetof NRadEngine::CArchiveEntry::size");
namespace NRadEngine {
struct SArchivePtrPatch {
public:
    unsigned int srcoffset;
    unsigned int dstoffset;
    unsigned int subtype;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CArchiveKey srcassetkey;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::SArchivePtrPatch) == 32, "sizeof NRadEngine::SArchivePtrPatch");
static_assert(offsetof(::NRadEngine::SArchivePtrPatch, srcoffset) == 0, "offsetof NRadEngine::SArchivePtrPatch::srcoffset");
static_assert(offsetof(::NRadEngine::SArchivePtrPatch, dstoffset) == 4, "offsetof NRadEngine::SArchivePtrPatch::dstoffset");
static_assert(offsetof(::NRadEngine::SArchivePtrPatch, subtype) == 8, "offsetof NRadEngine::SArchivePtrPatch::subtype");
static_assert(offsetof(::NRadEngine::SArchivePtrPatch, padding) == 12, "offsetof NRadEngine::SArchivePtrPatch::padding");
static_assert(offsetof(::NRadEngine::SArchivePtrPatch, srcassetkey) == 16, "offsetof NRadEngine::SArchivePtrPatch::srcassetkey");
namespace NRadEngine {
class CArchiveHeaderData {
public:
    ::NRadEngine::SLanguageSelection languages;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> parents;
    ::NRadEngine::CTable<::NRadEngine::CArchiveEntry> entries;
    ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> contents;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned __int64> versions;
    ::NRadEngine::CTable<::NRadEngine::mmhash128> hashes;
    ::NRadEngine::CTable<::NRadEngine::SArchivePtrPatch> ptrpatches;
    static unsigned int MergeType(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int PackAsset(::NRadEngine::CMap<unsigned __int64,unsigned __int64> &, unsigned __int64 &, unsigned __int64 &, unsigned __int64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64, unsigned __int64, unsigned __int64);
    unsigned int FindAsset(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void * &, unsigned __int64 &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(CStream &s)
    {
        RAD_RETURN_ON_ERROR(s.Read(1, &languages));
        RAD_RETURN_ON_ERROR(parents.AttachToStream(s));
        RAD_RETURN_ON_ERROR(entries.AttachToStream(s));
        RAD_RETURN_ON_ERROR(contents.AttachToStream(s));
        RAD_RETURN_ON_ERROR(versions.AttachToStream(s));
        RAD_RETURN_ON_ERROR(hashes.AttachToStream(s));
        RAD_RETURN_ON_ERROR(ptrpatches.AttachToStream(s));
        return 0;
    }
    void Detach()
    {
        contents.Detach();
        versions.Detach();
        entries.Detach();
        hashes.Detach();
        ptrpatches.Detach();
        parents.Detach();
    }
    const ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> & Contents() const;
};
}
static_assert(sizeof(::NRadEngine::CArchiveHeaderData) == 528, "sizeof NRadEngine::CArchiveHeaderData");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, languages) == 0, "offsetof NRadEngine::CArchiveHeaderData::languages");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, parents) == 176, "offsetof NRadEngine::CArchiveHeaderData::parents");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, entries) == 232, "offsetof NRadEngine::CArchiveHeaderData::entries");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, contents) == 288, "offsetof NRadEngine::CArchiveHeaderData::contents");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, versions) == 352, "offsetof NRadEngine::CArchiveHeaderData::versions");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, hashes) == 416, "offsetof NRadEngine::CArchiveHeaderData::hashes");
static_assert(offsetof(::NRadEngine::CArchiveHeaderData, ptrpatches) == 472, "offsetof NRadEngine::CArchiveHeaderData::ptrpatches");
namespace NRadEngine {
inline CArchiveKey::CArchiveKey(CSymbol64 c, CSymbol64 n) : category(c), name(n) {}
}

namespace NRadEngine {
inline __int64 CArchiveKey::Compare(const CArchiveKey &k) const {
    if (category != k.category)
        return category < k.category ? -1 : 1;
    if (name != k.name)
        return name < k.name ? -1 : 1;
    return 0;
}
inline unsigned int CArchiveKey::operator<(const CArchiveKey &k) const { return Compare(k) < 0; }
inline unsigned int CArchiveKey::operator>(const CArchiveKey &k) const { return Compare(k) > 0; }
}

#include "essentials/cstream.h"
#include "error/errormacros.h"
#include "containers/cmap.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
#include "hash/murmurhash.h"
namespace NRadEngine {
}

inline const ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> & NRadEngine::CArchiveHeaderData::Contents() const { return contents; }

namespace NRadEngine {
}
