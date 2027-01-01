#pragma once

#include "engine/libs/resource/cassetname.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhysicsNode; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct STransformCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CNode; }
namespace NRadEngine { enum EAttachOffsetType : unsigned int; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine {
enum EAttachOffsetType : unsigned int { eAttachOffsetSnap = 0, eAttachOffsetAuto = 1, eAttachOffsetFixed = 2 };
}
namespace NRadEngine {
enum ETransformSpace : unsigned int { eTransformParentSpace = 0, eTransformLevelSpace = 1, eTransformWorldSpace = 2 };
}
namespace NRadEngine {
struct STransformCD {
public:
    struct SProperties;
    struct STransformOffsetD;
};
}
static_assert(sizeof(::NRadEngine::STransformCD) == 1, "sizeof NRadEngine::STransformCD");
struct NRadEngine::STransformCD::STransformOffsetD {
    static const unsigned __int64 kDataVersion;
    unsigned int transformoffsettype = 1;
    ::NRadEngine::SPad<4> pad0_;
    ::NRadEngine::CQuaternion rotation;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::SPad<4> pad1_;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(transformoffsettype);
        RAD_INSPECT(pad0_);
        RAD_INSPECT(rotation);
        RAD_INSPECT(offset);
        RAD_INSPECT(pad1_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::STransformCD::STransformOffsetD) == 40, "sizeof NRadEngine::STransformCD::STransformOffsetD");
static_assert(offsetof(::NRadEngine::STransformCD::STransformOffsetD, transformoffsettype) == 0, "offsetof NRadEngine::STransformCD::STransformOffsetD::transformoffsettype");
static_assert(offsetof(::NRadEngine::STransformCD::STransformOffsetD, pad0_) == 4, "offsetof NRadEngine::STransformCD::STransformOffsetD::pad0_");
static_assert(offsetof(::NRadEngine::STransformCD::STransformOffsetD, rotation) == 8, "offsetof NRadEngine::STransformCD::STransformOffsetD::rotation");
static_assert(offsetof(::NRadEngine::STransformCD::STransformOffsetD, offset) == 24, "offsetof NRadEngine::STransformCD::STransformOffsetD::offset");
static_assert(offsetof(::NRadEngine::STransformCD::STransformOffsetD, pad1_) == 36, "offsetof NRadEngine::STransformCD::STransformOffsetD::pad1_");
struct NRadEngine::STransformCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTransfQ initialxf;
    unsigned int parenttype = 0;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::SActorComponentPair parentxf;
    ::NRadEngine::SActorComponentPair model;
    ::NRadEngine::CSymbol64 jointorrefpointname;
    ::NRadEngine::STransformCD::STransformOffsetD transformoffset;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::STransformCD::SProperties) == 168, "sizeof NRadEngine::STransformCD::SProperties");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, initialxf) == 32, "offsetof NRadEngine::STransformCD::SProperties::initialxf");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, parenttype) == 64, "offsetof NRadEngine::STransformCD::SProperties::parenttype");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, pad_) == 68, "offsetof NRadEngine::STransformCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, parentxf) == 72, "offsetof NRadEngine::STransformCD::SProperties::parentxf");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, model) == 96, "offsetof NRadEngine::STransformCD::SProperties::model");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, jointorrefpointname) == 120, "offsetof NRadEngine::STransformCD::SProperties::jointorrefpointname");
static_assert(offsetof(::NRadEngine::STransformCD::SProperties, transformoffset) == 128, "offsetof NRadEngine::STransformCD::SProperties::transformoffset");
namespace NRadEngine {
struct STransformCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CPhysicsNode * node;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> parentxf;
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> parentmodel;
    ::NRadEngine::CSymbol64 attachname;
    unsigned int attachisrefpoint;
    unsigned int drawdebugsphere;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::STransformCI) == 128, "sizeof NRadEngine::STransformCI");
