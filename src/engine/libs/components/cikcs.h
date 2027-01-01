#pragma once

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { struct SIKControlNames; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0> class CEvaluatorTarget; }
namespace NRadEngine { class CJointOffsetEvaluator; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { class CCharacterBlender; }
namespace NRadEngine { class CBlenderTransfQ; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CIKControl; }
namespace NRadEngine { struct SIKCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine {
struct SIKControlNames {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 posblender;
    ::NRadEngine::CSymbol64 oriblender;
    ::NRadEngine::CSymbol64 effector;
    static __int64 Compare(const ::NRadEngine::SIKControlNames &, const ::NRadEngine::SIKControlNames &);
    static __int64 Compare(const ::NRadEngine::SIKControlNames &, const ::NRadEngine::CSymbol64 &);
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(posblender);
        RAD_INSPECT(oriblender);
        RAD_INSPECT(effector);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SIKControlNames) == 32, "sizeof NRadEngine::SIKControlNames");
static_assert(offsetof(::NRadEngine::SIKControlNames, name) == 0, "offsetof NRadEngine::SIKControlNames::name");
static_assert(offsetof(::NRadEngine::SIKControlNames, posblender) == 8, "offsetof NRadEngine::SIKControlNames::posblender");
static_assert(offsetof(::NRadEngine::SIKControlNames, oriblender) == 16, "offsetof NRadEngine::SIKControlNames::oriblender");
static_assert(offsetof(::NRadEngine::SIKControlNames, effector) == 24, "offsetof NRadEngine::SIKControlNames::effector");
typedef ::NRadEngine::CEvaluatorTarget<::NRadEngine::CJointOffsetEvaluator> NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator;
namespace NRadEngine {
template <> class CEvaluatorTarget<::NRadEngine::CJointOffsetEvaluator> {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> parenttree;
    ::NRadEngine::CJointOffsetEvaluator * eval;
    CEvaluatorTarget();
    CEvaluatorTarget(::NRadEngine::CEvaluator *);
    ~CEvaluatorTarget();
    void Refresh() const;
    unsigned int Valid() const;
    ::NRadEngine::CJointOffsetEvaluator * Instance() const;
    ::NRadEngine::CJointOffsetEvaluator * operator->() const;
    ::NRadEngine::CJointOffsetEvaluator & operator*() const;
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator) == 24, "sizeof NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator, parenttree) == 0, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator::parenttree");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator, eval) == 16, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CJointOffsetEvaluator::eval");
namespace NRadEngine {
class CIKControl {
public:
    ::NRadEngine::CCharacterBlender * posblender;
    ::NRadEngine::CCharacterBlender * oriblender;
    ::NRadEngine::CSymbol64 effectorname;
    ::NRadEngine::CBlenderTransfQ * effector;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CJointOffsetEvaluator> jointoffseteval;
    CIKControl();
    void Initialize(const ::NRadEngine::SIKControlNames &, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void CleanUp(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void Update(float);
    void StartBlend(float, float);
    const ::NRadEngine::CCharacterBlender & PosBlender() const;
    ::NRadEngine::CCharacterBlender & PosBlender();
    const ::NRadEngine::CCharacterBlender & OriBlender() const;
    ::NRadEngine::CCharacterBlender & OriBlender();
    const ::NRadEngine::CTransfQ & Effector() const;
    ::NRadEngine::CTransfQ & Effector();
    ::NRadEngine::CJointOffsetEvaluator * JointOffsetEvaluator() const;
    void SetManual(unsigned int);
    void SetBlendValue(float);
    void SetDisabled(unsigned int);
    void SetJointOffsetEvaluator(::NRadEngine::CJointOffsetEvaluator *);
};
}
static_assert(sizeof(::NRadEngine::CIKControl) == 56, "sizeof NRadEngine::CIKControl");
static_assert(offsetof(::NRadEngine::CIKControl, posblender) == 0, "offsetof NRadEngine::CIKControl::posblender");
static_assert(offsetof(::NRadEngine::CIKControl, oriblender) == 8, "offsetof NRadEngine::CIKControl::oriblender");
static_assert(offsetof(::NRadEngine::CIKControl, effectorname) == 16, "offsetof NRadEngine::CIKControl::effectorname");
static_assert(offsetof(::NRadEngine::CIKControl, effector) == 24, "offsetof NRadEngine::CIKControl::effector");
static_assert(offsetof(::NRadEngine::CIKControl, jointoffseteval) == 32, "offsetof NRadEngine::CIKControl::jointoffseteval");
namespace NRadEngine {
struct SIKCD : public ::NRadEngine::SncaComponentData {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SIKCD) == 1, "sizeof NRadEngine::SIKCD");
struct NRadEngine::SIKCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::SAnimIdData ikanimid;
    ::NRadEngine::CSymbol64 animcomp;
    ::NRadEngine::CTable<::NRadEngine::SIKControlNames> controllist;
    SProperties() : animcomp(::NRadEngine::CSymbol64((__int64)-1)) {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SIKCD::SProperties) == 112, "sizeof NRadEngine::SIKCD::SProperties");
static_assert(offsetof(::NRadEngine::SIKCD::SProperties, ikanimid) == 32, "offsetof NRadEngine::SIKCD::SProperties::ikanimid");
static_assert(offsetof(::NRadEngine::SIKCD::SProperties, animcomp) == 48, "offsetof NRadEngine::SIKCD::SProperties::animcomp");
static_assert(offsetof(::NRadEngine::SIKCD::SProperties, controllist) == 56, "offsetof NRadEngine::SIKCD::SProperties::controllist");
namespace NRadEngine {
struct SIKCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CAnimTreeTarget iktree;
    ::NRadEngine::CTableXT<::NRadEngine::CIKControl> ikcontrols;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> anim;
};
}
static_assert(sizeof(::NRadEngine::SIKCI) == 96, "sizeof NRadEngine::SIKCI");
static_assert(offsetof(::NRadEngine::SIKCI, dataidx) == 0, "offsetof NRadEngine::SIKCI::dataidx");
static_assert(offsetof(::NRadEngine::SIKCI, iktree) == 8, "offsetof NRadEngine::SIKCI::iktree");
static_assert(offsetof(::NRadEngine::SIKCI, ikcontrols) == 24, "offsetof NRadEngine::SIKCI::ikcontrols");
static_assert(offsetof(::NRadEngine::SIKCI, anim) == 80, "offsetof NRadEngine::SIKCI::anim");
namespace NRadEngine {
class CIKCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SIKCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SIKCI,::NRadEngine::SComponentID> components;
protected:
    int InitIKCI(::NRadEngine::SIKCI &, const ::NRadEngine::SIKCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SIKCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CIKCS::Category_() && a1 == ::NRadEngine::CIKCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CIKCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CIKCS::MT *> &);
    ::NRadEngine::CIKCS * GetST();
    const ::NRadEngine::CIKCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CIKCS *> &);
    ::NRadEngine::CIKCS * UnsafeGetST();
    const ::NRadEngine::CIKCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SIKCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SIKCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SIKCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SIKCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SIKCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SIKCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SIKCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SIKCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SIKCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SIKCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SIKCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SIKCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SIKCD>(*(CTableXT<SIKCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SIKCD>(*(CTableXT<SIKCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SIKCD::SProperties> *a0) { datatable = a0; }
    CIKCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CIKCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void StartBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, float);
    void SetEffector(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CTransfQ);
    void SetManual(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void SetDisabled(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void RestartBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void SetIKLocked(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float, float, float, unsigned int);
    void DeferredStartBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, float);
    void DeferredSetEffector(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CTransfQ);
    void DeferredSetIKLocked(::NRadEngine::SCompactPoolHandle handle, ::NRadEngine::CSymbol64 name, ::NRadEngine::CSymbol64 evaluatorname,
                                                       float blendtime, float posweight, float oriweight, unsigned int locked) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor7<void, ::NRadEngine::CIKCS, ::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float, float, float, unsigned int>::QueueMethod(
            __MethodQueue(), this, &::NRadEngine::CIKCS::SetIKLocked, handle, name, evaluatorname, blendtime, posweight, oriweight, locked);
    }
};
}
static_assert(sizeof(::NRadEngine::CIKCS) == 288, "sizeof NRadEngine::CIKCS");
static_assert(offsetof(::NRadEngine::CIKCS, datatable) == 168, "offsetof NRadEngine::CIKCS::datatable");
static_assert(offsetof(::NRadEngine::CIKCS, components) == 176, "offsetof NRadEngine::CIKCS::components");
struct NRadEngine::CIKCS::MT : public ::NRadEngine::CIKCS {
public:
};
static_assert(sizeof(::NRadEngine::CIKCS::MT) == 288, "sizeof NRadEngine::CIKCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
inline CIKCS::CIKCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SIKCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(ikanimid);
    RAD_INSPECT(animcomp);
    RAD_INSPECT_TABLE(controllist, "controllist");
    return 0;
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CJointOffsetEvaluator>::CEvaluatorTarget() : parenttree(0), eval(0) {}
}

namespace NRadEngine {
inline CIKControl::CIKControl() : posblender(0), oriblender(0), effectorname(kEmptySymbol), effector(0) {}
}

namespace NRadEngine {
inline CEvaluatorTarget<CJointOffsetEvaluator>::~CEvaluatorTarget() {}
}

#include "engine/libs/animation/cblendertransf.h"
namespace NRadEngine {
inline CTransfQ &CIKControl::Effector() {
    RAD_ASSERT(effector != nullptr);
    return effector->TransfQ();
}
}

namespace NRadEngine {
inline CJointOffsetEvaluator *CEvaluatorTarget<CJointOffsetEvaluator>::Instance() const { return eval; }
}

#include "engine/libs/animation/cjointoffsetevaluator.h"
#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/animation/cevaluator.h"
namespace NRadEngine {
inline unsigned int CJointOffsetEvaluator::IsType(CEvaluator *evaluator) { return evaluator->EvaluatorType() == eEvalTypeJointOffset; }
inline CEvaluatorTarget<CJointOffsetEvaluator>::CEvaluatorTarget(CEvaluator *evaluator) : parenttree(0), eval(0) {
    if (evaluator) {
        if (!CJointOffsetEvaluator::IsType(evaluator)) {
            RAD_ASSERT(false);
        } else {
            eval = static_cast<CJointOffsetEvaluator *>(evaluator);
            RAD_ASSERT(eval->ParentTree() != 0);
            parenttree = eval->ParentTree();
        }
    } else {
        eval = 0;
        parenttree = 0;
    }
}
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CIKCS::~CIKCS() {}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline __int64 SIKControlNames::Compare(const SIKControlNames &a, const CSymbol64 & b) { return CSymbol64::Compare(a.name, b); }
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "components/canimationcs.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CJointOffsetEvaluator * NRadEngine::CIKControl::JointOffsetEvaluator() const { return jointoffseteval.Instance(); }
inline ::NRadEngine::CCharacterBlender & NRadEngine::CIKControl::OriBlender() { return *oriblender; }
inline ::NRadEngine::CCharacterBlender & NRadEngine::CIKControl::PosBlender() { return *posblender; }
inline ::NRadEngine::CSymbol64 NRadEngine::SIKCD::SProperties::ComponentType() { return RAD_SYM("IKComponent"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SIKCD::SProperties::DefaultName() { return ::NRadEngine::SIKCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
