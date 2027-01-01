#pragma once

#include "engine/libs/components/ceventcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/game/clevelloadset.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CLevelLoadSet; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CLevelLoadEventCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine {
struct SLevelLoadEventCD {
public:
    struct SResource;
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SLevelLoadEventCD) == 1, "sizeof NRadEngine::SLevelLoadEventCD");
struct NRadEngine::SLevelLoadEventCD::SProperties : public ::NRadEngine::SEventCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CLevelLoadSet levels;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SLevelLoadEventCD::SProperties) == 1192, "sizeof NRadEngine::SLevelLoadEventCD::SProperties");
static_assert(offsetof(::NRadEngine::SLevelLoadEventCD::SProperties, levels) == 160, "offsetof NRadEngine::SLevelLoadEventCD::SProperties::levels");
struct NRadEngine::SLevelLoadEventCD::SResource : public ::NRadEngine::SEventCD::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CLevelLoadSet> levels;
    int Grow(const ::NRadEngine::SLevelLoadEventCD::SProperties &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SEventCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(levels, "levels");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SLevelLoadEventCD::SResource) == 208, "sizeof NRadEngine::SLevelLoadEventCD::SResource");
static_assert(offsetof(::NRadEngine::SLevelLoadEventCD::SResource, levels) == 152, "offsetof NRadEngine::SLevelLoadEventCD::SResource::levels");
namespace NRadEngine {
class CLevelLoadEventCS : public ::NRadEngine::CEventCS {
public:
    struct MT;
    const ::NRadEngine::SLevelLoadEventCD::SResource * levelloaddata;
    const ::NRadEngine::CTableXT<::NRadEngine::SLevelLoadEventCD::SProperties> * levelloadproperties;
    ::NRadEngine::SCompactPoolHandle pendingload;
    ::NRadEngine::SPad<4> pad_;
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CEventCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SLevelLoadEventCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CLevelLoadEventCS::Category_() && type == ::NRadEngine::CLevelLoadEventCS::Identity_())
            return 1;
        return ::NRadEngine::CEventCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CLevelLoadEventCS::MT * GetMT();
    const ::NRadEngine::CLevelLoadEventCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CLevelLoadEventCS::MT *> &);
    ::NRadEngine::CLevelLoadEventCS * GetST();
    const ::NRadEngine::CLevelLoadEventCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CLevelLoadEventCS *> &);
    ::NRadEngine::CLevelLoadEventCS * UnsafeGetST();
    const ::NRadEngine::CLevelLoadEventCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CLevelLoadEventCS, SLevelLoadEventCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SLevelLoadEventCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SLevelLoadEventCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SLevelLoadEventCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SLevelLoadEventCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SLevelLoadEventCD>(*(SncaComponentData::SCombinedData<SLevelLoadEventCD> *)dest, destactor, *levelloadproperties, compid);
    }
    void SetData(const SLevelLoadEventCD::SResource *data_) {
        CEventCS::SetData(data_);
        levelloaddata = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SLevelLoadEventCD::SProperties> * p) { levelloadproperties = p; }
    CLevelLoadEventCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CLevelLoadEventCS();
    virtual void OnEnter(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
    void ProcessPendingLoad();
};
}
static_assert(sizeof(::NRadEngine::CLevelLoadEventCS) == 320, "sizeof NRadEngine::CLevelLoadEventCS");
static_assert(offsetof(::NRadEngine::CLevelLoadEventCS, levelloaddata) == 296, "offsetof NRadEngine::CLevelLoadEventCS::levelloaddata");
static_assert(offsetof(::NRadEngine::CLevelLoadEventCS, levelloadproperties) == 304, "offsetof NRadEngine::CLevelLoadEventCS::levelloadproperties");
static_assert(offsetof(::NRadEngine::CLevelLoadEventCS, pendingload) == 312, "offsetof NRadEngine::CLevelLoadEventCS::pendingload");
static_assert(offsetof(::NRadEngine::CLevelLoadEventCS, pad_) == 316, "offsetof NRadEngine::CLevelLoadEventCS::pad_");
struct NRadEngine::CLevelLoadEventCS::MT : public ::NRadEngine::CLevelLoadEventCS {
public:
};
static_assert(sizeof(::NRadEngine::CLevelLoadEventCS::MT) == 320, "sizeof NRadEngine::CLevelLoadEventCS::MT");
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SLevelLoadEventCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SEventCD::SProperties::Inspect(inspector));
    RAD_INSPECT_AS(levels, "Levels");
    return 0;
}
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void SLevelLoadEventCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

#include "engine/libs/components/ceventcs.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline NRadEngine::CLevelLoadEventCS::~CLevelLoadEventCS() {}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline int SLevelLoadEventCD::SResource::Grow(const SProperties &entry) {
    RAD_RETURN_ON_ERROR(SEventCD::SResource::Grow(entry));
    levels.Grow(entry.levels);
    return 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SLevelLoadEventCD::SProperties::ComponentType() { return RAD_SYM("LevelLoadEvent"); }
