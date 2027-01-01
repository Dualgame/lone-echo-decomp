#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CEvaluator; }
namespace NRadEngine { struct SCharacterEvaluatorFork; }
namespace NRadEngine { class CCharacterEvaluatorIterator; }
namespace NRadEngine {
struct SCharacterEvaluatorFork {
public:
    ::NRadEngine::CEvaluator * parent;
    unsigned __int64 childidx;
    SCharacterEvaluatorFork(::NRadEngine::CEvaluator *);
    ::NRadEngine::CEvaluator * CurrentChild();
    ::NRadEngine::CEvaluator * Parent() const;
    unsigned int ShouldSkipCurrentChild();
    void ToNextChild();
};
}
static_assert(sizeof(::NRadEngine::SCharacterEvaluatorFork) == 16, "sizeof NRadEngine::SCharacterEvaluatorFork");
static_assert(offsetof(::NRadEngine::SCharacterEvaluatorFork, parent) == 0, "offsetof NRadEngine::SCharacterEvaluatorFork::parent");
static_assert(offsetof(::NRadEngine::SCharacterEvaluatorFork, childidx) == 8, "offsetof NRadEngine::SCharacterEvaluatorFork::childidx");
namespace NRadEngine {
class CCharacterEvaluatorIterator {
public:
    ::NRadEngine::CStack<::NRadEngine::SCharacterEvaluatorFork,::NRadEngine::CTable> * forks;
    CCharacterEvaluatorIterator(::NRadEngine::CEvaluator *, ::NRadEngine::CStack<::NRadEngine::SCharacterEvaluatorFork,::NRadEngine::CTable> *);
    ::NRadEngine::CCharacterEvaluatorIterator & operator++();
    ::NRadEngine::CEvaluator * Instance() const;
    unsigned __int64 Depth() const;
};
}
static_assert(sizeof(::NRadEngine::CCharacterEvaluatorIterator) == 8, "sizeof NRadEngine::CCharacterEvaluatorIterator");
static_assert(offsetof(::NRadEngine::CCharacterEvaluatorIterator, forks) == 0, "offsetof NRadEngine::CCharacterEvaluatorIterator::forks");
#include "components/canimationcs.h"
#include "containers/ccompactpool.h"
#include "engine/libs/animation/canimtree.h"
#include "engine/libs/animation/cattachmentevaluator.h"
#include "engine/libs/animation/cautolayerevaluator.h"
#include "engine/libs/animation/ctransitionmanager.h"
#include "engine/libs/animation/clayerevaluator.h"
#include "engine/libs/animation/clinearblend.h"
#include "engine/libs/animation/crootevaluator.h"
#include "engine/libs/animation/splayanimspec.h"
#include "engine/libs/components/canimtreehandle.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/canimtreetarget.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/threading/cthreaddata.h"

#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/components/cplugincs.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
static CLayerEvaluator *GetFirstLayerEvaluator(CRootEvaluator *rooteval) {
    RAD_ASSERT(rooteval != 0);
    RAD_ASSERT(rooteval->Child(0) != 0);
    RAD_ASSERT(rooteval->Child(0)->EvaluatorType() == eEvalTypeLayer);
    return static_cast<CLayerEvaluator *>(rooteval->Child(0));
}
}
namespace NRadEngine {
inline SCharacterEvaluatorFork::SCharacterEvaluatorFork(CEvaluator *parent_) : parent(parent_), childidx(0) {}
}

namespace NRadEngine {
inline CEvaluator *SCharacterEvaluatorFork::CurrentChild() { return parent->Child(childidx); }
}

namespace NRadEngine {
inline CEvaluator *SCharacterEvaluatorFork::Parent() const { return parent; }
}

