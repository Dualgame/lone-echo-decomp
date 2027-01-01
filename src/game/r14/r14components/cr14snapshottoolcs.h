#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "game/r14/r14components/cr14toolabilitycs.h"
#include <stddef.h>
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { struct SToolResourceSet; }}
namespace NRadEngine { namespace NRadGame { class CR14SnapshotToolCS; }}
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { class CR14ScanRenderer; }}
namespace NRadEngine { namespace NRadGame { struct SR14SnapshotToolCI; }}
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { namespace NRadGame {
struct SR14SnapshotToolCD {
public:
    struct SResource;
    struct SProperties;
    struct SRuntimeSnapshotData;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotToolCD) == 1, "sizeof NRadEngine::NRadGame::SR14SnapshotToolCD");
struct NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData {
public:
    float translatespeed;
    float rotationspeed;
    float zoomrate;
    float defaultzoom;
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData) == 16, "sizeof NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData, translatespeed) == 0, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData::translatespeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData, rotationspeed) == 4, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData::rotationspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData, zoomrate) == 8, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData::zoomrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData, defaultzoom) == 12, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData::defaultzoom");
struct NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    ::NRadEngine::CTableXT<::NRadEngine::SInputActionData> inputs;
    float translatespeed;
    float rotationspeed;
    float zoomrate;
    float defaultzoom;
    static const unsigned __int64 kDataVersion;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SProperties::Inspect(inspector));
        RAD_INSPECT_TABLE(inputs, "inputs");
        RAD_INSPECT(translatespeed);
        RAD_INSPECT(rotationspeed);
        RAD_INSPECT(zoomrate);
        RAD_INSPECT(defaultzoom);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties) == 104, "sizeof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties, inputs) == 32, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties, translatespeed) == 88, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::translatespeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties, rotationspeed) == 92, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::rotationspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties, zoomrate) == 96, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::zoomrate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties, defaultzoom) == 100, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::defaultzoom");
struct NRadEngine::NRadGame::SR14SnapshotToolCD::SResource : public ::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource {
    void Setup(const CMemParmsT<unsigned __int64> &parms) {
        CContainerSetupInspector inspector(parms);
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Reset() {
        CContainerResetInspector inspector;
        RAD_CHECK_NOBREAK(Inspect(inspector));
    }
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::CTableXT<::NRadEngine::SInputActionData> > inputtable;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SnapshotToolCD::SRuntimeSnapshotData> snapshotdatatable;
    int Grow(const SProperties &entry) {
        RAD_RETURN_ON_ERROR(SR14ToolAbilityCD::SResource::Grow(entry));
        inputtable.Grow(entry.inputs);
        inputtable.GetLast().Sort();
        SRuntimeSnapshotData ssd;
        ssd.translatespeed = entry.translatespeed;
        ssd.rotationspeed = entry.rotationspeed;
        ssd.zoomrate = entry.zoomrate;
        ssd.defaultzoom = entry.defaultzoom;
        snapshotdatatable.Grow(ssd);
        return 0;
    }
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_CHECK_RETURN(::NRadEngine::NRadGame::SR14ToolAbilityCD::SResource::Inspect(inspector));
        RAD_INSPECT_TABLE(inputtable, "inputtable");
        RAD_INSPECT_TABLE(snapshotdatatable, "snapshotdatatable");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SResource) == 208, "sizeof NRadEngine::NRadGame::SR14SnapshotToolCD::SResource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SResource, inputtable) == 96, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SResource::inputtable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCD::SResource, snapshotdatatable) == 152, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCD::SResource::snapshotdatatable");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolInactiveState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolInactiveState) == 32, "sizeof NRadEngine::NRadGame::CR14SnapshotToolInactiveState");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolActiveState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14SnapshotToolCS> handle;
    unsigned int skiptoggle;
    ::NRadEngine::SPad<4> pad_;
    virtual void Enter();
    virtual void Exit();
    virtual void Update(float);
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolActiveState) == 56, "sizeof NRadEngine::NRadGame::CR14SnapshotToolActiveState");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolActiveState, handle) == 32, "offsetof NRadEngine::NRadGame::CR14SnapshotToolActiveState::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolActiveState, skiptoggle) == 48, "offsetof NRadEngine::NRadGame::CR14SnapshotToolActiveState::skiptoggle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolActiveState, pad_) == 52, "offsetof NRadEngine::NRadGame::CR14SnapshotToolActiveState::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolViewingState : public ::NRadEngine::NRadGame::CR14ToolAbilityResourceState {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14SnapshotToolCS> handle;
    unsigned int skiptoggle;
    ::NRadEngine::SPad<4> pad_;
protected:
    void HandleManipulation(float);
