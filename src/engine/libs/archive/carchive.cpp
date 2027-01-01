#include "archive/carchive.h"
#include "resource/cresource.h"
#include "essentials/csymbol64.h"
#include "error/cerrmsg.h"
#include "presence/cpresence.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("Archive Error:");
static const CSymbol64 lngresource = RAD_SYM("CLanguageTableResource");
CFixedTable<CSymbol64, 64> CArchive::ignoredassettypes;
}
#include "containers/csimplekeytable.h"
#include "engine/libs/archive/carchiveloader.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/i18n/resource/clanguagetableresource.h"

namespace NRadEngine {
void CArchiveCallbackRegistry::RegisterCallback(CSymbol64 type, SArchiveCb callback)
{
    unsigned __int64 index;
    if (!callbacks.FindKey(type, index))
        callbacks.AddKeyAtIndex(type, callback, index);
}
}

namespace NRadEngine {
void CArchiveCallbackRegistry::UnregisterCallback(CSymbol64 type)
{
    unsigned __int64 index;
    if (callbacks.FindKey(type, index))
        callbacks.RemoveKeyAt(index);
}
}

namespace NRadEngine {
unsigned __int64 CArchive::GetContentIdx(CSymbol64 assettype, CSymbol64 resourcename, EAssetSubType subtype) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    RAD_ASSERT(subtype < kNumAssetSubTypes);
    if (!allcontents[subtype].FindKey(CArchiveKey(assettype, resourcename), idx))
        return (unsigned __int64)-1;
    return idx;
}
}

namespace NRadEngine {
unsigned __int64 CArchive::GetResourceIdx(CSymbol64 assettype, CSymbol64 resourcename, EAssetSubType subtype, unsigned __int64 &contentidx) const
{
    contentidx = (unsigned __int64)-1;
    if (!allcontents[subtype].FindKey(CArchiveKey(assettype, resourcename), contentidx))
        return (unsigned __int64)-1;
    return allcontents[subtype].GetValue(contentidx);
}
}

namespace NRadEngine {
}
namespace NRadEngine {

unsigned __int64 CArchive::GetHeaderResourceIdx(CSymbol64 assettype, CSymbol64 resourcename, EAssetSubType subtype, unsigned __int64 &contentidx) const
{
    contentidx = (unsigned __int64)-1;
    if (!header[subtype].contents.FindKey(CArchiveKey(assettype, resourcename), contentidx))
        return (unsigned __int64)-1;
    return header[subtype].contents.GetValue(contentidx);
}
void CArchive::ReleaseResource(unsigned __int64 idx)
{
    CAllocatorSelect select(memspace);
    RAD_ASSERT(resources[idx]);
    CResource &res = *resources[idx];
    CResourceTable::DestroyResource(res);
    resources[idx] = 0;
}
}

namespace NRadEngine {
CArchive::CArchive() : resources(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), parents(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), languagearchive(nullptr), allresources(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
    for (unsigned int i = 0; i < kNumAssetSubTypes; ++i)
        data[i] = nullptr;
}
}
namespace NRadEngine {
CArchive::~CArchive() {
}
}

namespace NRadEngine {
void CArchive::Reset()
{
    const unsigned __int64 numparents = parents.Used();
    for (unsigned __int64 i = 0; i < numparents; ++i) {
        if (parents[i]) {
            CDefaultResourceTableSelect s_;
            CSystemAllocatorSelect ms_;
            OutputError(CGlobal<CArchiveLoader>::Instance()->UnloadArchive(*parents[i], 0), NWriteLog::eError);
            parents[i] = nullptr;
        }
    }
    parents.RemoveAll();
    if (languagearchive) {
        CDefaultResourceTableSelect s_;
        CSystemAllocatorSelect ms_;
        OutputError(CGlobal<CArchiveLoader>::Instance()->UnloadArchive(*languagearchive, 0), NWriteLog::eError);
        languagearchive = nullptr;
    }
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        header[i].Detach();
        data[i] = nullptr;
    }
    resources.Reset();
}
}

