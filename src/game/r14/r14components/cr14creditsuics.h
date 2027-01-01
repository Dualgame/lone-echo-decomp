#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { namespace NRadGame { struct SR14CreditsUICI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14CreditsUICS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14CreditsUICD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreditsUICD) == 1, "sizeof NRadEngine::NRadGame::SR14CreditsUICD");
struct NRadEngine::NRadGame::SR14CreditsUICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreditsUICD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14CreditsUICD::SProperties");
typedef ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25;
namespace NRadEngine {
template <> class CFixedQueue<::NRadEngine::CSymbol64,25> {
public:
    ::NRadEngine::CSymbol64 data[25];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const ::NRadEngine::CSymbol64 &);
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::CSymbol64 &);
    void Reset();
    ::NRadEngine::CSymbol64 & GetFirst();
    const ::NRadEngine::CSymbol64 & GetFirst() const;
    ::NRadEngine::CSymbol64 & GetLast();
    const ::NRadEngine::CSymbol64 & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const ::NRadEngine::CSymbol64 & GetEntry(unsigned int) const;
    ::NRadEngine::CSymbol64 & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25) == 216, "sizeof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25, data) == 0, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25, current) == 200, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25, end) == 204, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25, count) == 208, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25, pad) == 212, "offsetof NRadEngine_CFixedQueue_NRadEngine_CSymbol64_25::pad");
namespace NRadEngine { namespace NRadGame {
struct SR14CreditsUICI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::SCompactPoolHandle hself;
    ::NRadEngine::SCompactPoolHandle hcanvas;
    const char * current;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> updatename;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> updatetitle;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> updatecenter;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> freename;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> freetitle;
    ::NRadEngine::CFixedQueue<::NRadEngine::CSymbol64,25> freecenter;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CreditsUICI) == 1320, "sizeof NRadEngine::NRadGame::SR14CreditsUICI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, hself) == 8, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::hself");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, hcanvas) == 12, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::hcanvas");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, current) == 16, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::current");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, updatename) == 24, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::updatename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, updatetitle) == 240, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::updatetitle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, updatecenter) == 456, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::updatecenter");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, freename) == 672, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::freename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, freetitle) == 888, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::freetitle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CreditsUICI, freecenter) == 1104, "offsetof NRadEngine::NRadGame::SR14CreditsUICI::freecenter");
namespace NRadEngine { namespace NRadGame {
class CR14CreditsUICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CreditsUICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14CreditsUICI,::NRadEngine::SComponentID> components;
protected:
    int InitCreditsUICI(::NRadEngine::NRadGame::SR14CreditsUICI &, const ::NRadEngine::NRadGame::SR14CreditsUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14CreditsUICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14CreditsUICS::Category_() && a1 == ::NRadEngine::NRadGame::CR14CreditsUICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14CreditsUICS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14CreditsUICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CreditsUICS::MT *> &);
    ::NRadEngine::NRadGame::CR14CreditsUICS * GetST();
    const ::NRadEngine::NRadGame::CR14CreditsUICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14CreditsUICS *> &);
    ::NRadEngine::NRadGame::CR14CreditsUICS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14CreditsUICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14CreditsUICD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14CreditsUICD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, id))
            return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14CreditsUICD>(*(CTableXT<SR14CreditsUICD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14CreditsUICD>(*(CTableXT<SR14CreditsUICD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14CreditsUICD::SProperties> * p) { datatable = p; }
    CR14CreditsUICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14CreditsUICS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    void Update();
    void EmitCompleted(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_Completed"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreditsUICS) == 288, "sizeof NRadEngine::NRadGame::CR14CreditsUICS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreditsUICS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14CreditsUICS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14CreditsUICS, components) == 176, "offsetof NRadEngine::NRadGame::CR14CreditsUICS::components");
struct NRadEngine::NRadGame::CR14CreditsUICS::MT : public ::NRadEngine::NRadGame::CR14CreditsUICS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14CreditsUICS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14CreditsUICS::MT");
namespace NRadEngine { inline CFixedQueue<CSymbol64, 25>::CFixedQueue() : current(0), end(0), count(0), pad(0) {} }
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14CreditsUICD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14CreditsUICD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}}

namespace NRadEngine {
}

#include "error/errormacros.h"
namespace NRadEngine {
inline unsigned __int64 CFixedQueue<CSymbol64,25>::MaxSize() const { return 25; }
inline unsigned __int64 CFixedQueue<CSymbol64,25>::Used() const { return count; }
inline unsigned int CFixedQueue<CSymbol64,25>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<CSymbol64,25>::Full() const { return count == 25; }
inline CSymbol64 &CFixedQueue<CSymbol64,25>::GetFirst() { RAD_ASSERT(IsEmpty() == false); return data[current]; }
inline unsigned int CFixedQueue<CSymbol64,25>::GetFirstIndex() const { RAD_ASSERT(IsEmpty() == false); return current; }
inline CSymbol64 &CFixedQueue<CSymbol64,25>::GetEntry(unsigned int i) { RAD_ASSERT(i < 25); return data[i]; }
inline unsigned int CFixedQueue<CSymbol64,25>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < 25);
    if (++curridx == 25)
        curridx = 0;
    if (curridx == end)
        return 0xffffffff;
    else
        return curridx;
}
inline void CFixedQueue<CSymbol64,25>::Enqueue(const CSymbol64 &val) {
    RAD_ASSERT_LOG(Full() == false);
    data[end] = val;
    if (++end == 25)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<CSymbol64,25>::Dequeue() {
    if (IsEmpty())
        return 0;
    if (++current == 25)
        current = 0;
    --count;
    return 1;
}
inline unsigned int CFixedQueue<CSymbol64,25>::Dequeue(CSymbol64 &val) {
    if (IsEmpty())
        return 0;
    val = GetFirst();
    if (++current == 25)
        current = 0;
    --count;
    return 1;
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14CreditsUICD::SProperties::ComponentType() { return RAD_SYM("R14CreditsUI"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
