#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14net/r14netgame/sr14netuserid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14NetVoipReceiverCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CSpinLock; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserVoipEvent; }}
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14NetVoipReceiverCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { struct SR14NetUserId; }}
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipReceiverCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipReceiverCD) == 1, "sizeof NRadEngine::NRadGame::SR14NetVoipReceiverCD");
struct NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14NetVoipReceiverCI {
public:
    unsigned short dataidx;
    unsigned short voipframe : 10;
    unsigned short unused : 6;
    ::NRadEngine::SCompactPoolHandle hsound;
    unsigned short voipfpmsg;
    ::NRadEngine::SPad<2> pad;
    ::NRadEngine::NRadGame::SR14NetUserId userid;
    ::NRadEngine::SSoundHandle * voipsound;
    short *voipbuffer;
    unsigned short voipreadidx;
    unsigned short voipwriteidx;
    float voipframetimeoutms;
    float voiplastrcvdtime;
    ::NRadEngine::SPad<4> align;
    unsigned short VoipReadIndex() const;
    unsigned short VoipWriteIndex() const;
    unsigned short VoipBufferUsed() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI) == 48, "sizeof NRadEngine::NRadGame::SR14NetVoipReceiverCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, hsound) == 4, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::hsound");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipfpmsg) == 8, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipfpmsg");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, pad) == 10, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, userid) == 12, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::userid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipsound) == 16, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipsound");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipbuffer) == 24, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipbuffer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipreadidx) == 32, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipreadidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipwriteidx) == 34, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipwriteidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voipframetimeoutms) == 36, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voipframetimeoutms");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, voiplastrcvdtime) == 40, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::voiplastrcvdtime");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetVoipReceiverCI, align) == 44, "offsetof NRadEngine::NRadGame::SR14NetVoipReceiverCI::align");
namespace NRadEngine { namespace NRadGame {
class CR14NetVoipReceiverCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SVoipIncomingInfo {
    public:
        ::NRadEngine::SCompactPoolHandle hcomp;
        unsigned short frame : 10;
        unsigned short unused : 6;
        ::NRadEngine::SPad<2> pad;
        unsigned int size;
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14NetVoipReceiverCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSoundCS::MT * sound;
    unsigned short voipfps;
    unsigned short voipmspf;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CSpinLock * * voiplocks;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > voipincoming;
    ::NRadEngine::CTable<char> voipdata;
protected:
    int InitCI(::NRadEngine::NRadGame::SR14NetVoipReceiverCI &, const ::NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void UserVoipCB(const ::NRadEngine::SMsg<::NRadEngine::NRadGame::SR14NetUserVoipEvent> &);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    void ReceiveVoip(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SR14NetUserVoipEvent &, const void *, unsigned int);
    unsigned __int64 VoipInput(void *, unsigned __int64, unsigned __int64);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14NetVoipReceiverCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14NetVoipReceiverCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    ::NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT * GetMT();
    const ::NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT *> &);
    ::NRadEngine::NRadGame::CR14NetVoipReceiverCS * GetST();
    const ::NRadEngine::NRadGame::CR14NetVoipReceiverCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14NetVoipReceiverCS *> &);
    ::NRadEngine::NRadGame::CR14NetVoipReceiverCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14NetVoipReceiverCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14NetVoipReceiverCD::SProperties> *>(data_); }
    static void *CreateDataS();
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::CreateData(); }
    static void DestroyDataS(void *);
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::DestroyData; }
    static void *CloneDataS(void *);
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::CloneData; }
    static int SaveLoadDataS(void *, ::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14NetVoipReceiverCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SR14NetVoipReceiverCD>(*(CTableXT<SR14NetVoipReceiverCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14NetVoipReceiverCD>(*(CTableXT<SR14NetVoipReceiverCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties> * p) { datatable = p; }
    CR14NetVoipReceiverCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14NetVoipReceiverCS();
    void Connect(::NRadEngine::SActor, ::NRadEngine::NRadGame::SR14NetUserId);
    void Disconnect(::NRadEngine::SActor);
    virtual int Initialize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    void UpdateDecode();
    void UpdateDecodeInstance(unsigned int, unsigned int);
    void UpdateCleanup();
    ::NRadEngine::NRadGame::SR14NetUserId UserId(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS) == 496, "sizeof NRadEngine::NRadGame::CR14NetVoipReceiverCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, sound) == 288, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::sound");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, voipfps) == 296, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::voipfps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, voipmspf) == 298, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::voipmspf");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, pad_) == 300, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, voiplocks) == 304, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::voiplocks");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, voipincoming) == 312, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::voipincoming");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS, voipdata) == 440, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::voipdata");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo) == 12, "sizeof NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo, hcomp) == 0, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo, pad) == 6, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo, size) == 8, "offsetof NRadEngine::NRadGame::CR14NetVoipReceiverCS::SVoipIncomingInfo::size");
struct NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT : public ::NRadEngine::NRadGame::CR14NetVoipReceiverCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT) == 496, "sizeof NRadEngine::NRadGame::CR14NetVoipReceiverCS::MT");

inline unsigned short NRadEngine::NRadGame::SR14NetVoipReceiverCI::VoipReadIndex() const { return voipreadidx & 0x1fff; }
inline unsigned short NRadEngine::NRadGame::SR14NetVoipReceiverCI::VoipWriteIndex() const { return voipwriteidx & 0x1fff; }
inline unsigned short NRadEngine::NRadGame::SR14NetVoipReceiverCI::VoipBufferUsed() const { RAD_ASSERT(voipwriteidx - voipreadidx <= eVoipMaxSamples); return voipwriteidx - voipreadidx; }

#include "game/r14net/r14netcomponents/cr14netvoipreceivercs.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetVoipReceiverCS::CR14NetVoipReceiverCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(0), sound(0), pad_(0), voipincoming(0), voipdata(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) {}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14NetVoipReceiverCD::SProperties::ComponentType() { return RAD_SYM("R14NetVoipReceiver"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14NetVoipReceiverCS::~CR14NetVoipReceiverCS() {}
}}
