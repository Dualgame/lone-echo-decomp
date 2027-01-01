#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/cflags.h"
#include "essentials/csymbol64.h"
#include "error/errormacros.h"

namespace NRadEngine {

class CResource;
class CPresenceInit;

class CResourceInstance {
public:
    CResource *resource;
    CFlagsT<unsigned int, 1> flags;
    unsigned int pad;
protected:
    int UnloadResource();
    template <class T> int LoadResource(CSymbol64, typename T::TInit *);
public:
    CResourceInstance();
    virtual ~CResourceInstance() { RAD_ASSERT(resource == 0);}
    virtual int Load(CSymbol64, unsigned int) = 0;
    virtual int Unload(unsigned int) = 0;
    virtual int Initialize() = 0;
    virtual int Shutdown() = 0;
    int LoadAndInit(CSymbol64, unsigned int);
    int UnloadAndShutdown();
    CSymbol64 AssetID() const;
    unsigned int Loaded() const { return flags.True(1); }
    unsigned int Initialized() const;
    unsigned int LoadedAndInitialized() const { return flags.True(1 | 2); }
};

template <class T> class CResourceInstanceT : public CResourceInstance {
public:
    virtual int Load(CSymbol64 assetid, unsigned int recursiveload) {
        RAD_RETURN_ON_ERROR(LoadResource<T>(assetid, nullptr));
        RAD_RETURN_ON_ERROR(CResourceInstance::Load(assetid, recursiveload));
        return 0;
    }
    virtual int Unload(unsigned int recursiveunload) {
        return CResourceInstance::Unload(recursiveunload);
    }
    virtual int Initialize() {
        return CResourceInstance::Initialize();
    }
    virtual int Shutdown() {
        return CResourceInstance::Shutdown();
    }
    const T *Resource() const { return prcast_<const T>(resource); }
    T *Resource() { return prcast_<T>(resource); }
    const T *operator->() const {
        const T *res = Resource();
        RAD_ASSERT(res != 0);
        return res;
    }
    T *operator->() {
        T *res = Resource();
        RAD_ASSERT(res != 0);
        return res;
    }
    void TransferTo(CResourceInstanceT<T> &other) {
        other.resource = resource;
        other.flags = flags;
        resource = 0;
        flags = 0;
    }
};

}
static_assert(sizeof(::NRadEngine::CResourceInstance) == 24, "sizeof NRadEngine::CResourceInstance");
static_assert(offsetof(::NRadEngine::CResourceInstance, resource) == 8, "offsetof NRadEngine::CResourceInstance::resource");
static_assert(offsetof(::NRadEngine::CResourceInstance, flags) == 16, "offsetof NRadEngine::CResourceInstance::flags");
namespace NRadEngine {
inline CResourceInstance::CResourceInstance() : resource(0), flags(0), pad(0) {}
}
namespace NRadEngine {
inline unsigned int CResourceInstance::Initialized() const { return flags.True(2); }
}

#include "engine/libs/resource/cresource.h"
inline NRadEngine::CSymbol64 NRadEngine::CResourceInstance::AssetID() const { RAD_ASSERT(resource != 0); return resource->GetID().second; }

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/resource/cresourceloader.h"
namespace NRadEngine {
template <class T> int CResourceInstance::LoadResource(CSymbol64 assetid, typename T::TInit *init)
{
    CGlobal<CResourceLoader> loader(nullptr);
    T *res = nullptr;
    RAD_RETURN_ON_ERROR(loader->Load(res, assetid, init));
    resource = res;
    return 0;
}
}
