#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SR14TestMirrorCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14TestMirrorCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14TestMirrorCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TestMirrorCD) == 1, "sizeof NRadEngine::NRadGame::SR14TestMirrorCD");
struct NRadEngine::NRadGame::SR14TestMirrorCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 mirroredactor;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties) == 40, "sizeof NRadEngine::NRadGame::SR14TestMirrorCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties, mirroredactor) == 32, "offsetof NRadEngine::NRadGame::SR14TestMirrorCD::SProperties::mirroredactor");
namespace NRadEngine { namespace NRadGame {
struct SR14TestMirrorCI {
public:
    unsigned __int64 dataidx;
    unsigned __int64 nummodels;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CModelCS> hselfmodel[4];
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> hselfanim;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> hselftransf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> hmirroredmodel[4];
    ::NRadEngine::CComponentHandle<::NRadEngine::CAnimationCS> hmirroredanim;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hmirroredtransf;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14TestMirrorCI) == 400, "sizeof NRadEngine::NRadGame::SR14TestMirrorCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, nummodels) == 8, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::nummodels");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hselfmodel) == 16, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hselfmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hselfanim) == 80, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hselfanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hselftransf) == 96, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hselftransf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hmirroredmodel) == 112, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hmirroredmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hmirroredanim) == 304, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hmirroredanim");
static_assert(offsetof(::NRadEngine::NRadGame::SR14TestMirrorCI, hmirroredtransf) == 352, "offsetof NRadEngine::NRadGame::SR14TestMirrorCI::hmirroredtransf");
namespace NRadEngine { namespace NRadGame {
class CR14TestMirrorCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14TestMirrorCI,::NRadEngine::SComponentID> components;
protected:
    int InitTestMirrorCI(::NRadEngine::NRadGame::SR14TestMirrorCI &, const ::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14TestMirrorCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14TestMirrorCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14TestMirrorCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14TestMirrorCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TestMirrorCS::MT *> &);
    ::NRadEngine::NRadGame::CR14TestMirrorCS * GetST();
    const ::NRadEngine::NRadGame::CR14TestMirrorCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14TestMirrorCS *> &);
    ::NRadEngine::NRadGame::CR14TestMirrorCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14TestMirrorCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14TestMirrorCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14TestMirrorCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *, ::NRadEngine::SActor, ::NRadEngine::SComponentID) const;
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14TestMirrorCD>(*(CTableXT<SR14TestMirrorCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14TestMirrorCD::SProperties> * p) { datatable = p; }
    CR14TestMirrorCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14TestMirrorCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14TestMirrorCS) == 288, "sizeof NRadEngine::NRadGame::CR14TestMirrorCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TestMirrorCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14TestMirrorCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14TestMirrorCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14TestMirrorCS::components");
struct NRadEngine::NRadGame::CR14TestMirrorCS::MT : public ::NRadEngine::NRadGame::CR14TestMirrorCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14TestMirrorCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14TestMirrorCS::MT");
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14TestMirrorCD::SProperties::SProperties() {}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14TestMirrorCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(mirroredactor);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/canimationcs.h"
#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14TestMirrorCD::SProperties::ComponentType() { return RAD_SYM("R14TestMirror"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
