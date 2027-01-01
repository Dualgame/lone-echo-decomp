#pragma once

#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14TouchInteractCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14StaticArtTouchInteractCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14StaticArtTouchInteractCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD) == 1, "sizeof NRadEngine::NRadGame::SR14StaticArtTouchInteractCD");
struct NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties) == 32, "sizeof NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties");
namespace NRadEngine { namespace NRadGame {
class CR14StaticArtTouchInteractCS : public ::NRadEngine::NRadGame::CR14TouchInteractCS {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties> * datatable;
protected:
    virtual void EnableIntegration(::NRadEngine::SCompactPoolHandle, unsigned int);
    int InitR14TouchInteractCI(::NRadEngine::NRadGame::SR14TouchInteractCI &, const ::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::NRadGame::CR14TouchInteractCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14StaticArtTouchInteractCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::Category_() && type == ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::Identity_())
            return 1;
        return ::NRadEngine::NRadGame::CR14TouchInteractCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::MT *> &);
    ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS * GetST();
    const ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS *> &);
    ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14StaticArtTouchInteractCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14StaticArtTouchInteractCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14StaticArtTouchInteractCD>(*(CTableXT<SR14StaticArtTouchInteractCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14StaticArtTouchInteractCD>(*(CTableXT<SR14StaticArtTouchInteractCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties> * p) { datatable = p; }
    CR14StaticArtTouchInteractCS(const ::NRadEngine::CComponentSystemInit &);
    virtual unsigned int CanPlayerMoveObject(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CPhTarget PhTarget(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ ComputeLevelToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ LocalTransform(::NRadEngine::SCompactPoolHandle) const;
    virtual ::NRadEngine::CTransfQ TransformWorldImmediate(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::SCompactPoolHandle GetFreeHoldable() const;
    virtual int Initialize();
    virtual int Shutdown();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS) == 472, "sizeof NRadEngine::NRadGame::CR14StaticArtTouchInteractCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS, datatable) == 464, "offsetof NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::datatable");
struct NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::MT : public ::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::MT) == 472, "sizeof NRadEngine::NRadGame::CR14StaticArtTouchInteractCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14StaticArtTouchInteractCD::SProperties::ComponentType() { return RAD_SYM("R14StaticArtTouchInteract"); }
