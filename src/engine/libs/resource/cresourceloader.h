#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/cfixedstring.h"
#include "containers/cpair.h"
#include "essentials/csymbol64.h"
#include "engine/libs/error/cerrmsg.h"
#include "threading/cspinlockptr.h"
#include "engine/libs/resource/cresource.h"

namespace NRadEngine {

class CAssetID;
class CResource;
class CPresenceInit;
class CGTextureResourceInit;

class CResourceLoader {
public:
    CSpinLockPtr mtlock;
    unsigned int (*resourcepathcb)(CAssetID, CFixedStringT<512> &);
protected:
    int LoadResource(CResource *&, const CPair<CSymbol64, CSymbol64> &, const CSymbol64 *, CPresenceInit *, unsigned __int64);
public:
    CResourceLoader();
    ~CResourceLoader();
    int Initialize();
    int Shutdown();
    int Unload(CResource &);
    int GetPathForResource(CSymbol64, CSymbol64, CFixedStringT<512> &) const;
    void SetResourcePathCB(unsigned int (*)(CAssetID, CFixedStringT<512> &));
    template <class T> static int AssetTypes(CSymbol64 types[kNumAssetSubTypes]);
    template <class T> int Load(T *&, CSymbol64, typename T::TInit *);
};

}
static_assert(sizeof(::NRadEngine::CResourceLoader) == 24, "sizeof NRadEngine::CResourceLoader");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine {
inline CResourceLoader::CResourceLoader() : mtlock(CMemoryContext::Current()), resourcepathcb(nullptr) {}
inline CResourceLoader::~CResourceLoader() { RAD_ASSERT(assettable == 0);}
}
namespace NRadEngine {
template <class T> int CResourceLoader::AssetTypes(CSymbol64 types[kNumAssetSubTypes])
{
    for (unsigned int i = 0; i < kNumAssetSubTypes; ++i)
        types[i] = T::AssetType_((EAssetSubType)i);
    if (types[ePrimarySubType] == kEmptySymbol)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\resource/cresourceloader.h", 131, RAD_SYM("RAD:CODE ERROR"),
                                          "Invalid primary asset type for resource class %s", T::Identity_().String());
    return 0;
}
}

#include "engine/libs/containers/cpair.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
template <class T> int CResourceLoader::Load(T *&res, CSymbol64 name, typename T::TInit *init)
{
    CSymbol64 assettypes[kNumAssetSubTypes];
    RAD_RETURN_ON_ERROR(AssetTypes<T>(assettypes));
    CPair<CSymbol64, CSymbol64> id(T::Identity_(), name);
    CResource *resource;
    int err = LoadResource(resource, id, assettypes, init, T::Version_());
    res = prcast_<T>(resource);
    return err;
}
}
