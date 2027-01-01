#pragma once

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CEventNode; }
namespace NRadEngine { namespace NRadGame { struct SR14NetBotCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SPhRegionEventRecord; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetBotCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetBotCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetBotCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetBotCD");
struct NRadEngine::NRadGame::SR14NetBotCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetBotCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14NetBotCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14NetBotCI {
public:
    unsigned short dataidx;
    ::NRadEngine::SPad<2> pad0;
    ::NRadEngine::CPhId catchregion;
    ::NRadEngine::CEventNode * catchregionnode;
    ::NRadEngine::NRadGame::SR14NetUserId passto;
    ::NRadEngine::SPad<4> pad1;
    ::NRadEngine::SCompactPoolHandle hxf;
    ::NRadEngine::SCompactPoolHandle hbody;
    SR14NetBotCI();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetBotCI) == 32, "sizeof NRadEngine::NRadGame::SR14NetBotCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetBotCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, pad0) == 2, "offsetof NRadEngine::NRadGame::SR14NetBotCI::pad0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, catchregion) == 4, "offsetof NRadEngine::NRadGame::SR14NetBotCI::catchregion");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, catchregionnode) == 8, "offsetof NRadEngine::NRadGame::SR14NetBotCI::catchregionnode");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, passto) == 16, "offsetof NRadEngine::NRadGame::SR14NetBotCI::passto");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, pad1) == 20, "offsetof NRadEngine::NRadGame::SR14NetBotCI::pad1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, hxf) == 24, "offsetof NRadEngine::NRadGame::SR14NetBotCI::hxf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetBotCI, hbody) == 28, "offsetof NRadEngine::NRadGame::SR14NetBotCI::hbody");
namespace NRadEngine { namespace NRadGame {
class CR14NetBotCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetBotCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetBotCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTransformCS::MT * xf;
    ::NRadEngine::NRadGame::CR14BodyCS::MT * body;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::C3Vector passvel;
    ::NRadEngine::CPhBody * passbody;
    ::NRadEngine::SPad<4> pad_;
    float updatedt;
    unsigned __int64 updateidt;
protected:
    int InitNetBotCI(::NRadEngine::NRadGame::SR14NetBotCI &, const ::NRadEngine::NRadGame::SR14NetBotCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    unsigned int CatchRegionCB(const ::NRadEngine::SPhRegionEventRecord &);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NetBotCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetBotCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetBotCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14NetBotCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetBotCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetBotCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetBotCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetBotCS *> &);
    ::NRadEngine::NRadGame::CR14NetBotCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetBotCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetBotCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetBotCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetBotCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetBotCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetBotCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetBotCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetBotCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SR14NetBotCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NetBotCD>(*(CTableXT<SR14NetBotCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetBotCD>(*(CTableXT<SR14NetBotCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetBotCD::SProperties> * p) { datatable = p; }
    CR14NetBotCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetBotCS();
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void UpdateBody();
    void UpdateBotBody(unsigned int, unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetBotCS) == 344, "sizeof NRadEngine::NRadGame::CR14NetBotCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetBotCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetBotCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, xf) == 288, "offsetof NRadEngine::NRadGame::CR14NetBotCS::xf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, body) == 296, "offsetof NRadEngine::NRadGame::CR14NetBotCS::body");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, flags) == 304, "offsetof NRadEngine::NRadGame::CR14NetBotCS::flags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, passvel) == 308, "offsetof NRadEngine::NRadGame::CR14NetBotCS::passvel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, passbody) == 320, "offsetof NRadEngine::NRadGame::CR14NetBotCS::passbody");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, pad_) == 328, "offsetof NRadEngine::NRadGame::CR14NetBotCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, updatedt) == 332, "offsetof NRadEngine::NRadGame::CR14NetBotCS::updatedt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetBotCS, updateidt) == 336, "offsetof NRadEngine::NRadGame::CR14NetBotCS::updateidt");
struct NRadEngine::NRadGame::CR14NetBotCS::MT : public ::NRadEngine::NRadGame::CR14NetBotCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetBotCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14NetBotCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {

inline CR14NetBotCS::CR14NetBotCS(const ::NRadEngine::CComponentSystemInit & init)
    : CComponentSystem(init)
    , datatable(0)
    , components()
    , flags(0)
    , passvel(0.0f)
    , pad_(0)
{
}

}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetBotCD::SProperties::SProperties() {}
inline NRadEngine::NRadGame::SR14NetBotCI::SR14NetBotCI() : dataidx(0xffff), catchregionnode(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetBotCD::SProperties::ComponentType() { return RAD_SYM("R14NetBot"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetBotCS::~CR14NetBotCS() {}
}}
