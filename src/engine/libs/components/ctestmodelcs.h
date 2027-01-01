#pragma once

#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct STestModelCI; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CTestModelCS; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine {
struct STestModelCD {
public:
    struct SResource;
    struct SProperties;
    struct STestData;
};
}
static_assert(sizeof(::NRadEngine::STestModelCD) == 1, "sizeof NRadEngine::STestModelCD");
struct NRadEngine::STestModelCD::STestData {
    static const unsigned __int64 kDataVersion;
    float scale;
    float scalefreq;
    float rotvel;
    ::NRadEngine::SPad<4> pad_;
    STestData();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::STestModelCD::STestData) == 16, "sizeof NRadEngine::STestModelCD::STestData");
static_assert(offsetof(::NRadEngine::STestModelCD::STestData, scale) == 0, "offsetof NRadEngine::STestModelCD::STestData::scale");
static_assert(offsetof(::NRadEngine::STestModelCD::STestData, scalefreq) == 4, "offsetof NRadEngine::STestModelCD::STestData::scalefreq");
static_assert(offsetof(::NRadEngine::STestModelCD::STestData, rotvel) == 8, "offsetof NRadEngine::STestModelCD::STestData::rotvel");
static_assert(offsetof(::NRadEngine::STestModelCD::STestData, pad_) == 12, "offsetof NRadEngine::STestModelCD::STestData::pad_");
struct NRadEngine::STestModelCD::SProperties : public ::NRadEngine::SModelCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::STestModelCD::STestData testdata;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::STestModelCD::SProperties) == 192, "sizeof NRadEngine::STestModelCD::SProperties");
static_assert(offsetof(::NRadEngine::STestModelCD::SProperties, testdata) == 176, "offsetof NRadEngine::STestModelCD::SProperties::testdata");
struct NRadEngine::STestModelCD::SResource : public ::NRadEngine::SModelCD::SResource {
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
    ::NRadEngine::CTableXT<::NRadEngine::STestModelCD::STestData> testtable;
    int Grow(const ::NRadEngine::STestModelCD::SProperties &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SModelCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(testtable, "testtable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::STestModelCD::SResource) == 288, "sizeof NRadEngine::STestModelCD::SResource");
static_assert(offsetof(::NRadEngine::STestModelCD::SResource, testtable) == 232, "offsetof NRadEngine::STestModelCD::SResource::testtable");
namespace NRadEngine {
struct STestModelCI {
public:
    unsigned int scaleenabled;
    unsigned int rotenabled;
    float curscale;
    float currot;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::STestModelCI) == 16, "sizeof NRadEngine::STestModelCI");
static_assert(offsetof(::NRadEngine::STestModelCI, scaleenabled) == 0, "offsetof NRadEngine::STestModelCI::scaleenabled");
static_assert(offsetof(::NRadEngine::STestModelCI, rotenabled) == 4, "offsetof NRadEngine::STestModelCI::rotenabled");
static_assert(offsetof(::NRadEngine::STestModelCI, curscale) == 8, "offsetof NRadEngine::STestModelCI::curscale");
static_assert(offsetof(::NRadEngine::STestModelCI, currot) == 12, "offsetof NRadEngine::STestModelCI::currot");
namespace NRadEngine {
class CTestModelCS : public ::NRadEngine::CModelCS {
public:
    struct MT;
    const ::NRadEngine::STestModelCD::SResource * testdata;
    const ::NRadEngine::CTableXT<::NRadEngine::STestModelCD::SProperties> * testproperties;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::STestModelCI> testcomponents;
protected:
    int InitTestModelCI(::NRadEngine::STestModelCI &, const ::NRadEngine::STestModelCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CModelCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::STestModelCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CTestModelCS::Category_() && type == ::NRadEngine::CTestModelCS::Identity_())
            return 1;
        return ::NRadEngine::CModelCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CModelCS::Category_(); identity = CModelCS::Identity_(); } else CModelCS::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CTestModelCS::MT * GetMT();
    const ::NRadEngine::CTestModelCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CTestModelCS::MT *> &);
    ::NRadEngine::CTestModelCS * GetST();
    const ::NRadEngine::CTestModelCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CTestModelCS *> &);
    ::NRadEngine::CTestModelCS * UnsafeGetST();
    const ::NRadEngine::CTestModelCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CTestModelCS, STestModelCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<STestModelCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<STestModelCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STestModelCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<STestModelCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STestModelCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STestModelCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<STestModelCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STestModelCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STestModelCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<STestModelCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<STestModelCD>(*(SncaComponentData::SCombinedData<STestModelCD> *)dest, destactor, *testproperties, compid);
    }
    void SetData(const STestModelCD::SResource *data_) {
        CModelCS::SetData(data_);
        testdata = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::STestModelCD::SProperties> * p) { testproperties = p; }
    CTestModelCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CTestModelCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    unsigned int ScaleEnabled(::NRadEngine::SCompactPoolHandle) const;
    unsigned int RotationEnabled(::NRadEngine::SCompactPoolHandle) const;
    void SetScaleEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void SetRotationEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetScaleEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
    void DeferredSetRotationEnabled(::NRadEngine::SCompactPoolHandle, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CTestModelCS) == 352, "sizeof NRadEngine::CTestModelCS");
static_assert(offsetof(::NRadEngine::CTestModelCS, testdata) == 296, "offsetof NRadEngine::CTestModelCS::testdata");
static_assert(offsetof(::NRadEngine::CTestModelCS, testproperties) == 304, "offsetof NRadEngine::CTestModelCS::testproperties");
static_assert(offsetof(::NRadEngine::CTestModelCS, testcomponents) == 312, "offsetof NRadEngine::CTestModelCS::testcomponents");
struct NRadEngine::CTestModelCS::MT : public ::NRadEngine::CTestModelCS {
public:
};
static_assert(sizeof(::NRadEngine::CTestModelCS::MT) == 352, "sizeof NRadEngine::CTestModelCS::MT");
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int STestModelCD::STestData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(scale);
    RAD_INSPECT(scalefreq);
    RAD_INSPECT(rotvel);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
inline STestModelCD::STestData::STestData() : scale(1.0f), scalefreq(1.0f), rotvel(0.0f) {}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int STestModelCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SModelCD::SProperties::Inspect(inspector));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, testdata, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
}

#include "engine/libs/components/cmodelcs.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline int STestModelCD::SResource::Grow(const SProperties &entry) {
    RAD_RETURN_ON_ERROR(SModelCD::SResource::Grow(entry));
    testtable.Grow(entry.testdata);
    return 0;
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::STestModelCD::SProperties::ComponentType() { return RAD_SYM("ncaTestModel"); }

inline NRadEngine::STestModelCD::SProperties::SProperties() {}
