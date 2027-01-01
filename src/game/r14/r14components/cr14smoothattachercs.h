#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14SmoothAttacherCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14SmoothAttacherCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14SmoothAttacherCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SmoothAttacherCD) == 1, "sizeof NRadEngine::NRadGame::SR14SmoothAttacherCD");
struct NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    unsigned int offsettype = 1;
    unsigned int offsetspace = 0;
    ::NRadEngine::C3Vector offset = ::NRadEngine::C3Vector::zero;
    float smoothingcoefficient = 0.0f;
    ::NRadEngine::CSymbol64 parenttf = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 parentphys = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CSymbol64 transform = ::NRadEngine::kEmptySymbol;
    ::NRadEngine::CncaConnection parent;
    unsigned int DebugEnabled() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(offsettype);
        RAD_INSPECT(offsetspace);
        RAD_INSPECT(offset);
        RAD_INSPECT(smoothingcoefficient);
        RAD_INSPECT(parenttf);
        RAD_INSPECT(parentphys);
        RAD_INSPECT(transform);
        RAD_INSPECT(parent);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "DebugEnabled");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties) == 96, "sizeof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, offsettype) == 32, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::offsettype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, offsetspace) == 36, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::offsetspace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, offset) == 40, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::offset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, smoothingcoefficient) == 52, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::smoothingcoefficient");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, parenttf) == 56, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::parenttf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, parentphys) == 64, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::parentphys");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, transform) == 72, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties, parent) == 80, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::parent");
namespace NRadEngine { namespace NRadGame {
struct SR14SmoothAttacherCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::C3Vector specifiedoffset = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector currentoffset = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector countervelocity = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector physicsoffset = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector parentposition = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector parentpositionprev = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector parentvel = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector parentvelocityprev = ::NRadEngine::C3Vector::zero;
    ::NRadEngine::C3Vector staticoffset = ::NRadEngine::C3Vector::zero;
    float recomputedsmoothingcoeff = 0.0f;
    unsigned int parentinitialized = 0;
    ::NRadEngine::CBox parentbox;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CComponentHandle<::NRadEngine::CPhysicsCS> hparentphys;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hparenttf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> htf;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SmoothAttacherCI) == 296, "sizeof NRadEngine::NRadGame::SR14SmoothAttacherCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, specifiedoffset) == 8, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::specifiedoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, currentoffset) == 20, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::currentoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, countervelocity) == 32, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::countervelocity");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, physicsoffset) == 44, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::physicsoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentposition) == 56, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentposition");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentpositionprev) == 68, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentpositionprev");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentvel) == 80, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentvelocityprev) == 92, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentvelocityprev");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, staticoffset) == 104, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::staticoffset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, recomputedsmoothingcoeff) == 116, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::recomputedsmoothingcoeff");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentinitialized) == 120, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentinitialized");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, parentbox) == 124, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::parentbox");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, pad_) == 148, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, hparentphys) == 152, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::hparentphys");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, hparenttf) == 200, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::hparenttf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SmoothAttacherCI, htf) == 248, "offsetof NRadEngine::NRadGame::SR14SmoothAttacherCI::htf");
namespace NRadEngine { namespace NRadGame {
class CR14SmoothAttacherCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14SmoothAttacherCI,::NRadEngine::SComponentID> components;
protected:
    int InitSmoothAttacherCI(::NRadEngine::NRadGame::SR14SmoothAttacherCI &, const ::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void ComputeParentPosition(::NRadEngine::NRadGame::SR14SmoothAttacherCI &);
    void ComputePosition(::NRadEngine::NRadGame::SR14SmoothAttacherCI &);
    void ComputeStaticOffset(::NRadEngine::NRadGame::SR14SmoothAttacherCI &);
    int SetParent(::NRadEngine::NRadGame::SR14SmoothAttacherCI &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
public:
    void SetParent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
protected:
    void ZeroOffset(::NRadEngine::NRadGame::SR14SmoothAttacherCI &);
    ::NRadEngine::C3Vector StepToTarget(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14SmoothAttacherCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14SmoothAttacherCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14SmoothAttacherCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SmoothAttacherCS::MT *> &);
    ::NRadEngine::NRadGame::CR14SmoothAttacherCS * GetST();
    const ::NRadEngine::NRadGame::CR14SmoothAttacherCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14SmoothAttacherCS *> &);
    ::NRadEngine::NRadGame::CR14SmoothAttacherCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14SmoothAttacherCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14SmoothAttacherCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SmoothAttacherCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14SmoothAttacherCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14SmoothAttacherCD, 0>::SaveLoadData(data, s); }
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14SmoothAttacherCD>(*(CTableXT<SR14SmoothAttacherCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14SmoothAttacherCD>(*(CTableXT<SR14SmoothAttacherCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties> * p) { datatable = p; }
    CR14SmoothAttacherCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14SmoothAttacherCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void UpdateMT(unsigned int, unsigned int);
    void DeferredSetParent(SCompactPoolHandle handle, CSymbol64 parent, CSymbol64 parentphys, CSymbol64 parenttf) {
        CDeferredMethodQueue::SFunctor4<void,CR14SmoothAttacherCS,SCompactPoolHandle,CSymbol64,CSymbol64,CSymbol64>::QueueMethod(__MethodQueue(), this, &CR14SmoothAttacherCS::SetParent, handle, parent, parentphys, parenttf);
    }
    virtual void Translate(const ::NRadEngine::C3Vector &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SmoothAttacherCS) == 288, "sizeof NRadEngine::NRadGame::CR14SmoothAttacherCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SmoothAttacherCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14SmoothAttacherCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SmoothAttacherCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14SmoothAttacherCS::components");
struct NRadEngine::NRadGame::CR14SmoothAttacherCS::MT : public ::NRadEngine::NRadGame::CR14SmoothAttacherCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14SmoothAttacherCS::MT) == 288, "sizeof NRadEngine::NRadGame::CR14SmoothAttacherCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

inline unsigned int NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::DebugEnabled() const { return flags.True(2); }

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline C3Vector CR14SmoothAttacherCS::StepToTarget(const C3Vector &input, const C3Vector &target, float step)
{
    C3Vector d = target - input;
    const float s = CMath::Abs(step);
    d = d.Mag() > s ? input + d.Normalized() * s : target;
    return d;
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cphysicscs.h"
#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14SmoothAttacherCD::SProperties::ComponentType() { return RAD_SYM("R14SmoothAttacher"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
