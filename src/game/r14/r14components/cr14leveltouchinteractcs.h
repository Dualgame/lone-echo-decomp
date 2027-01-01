#pragma once

#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/cmutex.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SR14LevelTouchInteractCI; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { namespace NRadGame { struct SR14TouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14LevelTouchInteractCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame { struct SPlayerState; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { namespace NRadGame {
struct SR14LevelTouchInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LevelTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14LevelTouchInteractCD");
struct NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties");
namespace NRadEngine { namespace NRadGame {
struct SR14LevelTouchInteractCI {
    SR14LevelTouchInteractCI();
    unsigned __int64 frameage;
    ::NRadEngine::CPhTarget bodytarget;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LevelTouchInteractCI) == 32, "sizeof NRadEngine::NRadGame::SR14LevelTouchInteractCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LevelTouchInteractCI, frameage) == 0, "offsetof NRadEngine::NRadGame::SR14LevelTouchInteractCI::frameage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LevelTouchInteractCI, bodytarget) == 8, "offsetof NRadEngine::NRadGame::SR14LevelTouchInteractCI::bodytarget");
namespace NRadEngine { namespace NRadGame {
class CR14LevelTouchInteractCS : public ::NRadEngine::NRadGame::CR14TouchInteractCS {
public:
    struct MT;
    ::NRadEngine::CMutex mtlock;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::NRadGame::SR14LevelTouchInteractCI> levelinteractcomps;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties> * datatable;
protected:
    int InitR14TouchInteractCI(::NRadEngine::NRadGame::SR14TouchInteractCI &, const ::NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::NRadGame::CR14TouchInteractCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14LevelTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14LevelTouchInteractCS::Category_() && type == ::NRadEngine::NRadGame::CR14LevelTouchInteractCS::Identity_())
            return 1;
        return ::NRadEngine::NRadGame::CR14TouchInteractCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CR14TouchInteractCS::Category_(); identity = CR14TouchInteractCS::Identity_(); } else CR14TouchInteractCS::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14LevelTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LevelTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14LevelTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14LevelTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14LevelTouchInteractCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14LevelTouchInteractCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14LevelTouchInteractCD>(*(CTableXT<SR14LevelTouchInteractCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14LevelTouchInteractCD>(*(CTableXT<SR14LevelTouchInteractCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties> * p) { datatable = p; }
    CR14LevelTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    ::NRadEngine::SCompactPoolHandle GetFreeHoldable(::NRadEngine::CPhBody *);
    virtual int Initialize();
    virtual int Shutdown();
    virtual void UpdateBeforePhysics(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::NRadGame::SPlayerState &);
    void UpdateEndOfFrameLevelInteracts();
    virtual ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ LocalTransform(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CPhTarget PhTarget(::NRadEngine::SCompactPoolHandle) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelTouchInteractCS) == 520, "sizeof NRadEngine::NRadGame::CR14LevelTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LevelTouchInteractCS, mtlock) == 464, "offsetof NRadEngine::NRadGame::CR14LevelTouchInteractCS::mtlock");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LevelTouchInteractCS, levelinteractcomps) == 472, "offsetof NRadEngine::NRadGame::CR14LevelTouchInteractCS::levelinteractcomps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LevelTouchInteractCS, datatable) == 512, "offsetof NRadEngine::NRadGame::CR14LevelTouchInteractCS::datatable");
struct NRadEngine::NRadGame::CR14LevelTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14LevelTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14LevelTouchInteractCS::MT) == 520, "sizeof NRadEngine::NRadGame::CR14LevelTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
inline CR14LevelTouchInteractCS *CR14LevelTouchInteractCS::GetST() { return GetSTInternal<CR14LevelTouchInteractCS>(); }
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties::SProperties() {}
inline NRadEngine::NRadGame::SR14LevelTouchInteractCI::SR14LevelTouchInteractCI() : frameage(0xffffffffffffffff) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14LevelTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14LevelTouchInteract"); }