namespace NRadEngine {
unsigned int SCharacterEvaluatorFork::ShouldSkipCurrentChild() {
    if (parent->EvaluatorType() == eEvalTypeAutoLayer)
        return 1;
    else if (parent->EvaluatorType() == eEvalTypeLayer) {
        CLayerEvaluator *layerparent = static_cast<CLayerEvaluator *>(parent);
        CLayerInst &layerinst = layerparent->Layer(childidx);
        if (layerinst.AttachChildAsAutoLayerEval())
            return 0;
        else if (layerinst.IsBlenderActive() || layerinst.IsBlendingIn() || layerinst.IsAttachDirty())
            return 0;
        return 1;
    }
    if (parent->EvaluatorType() == eEvalTypeAttachment) {
        CAttachmentEvaluator *attachparent = static_cast<CAttachmentEvaluator *>(parent);
        CAnimTree *tree = attachparent->Attachment().GetTree();
        if (!tree || !tree->HasAttachments())
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
inline void SCharacterEvaluatorFork::ToNextChild() {
    ++childidx;
    while (CurrentChild() && ShouldSkipCurrentChild())
        ++childidx;
}
}
namespace NRadEngine {
inline CCharacterEvaluatorIterator::CCharacterEvaluatorIterator(CEvaluator *root, CStack<SCharacterEvaluatorFork, CTable> *forks_) {
    RAD_ASSERT(root && forks_);
    forks = forks_;
    forks->Push(SCharacterEvaluatorFork(root));
}
}

namespace NRadEngine {
CCharacterEvaluatorIterator &CCharacterEvaluatorIterator::operator++() {
    CEvaluator *child = 0;
    while (forks->Used() > 0) {
        SCharacterEvaluatorFork &fork = forks->Top();
        child = fork.CurrentChild();
        if (child && fork.ShouldSkipCurrentChild()) {
            fork.ToNextChild();
            child = fork.CurrentChild();
        }
        if (child) {
            forks->Push(SCharacterEvaluatorFork(child));
            break;
        }
        forks->Pop();
        if (forks->Used() > 0)
            forks->Top().ToNextChild();
    }
    return *this;
}
}

namespace NRadEngine {
inline CEvaluator *CCharacterEvaluatorIterator::Instance() const {
    if (forks->Used() == 0)
        return 0;
    const SCharacterEvaluatorFork &fork = forks->Top();
    return fork.Parent();
}
}

namespace NRadEngine {
void CAnimLayer::Initialize(CSymbol64 layername, CLocalComponentHandle<CAnimationCS> &anim) {
    CFixedStringT<64> blendname;
    blendname.SPrintF("%sblend", layername.String());
    blender.Initialize(CSymbol64(CSymbol64::CalculateSymbolValue(blendname.Ascii(), -1, 1, (unsigned __int64)-1, 1)), anim);
}
}

namespace NRadEngine {
void CAnimLayer::Reset(CLocalComponentHandle<CAnimationCS> &pluginanim_)
{
    blender.Reset(pluginanim_);
    cache = (CAnimTreeHandle *)0;
    name = kEmptySymbol;
    evalidx = (unsigned __int64)-1;
    hassubparents = 0;
}
}
namespace NRadEngine {
int SCharacterAnimationCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp) {
    return static_cast<CCharacterAnimationCS &>(cs).SaveLoadCharacterCI(s, hcomp);
}
}

namespace NRadEngine {
int CCharacterAnimationCS::InitCharacterCI(SCharacterAnimationCI &ci, const SCharacterAnimationCD::SResource &cd, SComponentID compid,
                                           SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context) {
    ci.dataidx = dataidx;
    ci.self = comphandle;
    ci.bufferinganimstatecount = 0;
    ci.baselayer = kEmptySymbol;

    ci.leftbehindanims.Reserve(8);
    ci.baseanims.Reserve(32);
    ci.basecopylayers.Reserve(2);
    ci.bufferedbaseanims.Reserve(32);
    ci.animlayers.InitConstruct(32, 0, CMemoryContext::CurrentPtr());
    ci.animlayeridxs.Reserve(32);

    ci.leftbehindanims.SetExpansion(0);
    ci.baseanims.SetExpansion(0);
    ci.basecopylayers.SetExpansion(0);
    ci.bufferedbaseanims.SetExpansion(0);
    ci.animlayeridxs.SetExpansion(0);

    CRootEvaluator *rooteval = RootEvaluator(ci.self);
    if (!rooteval)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccharacteranimationcs.cpp", 318, RAD_SYM("RAD:DATA ERROR"),
                                          "Actor %s has a character animation component, but no root animation evaluator. Make sure to specify a setupanim in data for the character animation component.",
                                          gamespace->ActorDisplayName(compid.actor));
    ci.rootlayereval = rooteval->Child(0);
    SetUpdateDeltaTransform(ci.self, 1);
    return 0;
}
}

namespace NRadEngine {
int CCharacterAnimationCS::InitCharacterCIAnimLayers(SCompactPoolHandle comphandle) {
    if (!components.IsValidHandle(comphandle))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccharacteranimationcs.cpp", 334, RAD_SYM("RAD:CODE ERROR"),
                                          "InitCharacterCIAnimLayers called for invalid handle.");
    SCharacterAnimationCI &ci = charcomponents.Get(comphandle);
    SActor actor = components.Owner(comphandle).actor;
    CAnimationCS *animcs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    CPluginCS *plugincs = gamespace->GetST()->FindComponentSystem<CPluginCS>();
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    CTable<CSymbol64> names(CMemParmsT<unsigned __int64>(16, 0, allocator));
    if (plugincs) {
        SComponentID compid;
        for (plugincs->FirstActorComponent(actor, compid); compid.actor.Valid(); plugincs->NextActorComponent(compid))
            names.Grow(compid.componentname);
    }
    CTable<SCompactPoolHandle> handles(CMemParmsT<unsigned __int64>(names.Used(), 0, allocator));
    unsigned __int64 numlayers = ci.rootlayereval.Instance()->NumLayers();
    for (unsigned __int64 i = 0; i < names.Used(); ++i) {
        SCompactPoolHandle pch = animcs->Component(actor, names[i]);
        if (!animcs->IsComponentValid(pch))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/ccharacteranimationcs.cpp", 362, RAD_SYM("RAD:DATA ERROR"),
                                              "Could not find valid anim component %s on actor %s", names[i].String(), gamespace->ActorName(actor).String());
        handles.Grow(pch);
        CLayerEvaluator *layereval = GetFirstLayerEvaluator(animcs->RootEvaluator(pch));
        if (layereval) {
            const unsigned __int64 nlayers = layereval->NumLayers();
            numlayers += nlayers;
            for (unsigned __int64 j = 0; j < nlayers; ++j) {
                CLayerInst &layerinst = layereval->Layer(j);
                if (layerinst.AttachChildType() == eEvalTypeAutoLayer) {
                    CEvaluator *autolayer = layerinst.AttachChild();
                    unsigned __int64 childidx = 0;
                    CEvaluator *child = autolayer->Child(childidx);
                    while (child) {
                        if (child->EvaluatorType() == eEvalTypeAttachment)
                            ++numlayers;
                        ++childidx;
                        child = autolayer->Child(childidx);
                    }
                }
            }
        }
    }
    ci.animlayeridxs.RemoveAll();
    for (unsigned __int64 i = 0; i < ci.animlayers.Used(); ++i)
        ci.animlayers[i].cache = (CAnimTreeHandle *)0;
    CLocalComponentHandle<CAnimationCS> ah;
    ah.Set(CAnimationCS::GetMT(), ci.self);
    ci.animlayers.SetUsed(numlayers);
    if (gamespace->Initializing()) {
        for (unsigned __int64 i = 0; i < ci.animlayers.Used(); ++i)
            CMemory::Construct<CAnimLayer>(&ci.animlayers[i]);
    } else {
        for (unsigned __int64 i = 0; i < ci.animlayers.Used(); ++i)
            ci.animlayers[i].Reset(ah);
    }
    unsigned __int64 startidx = 0;
    AddLayers(ci, ah, ci.rootlayereval.Instance(), 0, startidx);
    for (unsigned __int64 i = 0; i < handles.Used(); ++i) {
        ah.Set(animcs->GetMT(), handles[i]);
        AddLayers(ci, ah, GetFirstLayerEvaluator(animcs->RootEvaluator(handles[i])), 1, startidx);
    }
    return 0;
}
}