namespace NRadEngine {
int CArchive::Load(SResourceLoadContext &context)
{
    RAD_ASSERT(resources.Used() == 0);
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i)
        RAD_RETURN_ON_ERROR(context.data[ePrimarySubType].Read(sizeof(datasizes[i]), reinterpret_cast<char *>(&datasizes[i]), 1));
    for (unsigned __int64 i = kNumAssetSubTypes; i < kMaxNumAssetSubTypes; ++i)
        RAD_RETURN_ON_ERROR(context.data[ePrimarySubType].SetPos(CStream::eFromCurrent, sizeof(datasizes[0])));
    unsigned __int64 padlength;
    RAD_CHECK_RETURN(context.data[ePrimarySubType].Read(sizeof(padlength), reinterpret_cast<char *>(&padlength), 1));
    RAD_CHECK_RETURN(context.data[ePrimarySubType].SetPos(CStream::eFromCurrent, padlength));
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        if (context.data[i].GetSize() == 0)
            continue;
        RAD_RETURN_ON_ERROR(context.data[i].Attach(data[i], datasizes[i]));
        RAD_ASSERT((unint)data[i] % CArchiveData::kArchiveMemoryAlignment == 0);
    }
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i)
        RAD_RETURN_ON_ERROR(header[i].AttachToStream(context.data[ePrimarySubType]));
    resources.Reset(header[ePrimarySubType].entries.Used(), 0);
    resources.ZeroAllUsed();
    CDefaultResourceTableSelect s_;
    CGlobal<CArchiveLoader> loader(nullptr);
    RAD_ASSERT(parents.Used() == 0);
    const unsigned __int64 numparents = header[ePrimarySubType].parents.Used();
    parents.Grow(static_cast<CArchiveResource *>(nullptr), numparents);
    for (unsigned __int64 i = 0; i < numparents; ++i) {
        CDefaultResourceTableSelect s__;
        RAD_RETURN_ON_ERROR(loader->LoadArchiveAsync(header[ePrimarySubType].parents[i], &CMemoryContext::System()));
    }
    const CSymbol64 langarchname = LanguageArchiveName(loader->CurrentLanguage());
    if (langarchname != kEmptySymbol)
        RAD_RETURN_ON_ERROR(loader->LoadArchiveAsync(langarchname, &CMemoryContext::System()));
    return 0;
}
}

namespace NRadEngine {
unsigned int CArchive::ResourceExists(const CPair<CSymbol64, CSymbol64> &id) const {
    unsigned __int64 idx = (unsigned __int64)-1;
    return GetResourceIdx(id.first, id.second, ePrimarySubType, idx) != (unsigned __int64)-1;
}
}

namespace NRadEngine {
CResource *CArchive::FindResource(const CPair<CSymbol64, CSymbol64> &id)
{
    unsigned __int64 index = (unsigned __int64)-1;
    index = GetResourceIdx(id.first, id.second, ePrimarySubType, index);
    if (index == (unsigned __int64)-1)
        return 0;
    return allresources[index];
}
}

namespace NRadEngine {
int CArchive::LoadResource(const CPair<CSymbol64, CSymbol64> &id, const CSymbol64 *assettypes, CPresenceInit *init, CResource *&resource_)
{
    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchive.cpp", 434, RAD_SYM("RAD:CODE ERROR"), "Fatal archive load failure for resource %s/%s", id.first.String(), id.second.String());
}
}

namespace NRadEngine {
void CArchive::ReleaseResource(::NRadEngine::CResource &) {}
}

namespace NRadEngine {
int CArchive::HasResource(const CSymbol64 *assettypes, CSymbol64 resourcename, unsigned int &result, CArchive *&archivewithasset, unsigned __int64 &resourceidx, unsigned int checkparents)
{
    result = 0;
    const unsigned __int64 contentidx = GetContentIdx(assettypes[0], resourcename, (EAssetSubType)0);
    result = contentidx != (unsigned __int64)-1;
    if (contentidx == (unsigned __int64)-1)
        return 0;
    archivewithasset = this;
    resourceidx = allcontents[0].GetValue(contentidx);
    return 0;
}
}

namespace NRadEngine {
void CArchive::IgnoreAssetType(CSymbol64 assettype)
{
    if (!IsAssetTypeIgnored(assettype))
        ignoredassettypes.Grow(assettype);
}
}

namespace NRadEngine {
unsigned int CArchive::IsAssetTypeIgnored(CSymbol64 assettype)
{
    for (unsigned __int64 i = 0, used = ignoredassettypes.Used(); i < used; ++i) {
        if (assettype == ignoredassettypes[i])
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
static const char *kNoLanguagesLoaded = "No Languages Loaded";

const char *CArchive::SearchForLocalizedText(const char *text, CSymbol64 id, unsigned int searchparents, unsigned int &found) const {
    if (languagearchive) {
        text = languagearchive->Archive().SearchForLocalizedText(text, id, 1, found);
        if (found)
            return text;
    }
    for (unsigned __int64 i = 0; i < resources.Used(); ++i) {
        if (resources[i] && resources[i]->Identity() == lngresource) {
            CLanguageTableResource *language = (CLanguageTableResource *)resources[i];
            found = language->GetLocalizedText(id, text);
            if (found)
                break;
        }
    }
    if (!found && searchparents) {
        const unsigned __int64 numparents = parents.Used();
        for (unsigned __int64 i = 0; i < numparents; ++i) {
            const CArchiveResource *parent = parents[i];
            RAD_ASSERT(parent);
            text = parent->Archive().SearchForLocalizedText(text, id, 0, found);
            if (found)
                return text;
        }
    }
    return text;
}

const char *CArchive::GetLocalizedText(CSymbol64 id) const {
    const char *text = kNoLanguagesLoaded;
    unsigned int found = 0;
    text = SearchForLocalizedText(text, id, 1, found);
    return text;
}
}
