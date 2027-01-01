#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CResourceInstance; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine {
class CComponentResourceLoadCallbacks {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,int(__cdecl *)(::NRadEngine::CAllocator &,::NRadEngine::CTable<::NRadEngine::CResourceInstance *> &,::NRadEngine::CSymbol64,::NRadEngine::CComponentSystem *)> map;
    CComponentResourceLoadCallbacks();
    ~CComponentResourceLoadCallbacks();
    void Reset();
    int (* ResourceLoadCallback(::NRadEngine::CSymbol64) const)(::NRadEngine::CAllocator &, ::NRadEngine::CTable<::NRadEngine::CResourceInstance *> &, ::NRadEngine::CSymbol64, ::NRadEngine::CComponentSystem *);
    int Register(::NRadEngine::CSymbol64, int (* const &)(::NRadEngine::CAllocator &, ::NRadEngine::CTable<::NRadEngine::CResourceInstance *> &, ::NRadEngine::CSymbol64, ::NRadEngine::CComponentSystem *));
    void Unregister(::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CComponentResourceLoadCallbacks) == 64, "sizeof NRadEngine::CComponentResourceLoadCallbacks");
static_assert(offsetof(::NRadEngine::CComponentResourceLoadCallbacks, map) == 0, "offsetof NRadEngine::CComponentResourceLoadCallbacks::map");
namespace NRadEngine {
template <class CRI, class CS> int LoadResource(CAllocator &, CTable<CResourceInstance *> &, CSymbol64, CComponentSystem *);
}
inline NRadEngine::CComponentResourceLoadCallbacks::~CComponentResourceLoadCallbacks() {}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
namespace NRadEngine {
inline int (*CComponentResourceLoadCallbacks::ResourceLoadCallback(CSymbol64 type) const)(CAllocator &, CTable<CResourceInstance *> &, CSymbol64, CComponentSystem *)
{
    unsigned __int64 index;
    return map.FindKey(type, index) ? map.GetValue(index) : 0;
}
}

#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/cerrmsg.h"
namespace NRadEngine {
inline int CComponentResourceLoadCallbacks::Register(CSymbol64 type, int (*const &callback)(CAllocator &, CTable<CResourceInstance *> &, CSymbol64, CComponentSystem *)) {
    unsigned __int64 index;
    if (map.FindKey(type, index))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\components/ccomponentresourceloadcallbacks.h", 0xa7, RAD_SYM("RAD:CODE ERROR"),
                                          "%s component resource load callback is already registered", type.String());
    map.AddKeyAtIndex(type, callback, index);
    return 0;
}
}

namespace NRadEngine {
inline CComponentResourceLoadCallbacks::CComponentResourceLoadCallbacks() {}
}

#include <new>
namespace NRadEngine {
template <class CD, __int64 N> class CComponentResource;
template <class CRI, class CS, __int64 Layout> struct SComponentResourceLoadDataSetter {
    SComponentResourceLoadDataSetter(CS *compsys, CRI *instance) { compsys->SetData(instance->Resource()->DataPtr()); }
};
template <class CRI, class CS> struct SComponentResourceLoadDataSetter<CRI, CS, 2> {
    SComponentResourceLoadDataSetter(CS *compsys, CRI *instance) {
        compsys->SetData(&instance->Resource()->Data().resource);
        compsys->SetProperties(&instance->Resource()->Data().properties);
    }
};
template <class CRI, class CS, class CD, __int64 Layout> void SetComponentData(CS *compsys, CRI *instance, const CComponentResource<CD, Layout> *) {
    SComponentResourceLoadDataSetter<CRI, CS, Layout> setter(compsys, instance);
}
template <class CRI, class CS> int LoadResource(CAllocator &alloc, CTable<CResourceInstance *> &instances, CSymbol64 resourcename, CComponentSystem *basecompsys) {
    CS *compsys = static_cast<CS *>(basecompsys);
    CRI *instance = RAD_NEW_IN_(alloc, CRI)();
    RAD_RETURN_ON_ERROR(instance->LoadAndInit(resourcename, 0));
    instances.Grow(instance);
    const SActorData::SResource &actordata = compsys->GameSpaceMT()->ActorData();
    RAD_RETURN_ON_ERROR(instance->Resource()->BakeActorIDs(actordata));
    SetComponentData(compsys, instance, instance->Resource());
    return 0;
}
}