namespace NRadEngine {
int CCharacterAnimationCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(CAnimationCS::SaveLoadInternal(s));
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, charcomponents));
    return 0;
}
}

namespace NRadEngine {
int CCharacterAnimationCS::SaveLoadComponentInternal(CGameSaveStream &stream, SComponentID id)
{
    int erval = CAnimationCS::SaveLoadInternal(stream);
    if (erval)
        return erval;
    return SaveLoadComponentInstance(stream, CAnimationCS::components, id);
}
}

namespace NRadEngine {
void CCharacterAnimationCS::AddLayers(SCharacterAnimationCI &ci, CLocalComponentHandle<CAnimationCS> &anim, CLayerEvaluator *layereval, unsigned int plugin,
                                      unsigned __int64 &startidx) {
    const unsigned __int64 numlayers = layereval->NumLayers();
    for (unsigned __int64 i = 0; i < numlayers; ++i) {
        CLayerInst &layerinst = layereval->Layer(i);
        if (!layerinst.AttachChild())
            continue;
        const EEvalType attachtype = layerinst.AttachChildType();
        if (attachtype != eEvalTypeAttachment && attachtype != eEvalTypeAutoLayer)
            continue;

        const CSymbol64 layername = layerinst.Name();
        RAD_ASSERT(ci.animlayeridxs.FindKey(layername) == (unsigned __int64)-1);
        if (ci.baselayer == kEmptySymbol)
            ci.baselayer = layername;
        ci.animlayeridxs.InsertSorted(layername, startidx);

        CAnimLayer &layer = ci.animlayers[startidx];
        layer.name = layername;
        layer.evalidx = i;
        if (plugin)
            layer.pluginanim = anim;
        layer.hassubparents = attachtype == eEvalTypeAutoLayer;
        if (layer.hassubparents) {
            CEvaluator *autolayer = layerinst.AttachChild();
            unsigned __int64 childidx = 0;
            CEvaluator *child = autolayer->Child(childidx);
            while (child) {
                if (child->EvaluatorType() == eEvalTypeAttachment)
                    ci.animlayeridxs.InsertSorted(child->Name(), startidx);
                ++childidx;
                child = autolayer->Child(childidx);
            }
        }
        ++startidx;

        if (i == 0 && !plugin)
            continue;
        layer.Initialize(layername, anim);
        layerinst.SetBlender(&layer.blender.Blender(), 0);
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::PullAnimStateFromRoot(CTable<SAnimHeader> &playinganims, CRootEvaluator *rooteval, CLocalComponentHandle<CAnimationCS> &pluginanim,
                                                  unsigned int plugin) {
    RAD_ASSERT(rooteval != 0);
    CStack<SCharacterEvaluatorFork, CTable> forks(CMemParmsT<unsigned __int64>(32, 32, CThreadData<CStackAllocator, 0>::Instance()));
    CCharacterEvaluatorIterator iter(rooteval, &forks);
    while (iter.Instance()) {
        if (iter.Instance()->EvaluatorType() == eEvalTypeAttachment) {
            CAttachmentEvaluator *attacheval = static_cast<CAttachmentEvaluator *>(iter.Instance());
            CAnimTree *attachtree = attacheval->Attachment().GetTree();
            if (attachtree) {
                CRootEvaluator *attachroot = attachtree->Root();
                if (!attachroot->IsFinished()) {
                    playinganims.Grow(SAnimHeader());
                    SAnimHeader &header = playinganims.GetLast();
                    header.parentnode = attacheval->Name();
                    header.name = attachroot->TreeName();
                    header.animset = attachroot->TreeAnimSet();
                    header.prog = attachroot->GetProgress();
                    header.pluginanim = plugin ? pluginanim : CLocalComponentHandle<CAnimationCS>();
                }
            }
        } else if (iter.Instance()->EvaluatorType() == eEvalTypeAutoLayer) {
            CAutoLayerEvaluator *autoeval = static_cast<CAutoLayerEvaluator *>(iter.Instance());
            unsigned __int64 idx = 0;
            while (autoeval->Child(idx)) {
                CEvaluator *eval = autoeval->Child(idx);
                if (eval->EvaluatorType() == eEvalTypeAttachment) {
                    CAttachmentEvaluator *attacheval = static_cast<CAttachmentEvaluator *>(eval);
                    CAnimTree *attachtree = attacheval->Attachment().GetTree();
                    if (attachtree) {
                        CRootEvaluator *attachroot = attachtree->Root();
                        if (!attachroot->IsFinished()) {
                            playinganims.Grow(SAnimHeader());
                            SAnimHeader &header = playinganims.GetLast();
                            header.parentnode = autoeval->Name();
                            header.subparentnode = attacheval->Name();
                            header.name = attachroot->TreeName();
                            header.animset = attachroot->TreeAnimSet();
                            header.prog = attachroot->GetProgress();
                            header.pluginanim = plugin ? pluginanim : CLocalComponentHandle<CAnimationCS>();
                        }
                    }
                }
                ++idx;
            }
        }
        ++iter;
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::PullAnimState(SCharacterAnimationCI &ci, CTable<SAnimHeader> &playinganims, CTable<SAnimToPlay> &toplayanims) {
    playinganims.RemoveAll();
    CLocalComponentHandle<CAnimationCS> pluginanim;
    PullAnimStateFromRoot(playinganims, RootEvaluator(ci.self), pluginanim, 0);
    const unsigned __int64 numlayers = ci.animlayers.Used();
    CTable<SCompactPoolHandle> pulledplugins(CMemParmsT<unsigned __int64>(numlayers, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 i = 0; i < numlayers; ++i) {
        CAnimLayer &layer = ci.animlayers[i];
        if (!layer.IsPluginLayer())
            continue;
        unsigned __int64 idx = (unsigned __int64)-1;
        SCompactPoolHandle plugincomp = layer.pluginanim.Component();
        if (pulledplugins.BinarySearch(plugincomp, idx))
            continue;
        pulledplugins.Insert(idx, plugincomp, 1);
        PullAnimStateFromRoot(playinganims, GetAnimST(layer.pluginanim)->RootEvaluator(plugincomp), layer.pluginanim, 1);
    }
    playinganims.Sort();
    toplayanims.RemoveAll();
    CullOldBaseAnims(ci, playinganims);
    CullOldLeftBehindAnims(ci, playinganims);
    InitWithBaseAnims(ci, toplayanims);
}
}

namespace NRadEngine {
void CCharacterAnimationCS::CullOldBaseAnims(SCharacterAnimationCI &ci, const CTable<SAnimHeader> &playinganims) {
    unsigned __int64 i = 0;
    while (i < ci.baseanims.Used()) {
        SAnimHeader &baseanim = ci.baseanims[i];
        unsigned __int64 idx = (unsigned __int64)-1;
        if (!playinganims.BinarySearch(baseanim.parentnode, idx)) {
            ci.baseanims.Remove(i, 1);
        } else {
            baseanim.prog = playinganims[idx].prog;
            ++i;
        }
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::CullOldLeftBehindAnims(SCharacterAnimationCI &ci, const CTable<SAnimHeader> &playinganims) {
    unsigned __int64 i = 0;
    while (i < ci.leftbehindanims.Used()) {
        SAnimHeader &anim = ci.leftbehindanims[i];
        unsigned __int64 idx = (unsigned __int64)-1;
        SAnimParentNodeUtil util(anim);
        if (!playinganims.BinarySearch(util, idx) || playinganims[idx] != anim)
            ci.leftbehindanims.Remove(i, 1);
        else
            ++i;
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::InitWithBaseAnims(SCharacterAnimationCI &ci, CTable<SAnimToPlay> &toplayanims) {
    toplayanims.RemoveAll();
    const unsigned __int64 used = ci.baseanims.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        toplayanims.Grow(SAnimToPlay());
        SAnimToPlay &baseanimtoplay = toplayanims.GetLast();
        SPlayAnimSpec &spec = baseanimtoplay.spec;
        SAnimHeader &baseanim = ci.baseanims[i];
        baseanimtoplay.gamespace = baseanim.gamespace;
        baseanimtoplay.subparentnode = baseanim.subparentnode;
        baseanimtoplay.wasbaseanim = 1;

        spec.Init(kEmptySymbol, 0);
        baseanim.FillSpec(spec);
        if (baseanim.pluginanim.Valid())
            spec.parenttree = CTarget(GetAnimST(baseanim.pluginanim)->RootTree(baseanim.pluginanim.Component()));
        else
            spec.parenttree = CTarget(RootTree(ci.self));
        spec.startprogress = baseanim.prog;
        spec.SetNoRestart(1);
    }
}
}

namespace NRadEngine {
inline CSymbol64 CCharacterAnimationCS::GetSubParentNode(SCharacterAnimationCI &ci, CSymbol64 layername) {
    const unsigned __int64 layeridx = AnimLayerIndex(ci, layername);
    if (layeridx == (unsigned __int64)-1)
        return kEmptySymbol;
    return GetSubParentNode(ci, layeridx);
}
inline CSymbol64 CCharacterAnimationCS::GetSubParentNode(SCharacterAnimationCI &ci, unsigned __int64 layeridx) {
    CAnimLayer &layer = AnimLayer(ci, layeridx);
    if (!layer.HasSubParents())
        return kEmptySymbol;
    CLayerEvaluator *layereval = RootLayerEval(ci, layer);
    if (!layereval)
        return kEmptySymbol;
    CEvaluator *attachchild = layereval->Layer(layer.evalidx).AttachChild();
    if (!attachchild)
        return kEmptySymbol;
    if (attachchild->EvaluatorType() != eEvalTypeAutoLayer)
        return kEmptySymbol;
    return static_cast<CAutoLayerEvaluator *>(attachchild)->GetLayerCandidate();
}
void CCharacterAnimationCS::AddNewBaseAnim(SCharacterAnimationCI &ci, CTable<SAnimToPlay> &toplayanims, const SPlayAnimSpec &newbasespec, CSymbol64 animgamespace) {
    RAD_ASSERT(ci.flags.False(0x1));
    RAD_ASSERT(toplayanims.Used() == ci.baseanims.Used());
    CSymbol64 subparentnode = GetSubParentNode(ci, newbasespec.parentnode);
    unsigned __int64 idx = (unsigned __int64)-1;
    SAnimParentNodeUtil parentnodeutil(newbasespec.parentnode, subparentnode);
    if (ci.baseanims.BinarySearch(parentnodeutil, idx)) {
        ci.baseanims[idx] = newbasespec;
        ci.baseanims[idx].gamespace = animgamespace;
        toplayanims[idx].spec = newbasespec;
        toplayanims[idx].newbaseanim = 1;
        toplayanims[idx].gamespace = animgamespace;
    } else {
        ci.baseanims.Insert(idx, SAnimHeader(newbasespec, animgamespace, subparentnode, 0), 1);
        toplayanims.Insert(idx, SAnimToPlay(1, 1, newbasespec, animgamespace, subparentnode), 1);
        const unsigned __int64 layeridx = AnimLayerIndex(ci, newbasespec.parentnode);
        if (layeridx != (unsigned __int64)-1) {
            CAnimLayer &layer = ci.animlayers[layeridx];
            ci.baseanims[idx].pluginanim = layer.IsPluginLayer() ? layer.pluginanim : CLocalComponentHandle<CAnimationCS>();
        }
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::PushAnimState(SCharacterAnimationCI &ci, CTable<SAnimHeader> &playinganims, CTable<SAnimToPlay> &toplayanims,
                                          void (*customizecb)(void *, SPlayAnimSpec &), void *customizectxt) {
    ci.flags.Set(0x1);
    unsigned __int64 i = 0;
    while (i < toplayanims.Used()) {
        SAnimToPlay &toplayanim = toplayanims[i];
        const SPlayAnimSpec &spec = toplayanim.spec;
        unsigned __int64 idx = (unsigned __int64)-1;
        if (playinganims.BinarySearch(spec.parentnode, idx)) {
            if (playinganims[idx] == spec) {
                playinganims.Remove(idx, 1);
                if (toplayanim.spec.NoRestart())
                    toplayanims.Remove(i, 1);
                continue;
            }
            playinganims.Remove(idx, 1);
        }
        ++i;
    }
    ClearAllAnims(ci, playinganims);
    SetBufferAnimState(ci, 1);
    PlayAllAnims(ci, toplayanims, customizecb, customizectxt);
    ci.flags.Clear(0x1);
    SetBufferAnimState(ci, 0);
}
}

namespace NRadEngine {
void CCharacterAnimationCS::ClearAllAnims(SCharacterAnimationCI &ci, CTable<SAnimHeader> &playinganims) {
    const unsigned __int64 used = playinganims.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        SAnimHeader &header = playinganims[i];
        unsigned __int64 idx = (unsigned __int64)-1;
        SAnimParentNodeUtil util(header);
        if (ci.leftbehindanims.BinarySearch(util, idx) && ci.leftbehindanims[idx] == header)
            continue;
        ClearAnimationInternal(ci, header.parentnode, 0.166665f, 0.0f, 0.0f);
    }
    playinganims.RemoveAll();
}
}

namespace NRadEngine {
void CCharacterAnimationCS::PlayAllAnims(SCharacterAnimationCI &ci, CTable<SAnimToPlay> &toplayanims, void (*)(void *, SPlayAnimSpec &), void *) {
    RAD_ASSERT(PushingAnimState(ci));
    for (unsigned __int64 i = 0, used = toplayanims.Used(); i < used; ++i) {
        SAnimToPlay &toplayanim = toplayanims[i];
        SPlayAnimSpec toplayspec = toplayanim.spec;
        if (toplayanim.subparentnode != kEmptySymbol)
            toplayspec.parentnode = toplayanim.subparentnode;
        CAnimTree *result = PlayAnimationInternal(ci, toplayspec, toplayanim.gamespace, 0);
        if (toplayanim.newbaseanim) {
            unsigned __int64 idx = (unsigned __int64)-1;
            if (ci.baseanims.BinarySearch(SAnimParentNodeUtil(toplayanim), idx)) {
                SAnimHeader &baseanim = ci.baseanims[idx];
                baseanim.treename = toplayanim.spec.name;
                baseanim.treeanimset = toplayanim.spec.animset;
                baseanim.treeparentnode = toplayanim.spec.parentnode;
            }
        } else if (toplayanim.wasbaseanim && result) {
            unsigned __int64 idx = (unsigned __int64)-1;
            if (ci.baseanims.BinarySearch(SAnimParentNodeUtil(toplayanim), idx)) {
                SAnimHeader &baseanim = ci.baseanims[idx];
                SPlayAnimSpec treespec(kEmptySymbol, 0);
                treespec.name = baseanim.treename;
                treespec.animset = baseanim.treeanimset;
                if (baseanim.subparentnode != kEmptySymbol)
                    treespec.parentnode = baseanim.subparentnode;
                else
                    treespec.parentnode = baseanim.treeparentnode;
                if (baseanim.pluginanim.Valid())
                    GetAnimST(baseanim.pluginanim)->UpdateAnimTreeHandle(baseanim.pluginanim.Component(), treespec, result);
                else
                    UpdateAnimTreeHandle(ci.self, treespec, result);
            }
        }
    }
    toplayanims.RemoveAll();
}
}

namespace NRadEngine {
void CCharacterAnimationCS::ClearAnimationInternal(SCharacterAnimationCI &ci, unsigned __int64 layeridx, float transout, float smoothp, float smooths) {
    CAnimLayer &layer = AnimLayer(ci, layeridx);
    CLayerEvaluator *rootlayereval = RootLayerEval(ci, layer);
    RAD_ASSERT(rootlayereval != 0);
    CLayerInst &layerinst = rootlayereval->Layer(layer.evalidx);
    CAttachmentEvaluator *attacheval = layerinst.AttachChildAsAttachEval();
    if (attacheval) {
        if (layer.IsPluginLayer())
            GetAnimST(layer.pluginanim)->UpdateResumeCache(layer.pluginanim.Component(), attacheval->Attachment(), layer.name);
        else
            UpdateResumeCache(ci.self, attacheval->Attachment(), layer.name);
    }
    rootlayereval->ClearLayer(layer.evalidx, transout, smoothp, smooths);
}
}
namespace NRadEngine {
inline void CCharacterAnimationCS::ClearAnimationInternal(SCharacterAnimationCI &ci, CSymbol64 layername, float transout, float smoothp, float smooths) {
    ClearAnimationInternal(ci, AnimLayerIndex(ci, layername), transout, smoothp, smooths);
}
}

namespace NRadEngine {
CAnimTree *CCharacterAnimationCS::PlayAnimationInternal(SCharacterAnimationCI &ci, SPlayAnimSpec &spec, CSymbol64 animgamespace, CAnimTreeTarget *cache) {
    CAnimTree *result = 0;
    CSymbol64 layername = spec.parentnode;
    if (layername == kEmptySymbol)
        layername = components.Get(ci.self).rootnode;
    const unsigned __int64 layeridx = AnimLayerIndex(ci, layername);
    RAD_ASSERT(layeridx < ci.animlayers.Used());
    CAnimLayer &layer = AnimLayer(ci, layeridx);
    if (layer.IsPluginLayer())
        result = GetAnimST(layer.pluginanim)->PlayAnimation(layer.pluginanim.Component(), spec, animgamespace, &layer.cache);
    else
        result = CAnimationCS::PlayAnimation(ci.self, spec, animgamespace, &layer.cache);
    if (cache)
        *cache = layer.cache;
    return result;
}
}

namespace NRadEngine {
CLayerEvaluator *CCharacterAnimationCS::RootLayerEval(SCharacterAnimationCI &ci, CAnimLayer &layer) {
    if (layer.IsPluginLayer())
        return static_cast<CLayerEvaluator *>(GetAnimST(layer.pluginanim)->RootEvaluator(layer.pluginanim.Component())->Child(0));
    else if (ci.rootlayereval.Valid())
        return ci.rootlayereval.Instance();
    return 0;
}
}

namespace NRadEngine {
void CCharacterAnimationCS::ReplayAllAnimation(SCharacterAnimationCI &ci, __int64 transutime, unsigned int addbuffered, unsigned int restart) {
    if (!ci.rootlayereval.Valid() || BufferingAnimState(ci))
        return;
    CMemParmsT<unsigned __int64> parms(32, 32, CThreadData<CStackAllocator, 0>::Instance());
    CTable<SAnimHeader> playinganims(parms);
    CTable<SAnimToPlay> toplayanims(parms);
    PullAnimState(ci, playinganims, toplayanims);
    if (addbuffered) {
        while (ci.bufferedbaseanims.Used() > 0) {
            SBufferedAnim &bufferedanim = ci.bufferedbaseanims.GetLast();
            AddNewBaseAnim(ci, toplayanims, bufferedanim.spec, bufferedanim.gamespace);
            ci.bufferedbaseanims.RemoveLast();
        }
    }
    for (unsigned __int64 i = 0, used = toplayanims.Used(); i < used; ++i)
        toplayanims[i].spec.transitionparms = STransitionParms(transutime);
    if (restart) {
        playinganims.RemoveAll();
        for (unsigned __int64 i = 0, used = toplayanims.Used(); i < used; ++i) {
            SPlayAnimSpec &spec = toplayanims[i].spec;
            CAnimLayer &layer = AnimLayerByName(ci, spec.parentnode);
            if (layer.cache.Valid() && layer.cache->Root()->TransitionMode() != eNewPhase)
                spec.SetNoRestart(0);
        }
    }
    PushAnimState(ci, playinganims, toplayanims, 0, 0);
}
}

namespace NRadEngine {
int CCharacterAnimationCS::Initialize() {
    RAD_RETURN_ON_ERROR(CAnimationCS::Initialize());
    RAD_RETURN_ON_ERROR(InitializeBufferFromData(chardata, components, charcomponents, &CCharacterAnimationCS::InitCharacterCI, 0));
    CAnimationCS::MT *animcs = gamespace->FindComponentSystemMT<CAnimationCS>();
    if (animcs)
        gamespace->GetST()->MethodQueue().AddToGroup(this, animcs);
    return 0;
}
}

namespace NRadEngine {
void CCharacterAnimationCS::Shutdown(SCharacterAnimationCI &ci) {
    CLocalComponentHandle<CAnimationCS> anim;
    anim.Set(CAnimationCS::GetMT(), ci.self);
    for (unsigned __int64 i = 0; i < ci.animlayers.Used(); ++i) {
        CAnimLayer &layer = ci.animlayers[i];
        if (layer.IsPluginLayer())
            layer.CleanUp(layer.pluginanim);
        else
            layer.CleanUp(anim);
        layer.cache = (CAnimTreeHandle *)0;
    }
}
}

namespace NRadEngine {
int CCharacterAnimationCS::SaveLoadCharacterCI(CGameSaveStream &stream, SCompactPoolHandle comphandle) {
    SCharacterAnimationCI &ci = charcomponents.Get(comphandle);
    if (stream.Loading()) {
        ci.self = comphandle;
        ci.rootlayereval = GetFirstLayerEvaluator(RootEvaluator(comphandle));
        OutputError(InitCharacterCIAnimLayers(comphandle), NWriteLog::eError);
    }
    CMemParmsT<unsigned __int64> parms(32, 32, CThreadData<CStackAllocator, 0>::Instance());
    CTable<SAnimHeader> playinganims(parms);
    CTable<SAnimToPlay> toplayanims(parms);
    PullAnimState(ci, playinganims, toplayanims);
    stream.Copy(toplayanims);
    for (unsigned __int64 i = 0; i < toplayanims.Used(); ++i) {
        SPlayAnimSpec &spec = toplayanims[i].spec;
        RAD_ASSERT(spec.newtree == 0);
        RAD_ASSERT(spec.mask == 0);
        RAD_ASSERT(spec.scene == 0);
        CSymbol64 treename = kEmptySymbol;
        CSymbol64 treeanimset = kEmptySymbol;
        if (stream.Saving()) {
            CAnimTree *tree = prcast_<CAnimTree>(spec.parenttree.Target_());
            if (tree && tree->Root()) {
                treename = tree->Root()->TreeName();
                treeanimset = tree->Root()->TreeAnimSet();
            }
        }
        stream.Copy(treename);
        stream.Copy(treeanimset);
        if (stream.Loading()) {
            CAnimController &controller = components.Get(comphandle).animfeature->Controller();
            spec.parenttree = CTarget(controller.AnimTree(treename, treeanimset));
        }
    }
    if (stream.Loading()) {
        CTable<SAnimHeader> noplayinganims(parms);
        CTable<SAnimToPlay> notoplayanims(parms);
        PushAnimState(ci, playinganims, notoplayanims, 0, 0);
        PushAnimState(ci, noplayinganims, toplayanims, 0, 0);
    }
    CncaGame *game = gamespace->GetST()->Game();
    unsigned __int64 used = ci.baseanims.Used();
    stream.Copy(used);
    if (stream.Loading())
        ci.baseanims.SetUsed(used, 0);
    for (unsigned __int64 i = 0; i < used; ++i) {
        SAnimHeader &baseanim = ci.baseanims[i];
        CLocalComponentHandle<CAnimationCS> pluginanim = baseanim.pluginanim;
        stream.Copy(baseanim);
        pluginanim.SaveLoad(stream, *game);
        if (stream.Loading())
            baseanim.pluginanim = pluginanim;
    }
    return 0;
}
}

namespace NRadEngine {
int CCharacterAnimationCS::InitializeAnimLayers() {
    for (unsigned short i = 0; i < components.numitems; ++i)
        RAD_RETURN_ON_ERROR(InitCharacterCIAnimLayers(components.HandleFromCompactIndex(i)));
    return 0;
}
}

namespace NRadEngine {
int CCharacterAnimationCS::Shutdown() {
    for (unsigned short i = 0; i < components.numitems; ++i)
        Shutdown(charcomponents.entries[i]);
    charcomponents.Shutdown();
    chardata = 0;
    return CAnimationCS::Shutdown();
}
}

namespace NRadEngine {
void CCharacterAnimationCS::UpdateAnimationsGlobal() {
    charmtupdateitr = 0;
    CGlobal<CTaskScheduler> scheduler(0);
    const unsigned short count = (unsigned short)(uint16_(scheduler->UsedKernels()) + 1);
    TaskedUpdate(&CCharacterAnimationCS::UpdateAnimationsGlobalMT, count, 1, "CCharacterAnimationCS::UpdateAnimationsGlobal");
}
}

namespace NRadEngine {
void CCharacterAnimationCS::UpdateIKGlobal() {
    charmtupdateitr = 0;
    CGlobal<CTaskScheduler> scheduler(0);
    const unsigned short count = (unsigned short)(uint16_(scheduler->UsedKernels()) + 1);
    TaskedUpdate(&CCharacterAnimationCS::UpdateIKGlobalMT, count, 1, "CCharacterAnimationCS::UpdateIKGlobal");
}
}

namespace NRadEngine {
void CCharacterAnimationCS::UpdateAnimationsGlobalMT(unsigned int, unsigned int) {
    CTable<CCharacterAnimationCS *> cs(CMemParmsT<unsigned __int64>(GameSpaceMT()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(cs);

    const unsigned __int64 numcs = cs.Used();
    if (numcs == 0)
        return;

    TUpdateItr itr;
    itr.val = charmtupdateitr;
    while (itr.itr.csitr < numcs) {
        TUpdateItr nextitr = itr;
        ++nextitr.itr.ciitr;
        if (nextitr.itr.ciitr >= cs[nextitr.itr.csitr]->components.numenabled) {
            ++nextitr.itr.csitr;
            nextitr.itr.ciitr = 0;
        }
        if (CSysThread::AtomicUpdateVariable64(&charmtupdateitr, itr.val, nextitr.val)) {
            if (itr.itr.csitr < numcs && itr.itr.ciitr < cs[itr.itr.csitr]->components.numenabled) {
                SAnimationCI &ci = cs[itr.itr.csitr]->components.entries[itr.itr.ciitr];
                CAnimationFeature *animfeat = ci.animfeature;
                CAnimController &controller = animfeat->Controller();
                if (controller.RequiresPoseUpdate())
                    animfeat->UpdatePose(0x9, 0, 0, 0);
            }
        }
        itr.val = charmtupdateitr;
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::UpdateIKGlobalMT(unsigned int, unsigned int) {
    CTable<CCharacterAnimationCS *> cs(CMemParmsT<unsigned __int64>(GameSpaceMT()->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(cs);

    const unsigned __int64 numcs = cs.Used();
    if (numcs == 0)
        return;

    TUpdateItr itr;
    itr.val = charmtupdateitr;
    while (itr.itr.csitr < numcs) {
        TUpdateItr nextitr = itr;
        ++nextitr.itr.ciitr;
        if (nextitr.itr.ciitr >= cs[nextitr.itr.csitr]->components.numenabled) {
            ++nextitr.itr.csitr;
            nextitr.itr.ciitr = 0;
        }
        if (CSysThread::AtomicUpdateVariable64(&charmtupdateitr, itr.val, nextitr.val)) {
            if (itr.itr.csitr < numcs && itr.itr.ciitr < cs[itr.itr.csitr]->components.numenabled) {
                SAnimationCI &ci = cs[itr.itr.csitr]->components.entries[itr.itr.ciitr];
                CAnimationFeature *animfeat = ci.animfeature;
                CAnimController &controller = animfeat->Controller();
                unsigned __int64 updateflags = 0x4;
                if (ci.flags.False(0x2))
                    updateflags |= 0x10;
                if (controller.RequiresIKUpdate())
                    updateflags |= 0x2;
                animfeat->UpdatePose(updateflags, 0, 0, 0);
            }
        }
        itr.val = charmtupdateitr;
    }
}
}

namespace NRadEngine {
void CCharacterAnimationCS::SetLayerPaused(SCompactPoolHandle handle, unsigned __int64 layeridx, unsigned int paused) {
    SCharacterAnimationCI &ci = charcomponents.Get(handle);
    CAnimLayer &layer = AnimLayer(ci, layeridx);
    CLayerEvaluator *layereval = RootLayerEval(ci, layer);
    RAD_ASSERT(layereval != 0);
    RAD_ASSERT(layer.evalidx < layereval->NumLayers());
    CLayerInst &layerinst = layereval->Layer(layer.evalidx);
    layerinst.SetIsPaused(paused);
}
}

namespace NRadEngine {
void CCharacterAnimationCS::SetLayerPaused(SCompactPoolHandle handle, CSymbol64 layername, unsigned int paused) {
    SCharacterAnimationCI &ci = charcomponents.Get(handle);
    SetLayerPaused(handle, AnimLayerIndex(ci, layername), paused);
}
}

namespace NRadEngine {
CAnimTree *CCharacterAnimationCS::PlayAnimation(SCompactPoolHandle handle, SPlayAnimSpec spec, CSymbol64 animgamespace, CAnimTreeTarget *cache) {
    SCharacterAnimationCI &ci = charcomponents.Get(handle);
    RAD_ASSERT(ci.animlayers.Used() > 0);
    SPlayAnimSpec basespec(spec);
    if (basespec.parentnode == kEmptySymbol)
        basespec.parentnode = components.Get(handle).rootnode;
    if (!BufferingAnimState(ci)) {
        CMemParmsT<unsigned __int64> parms(32, 32, CThreadData<CStackAllocator, 0>::Instance());
        CTable<SAnimHeader> playinganims(parms);
        CTable<SAnimToPlay> toplayanims(parms);
        PullAnimState(ci, playinganims, toplayanims);
        unsigned int playoncopylayer[2];
        const unsigned __int64 numcopylayers = ci.basecopylayers.Used();
        RAD_ASSERT(numcopylayers < 2);
        for (unsigned __int64 i = 0; i < numcopylayers; ++i) {
            playoncopylayer[i] = 1;
            if (basespec.parentnode == ci.basecopylayers[i])
                playoncopylayer[i] = 0;
        }
        AddNewBaseAnim(ci, toplayanims, basespec, animgamespace);
        if (basespec.parentnode == ci.baselayer) {
            for (unsigned __int64 i = 0; i < numcopylayers; ++i) {
                if (playoncopylayer[i]) {
                    SPlayAnimSpec copyspec(basespec);
                    copyspec.parentnode = ci.basecopylayers[i];
                    copyspec.SetClonedAnimation(1);
                    AddNewBaseAnim(ci, toplayanims, copyspec, animgamespace);
                }
            }
        }
        PushAnimState(ci, playinganims, toplayanims, 0, 0);
        const unsigned __int64 layeridx = AnimLayerIndex(ci, basespec.parentnode);
        if (layeridx < ci.animlayers.Used()) {
            CAnimTreeTarget &layercache = AnimLayer(ci, layeridx).cache;
            if (cache)
                *cache = layercache;
            return layercache.Instance();
        }
    } else {
        ci.bufferedbaseanims.Grow(SBufferedAnim(basespec, animgamespace));
        if (cache)
            *cache = (CAnimTreeHandle *)0;
    }
    return 0;
}
}

namespace NRadEngine {
void CCharacterAnimationCS::ClearAnimation(SCompactPoolHandle handle, unsigned __int64 layeridx, float transout, float smoothp, float smooths) {
    ClearAnimationInternal(charcomponents.Get(handle), layeridx, transout, smoothp, smooths);
}
void CCharacterAnimationCS::ClearAnimation(SCompactPoolHandle handle, CSymbol64 layername, float transout, float smoothp, float smooths) {
    SCharacterAnimationCI &ci = charcomponents.Get(handle);
    ClearAnimation(handle, AnimLayerIndex(ci, layername), transout, smoothp, smooths);
}
}

namespace NRadEngine {
volatile __int64 CCharacterAnimationCS::charmtupdateitr;
}