static_assert(offsetof(::NRadEngine::STransformCI, dataidx) == 0, "offsetof NRadEngine::STransformCI::dataidx");
static_assert(offsetof(::NRadEngine::STransformCI, node) == 8, "offsetof NRadEngine::STransformCI::node");
static_assert(offsetof(::NRadEngine::STransformCI, parentxf) == 16, "offsetof NRadEngine::STransformCI::parentxf");
static_assert(offsetof(::NRadEngine::STransformCI, parentmodel) == 64, "offsetof NRadEngine::STransformCI::parentmodel");
static_assert(offsetof(::NRadEngine::STransformCI, attachname) == 112, "offsetof NRadEngine::STransformCI::attachname");
static_assert(offsetof(::NRadEngine::STransformCI, attachisrefpoint) == 120, "offsetof NRadEngine::STransformCI::attachisrefpoint");
static_assert(offsetof(::NRadEngine::STransformCI, drawdebugsphere) == 124, "offsetof NRadEngine::STransformCI::drawdebugsphere");
namespace NRadEngine {
class CTransformCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::STransformCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::STransformCI,::NRadEngine::SComponentID> components;
protected:
    int InitTransformCI(::NRadEngine::STransformCI &, const ::NRadEngine::STransformCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    int FinishInitTransformCI(void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::STransformCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CTransformCS::Category_() && a1 == ::NRadEngine::CTransformCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CTransformCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CTransformCS::MT *> &);
    ::NRadEngine::CTransformCS * GetST();
    const ::NRadEngine::CTransformCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CTransformCS *> &);
    ::NRadEngine::CTransformCS * UnsafeGetST();
    const ::NRadEngine::CTransformCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<STransformCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<STransformCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<STransformCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<STransformCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<STransformCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STransformCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STransformCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<STransformCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<STransformCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::STransformCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<STransformCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<STransformCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<STransformCD>(*(CTableXT<STransformCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<STransformCD>(*(CTableXT<STransformCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::STransformCD::SProperties> *a0) { datatable = a0; }
    CTransformCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CTransformCS();
    virtual int Initialize();
    virtual int Shutdown();
    int InitializeModelAttach();
    int SaveLoadCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    unsigned int AttachedToRoot(::NRadEngine::SCompactPoolHandle) const;
    void Attach(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode &);
    void Attach(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CNode *);
    void AttachToRoot(::NRadEngine::SCompactPoolHandle);
    void DetachFromParent(::NRadEngine::SCompactPoolHandle, unsigned int);
    void AttachToJointOrRefPoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS>, ::NRadEngine::CSymbol64, ::NRadEngine::EAttachOffsetType, ::NRadEngine::CTransfQ, unsigned int, unsigned int);
    void AttachToTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>, ::NRadEngine::EAttachOffsetType, ::NRadEngine::CTransfQ, unsigned int);
    void AttachToJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS>, ::NRadEngine::CSymbol64, ::NRadEngine::EAttachOffsetType, ::NRadEngine::CTransfQ, unsigned int);
    void AttachToRefPoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS>, ::NRadEngine::CSymbol64, ::NRadEngine::EAttachOffsetType, ::NRadEngine::CTransfQ, unsigned int);
    void DetachFromTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>, unsigned int);
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> Parent(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsParent(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CNode *) const;
    unsigned int IsParent(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &) const;
    ::NRadEngine::CTransfQ InitialTransform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ LocalTransform(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::C3Vector & LocalPosition(::NRadEngine::SCompactPoolHandle) const;
    const ::NRadEngine::CQuaternion & LocalRotation(::NRadEngine::SCompactPoolHandle) const;
    float LocalScale(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::C3Vector LocalNonUniformScale(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLocalToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeWorldToLocalTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeParentToWorldTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeWorldToParentTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLocalToLevelTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLevelToLocalTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeParentToLevelTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLevelToParentTransfQ(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ ComputeLevelToWorldTransfQ() const;
    ::NRadEngine::CPhysicsNode * Node(::NRadEngine::SCompactPoolHandle) const;
    void SetLocalTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CTransfQ);
    void SetLocalPosition(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    void SetLocalRotation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CQuaternion);
    void SetLocalScale(::NRadEngine::SCompactPoolHandle, float);
    void SetLocalScale(::NRadEngine::SCompactPoolHandle, ::NRadEngine::C3Vector);
    virtual void Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &);
    static ::NRadEngine::CTransfQ ComputeLocalTransform(const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &, const ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> &);
    void DeferredAttach(SCompactPoolHandle h, CNode * node) {
        CDeferredMethodQueue::SFunctor2<void,CTransformCS,SCompactPoolHandle,CNode *>::QueueMethod(__MethodQueue(), this, &CTransformCS::Attach, h, node);
    }
    void DeferredAttachToRoot(SCompactPoolHandle h) {
        CDeferredMethodQueue::SFunctor1<void,CTransformCS,SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CTransformCS::AttachToRoot, h);
    }
    void DeferredDetachFromParent(SCompactPoolHandle transfhandle, unsigned int physicspull) {
        CDeferredMethodQueue::SFunctor2<void,CTransformCS,SCompactPoolHandle,unsigned int>::QueueMethod(__MethodQueue(), this, &CTransformCS::DetachFromParent, transfhandle, physicspull);
    }
    void DeferredAttachToTransform(SCompactPoolHandle transform, CComponentHandle<CTransformCS> parent, EAttachOffsetType attachoffsettype, CTransfQ offset, unsigned int physicspull) {
        CDeferredMethodQueue::SFunctor5<void,CTransformCS,SCompactPoolHandle,CComponentHandle<CTransformCS>,EAttachOffsetType,CTransfQ,unsigned int>::QueueMethod(__MethodQueue(), this, &CTransformCS::AttachToTransform, transform, parent, attachoffsettype, offset, physicspull);
    }
    void DeferredAttachToJoint(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CSymbol64 joint, EAttachOffsetType offsetType, CTransfQ transform, unsigned int id) {
        CDeferredMethodQueue::SFunctor6<void,CTransformCS,SCompactPoolHandle,CComponentHandle<CModelCS>,CSymbol64,EAttachOffsetType,CTransfQ,unsigned int>::QueueMethod(__MethodQueue(), this, &CTransformCS::AttachToJoint, handle, model, joint, offsetType, transform, id);
    }
    void DeferredAttachToRefPoint(SCompactPoolHandle handle, CComponentHandle<CModelCS> model, CSymbol64 refPoint, EAttachOffsetType offsetType, CTransfQ transform, unsigned int id) {
        CDeferredMethodQueue::SFunctor6<void,CTransformCS,SCompactPoolHandle,CComponentHandle<CModelCS>,CSymbol64,EAttachOffsetType,CTransfQ,unsigned int>::QueueMethod(__MethodQueue(), this, &CTransformCS::AttachToRefPoint, handle, model, refPoint, offsetType, transform, id);
    }
    void DeferredDetachFromTransform(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS>, unsigned int);
    void DeferredDetachFromJoint(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> &, unsigned int) const;
    void DeferredSetLocalTransform(SCompactPoolHandle h, CTransfQ trans) {
        CDeferredMethodQueue::SFunctor2<void, CTransformCS, SCompactPoolHandle, CTransfQ>::QueueMethod(__MethodQueue(), this, &CTransformCS::SetLocalTransform, h, trans);
    }
    void DeferredSetLocalPosition(SCompactPoolHandle h, C3Vector pos) {
        CDeferredMethodQueue::SFunctor2<void, CTransformCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CTransformCS::SetLocalPosition, h, pos);
    }
    void DeferredSetLocalRotation(SCompactPoolHandle h, CQuaternion rot) {
        CDeferredMethodQueue::SFunctor2<void, CTransformCS, SCompactPoolHandle, CQuaternion>::QueueMethod(__MethodQueue(), this, &CTransformCS::SetLocalRotation, h, rot);
    }
    void DeferredSetLocalScale(SCompactPoolHandle a0, float a1) {
        CDeferredMethodQueue::SFunctor2<void, CTransformCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CTransformCS::SetLocalScale, a0, a1);
    }
    void DeferredSetLocalScale(SCompactPoolHandle a0, C3Vector a1) {
        CDeferredMethodQueue::SFunctor2<void, CTransformCS, SCompactPoolHandle, C3Vector>::QueueMethod(__MethodQueue(), this, &CTransformCS::SetLocalScale, a0, a1);
    }
};
}
static_assert(sizeof(::NRadEngine::CTransformCS) == 288, "sizeof NRadEngine::CTransformCS");
static_assert(offsetof(::NRadEngine::CTransformCS, datatable) == 168, "offsetof NRadEngine::CTransformCS::datatable");
static_assert(offsetof(::NRadEngine::CTransformCS, components) == 176, "offsetof NRadEngine::CTransformCS::components");
struct NRadEngine::CTransformCS::MT : public ::NRadEngine::CTransformCS {
public:
};
static_assert(sizeof(::NRadEngine::CTransformCS::MT) == 288, "sizeof NRadEngine::CTransformCS::MT");
namespace NRadEngine {
inline CTransformCS *CTransformCS::GetST() { return GetSTInternal<CTransformCS>(); }
}
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
template <class I> int STransformCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT_AS(initialxf, "InitialTransform");
    RAD_INSPECT(parenttype);
    RAD_INSPECT(pad_);
    RAD_INSPECT(parentxf);
    RAD_INSPECT(model);
    RAD_INSPECT(jointorrefpointname);
    RAD_INSPECT(transformoffset);
    return 0;
}
}

namespace NRadEngine {
inline CSymbol64 STransformCD::SProperties::ComponentType() { return RAD_SYM("ncaTransform"); }
}

namespace NRadEngine {
}
namespace NRadEngine {
inline CPhysicsNode *CTransformCS::Node(SCompactPoolHandle component) const { return components.Get(component).node; }
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::STransformCD::SProperties::DefaultName() { return ::NRadEngine::STransformCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
