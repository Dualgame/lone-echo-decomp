#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/resource/cresourceinstance.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine {
class CArchiveInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CArchiveResource> {
public:
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    ::NRadEngine::CArchive & Archive();
    const ::NRadEngine::CArchive & Archive() const;
};
}
static_assert(sizeof(::NRadEngine::CArchiveInstance) == 24, "sizeof NRadEngine::CArchiveInstance");
namespace NRadEngine { inline CArchive &CArchiveInstance::Archive() { CArchiveResource *res = Resource(); RAD_ASSERT(res); return res->Archive(); } }