public:
    virtual void Enter();
    virtual void Exit();
    virtual void Update(float);
    virtual void UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet);
    static ::NRadEngine::CSymbol64 ID();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolViewingState) == 56, "sizeof NRadEngine::NRadGame::CR14SnapshotToolViewingState");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolViewingState, handle) == 32, "offsetof NRadEngine::NRadGame::CR14SnapshotToolViewingState::handle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolViewingState, skiptoggle) == 48, "offsetof NRadEngine::NRadGame::CR14SnapshotToolViewingState::skiptoggle");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolViewingState, pad_) == 52, "offsetof NRadEngine::NRadGame::CR14SnapshotToolViewingState::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14SnapshotToolCI {
public:
    struct {
    public:
        unsigned __int64 toggle;
        unsigned __int64 takesnapshot;
        unsigned __int64 center;
        unsigned __int64 translatex;
        unsigned __int64 translatey;
        unsigned __int64 translatez;
        unsigned __int64 yaw;
        unsigned __int64 zoomin;
        unsigned __int64 zoomout;
    } inputs;
    unsigned __int64 dataidx;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CInputCS> input;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> playernav;
    ::NRadEngine::C3Vector screenoffset;
    float yaw;
    float scale;
    unsigned int capturequeued;
    ::NRadEngine::NRadGame::CR14SnapshotToolInactiveState inactivestate;
    ::NRadEngine::NRadGame::CR14SnapshotToolActiveState activestate;
    ::NRadEngine::NRadGame::CR14SnapshotToolViewingState viewingstate;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SnapshotToolCI) == 280, "sizeof NRadEngine::NRadGame::SR14SnapshotToolCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, inputs) == 0, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::inputs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, dataidx) == 72, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, input) == 80, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, playernav) == 96, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::playernav");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, screenoffset) == 112, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::screenoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, yaw) == 124, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::yaw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, scale) == 128, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::scale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, capturequeued) == 132, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::capturequeued");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, inactivestate) == 136, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::inactivestate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, activestate) == 168, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::activestate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SnapshotToolCI, viewingstate) == 224, "offsetof NRadEngine::NRadGame::SR14SnapshotToolCI::viewingstate");
namespace NRadEngine { namespace NRadGame {
class CR14SnapshotToolCS : public ::NRadEngine::NRadGame::CR14ToolAbilityCS {
public:
    struct MT;
    ::NRadEngine::NRadGame::CR14ScanRenderer * scanrenderer;
    const ::NRadEngine::NRadGame::SR14SnapshotToolCD::SResource * data;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties> * properties;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::NRadGame::SR14SnapshotToolCI> snapshotcis;
protected:
    int InitSnapshotCI(::NRadEngine::NRadGame::SR14SnapshotToolCI &, const ::NRadEngine::NRadGame::SR14SnapshotToolCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return SR14SnapshotToolCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::NRadGame::CR14SnapshotToolCS::Category_() && type == ::NRadEngine::NRadGame::CR14SnapshotToolCS::Identity_())
            return 1;
        return ::NRadEngine::NRadGame::CR14ToolAbilityCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::NRadGame::CR14ToolAbilityCS::Category_(); a1 = ::NRadEngine::NRadGame::CR14ToolAbilityCS::Identity_(); } else ::NRadEngine::NRadGame::CR14ToolAbilityCS::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SnapshotToolCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SnapshotToolCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SnapshotToolCS * GetST();
    const ::NRadEngine::NRadGame::CR14SnapshotToolCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SnapshotToolCS *> &);
    ::NRadEngine::NRadGame::CR14SnapshotToolCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SnapshotToolCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CR14SnapshotToolCS, SR14SnapshotToolCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SnapshotToolCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SnapshotToolCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SnapshotToolCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SnapshotToolCD, 2>::SaveLoadData(data, s); }
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SR14SnapshotToolCD>(*(SncaComponentData::SCombinedData<SR14SnapshotToolCD> *)dest, destactor, *properties, compid);
    }
    void SetData(const SR14SnapshotToolCD::SResource *data_) {
        CR14ToolAbilityCS::SetData(data_);
        data = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties> *a0) { properties = a0; }
    CR14SnapshotToolCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SnapshotToolCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void InitUI();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolCS) == 360, "sizeof NRadEngine::NRadGame::CR14SnapshotToolCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolCS, scanrenderer) == 296, "offsetof NRadEngine::NRadGame::CR14SnapshotToolCS::scanrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolCS, data) == 304, "offsetof NRadEngine::NRadGame::CR14SnapshotToolCS::data");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolCS, properties) == 312, "offsetof NRadEngine::NRadGame::CR14SnapshotToolCS::properties");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SnapshotToolCS, snapshotcis) == 320, "offsetof NRadEngine::NRadGame::CR14SnapshotToolCS::snapshotcis");
struct NRadEngine::NRadGame::CR14SnapshotToolCS::MT : public ::NRadEngine::NRadGame::CR14SnapshotToolCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SnapshotToolCS::MT) == 360, "sizeof NRadEngine::NRadGame::CR14SnapshotToolCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline CR14SnapshotToolCS::CR14SnapshotToolCS(const CComponentSystemInit &init) : CR14ToolAbilityCS(init), scanrenderer(nullptr), data(nullptr) {}
}}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SnapshotToolCD::SRuntimeSnapshotData::Inspect(I &inspector) {
    RAD_INSPECT(translatespeed);
    RAD_INSPECT(rotationspeed);
    RAD_INSPECT(zoomrate);
    RAD_INSPECT(defaultzoom);
    return 0;
}
}}
#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void NRadGame::SR14SnapshotToolCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}
#include "engine/libs/input/data/sinputdata.h"

inline NRadEngine::NRadGame::CR14SnapshotToolCS *NRadEngine::NRadGame::CR14SnapshotToolCS::GetST() { return GetSTInternal<CR14SnapshotToolCS>(); }

#include "game/r14/r14components/cr14toolabilitycs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::CR14SnapshotToolCS::~CR14SnapshotToolCS() {}

namespace NRadEngine { namespace NRadGame {
inline void CR14SnapshotToolInactiveState::UpdateShutdownState(::NRadEngine::NRadGame::SToolResourceSet) {}
}}

#include "components/cinputcs.h"
#include "game/r14/r14components/cr14playernavcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SnapshotToolActiveState::ID() { return RAD_SYM("CR14SnapshotToolActiveState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SnapshotToolInactiveState::ID() { return RAD_SYM("CR14SnapshotToolInactiveState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::CR14SnapshotToolViewingState::ID() { return RAD_SYM("CR14SnapshotToolViewingState"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::ComponentType() { return RAD_SYM("R14SnapshotTool"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14SnapshotToolCD::SProperties::ComponentType(); }

namespace NRadEngine { namespace NRadGame {
}}
