#pragma once

#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/archive/data/carchivedata.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/resource/cresource.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SArchiveCb; }
namespace NRadEngine { class CResource; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CArchiveKey; }
namespace NRadEngine { struct SResourceLoadContext; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CArchiveHeaderData; }
namespace NRadEngine {
struct SArchiveCb {
public:
    int (* load)(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, ::NRadEngine::CSymbol64, void *);
    int (* unload)(const ::NRadEngine::CTable<::NRadEngine::CSymbol64> &, ::NRadEngine::CSymbol64, void *);
    void *cookie;
    SArchiveCb();
};
}
static_assert(sizeof(::NRadEngine::SArchiveCb) == 24, "sizeof NRadEngine::SArchiveCb");
static_assert(offsetof(::NRadEngine::SArchiveCb, load) == 0, "offsetof NRadEngine::SArchiveCb::load");
static_assert(offsetof(::NRadEngine::SArchiveCb, unload) == 8, "offsetof NRadEngine::SArchiveCb::unload");
static_assert(offsetof(::NRadEngine::SArchiveCb, cookie) == 16, "offsetof NRadEngine::SArchiveCb::cookie");
namespace NRadEngine {
class CArchiveCallbackRegistry {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SArchiveCb> callbacks;
    void RegisterCallback(::NRadEngine::CSymbol64, ::NRadEngine::SArchiveCb);
    void UnregisterCallback(::NRadEngine::CSymbol64);
    unsigned __int64 NumCallbacks() const;
    ::NRadEngine::CSymbol64 AssetType(unsigned __int64) const;
    const ::NRadEngine::SArchiveCb & Callback(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CArchiveCallbackRegistry) == 64, "sizeof NRadEngine::CArchiveCallbackRegistry");
static_assert(offsetof(::NRadEngine::CArchiveCallbackRegistry, callbacks) == 0, "offsetof NRadEngine::CArchiveCallbackRegistry::callbacks");
namespace NRadEngine {
class CArchive : public ::NRadEngine::CResourceTable {
public:
    unsigned __int64 datasizes[2];
    ::NRadEngine::CArchiveHeaderData header[2];
    char *data[2];
    ::NRadEngine::CTable<::NRadEngine::CResource *> resources;
    ::NRadEngine::CSymbol64 archivename;
    ::NRadEngine::CTable<::NRadEngine::CArchiveResource *> parents;
    ::NRadEngine::CArchiveResource * languagearchive;
protected:
    static ::NRadEngine::CFixedTable<::NRadEngine::CSymbol64,64> ignoredassettypes;
public:
    ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> allcontents[2];
    ::NRadEngine::CTable<::NRadEngine::CResource *> allresources;
protected:
    unsigned __int64 GetContentIdx(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::EAssetSubType) const;
    unsigned __int64 GetResourceIdx(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::EAssetSubType) const;
    unsigned __int64 GetResourceIdx(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::EAssetSubType, unsigned __int64 &) const;
    unsigned __int64 GetHeaderResourceIdx(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::EAssetSubType, unsigned __int64 &) const;
    void ReleaseResource(unsigned __int64);
public:
    virtual void ReleaseResource(::NRadEngine::CResource &);
protected:
    const char * SearchForLocalizedText(const char *, ::NRadEngine::CSymbol64, unsigned int, unsigned int &) const;
public:
    CArchive();
    virtual ~CArchive();
    void Reset();
    int Load(::NRadEngine::SResourceLoadContext &);
    virtual unsigned int ResourceExists(const ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> &) const;
    virtual ::NRadEngine::CResource * FindResource(const ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> &);
    virtual int LoadResource(const ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> &, const ::NRadEngine::CSymbol64 *, ::NRadEngine::CPresenceInit *, ::NRadEngine::CResource * &);
    int HasResource(const ::NRadEngine::CSymbol64 *, ::NRadEngine::CSymbol64, unsigned int &, ::NRadEngine::CArchive * &, unsigned __int64 &, unsigned int);
    unsigned int InArchiveRecursive(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::EAssetSubType) const;
    const ::NRadEngine::CArchiveHeaderData & Data(::NRadEngine::EAssetSubType) const;
    const ::NRadEngine::CMap<::NRadEngine::CArchiveKey,unsigned __int64> & Contents(::NRadEngine::EAssetSubType) const;
    ::NRadEngine::CSymbol64 Name() const;
    const char * GetLocalizedText(::NRadEngine::CSymbol64) const;
    unsigned __int64 NumResources() const;
    ::NRadEngine::CResource * GetResource(unsigned __int64);
    unsigned __int64 Size(::NRadEngine::EAssetSubType) const;
    ::NRadEngine::CTable<::NRadEngine::CArchiveResource *> & Parents();
    const ::NRadEngine::CTable<::NRadEngine::CArchiveResource *> & Parents() const;
    ::NRadEngine::CSymbol64 LanguageArchiveName(unsigned int) const;
    void SetName(::NRadEngine::CSymbol64);
    static void IgnoreAssetType(::NRadEngine::CSymbol64);
    static unsigned int IsAssetTypeIgnored(::NRadEngine::CSymbol64);
private:
    ::NRadEngine::CArchive & operator=(const ::NRadEngine::CArchive &);
    friend class CArchiveLoader;
};
}
static_assert(sizeof(::NRadEngine::CArchive) == 1416, "sizeof NRadEngine::CArchive");
static_assert(offsetof(::NRadEngine::CArchive, datasizes) == 16, "offsetof NRadEngine::CArchive::datasizes");
static_assert(offsetof(::NRadEngine::CArchive, header) == 32, "offsetof NRadEngine::CArchive::header");
static_assert(offsetof(::NRadEngine::CArchive, data) == 1088, "offsetof NRadEngine::CArchive::data");
static_assert(offsetof(::NRadEngine::CArchive, resources) == 1104, "offsetof NRadEngine::CArchive::resources");
static_assert(offsetof(::NRadEngine::CArchive, archivename) == 1160, "offsetof NRadEngine::CArchive::archivename");
static_assert(offsetof(::NRadEngine::CArchive, parents) == 1168, "offsetof NRadEngine::CArchive::parents");
static_assert(offsetof(::NRadEngine::CArchive, languagearchive) == 1224, "offsetof NRadEngine::CArchive::languagearchive");
static_assert(offsetof(::NRadEngine::CArchive, allcontents) == 1232, "offsetof NRadEngine::CArchive::allcontents");
static_assert(offsetof(::NRadEngine::CArchive, allresources) == 1360, "offsetof NRadEngine::CArchive::allresources");
namespace NRadEngine {
class CArchiveSelect {
public:
    ::NRadEngine::CArchive * oldarc;
    CArchiveSelect(::NRadEngine::CArchive *);
    virtual ~CArchiveSelect();
};
}
static_assert(sizeof(::NRadEngine::CArchiveSelect) == 16, "sizeof NRadEngine::CArchiveSelect");
static_assert(offsetof(::NRadEngine::CArchiveSelect, oldarc) == 8, "offsetof NRadEngine::CArchiveSelect::oldarc");
namespace NRadEngine {
class CDefaultArchiveSelect : public ::NRadEngine::CArchiveSelect {
public:
    CDefaultArchiveSelect();
};
}
static_assert(sizeof(::NRadEngine::CDefaultArchiveSelect) == 16, "sizeof NRadEngine::CDefaultArchiveSelect");
#include "engine/libs/threading/cthreadselect.h"
namespace NRadEngine {
inline CArchiveSelect::CArchiveSelect(CArchive *a_) {
    CThreadSelect<CArchive, 1> arc;
    oldarc = arc.Instance();
    arc.SelectInstance(a_ ? a_ : oldarc);
}
inline CArchiveSelect::~CArchiveSelect() { CThreadSelect<CArchive, 1>::SelectInstance(oldarc); }
}
namespace NRadEngine {
inline CSymbol64 CArchive::Name() const { return archivename; }
}

inline NRadEngine::CTable<NRadEngine::CArchiveResource *> &NRadEngine::CArchive::Parents() { return parents; }

inline NRadEngine::SArchiveCb::SArchiveCb() {}

#include "engine/libs/i18n/slanguageselection.h"
namespace NRadEngine {
inline CSymbol64 CArchiveCallbackRegistry::AssetType(unsigned __int64 index) const { RAD_ASSERT(index < callbacks.Used()); return callbacks.GetKeyID(index); }
inline const SArchiveCb &CArchiveCallbackRegistry::Callback(unsigned __int64 index) const { RAD_ASSERT(index < callbacks.Used()); return callbacks.GetValue(index); }
inline const CArchiveHeaderData &CArchive::Data(EAssetSubType subtype) const { RAD_ASSERT(subtype < kNumAssetSubTypes); return header[subtype]; }
inline const CMap<CArchiveKey, unsigned __int64> &CArchive::Contents(EAssetSubType subtype) const { RAD_ASSERT(subtype < kNumAssetSubTypes); return header[subtype].Contents(); }
inline CSymbol64 CArchive::LanguageArchiveName(unsigned int languageid) const { return header[ePrimarySubType].languages.LanguageArchiveName(languageid); }
}

inline NRadEngine::CResource * NRadEngine::CArchive::GetResource(unsigned __int64 idx) { return allresources[idx]; }

inline unsigned __int64 NRadEngine::CArchiveCallbackRegistry::NumCallbacks() const { return callbacks.Used(); }
