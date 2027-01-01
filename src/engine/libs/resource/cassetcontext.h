#pragma once

#include "engine/libs/essentials/centity.h"
#include <stddef.h>
namespace NRadEngine { class CArchive; }
namespace NRadEngine { class CResourceTable; }
namespace NRadEngine { class CAssetContext; }
namespace NRadEngine {
class CAssetContext : public ::NRadEngine::CEntity {
public:
    ::NRadEngine::CArchive * archive;
    ::NRadEngine::CResourceTable * resourcetable;
    CAssetContext();
    CAssetContext(const ::NRadEngine::CAssetContext &);
    CAssetContext(::NRadEngine::CArchive *, ::NRadEngine::CResourceTable *);
    const ::NRadEngine::CAssetContext & operator=(const ::NRadEngine::CAssetContext &);
    ::NRadEngine::CArchive * Archive() const;
    ::NRadEngine::CResourceTable * ResourceTable() const;
    unsigned int Valid() const;
    void SetArchive(::NRadEngine::CArchive *);
    void SetResourceTable(::NRadEngine::CResourceTable *);
};
}
static_assert(sizeof(::NRadEngine::CAssetContext) == 24, "sizeof NRadEngine::CAssetContext");
static_assert(offsetof(::NRadEngine::CAssetContext, archive) == 8, "offsetof NRadEngine::CAssetContext::archive");
static_assert(offsetof(::NRadEngine::CAssetContext, resourcetable) == 16, "offsetof NRadEngine::CAssetContext::resourcetable");
namespace NRadEngine {
class CAssetContextSelect {
public:
    ::NRadEngine::CAssetContext saved;
    CAssetContextSelect(const ::NRadEngine::CAssetContext &);
    ~CAssetContextSelect();
};
}
static_assert(sizeof(::NRadEngine::CAssetContextSelect) == 24, "sizeof NRadEngine::CAssetContextSelect");
static_assert(offsetof(::NRadEngine::CAssetContextSelect, saved) == 0, "offsetof NRadEngine::CAssetContextSelect::saved");
namespace NRadEngine {
inline CAssetContext::CAssetContext(const CAssetContext &src) : archive(src.archive), resourcetable(src.resourcetable) {}
}

#include "engine/libs/threading/cthreadselect.h"
inline NRadEngine::CAssetContext::CAssetContext(::NRadEngine::CArchive *a, ::NRadEngine::CResourceTable *r) : archive(a), resourcetable(r) {}
inline NRadEngine::CAssetContextSelect::~CAssetContextSelect() {
    CThreadSelect<CArchive, 1>::SelectInstance(saved.Archive());
    CThreadSelect<CResourceTable, 1380275011>::SelectInstance(saved.ResourceTable());
}

inline const NRadEngine::CAssetContext &NRadEngine::CAssetContext::operator=(const CAssetContext &src) {
    archive = src.archive;
    resourcetable = src.resourcetable;
    return *this;
}

namespace NRadEngine {
inline CAssetContextSelect::CAssetContextSelect(const CAssetContext &context) : saved() {
    saved = CAssetContext(CThreadSelect<CArchive, 1>::Instance(), CThreadSelect<CResourceTable, 1380275011>::Instance());
    if (context.Valid()) {
        CThreadSelect<CArchive, 1>::SelectInstance(context.Archive());
        CThreadSelect<CResourceTable, 1380275011>::SelectInstance(context.ResourceTable());
    }
}
}

namespace NRadEngine {
inline unsigned int CAssetContext::Valid() const { return archive != 0 && resourcetable != 0; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CAssetContext::CAssetContext() : archive(nullptr), resourcetable(nullptr) {}

inline ::NRadEngine::CArchive * NRadEngine::CAssetContext::Archive() const { return archive; }
inline ::NRadEngine::CResourceTable * NRadEngine::CAssetContext::ResourceTable() const { return resourcetable; }
inline void NRadEngine::CAssetContext::SetArchive(::NRadEngine::CArchive *a0) { archive = a0; }
inline void NRadEngine::CAssetContext::SetResourceTable(::NRadEngine::CResourceTable *a0) { resourcetable = a0; }
