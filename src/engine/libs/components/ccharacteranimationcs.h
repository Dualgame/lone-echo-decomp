#pragma once

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/components/ccharacterblender.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SAnimHeader; }
namespace NRadEngine { struct SAnimToPlay; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { struct SAnimParentNodeUtil; }
namespace NRadEngine { class CAnimLayer; }
namespace NRadEngine { template <class T0> class CEvaluatorTarget; }
namespace NRadEngine { class CLayerEvaluator; }
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { struct SBufferedAnim; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SCharacterAnimationCI; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CRootEvaluator; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CAnimTreeTarget; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { struct SAnimSchemeData; }
namespace NRadEngine {
struct SAnimParentNodeUtil {
public:
    ::NRadEngine::CSymbol64 parentnode;
    ::NRadEngine::CSymbol64 subparentnode;
    SAnimParentNodeUtil();
    SAnimParentNodeUtil(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    SAnimParentNodeUtil(const ::NRadEngine::SAnimHeader &);
    SAnimParentNodeUtil(const ::NRadEngine::SAnimToPlay &);
};
}
static_assert(sizeof(::NRadEngine::SAnimParentNodeUtil) == 16, "sizeof NRadEngine::SAnimParentNodeUtil");
static_assert(offsetof(::NRadEngine::SAnimParentNodeUtil, parentnode) == 0, "offsetof NRadEngine::SAnimParentNodeUtil::parentnode");
static_assert(offsetof(::NRadEngine::SAnimParentNodeUtil, subparentnode) == 8, "offsetof NRadEngine::SAnimParentNodeUtil::subparentnode");
namespace NRadEngine {
struct SAnimHeader {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animset;
    ::NRadEngine::CSymbol64 parentnode;
    ::NRadEngine::CSymbol64 subparentnode;
    unsigned __int64 udurationin;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> pluginanim;
    float prog;
    unsigned int resumeanim;
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::CSymbol64 treename;
    ::NRadEngine::CSymbol64 treeanimset;
    ::NRadEngine::CSymbol64 treeparentnode;
    SAnimHeader();
    SAnimHeader(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64, unsigned int);
    SAnimHeader(const ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
    SAnimHeader(const ::NRadEngine::SAnimToPlay &);
    void FillSpec(::NRadEngine::SPlayAnimSpec &) const;
    unsigned int operator==(const ::NRadEngine::SAnimHeader &) const;
    unsigned int operator==(const ::NRadEngine::SPlayAnimSpec &) const;
    unsigned int operator!=(const ::NRadEngine::SAnimHeader &) const;
    unsigned int operator!=(const ::NRadEngine::SPlayAnimSpec &) const;
    static __int64 Compare(const ::NRadEngine::SAnimHeader &, const ::NRadEngine::SAnimHeader &);
    static __int64 Compare(const ::NRadEngine::SAnimHeader &, const ::NRadEngine::SAnimParentNodeUtil &);
    static __int64 Compare(const ::NRadEngine::SAnimHeader &, const ::NRadEngine::CSymbol64 &);
    ::NRadEngine::SAnimHeader & operator=(const ::NRadEngine::SPlayAnimSpec &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SAnimHeader) == 96, "sizeof NRadEngine::SAnimHeader");
static_assert(offsetof(::NRadEngine::SAnimHeader, name) == 0, "offsetof NRadEngine::SAnimHeader::name");
static_assert(offsetof(::NRadEngine::SAnimHeader, animset) == 8, "offsetof NRadEngine::SAnimHeader::animset");
static_assert(offsetof(::NRadEngine::SAnimHeader, parentnode) == 16, "offsetof NRadEngine::SAnimHeader::parentnode");
static_assert(offsetof(::NRadEngine::SAnimHeader, subparentnode) == 24, "offsetof NRadEngine::SAnimHeader::subparentnode");
static_assert(offsetof(::NRadEngine::SAnimHeader, udurationin) == 32, "offsetof NRadEngine::SAnimHeader::udurationin");
static_assert(offsetof(::NRadEngine::SAnimHeader, pluginanim) == 40, "offsetof NRadEngine::SAnimHeader::pluginanim");
static_assert(offsetof(::NRadEngine::SAnimHeader, prog) == 56, "offsetof NRadEngine::SAnimHeader::prog");
static_assert(offsetof(::NRadEngine::SAnimHeader, resumeanim) == 60, "offsetof NRadEngine::SAnimHeader::resumeanim");
static_assert(offsetof(::NRadEngine::SAnimHeader, gamespace) == 64, "offsetof NRadEngine::SAnimHeader::gamespace");
static_assert(offsetof(::NRadEngine::SAnimHeader, treename) == 72, "offsetof NRadEngine::SAnimHeader::treename");
static_assert(offsetof(::NRadEngine::SAnimHeader, treeanimset) == 80, "offsetof NRadEngine::SAnimHeader::treeanimset");
static_assert(offsetof(::NRadEngine::SAnimHeader, treeparentnode) == 88, "offsetof NRadEngine::SAnimHeader::treeparentnode");
namespace NRadEngine {
struct SAnimToPlay {
public:
    ::NRadEngine::SPlayAnimSpec spec;
    unsigned int wasbaseanim;
    unsigned int newbaseanim;
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::CSymbol64 subparentnode;
    SAnimToPlay();
    SAnimToPlay(unsigned int, unsigned int, const ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::SAnimToPlay) == 216, "sizeof NRadEngine::SAnimToPlay");
static_assert(offsetof(::NRadEngine::SAnimToPlay, spec) == 0, "offsetof NRadEngine::SAnimToPlay::spec");
static_assert(offsetof(::NRadEngine::SAnimToPlay, wasbaseanim) == 192, "offsetof NRadEngine::SAnimToPlay::wasbaseanim");
static_assert(offsetof(::NRadEngine::SAnimToPlay, newbaseanim) == 196, "offsetof NRadEngine::SAnimToPlay::newbaseanim");
static_assert(offsetof(::NRadEngine::SAnimToPlay, gamespace) == 200, "offsetof NRadEngine::SAnimToPlay::gamespace");
static_assert(offsetof(::NRadEngine::SAnimToPlay, subparentnode) == 208, "offsetof NRadEngine::SAnimToPlay::subparentnode");
namespace NRadEngine {
struct SBufferedAnim {
public:
    ::NRadEngine::SPlayAnimSpec spec;
    ::NRadEngine::CSymbol64 gamespace;
    SBufferedAnim(const ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::SBufferedAnim) == 200, "sizeof NRadEngine::SBufferedAnim");
static_assert(offsetof(::NRadEngine::SBufferedAnim, spec) == 0, "offsetof NRadEngine::SBufferedAnim::spec");
static_assert(offsetof(::NRadEngine::SBufferedAnim, gamespace) == 192, "offsetof NRadEngine::SBufferedAnim::gamespace");
namespace NRadEngine {
class CAnimLayer {
public:
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> pluginanim;
    ::NRadEngine::CCharacterBlender blender;
    ::NRadEngine::CAnimTreeTarget cache;
    ::NRadEngine::CSymbol64 name;
    unsigned __int64 evalidx;
    unsigned int hassubparents;
    ::NRadEngine::SPad<4> _pad0;
protected:
    void SetManualBlend(unsigned int);
    CAnimLayer(const ::NRadEngine::CAnimLayer &);
public:
    CAnimLayer();
protected:
    ::NRadEngine::CAnimLayer & operator=(const ::NRadEngine::CAnimLayer &);
public:
    void Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void CleanUp(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void Reset(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void Reset(float);
    unsigned int ManualBlend() const;
    float Blend() const;
    ::NRadEngine::CSymbol64 Name() const;
    unsigned int IsPluginLayer() const;
    unsigned int HasSubParents() const;
    unsigned __int64 EvaluatorIdx() const;
    void SetBlend(float);
    static __int64 Compare(const ::NRadEngine::CAnimLayer &, const ::NRadEngine::CAnimLayer &);
    static __int64 Compare(const ::NRadEngine::CAnimLayer &, const ::NRadEngine::CSymbol64 &);
    static __int64 Compare(const ::NRadEngine::CAnimLayer * const &, const ::NRadEngine::CAnimLayer * const &);
    static __int64 Compare(const ::NRadEngine::CAnimLayer * const &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::CAnimLayer) == 96, "sizeof NRadEngine::CAnimLayer");
static_assert(offsetof(::NRadEngine::CAnimLayer, pluginanim) == 0, "offsetof NRadEngine::CAnimLayer::pluginanim");
static_assert(offsetof(::NRadEngine::CAnimLayer, blender) == 16, "offsetof NRadEngine::CAnimLayer::blender");
static_assert(offsetof(::NRadEngine::CAnimLayer, cache) == 56, "offsetof NRadEngine::CAnimLayer::cache");
static_assert(offsetof(::NRadEngine::CAnimLayer, name) == 72, "offsetof NRadEngine::CAnimLayer::name");
static_assert(offsetof(::NRadEngine::CAnimLayer, evalidx) == 80, "offsetof NRadEngine::CAnimLayer::evalidx");
static_assert(offsetof(::NRadEngine::CAnimLayer, hassubparents) == 88, "offsetof NRadEngine::CAnimLayer::hassubparents");
static_assert(offsetof(::NRadEngine::CAnimLayer, _pad0) == 92, "offsetof NRadEngine::CAnimLayer::_pad0");
namespace NRadEngine {
struct SCharacterAnimationCD {
public:
    struct SResource;
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SCharacterAnimationCD) == 1, "sizeof NRadEngine::SCharacterAnimationCD");
struct NRadEngine::SCharacterAnimationCD::SProperties : public ::NRadEngine::SAnimationCD::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
};
static_assert(sizeof(::NRadEngine::SCharacterAnimationCD::SProperties) == 152, "sizeof NRadEngine::SCharacterAnimationCD::SProperties");
struct NRadEngine::SCharacterAnimationCD::SResource : public ::NRadEngine::SAnimationCD::SResource {
    void Setup(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    void Reset();
    void Detach();
    void Optimize();
    static const unsigned __int64 kDataVersion;
};
static_assert(sizeof(::NRadEngine::SCharacterAnimationCD::SResource) == 208, "sizeof NRadEngine::SCharacterAnimationCD::SResource");
typedef ::NRadEngine::CEvaluatorTarget<::NRadEngine::CLayerEvaluator> NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator;
namespace NRadEngine {
template <> class CEvaluatorTarget<::NRadEngine::CLayerEvaluator> {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTree> parenttree;
    ::NRadEngine::CLayerEvaluator * eval;
    CEvaluatorTarget();
    CEvaluatorTarget(::NRadEngine::CEvaluator *);
    ~CEvaluatorTarget();
    void Refresh() const;
    unsigned int Valid() const;
    ::NRadEngine::CLayerEvaluator * Instance() const;
    ::NRadEngine::CLayerEvaluator * operator->() const;
    ::NRadEngine::CLayerEvaluator & operator*() const;
    operator unsigned int() const;
};
}
static_assert(sizeof(::NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator) == 24, "sizeof NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator, parenttree) == 0, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator::parenttree");
static_assert(offsetof(::NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator, eval) == 16, "offsetof NRadEngine_CEvaluatorTarget_NRadEngine_CLayerEvaluator::eval");
namespace NRadEngine {
struct SCharacterAnimationCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CEvaluatorTarget<::NRadEngine::CLayerEvaluator> rootlayereval;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned __int64> animlayeridxs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CAnimLayer> animlayers;
    ::NRadEngine::CTable<::NRadEngine::SAnimHeader> baseanims;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> basecopylayers;
    ::NRadEngine::CTable<::NRadEngine::SAnimHeader> leftbehindanims;
    ::NRadEngine::CTable<::NRadEngine::SBufferedAnim> bufferedbaseanims;
    unsigned __int64 bufferinganimstatecount;
    ::NRadEngine::CSymbol64 baselayer;
    ::NRadEngine::SCompactPoolHandle self;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SCharacterAnimationCI) == 376, "sizeof NRadEngine::SCharacterAnimationCI");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, dataidx) == 0, "offsetof NRadEngine::SCharacterAnimationCI::dataidx");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, rootlayereval) == 8, "offsetof NRadEngine::SCharacterAnimationCI::rootlayereval");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, animlayeridxs) == 32, "offsetof NRadEngine::SCharacterAnimationCI::animlayeridxs");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, animlayers) == 96, "offsetof NRadEngine::SCharacterAnimationCI::animlayers");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, baseanims) == 128, "offsetof NRadEngine::SCharacterAnimationCI::baseanims");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, basecopylayers) == 184, "offsetof NRadEngine::SCharacterAnimationCI::basecopylayers");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, leftbehindanims) == 240, "offsetof NRadEngine::SCharacterAnimationCI::leftbehindanims");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, bufferedbaseanims) == 296, "offsetof NRadEngine::SCharacterAnimationCI::bufferedbaseanims");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, bufferinganimstatecount) == 352, "offsetof NRadEngine::SCharacterAnimationCI::bufferinganimstatecount");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, baselayer) == 360, "offsetof NRadEngine::SCharacterAnimationCI::baselayer");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, self) == 368, "offsetof NRadEngine::SCharacterAnimationCI::self");
