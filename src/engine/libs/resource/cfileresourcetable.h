#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CResource; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CFileResourceData; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine {
class CFileResourceData {
public:
    ::NRadEngine::CResource * resource;
    ::NRadEngine::CMemBlockA<16> data[2];
    ::NRadEngine::CAllocator * memspace;
    CFileResourceData();
};
}
static_assert(sizeof(::NRadEngine::CFileResourceData) == 64, "sizeof NRadEngine::CFileResourceData");
static_assert(offsetof(::NRadEngine::CFileResourceData, resource) == 0, "offsetof NRadEngine::CFileResourceData::resource");
static_assert(offsetof(::NRadEngine::CFileResourceData, data) == 8, "offsetof NRadEngine::CFileResourceData::data");
static_assert(offsetof(::NRadEngine::CFileResourceData, memspace) == 56, "offsetof NRadEngine::CFileResourceData::memspace");
namespace NRadEngine {
class CFileResourceTable : public ::NRadEngine::CResourceTable {
public:
    ::NRadEngine::CMap<::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64>,::NRadEngine::CFileResourceData *> resources;
    ::NRadEngine::CSpinLockPtr lock;
protected:
    void DestroyFileResource(::NRadEngine::CFileResourceData *);
public:
    CFileResourceTable();
    virtual ~CFileResourceTable();
    virtual unsigned int ResourceExists(const ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> &) const;
    virtual int LoadResource(const ::NRadEngine::CPair<::NRadEngine::CSymbol64,::NRadEngine::CSymbol64> &, const ::NRadEngine::CSymbol64 *, ::NRadEngine::CPresenceInit *, ::NRadEngine::CResource * &);
    virtual void ReleaseResource(::NRadEngine::CResource &);
};
}
static_assert(sizeof(::NRadEngine::CFileResourceTable) == 96, "sizeof NRadEngine::CFileResourceTable");
static_assert(offsetof(::NRadEngine::CFileResourceTable, resources) == 16, "offsetof NRadEngine::CFileResourceTable::resources");
static_assert(offsetof(::NRadEngine::CFileResourceTable, lock) == 80, "offsetof NRadEngine::CFileResourceTable::lock");

inline NRadEngine::CFileResourceData::CFileResourceData() : resource(nullptr), memspace(nullptr) {}
