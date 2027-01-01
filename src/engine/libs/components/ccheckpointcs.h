#pragma once

#include "engine/libs/components/ceventcs.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CCheckpointCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine {
struct SCheckpointCD {
public:
    struct SResource;
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SCheckpointCD) == 1, "sizeof NRadEngine::SCheckpointCD");
struct NRadEngine::SCheckpointCD::SProperties : public ::NRadEngine::SEventCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    unsigned int Primary() const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SCheckpointCD::SProperties) == 160, "sizeof NRadEngine::SCheckpointCD::SProperties");
struct NRadEngine::SCheckpointCD::SResource : public ::NRadEngine::SEventCD::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach() {
        CContainerDetachInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 primarycheckpoint;
    SResource();
    int Grow(const SProperties &entry) {
        for (unsigned __int64 i = 0, count = lookuptable.Used(); i < count; ++i) {
            if (lookuptable[i].name == entry.lookup.name)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\components/ccheckpointcs.h", 0x5b, RAD_SYM("RAD:DATA ERROR"),
                                                  "The are multiple checkpoints with the name '%s' present in the same gamespace. Checkpoint names must be unique per gamespace, and may not have duplicates. You may fix this error by renaming one of the duplicate checkpoints.", entry.lookup.name.String());
        }
        if (entry.Primary()) {
            if (primarycheckpoint != kEmptySymbol)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\components/ccheckpointcs.h", 0x65, RAD_SYM("RAD:DATA ERROR"),
                                                  "The are multiple primary checkpoints present in the same gamespace: checkpoint '%s' and '%s'", entry.lookup.name.String(), primarycheckpoint.String());
            primarycheckpoint = entry.lookup.name;
        }
        RAD_RETURN_ON_ERROR(SEventCD::SResource::Grow(entry));
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SEventCD::SResource::Inspect(inspector));
        RAD_INSPECT(primarycheckpoint);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SCheckpointCD::SResource) == 160, "sizeof NRadEngine::SCheckpointCD::SResource");
static_assert(offsetof(::NRadEngine::SCheckpointCD::SResource, primarycheckpoint) == 152, "offsetof NRadEngine::SCheckpointCD::SResource::primarycheckpoint");
namespace NRadEngine {
class CCheckpointCS : public ::NRadEngine::CEventCS {
public:
    struct MT;
    const ::NRadEngine::SCheckpointCD::SResource * checkpointdata;
    const ::NRadEngine::CTableXT<::NRadEngine::SCheckpointCD::SProperties> * checkpointproperties;
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CEventCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SCheckpointCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CCheckpointCS::Category_() && type == ::NRadEngine::CCheckpointCS::Identity_())
            return 1;
        return ::NRadEngine::CEventCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 type) const { return StaticIsA(category, type); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) {
        if (!depth) { category = CEventCS::Category_(); identity = CEventCS::Identity_(); } else CEventCS::StaticParentInfo(category, identity, depth - 1);
    }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CCheckpointCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CCheckpointCS::MT *> &);
    ::NRadEngine::CCheckpointCS * GetST();
    const ::NRadEngine::CCheckpointCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CCheckpointCS *> &);
    ::NRadEngine::CCheckpointCS * UnsafeGetST();
    const ::NRadEngine::CCheckpointCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CCheckpointCS, SCheckpointCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SCheckpointCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CreateDataS(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCheckpointCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SCheckpointCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCheckpointCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCheckpointCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SCheckpointCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCheckpointCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCheckpointCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SCheckpointCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SCheckpointCD>(*(SncaComponentData::SCombinedData<SCheckpointCD> *)dest, destactor, *checkpointproperties, compid);
    }
    void SetData(const SCheckpointCD::SResource *data_) {
        CEventCS::SetData(data_);
        checkpointdata = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SCheckpointCD::SProperties> * p) { checkpointproperties = p; }
    CCheckpointCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CCheckpointCS();
    virtual int Initialize();
    virtual void OnEnter(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SPhRegionEventRecord &);
};
}
static_assert(sizeof(::NRadEngine::CCheckpointCS) == 312, "sizeof NRadEngine::CCheckpointCS");
static_assert(offsetof(::NRadEngine::CCheckpointCS, checkpointdata) == 296, "offsetof NRadEngine::CCheckpointCS::checkpointdata");
static_assert(offsetof(::NRadEngine::CCheckpointCS, checkpointproperties) == 304, "offsetof NRadEngine::CCheckpointCS::checkpointproperties");
struct NRadEngine::CCheckpointCS::MT : public ::NRadEngine::CCheckpointCS {
public:
};
static_assert(sizeof(::NRadEngine::CCheckpointCS::MT) == 312, "sizeof NRadEngine::CCheckpointCS::MT");

namespace NRadEngine { inline SCheckpointCD::SResource::SResource() : SEventCD::SResource(), primarycheckpoint(kEmptySymbol) {} }
namespace NRadEngine {
}
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SCheckpointCD::SProperties::SProperties() {}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SCheckpointCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SEventCD::SProperties::Inspect(inspector));
    RAD_INSPECT_FLAG(flags.flags[0], 0x80u, "Primary");
    return 0;
}
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}

#include "engine/libs/components/ceventcs.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int SCheckpointCD::SProperties::Primary() const { return flags.True(0x80); }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/cerrmsg.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SCheckpointCD::SProperties::ComponentType() { return RAD_SYM("Checkpoint"); }

namespace NRadEngine {
}
