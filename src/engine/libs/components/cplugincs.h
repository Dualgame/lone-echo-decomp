#pragma once

#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SCommonBone; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { struct SPluginCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CPluginCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SPluginCD : public ::NRadEngine::SncaComponentData {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SPluginCD) == 1, "sizeof NRadEngine::SPluginCD");
struct NRadEngine::SPluginCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SModelCD::SProperties model;
    ::NRadEngine::SAnimationCD::SProperties animation;
    ::NRadEngine::SAnimIdData ikanimid;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> commonbones;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> commonrootbones;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> commonblenders;
    ::NRadEngine::CSymbol64 attachjoint;
    SProperties() : attachjoint(::NRadEngine::CSymbol64((__int64)-1)) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(model);
        RAD_INSPECT(animation);
        RAD_INSPECT(ikanimid);
        RAD_INSPECT_TABLE(commonbones, "commonbones");
        RAD_INSPECT_TABLE(commonrootbones, "commonrootbones");
        RAD_INSPECT_TABLE(commonblenders, "commonblenders");
        RAD_INSPECT(attachjoint);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SPluginCD::SProperties) == 552, "sizeof NRadEngine::SPluginCD::SProperties");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, model) == 32, "offsetof NRadEngine::SPluginCD::SProperties::model");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, animation) == 208, "offsetof NRadEngine::SPluginCD::SProperties::animation");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, ikanimid) == 360, "offsetof NRadEngine::SPluginCD::SProperties::ikanimid");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, commonbones) == 376, "offsetof NRadEngine::SPluginCD::SProperties::commonbones");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, commonrootbones) == 432, "offsetof NRadEngine::SPluginCD::SProperties::commonrootbones");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, commonblenders) == 488, "offsetof NRadEngine::SPluginCD::SProperties::commonblenders");
static_assert(offsetof(::NRadEngine::SPluginCD::SProperties, attachjoint) == 544, "offsetof NRadEngine::SPluginCD::SProperties::attachjoint");
namespace NRadEngine {
struct SCommonBone {
public:
    unsigned int parentidx;
    unsigned int pluginidx;
    SCommonBone();
    SCommonBone(unsigned int, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SCommonBone) == 8, "sizeof NRadEngine::SCommonBone");
static_assert(offsetof(::NRadEngine::SCommonBone, parentidx) == 0, "offsetof NRadEngine::SCommonBone::parentidx");
static_assert(offsetof(::NRadEngine::SCommonBone, pluginidx) == 4, "offsetof NRadEngine::SCommonBone::pluginidx");
namespace NRadEngine {
struct SPluginCI {
public:
    ::NRadEngine::CSimpleTable<::NRadEngine::SCommonBone> commonbones;
    ::NRadEngine::CSimpleTable<::NRadEngine::SCommonBone> commonrootbones;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> parentanim;
    ::NRadEngine::SCompactPoolHandle pluginmodel;
    ::NRadEngine::SCompactPoolHandle pluginanim;
    ::NRadEngine::SCompactPoolHandle parentmodel;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SPluginCI) == 96, "sizeof NRadEngine::SPluginCI");
static_assert(offsetof(::NRadEngine::SPluginCI, commonbones) == 0, "offsetof NRadEngine::SPluginCI::commonbones");
static_assert(offsetof(::NRadEngine::SPluginCI, commonrootbones) == 32, "offsetof NRadEngine::SPluginCI::commonrootbones");
static_assert(offsetof(::NRadEngine::SPluginCI, parentanim) == 64, "offsetof NRadEngine::SPluginCI::parentanim");
static_assert(offsetof(::NRadEngine::SPluginCI, pluginmodel) == 80, "offsetof NRadEngine::SPluginCI::pluginmodel");
static_assert(offsetof(::NRadEngine::SPluginCI, pluginanim) == 84, "offsetof NRadEngine::SPluginCI::pluginanim");
static_assert(offsetof(::NRadEngine::SPluginCI, parentmodel) == 88, "offsetof NRadEngine::SPluginCI::parentmodel");
static_assert(offsetof(::NRadEngine::SPluginCI, pad_) == 92, "offsetof NRadEngine::SPluginCI::pad_");
namespace NRadEngine {
class CPluginCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SPluginCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SPluginCI,::NRadEngine::SComponentID> components;
protected:
    int InitPluginCI(::NRadEngine::SPluginCI &, const ::NRadEngine::SPluginCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SPluginCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CPluginCS::Category_() && a1 == ::NRadEngine::CPluginCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::CPluginCS::MT * GetMT();
    const ::NRadEngine::CPluginCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CPluginCS::MT *> &);
    ::NRadEngine::CPluginCS * GetST();
    const ::NRadEngine::CPluginCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CPluginCS *> &);
    ::NRadEngine::CPluginCS * UnsafeGetST();
    const ::NRadEngine::CPluginCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SPluginCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SPluginCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SPluginCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SPluginCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SPluginCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SPluginCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SPluginCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SPluginCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SPluginCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SPluginCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SPluginCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SPluginCD>(*(CTableXT<SPluginCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SPluginCD>(*(CTableXT<SPluginCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SPluginCD::SProperties> *a0) { datatable = a0; }
    CPluginCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CPluginCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}
static_assert(sizeof(::NRadEngine::CPluginCS) == 288, "sizeof NRadEngine::CPluginCS");
static_assert(offsetof(::NRadEngine::CPluginCS, datatable) == 168, "offsetof NRadEngine::CPluginCS::datatable");
static_assert(offsetof(::NRadEngine::CPluginCS, components) == 176, "offsetof NRadEngine::CPluginCS::components");
struct NRadEngine::CPluginCS::MT : public ::NRadEngine::CPluginCS {
public:
};
static_assert(sizeof(::NRadEngine::CPluginCS::MT) == 288, "sizeof NRadEngine::CPluginCS::MT");
namespace NRadEngine {
}

namespace NRadEngine {
inline CPluginCS::CPluginCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CPluginCS::~CPluginCS() {}
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SPluginCD::SProperties::ComponentType() { return RAD_SYM("Plugin"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
