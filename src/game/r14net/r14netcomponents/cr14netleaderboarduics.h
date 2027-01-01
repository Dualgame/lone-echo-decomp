#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine { namespace NRadGame { struct SR14NetLeaderboardUICI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetLeaderboardUICS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardUICD {
public:
    struct SProperties;
    struct SPlayerCard;
    struct SAwardCard;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD) == 1, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardUICD");
struct NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 cardname;
    ::NRadEngine::CSymbol64 playernameelement;
    ::NRadEngine::CSymbol64 awardnameelement;
    ::NRadEngine::CSymbol64 leveltextelement;
    ::NRadEngine::CSymbol64 levelspriteelement;
    SAwardCard();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(cardname);
        RAD_INSPECT(playernameelement);
        RAD_INSPECT(awardnameelement);
        RAD_INSPECT(leveltextelement);
        RAD_INSPECT(levelspriteelement);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard) == 40, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard, cardname) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard::cardname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard, playernameelement) == 8, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard::playernameelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard, awardnameelement) == 16, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard::awardnameelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard, leveltextelement) == 24, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard::leveltextelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard, levelspriteelement) == 32, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard::levelspriteelement");
struct NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 cardname;
    ::NRadEngine::CSymbol64 playernameelement;
    ::NRadEngine::CSymbol64 rankelement;
    ::NRadEngine::CSymbol64 leveltextelement;
    ::NRadEngine::CSymbol64 levelspriteelement;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> statvalueelements;
    SPlayerCard()
        : cardname(),
          playernameelement(kEmptySymbol),
          rankelement(kEmptySymbol),
          leveltextelement(kEmptySymbol),
          levelspriteelement(kEmptySymbol),
          statvalueelements(CMemParmsT<unsigned __int64>(0, 0x20)) {}
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(cardname);
        RAD_INSPECT(playernameelement);
        RAD_INSPECT(rankelement);
        RAD_INSPECT(leveltextelement);
        RAD_INSPECT(levelspriteelement);
        RAD_INSPECT_TABLE(statvalueelements, "statvalueelements");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard) == 96, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, cardname) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::cardname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, playernameelement) == 8, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::playernameelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, rankelement) == 16, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::rankelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, leveltextelement) == 24, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::leveltextelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, levelspriteelement) == 32, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::levelspriteelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard, statvalueelements) == 40, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard::statvalueelements");
struct NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SAwardCard> awardcards;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SPlayerCard> playercards;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> statheaderelements;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> fixedheaderelements;
    ::NRadEngine::CSymbol64 canvas;
    ::NRadEngine::CSymbol64 nameelement;
    float boardtime;
    float fadetime;
    int numdecimals;
    ::NRadEngine::SPad<4> pad_;
    SProperties() : canvas(::NRadEngine::kEmptySymbol), nameelement(::NRadEngine::kEmptySymbol), boardtime(0.0f), fadetime(0.0f), numdecimals(0) {}
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT_TABLE(awardcards, "awardcards");
        RAD_INSPECT_TABLE(playercards, "playercards");
        RAD_INSPECT_TABLE(statheaderelements, "statheaderelements");
        RAD_INSPECT_TABLE(fixedheaderelements, "fixedheaderelements");
        RAD_INSPECT(canvas);
        RAD_INSPECT(nameelement);
        RAD_INSPECT(boardtime);
        RAD_INSPECT(fadetime);
        RAD_INSPECT(numdecimals);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties) == 288, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, awardcards) == 32, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::awardcards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, playercards) == 88, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::playercards");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, statheaderelements) == 144, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::statheaderelements");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, fixedheaderelements) == 200, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::fixedheaderelements");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, canvas) == 256, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::canvas");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, nameelement) == 264, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::nameelement");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, boardtime) == 272, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::boardtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, fadetime) == 276, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::fadetime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, numdecimals) == 280, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::numdecimals");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties, pad_) == 284, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14NetLeaderboardUICI {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CCanvasUICS> canvas;
    unsigned __int64 dataidx;
    unsigned __int64 lbidx;
    unsigned __int64 entrycount;
    float curtime;
    float fadetime;
    unsigned int fadedir;
    unsigned int showawards;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI) == 56, "sizeof NRadEngine::NRadGame::SR14NetLeaderboardUICI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, canvas) == 0, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::canvas");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, dataidx) == 16, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, lbidx) == 24, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::lbidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, entrycount) == 32, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::entrycount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, curtime) == 40, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::curtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, fadetime) == 44, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::fadetime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, fadedir) == 48, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::fadedir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetLeaderboardUICI, showawards) == 52, "offsetof NRadEngine::NRadGame::SR14NetLeaderboardUICI::showawards");
namespace NRadEngine { namespace NRadGame {
class CR14NetLeaderboardUICS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetLeaderboardUICI,::NRadEngine::SComponentID> components;
protected:
    int InitNetLeaderboardUICI(::NRadEngine::NRadGame::SR14NetLeaderboardUICI &, const ::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void FadeAwards(::NRadEngine::NRadGame::SR14NetLeaderboardUICI &, unsigned int);
    void FadeLeaderboard(::NRadEngine::NRadGame::SR14NetLeaderboardUICI &, unsigned int);
    void DisplayAwards(::NRadEngine::NRadGame::SR14NetLeaderboardUICI &);
    void DisplayLeaderboard(::NRadEngine::NRadGame::SR14NetLeaderboardUICI &);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetLeaderboardUICS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetLeaderboardUICS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetLeaderboardUICS * GetST();
    const ::NRadEngine::NRadGame::CR14NetLeaderboardUICS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetLeaderboardUICS *> &);
    ::NRadEngine::NRadGame::CR14NetLeaderboardUICS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetLeaderboardUICS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetLeaderboardUICD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetLeaderboardUICD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14NetLeaderboardUICD>(*(CTableXT<SR14NetLeaderboardUICD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14NetLeaderboardUICD>(*(CTableXT<SR14NetLeaderboardUICD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties> * p) { datatable = p; }
    CR14NetLeaderboardUICS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetLeaderboardUICS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLeaderboardUICS) == 288, "sizeof NRadEngine::NRadGame::CR14NetLeaderboardUICS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLeaderboardUICS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetLeaderboardUICS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetLeaderboardUICS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetLeaderboardUICS::components");
struct NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT : public ::NRadEngine::NRadGame::CR14NetLeaderboardUICS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14NetLeaderboardUICS::MT");
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {
inline CR14NetLeaderboardUICS::CR14NetLeaderboardUICS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline SR14NetLeaderboardUICD::SAwardCard::SAwardCard() : playernameelement(::NRadEngine::kEmptySymbol), awardnameelement(::NRadEngine::kEmptySymbol), leveltextelement(::NRadEngine::kEmptySymbol), levelspriteelement(::NRadEngine::kEmptySymbol) {}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ccanvasuics.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetLeaderboardUICD::SProperties::ComponentType() { return RAD_SYM("R14NetLeaderboardUI"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetLeaderboardUICS::~CR14NetLeaderboardUICS() {}
}}
