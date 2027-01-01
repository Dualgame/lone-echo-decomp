#pragma once
#include "essentials/csymbol64.h"

namespace NRadEngine {

class CAllocator;
class CResource;
struct SResourceLoadContext;
class CPresenceInit;
template <class T0, class T1> class CPair;

class CResourceTable {
public:
    CAllocator *memspace;
protected:
    static CResource *CreateResource(const CPair<CSymbol64, CSymbol64> &, struct SResourceLoadContext &, CPresenceInit *, CResourceTable *);
    static CResource *CreateResource(const CPair<CSymbol64, CSymbol64> &, const char **, const unsigned __int64 *, CPresenceInit *, CResourceTable *);
    static unsigned int CreateResource(const CPair<CSymbol64, CSymbol64> &, SResourceLoadContext &, CResource *, CResourceTable *);
    friend class CArchiveLoader;
    static void DestroyResource(CResource &);
    CResourceTable();
public:
    virtual ~CResourceTable();
    virtual unsigned int ResourceExists(const CPair<CSymbol64, CSymbol64> &) const = 0;
    virtual int LoadResource(const CPair<CSymbol64, CSymbol64> &, const CSymbol64 *, CPresenceInit *, CResource *&) = 0;
    virtual void ReleaseResource(CResource &) = 0;
};

}
static_assert(sizeof(::NRadEngine::CResourceTable) == 16, "sizeof NRadEngine::CResourceTable");
#include <stddef.h>
namespace NRadEngine { class CResourceTable; }
namespace NRadEngine {
class CResourceTableSelect {
public:
    ::NRadEngine::CResourceTable * oldrtable;
    CResourceTableSelect(::NRadEngine::CResourceTable *);
    virtual ~CResourceTableSelect();
};
}
static_assert(sizeof(::NRadEngine::CResourceTableSelect) == 16, "sizeof NRadEngine::CResourceTableSelect");
static_assert(offsetof(::NRadEngine::CResourceTableSelect, oldrtable) == 8, "offsetof NRadEngine::CResourceTableSelect::oldrtable");
namespace NRadEngine {
class CDefaultResourceTableSelect : public ::NRadEngine::CResourceTableSelect {
public:
    CDefaultResourceTableSelect();
};
}
static_assert(sizeof(::NRadEngine::CDefaultResourceTableSelect) == 16, "sizeof NRadEngine::CDefaultResourceTableSelect");
namespace NRadEngine {
}

#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/threading/cthreadselect.h"
namespace NRadEngine {
inline CResourceTableSelect::CResourceTableSelect(CResourceTable *rtable) {
    oldrtable = CThreadSelect<CResourceTable, 1380275011>::Instance();
    CThreadSelect<CResourceTable, 1380275011>::SelectInstance(rtable);
}
inline CResourceTableSelect::~CResourceTableSelect() { CThreadSelect<CResourceTable, 1380275011>::SelectInstance(oldrtable); }
inline CDefaultResourceTableSelect::CDefaultResourceTableSelect() : CResourceTableSelect(CGlobal<CResourceTable, 1380275015>::Instance()) {}
}

#include "engine/libs/essentials/cmemorycontext.h"
inline NRadEngine::CResourceTable::CResourceTable() : memspace(&CMemoryContext::Current()) {}

namespace NRadEngine {
inline CResourceTable::~CResourceTable() {}
}