static_assert(offsetof(::NRadEngine::SCharacterAnimationCI, flags) == 372, "offsetof NRadEngine::SCharacterAnimationCI::flags");
namespace NRadEngine {
class CCharacterAnimationCS : public ::NRadEngine::CAnimationCS {
public:
    struct MT;
protected:
    static volatile __int64 charmtupdateitr;
public:
    const ::NRadEngine::SCharacterAnimationCD::SResource * chardata;
    const ::NRadEngine::CTableXT<::NRadEngine::SCharacterAnimationCD::SProperties> * charproperties;
    ::NRadEngine::CCompactPoolBuffer<::NRadEngine::SCharacterAnimationCI> charcomponents;
protected:
    int InitCharacterCI(::NRadEngine::SCharacterAnimationCI &, const ::NRadEngine::SCharacterAnimationCD::SResource &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    int InitCharacterCIAnimLayers(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    ::NRadEngine::CAnimLayer & AnimLayer(::NRadEngine::SCharacterAnimationCI &, unsigned __int64) const;
    ::NRadEngine::CAnimLayer & AnimLayerByName(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CAnimationCS * GetAnimST(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void AddLayers(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &, ::NRadEngine::CLayerEvaluator *, unsigned int, unsigned __int64 &);
    unsigned int PushingAnimState(::NRadEngine::SCharacterAnimationCI &) const;
    unsigned int BufferingAnimState(::NRadEngine::SCharacterAnimationCI &) const;
    void SetBufferAnimState(::NRadEngine::SCharacterAnimationCI &, unsigned int);
    void PullAnimStateFromRoot(::NRadEngine::CTable<::NRadEngine::SAnimHeader> &, ::NRadEngine::CRootEvaluator *, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &, unsigned int);
    void PullAnimState(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimHeader> &, ::NRadEngine::CTable<::NRadEngine::SAnimToPlay> &);
    void CullOldBaseAnims(::NRadEngine::SCharacterAnimationCI &, const ::NRadEngine::CTable<::NRadEngine::SAnimHeader> &);
    void CullOldLeftBehindAnims(::NRadEngine::SCharacterAnimationCI &, const ::NRadEngine::CTable<::NRadEngine::SAnimHeader> &);
    void InitWithBaseAnims(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimToPlay> &);
    unsigned int HasSubParentNodes(::NRadEngine::SCharacterAnimationCI &, unsigned __int64);
    ::NRadEngine::CSymbol64 GetSubParentNode(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64);
    ::NRadEngine::CSymbol64 GetSubParentNode(::NRadEngine::SCharacterAnimationCI &, unsigned __int64);
    void AddNewBaseAnim(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimToPlay> &, const ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CSymbol64);
    void AddNewLeftBehindAnim(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::SAnimToPlay &);
    virtual void PushAnimState(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimHeader> &, ::NRadEngine::CTable<::NRadEngine::SAnimToPlay> &, void (*)(void *, ::NRadEngine::SPlayAnimSpec &), void *);
    void ClearAllAnims(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimHeader> &);
    void PlayAllAnims(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CTable<::NRadEngine::SAnimToPlay> &, void (*)(void *, ::NRadEngine::SPlayAnimSpec &), void *);
    void ClearAnimationInternal(::NRadEngine::SCharacterAnimationCI &, unsigned __int64, float, float, float);
    void ClearAnimationInternal(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64, float, float, float);
    ::NRadEngine::CAnimTree * PlayAnimationInternal(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::SPlayAnimSpec &, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTreeTarget *);
    ::NRadEngine::CLayerEvaluator * RootLayerEval(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CAnimLayer &);
public:
    ::NRadEngine::CLayerEvaluator * RootLayerEval(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
protected:
    unsigned __int64 AnimLayerIndex(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64) const;
public:
    unsigned __int64 AnimLayerIndex(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
protected:
    unsigned int IsPluginLayer(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64) const;
public:
    unsigned int IsPluginLayer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
protected:
    unsigned int IsCopyLayer(::NRadEngine::SCharacterAnimationCI &, ::NRadEngine::CSymbol64);
    void ReplayAllAnimation(::NRadEngine::SCharacterAnimationCI &, __int64, unsigned int, unsigned int);
public:
    void ReplayAllAnimation(::NRadEngine::SCompactPoolHandle, __int64, unsigned int, unsigned int);
protected:
    void Shutdown(::NRadEngine::SCharacterAnimationCI &);
public:
    virtual int Shutdown();
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CAnimationCS::Category_(); }
    static CSymbol64 Identity_() { return SCharacterAnimationCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CCharacterAnimationCS::Category_() && type == ::NRadEngine::CCharacterAnimationCS::Identity_())
            return 1;
        return ::NRadEngine::CAnimationCS::StaticIsA(category, type);
    }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = CAnimationCS::Category_(); identity = CAnimationCS::Identity_(); } else CAnimationCS::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CCharacterAnimationCS::MT *> &);
    ::NRadEngine::CCharacterAnimationCS * GetST();
    const ::NRadEngine::CCharacterAnimationCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CCharacterAnimationCS *> &);
    ::NRadEngine::CCharacterAnimationCS * UnsafeGetST();
    const ::NRadEngine::CCharacterAnimationCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *p) { SDataSetter<CCharacterAnimationCS, SCharacterAnimationCD, 2>(this, p); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCharacterAnimationCD, 2 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCharacterAnimationCD, 2 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SCharacterAnimationCD, 2 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SCharacterAnimationCD, 2>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle Component(SComponentID id) const
    {
        if (id.componentname == kEmptySymbol)
            id.componentname = Identity();
        return components.HandleFromOwner(id);
    }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SAnimationCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *dest, SActor destactor, SComponentID compid) const {
        return GetComponentResourceDataT<SCharacterAnimationCD>(*(SncaComponentData::SCombinedData<SCharacterAnimationCD> *)dest, destactor, *charproperties, compid);
    }
    void SetData(const SCharacterAnimationCD::SResource *data_) {
        CAnimationCS::SetData(data_);
        chardata = data_;
    }
    void SetProperties(const ::NRadEngine::CTableXT<::NRadEngine::SCharacterAnimationCD::SProperties> * p) { charproperties = p; }
    CCharacterAnimationCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CCharacterAnimationCS();
    virtual int Initialize();
    int SaveLoadCharacterCI(::NRadEngine::CGameSaveStream &, ::NRadEngine::SCompactPoolHandle);
    void UpdateAnimationsGlobal();
    void UpdateIKGlobal();
    void UpdateAnimationsGlobalMT(unsigned int, unsigned int);
    void UpdateIKGlobalMT(unsigned int, unsigned int);
    int InitializeAnimLayers();
    float GetLayerBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    unsigned int IsLayerManualBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    const ::NRadEngine::CAnimTreeTarget & GetLayerAnimCache(::NRadEngine::SCompactPoolHandle, unsigned __int64) const;
    const ::NRadEngine::CAnimTreeTarget & GetLayerAnimCache(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    void SetLayerManualBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void SetLayerManualBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    void SetLayerManualBlendOn(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void SetLayerManualBlendOff(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int, float);
    void SetLayerDisabled(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    virtual void SetLayerPaused(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
    virtual void SetLayerPaused(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void SetLayerBlendOutputMax(::NRadEngine::SCompactPoolHandle, unsigned __int64, float);
    void PlayAnimationScheme(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::SAnimSchemeData &, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTreeTarget *, void (*)(void *, ::NRadEngine::SPlayAnimSpec &), void *);
    virtual ::NRadEngine::CAnimTree * PlayAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::SPlayAnimSpec, ::NRadEngine::CSymbol64, ::NRadEngine::CAnimTreeTarget *);
    void ClearAnimation(::NRadEngine::SCompactPoolHandle, unsigned __int64, float, float, float);
    void ClearAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float, float, float);
    void KillAnimation(::NRadEngine::SCompactPoolHandle, unsigned __int64);
    void KillAnimation(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    virtual CFuture<CAnimTree *> DeferredPlayAnimation(SCompactPoolHandle component, SPlayAnimSpec value, CSymbol64 value2, CAnimTreeTarget * value3)
    {
        return CDeferredMethodQueue::SFunctor4<CAnimTree *,CCharacterAnimationCS,SCompactPoolHandle,SPlayAnimSpec,CSymbol64,CAnimTreeTarget *>::QueueMethod(__MethodQueue(), this, &CCharacterAnimationCS::PlayAnimation, component, value, value2, value3);
    }
    virtual void DeferredSetLayerPaused(SCompactPoolHandle component, CSymbol64 value, unsigned int value2) {
        CDeferredMethodQueue::SFunctor3<void,CCharacterAnimationCS,SCompactPoolHandle,CSymbol64,unsigned int>::QueueMethod(__MethodQueue(), this, &CCharacterAnimationCS::SetLayerPaused, component, value, value2);
    }
    virtual void DeferredSetLayerPaused(SCompactPoolHandle component, unsigned __int64 value, unsigned int value2) {
        CDeferredMethodQueue::SFunctor3<void,CCharacterAnimationCS,SCompactPoolHandle,unsigned __int64,unsigned int>::QueueMethod(__MethodQueue(), this, &CCharacterAnimationCS::SetLayerPaused, component, value, value2);
    }
    virtual void DeferredClearAnimation(SCompactPoolHandle component, unsigned __int64 value, float value2, float value3, float value4)
    {
        CDeferredMethodQueue::SFunctor5<void,CCharacterAnimationCS,SCompactPoolHandle,unsigned __int64,float,float,float>::QueueMethod(__MethodQueue(), this, &CCharacterAnimationCS::ClearAnimation, component, value, value2, value3, value4);
    }
    virtual void DeferredClearAnimation(SCompactPoolHandle handle, CSymbol64 layeridx, float transout, float smoothp, float smooths) {
        CDeferredMethodQueue::SFunctor5<void,CCharacterAnimationCS,SCompactPoolHandle,CSymbol64,float,float,float>::QueueMethod(__MethodQueue(), this, &CCharacterAnimationCS::ClearAnimation, handle, layeridx, transout, smoothp, smooths);
    }
    void DeferredSetLayerManualBlend(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, unsigned int);
    void DeferredSetLayerManualBlend(::NRadEngine::SCompactPoolHandle, unsigned __int64, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CCharacterAnimationCS) == 472, "sizeof NRadEngine::CCharacterAnimationCS");
static_assert(offsetof(::NRadEngine::CCharacterAnimationCS, chardata) == 416, "offsetof NRadEngine::CCharacterAnimationCS::chardata");
static_assert(offsetof(::NRadEngine::CCharacterAnimationCS, charproperties) == 424, "offsetof NRadEngine::CCharacterAnimationCS::charproperties");
static_assert(offsetof(::NRadEngine::CCharacterAnimationCS, charcomponents) == 432, "offsetof NRadEngine::CCharacterAnimationCS::charcomponents");
struct NRadEngine::CCharacterAnimationCS::MT : public ::NRadEngine::CCharacterAnimationCS {
public:
};
static_assert(sizeof(::NRadEngine::CCharacterAnimationCS::MT) == 472, "sizeof NRadEngine::CCharacterAnimationCS::MT");

namespace NRadEngine { inline CEvaluatorTarget<CLayerEvaluator>::CEvaluatorTarget() : parenttree(0), eval(0) {} }

#include "engine/libs/animation/clayerevaluator.h"
namespace NRadEngine {
inline CSymbol64 SCharacterAnimationCD::SProperties::ComponentType() { return RAD_SYM("ncaCharacterAnimation"); }
inline CCharacterAnimationCS *CCharacterAnimationCS::GetST() { return GetSTInternal<CCharacterAnimationCS>(); }
inline unsigned int CCharacterAnimationCS::GlobalGetST(CTable<CCharacterAnimationCS *> &systems) { return GlobalGetSTInternal(systems); }
inline SAnimParentNodeUtil::SAnimParentNodeUtil(const SAnimHeader &header) : parentnode(header.parentnode), subparentnode(header.subparentnode) {}
inline unsigned int SAnimHeader::operator==(const SAnimHeader &rhs) const {
    return name == rhs.name && animset == rhs.animset && parentnode == rhs.parentnode && subparentnode == rhs.subparentnode;
}
inline unsigned int SAnimHeader::operator!=(const SAnimHeader &rhs) const { return !(*this == rhs); }
inline unsigned int SAnimHeader::operator==(const SPlayAnimSpec &rhs) const {
    return name == rhs.name && animset == rhs.animset && parentnode == rhs.parentnode;
}
inline __int64 SAnimHeader::Compare(const SAnimHeader &l, const SAnimParentNodeUtil &r) {
    const __int64 result = CSymbol64::Compare(l.parentnode, r.parentnode);
    if (result == 0)
        return CSymbol64::Compare(l.subparentnode, r.subparentnode);
    return result;
}
inline __int64 SAnimHeader::Compare(const SAnimHeader &l, const SAnimHeader &r) {
    const __int64 result = CSymbol64::Compare(l.parentnode, r.parentnode);
    if (result == 0)
        return CSymbol64::Compare(l.subparentnode, r.subparentnode);
    return result;
}
inline __int64 SAnimHeader::Compare(const SAnimHeader &l, const CSymbol64 &r) { return CSymbol64::Compare(l.parentnode, r); }
inline SAnimToPlay::SAnimToPlay() : spec(kEmptySymbol, 0), wasbaseanim(0), newbaseanim(0), gamespace(kEmptySymbol), subparentnode(kEmptySymbol) {}
inline SAnimParentNodeUtil::SAnimParentNodeUtil(const SAnimToPlay &toplay) : parentnode(toplay.spec.parentnode), subparentnode(toplay.subparentnode) {}
inline unsigned int CCharacterAnimationCS::PushingAnimState(SCharacterAnimationCI &ci) const { return ci.flags.True(0x1); }
inline unsigned int CCharacterAnimationCS::BufferingAnimState(SCharacterAnimationCI &ci) const { return ci.bufferinganimstatecount != 0; }
inline SAnimParentNodeUtil::SAnimParentNodeUtil(CSymbol64 parentnode_, CSymbol64 subparentnode_) : parentnode(parentnode_), subparentnode(subparentnode_) {}
inline SAnimHeader::SAnimHeader(const SPlayAnimSpec &spec, CSymbol64 gamespace_, CSymbol64 subparentnode_, unsigned __int64 udurationin_)
    : name(spec.name), animset(spec.animset), parentnode(spec.parentnode), subparentnode(subparentnode_), udurationin(udurationin_),
      resumeanim(spec.ResumeAnim()), gamespace(gamespace_), treename(spec.name), treeanimset(spec.animset), treeparentnode(spec.parentnode) {}
inline SAnimHeader &SAnimHeader::operator=(const SPlayAnimSpec &spec) {
    name = spec.name;
    animset = spec.animset;
    parentnode = spec.parentnode;
    udurationin = spec.transitionparms.udurationin;
    treename = spec.name;
    treeanimset = spec.animset;
    treeparentnode = spec.parentnode;
    resumeanim = spec.ResumeAnim();
    return *this;
}
inline SAnimToPlay::SAnimToPlay(unsigned int wasbaseanim_, unsigned int newbaseanim_, const SPlayAnimSpec &spec_, CSymbol64 gamespace_, CSymbol64 subparentnode_)
    : spec(spec_), wasbaseanim(wasbaseanim_), newbaseanim(newbaseanim_), gamespace(gamespace_), subparentnode(subparentnode_) {}
inline SBufferedAnim::SBufferedAnim(const SPlayAnimSpec &spec_, CSymbol64 gamespace_) : spec(spec_), gamespace(gamespace_) {}
inline unsigned int CAnimLayer::IsPluginLayer() const { return pluginanim.Valid(); }
inline unsigned int CAnimLayer::HasSubParents() const { return hassubparents; }
inline void CAnimLayer::CleanUp(CLocalComponentHandle<CAnimationCS> &anim) { blender.CleanUp(anim); }
inline CAnimationCS *CCharacterAnimationCS::GetAnimST(CLocalComponentHandle<CAnimationCS> &anim) {
    return anim.ComponentSystem<CAnimationCS>()->GetST();
}
inline CAnimLayer &CCharacterAnimationCS::AnimLayer(SCharacterAnimationCI &ci, unsigned __int64 layeridx) const { RAD_ASSERT(layeridx < ci.animlayers.Used()); return ci.animlayers[layeridx]; }
inline unsigned __int64 CCharacterAnimationCS::AnimLayerIndex(SCharacterAnimationCI &ci, CSymbol64 name) const {
    const unsigned __int64 key = ci.animlayeridxs.FindKey(name);
    return key != (unsigned __int64)-1 ? ci.animlayeridxs[key].Value() : (unsigned __int64)-1;
}
inline CAnimLayer &CCharacterAnimationCS::AnimLayerByName(SCharacterAnimationCI &ci, CSymbol64 name) const { return AnimLayer(ci, AnimLayerIndex(ci, name)); }
inline void CCharacterAnimationCS::SetBufferAnimState(SCharacterAnimationCI &ci, unsigned int buffer) {
    RAD_ASSERT(buffer || ci.bufferinganimstatecount > 0);
    if (buffer) {
        ++ci.bufferinganimstatecount;
    } else if (ci.bufferinganimstatecount == 1) {
        ci.bufferinganimstatecount = 0;
        if (ci.bufferedbaseanims.Used() > 0)
            ReplayAllAnimation(ci, 0, 1, 0);
    } else {
        --ci.bufferinganimstatecount;
    }
}
}

namespace NRadEngine {
inline CEvaluatorTarget<CLayerEvaluator>::~CEvaluatorTarget() {}
inline void CEvaluatorTarget<CLayerEvaluator>::Refresh() const { parenttree.Refresh(); }
inline unsigned int CEvaluatorTarget<CLayerEvaluator>::Valid() const { return parenttree.Valid() && eval; }
inline CLayerEvaluator *CEvaluatorTarget<CLayerEvaluator>::Instance() const { return eval; }
}

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CAnimLayer::CAnimLayer() : cache(0), name(kEmptySymbol), evalidx((unsigned __int64)-1), hassubparents(0), _pad0(0) {}
}

namespace NRadEngine {
inline void SAnimHeader::FillSpec(SPlayAnimSpec &spec) const
{
    spec.name = name;
    spec.animset = animset;
    spec.parentnode = parentnode;
    spec.transitionparms = STransitionParms(udurationin);
    spec.SetResumeAnim(resumeanim);
}
}

#include "engine/libs/components/canimationcs.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/clayerevaluator.h"
namespace NRadEngine {
inline unsigned int CLayerEvaluator::IsType(CEvaluator *eval) { return eval->EvaluatorType() == eEvalTypeLayer; }
inline CEvaluatorTarget<CLayerEvaluator>::CEvaluatorTarget(CEvaluator *e) : parenttree(0), eval(0) {
    if (e) {
        if (!CLayerEvaluator::IsType(e)) {
            RAD_ASSERT(false);
        } else {
            eval = static_cast<CLayerEvaluator *>(e);
            RAD_ASSERT(eval->ParentTree());
            parenttree = eval->ParentTree();
        }
    } else {
        eval = 0;
        parenttree = 0;
    }
}
}

namespace NRadEngine {
}

inline NRadEngine::CCharacterAnimationCS::~CCharacterAnimationCS() {}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

#include "engine/libs/containers/containerinspectors.h"
namespace NRadEngine {
inline void SCharacterAnimationCD::SResource::Reset() {
    CContainerResetInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
inline void SCharacterAnimationCD::SResource::Setup(const CMemParmsT<unsigned __int64> &parms) {
    CContainerSetupInspector inspector(parms);
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
inline void SCharacterAnimationCD::SResource::Detach() {
    CContainerDetachInspector inspector;
    RAD_CHECK_NOBREAK(Inspect(inspector));
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SAnimHeader::SAnimHeader() : name(::NRadEngine::kEmptySymbol), animset(::NRadEngine::kEmptySymbol), parentnode(::NRadEngine::kEmptySymbol), subparentnode(::NRadEngine::kEmptySymbol), udurationin(0), resumeanim(0), gamespace(::NRadEngine::kEmptySymbol), treename(::NRadEngine::kEmptySymbol), treeanimset(::NRadEngine::kEmptySymbol), treeparentnode(::NRadEngine::kEmptySymbol) {}
inline NRadEngine::SCharacterAnimationCD::SProperties::SProperties() {}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CAnimLayer::ManualBlend() const { return blender.Manual(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CAnimLayer::Name() const { return name; }
inline void NRadEngine::CAnimLayer::SetManualBlend(unsigned int a0) { blender.SetManual(a0); }
inline void NRadEngine::CCharacterAnimationCS::SetLayerManualBlendOn(::NRadEngine::SCompactPoolHandle a0, unsigned __int64 a1) { SetLayerManualBlend(a0, a1, 1); }

namespace NRadEngine {
inline CCharacterAnimationCS::CCharacterAnimationCS(const CComponentSystemInit &init) : CAnimationCS(init), chardata(nullptr) {}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
