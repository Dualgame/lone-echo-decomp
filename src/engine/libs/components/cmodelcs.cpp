#include "components/cmodelcs.h"
#include "nodes/cmodel.h"
#include "scene/c3dscenegraph.h"
#include "nodes/cattachmentfeature.h"
#include "nodes/cnode3d.h"
#include "containers/ccompactpool.h"
#include "gs/cgmesh.h"
#include "gs/data/cgmeshlistdata.h"
#include "components/canimationcs.h"
#include "components/cphysicscs.h"
#include "components/ccomponenthandle.h"
#include "nodes/canimationfeature.h"
#include "nodes/cphysicsnode.h"
#include "nodes/cphysicsfeature.h"
#include "gs/cgsceneresource.h"
#include "runtime/data/cshapelist.h"
#include "animation/data/canimpose.h"
#include "animation/data/skeletontypes.h"
#include "animation/canimcontroller.h"
#include "numerics/ctransf.h"
#include "components/ctransformcs.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "essentials/safecast.h"
#include "game/cgamesavestream.h"
#include "game/cncagamespace.h"
#include "gs/cglight.h"
#include "gs/cglightinstance.h"
#include "gs/cgmaterial.h"
#include "numerics/crandom.h"
#include "runtime/data/csimpleshapes.h"
#include "threading/cfiber.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/nodes/cmodel.h"
#include "engine/libs/threading/cthreaddata.h"
#include <stddef.h>
namespace NRadEngine { class CRandom; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace  {
struct SInitModelCI {
public:
    ::NRadEngine::CThreadData<::NRadEngine::CRandom,0> rng;
    ::NRadEngine::CModelLoadOptions options;
    ::NRadEngine::CTransformCS * tcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitModelCI) == 88, "sizeof NRadEngine::SInitModelCI");
static_assert(offsetof(::NRadEngine::SInitModelCI, rng) == 0, "offsetof NRadEngine::SInitModelCI::rng");
static_assert(offsetof(::NRadEngine::SInitModelCI, options) == 8, "offsetof NRadEngine::SInitModelCI::options");
static_assert(offsetof(::NRadEngine::SInitModelCI, tcs) == 80, "offsetof NRadEngine::SInitModelCI::tcs");
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/gs/cgscenesetsdata.h"

namespace NRadEngine {
int SModelCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp)
{
    CGScene &scene = model->Scene();
    s.Copy(modelidx);
    s.Copy(visible);
    s.Copy(model->ToLocal());
    s.Copy(scene.SceneSets().ActiveMasks());
    unsigned int usevisibility = scene.UseActorVis();
    s.Copy(usevisibility);
    if (s.Loading()) {
        if (cs.GameSpaceMT()->GetST()->Enabled() && cs.Enabled(hcomp))
            model->SetVisible(visible);
        if (scene.UseActorVis() != usevisibility)
            model->SetUseVisibility(usevisibility);
    }

    unsigned __int64 numlights = scene.NumLights();
    s.Copy(numlights);
    for (unsigned __int64 i = 0; i < numlights; ++i) {
        CGLight *light = 0;
        CSymbol64 name((__int64)-1);
        unsigned char enabled;
        float attenmethod;
        C3Vector color(0.0f);
        if (s.Saving()) {
            light = &scene.Light(i);
            name = light->Name();
            enabled = light->Enabled() ? 1 : 0;
            attenmethod = light->LightParams().attenmethod;
            color = light->LightParams().primarycolor;
        }
        s.Copy(name);
        s.Copy(enabled);
        s.Copy(attenmethod);
        s.Copy(color);
        if (s.Loading()) {
            light = scene.Light(name);
            if (light) {
                light->SetEnabled(enabled);
                light->LightParams().attenmethod = attenmethod;
                light->LightParams().primarycolor = color;
            }
            CGLightInstance *lightinst = scene.LightInstance(name);
            if (lightinst)
                lightinst->SetPrimaryColor(color);
        }
    }
    return 0;
}
}

namespace NRadEngine {
inline CGScene &CModelCS::Scene(SCompactPoolHandle hcomp) const { return components.Get(hcomp).model->Scene(); }
}

namespace NRadEngine {
int CModelCS::InitModelCI(SModelCI &modelci, const SModelCD::SResource &modelcd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx,
                          void *context)
{
    SInitModelCI *initcontext = static_cast<SInitModelCI *>(context);
    const SModelCD::SInitData &compdata = modelcd.inittable[dataidx];
    CModelLoadOptions options(initcontext->options);
    options.SetMaxAttachments(compdata.maxattachments);
    modelci.dataidx = dataidx;
    modelci.model = RAD_NEW_IN_(*mspace, CModel)(0, CModel::DefaultInit());
    modelci.model->SetNoParentDelete(1);
    modelci.visible = data->startvisible.True(dataidx);
    if (compdata.attachmode == 0) {
        const SCompactPoolHandle transf = initcontext->tcs->Component(compid.actor, compdata.transformname);
        if (transf.Valid())
            initcontext->tcs->Attach(transf, *modelci.model);
        else
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Model '%s' on actor '%s' couldn't find transform '%s' for attachment. The model will not be attached!",
                                    compid.componentname.String(), gamespace->ActorDisplayName(compid.actor), compdata.transformname.String());
            } while (0);
    } else if (compdata.attachmode == 1) {
        options.SetHasPhysics(0);
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Model '%s' on actor '%s' uses an unknown model attach mode (%u). The model will not be attached!",
                                compid.componentname.String(), gamespace->ActorDisplayName(compid.actor), compdata.attachmode);
        } while (0);
    }
    modelci.model->SetVisible(0);

    modelci.modelidx = initcontext->rng->dice_(uint32_(compdata.modelassets.Used()));
    CSymbol64 modelname = compdata.modelassets[modelci.modelidx];
    while (!modelci.model->Initialized()) {
        CFiber::Suspend(0);
        RAD_RETURN_ON_ERROR(modelci.model->LoadHeartbeat(modelname, options));
    }
    CFiber::Suspend(0);

    unsigned __int64 configidx = (unsigned __int64)-1;
    if (compdata.defaultscenesetconfigs.BinarySearch<SModelCD::SSceneSetConfig>(modelname, configidx)) {
        CGScene &scene = Scene(comphandle);
        const CGSceneSetsData &scenedata = scene.Data().Sets();
        const SModelCD::SSceneSetConfig &scenesetconfig = compdata.defaultscenesetconfigs[configidx];
        for (unsigned __int64 i = 0; i < scenesetconfig.activescenesets.Used(); ++i) {
            unsigned int isgroup = 0;
            const CSymbol64 name = scenesetconfig.activescenesets[i];
            unsigned int setidx = scenedata.LookupSet(name);
            if (setidx == (unsigned int)-1) {
                setidx = scenedata.LookupGroup(name);
                isgroup = 1;
            }
            if (setidx == (unsigned int)-1) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find scene set '%s' on model '%s' / '%s'", name.String(),
                                        gamespace->ActorDisplayName(compid.actor), compid.componentname.String());
                } while (0);
                continue;
            }
            if (isgroup)
                scene.ActivateGroup(setidx, 0xffffffff);
            else
                scene.ActivateSet(setidx, 0, 0xffffffff);
        }
        for (unsigned __int64 i = 0; i < scenesetconfig.inactivescenesets.Used(); ++i) {
            unsigned int isgroup = 0;
            const CSymbol64 name = scenesetconfig.inactivescenesets[i];
            unsigned int setidx = scenedata.LookupSet(name);
            if (setidx == (unsigned int)-1) {
                setidx = scenedata.LookupGroup(name);
                isgroup = 1;
            }
            if (setidx == (unsigned int)-1) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find scene set '%s' on '%s' / '%s'", name.String(),
                                        gamespace->ActorDisplayName(compid.actor), compid.componentname.String());
                } while (0);
                continue;
            }
            if (isgroup)
                scene.DeactivateGroup(setidx, 0xffffffff);
            else
                scene.DeactivateSet(setidx, 0, 0xffffffff);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CModelCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}

namespace NRadEngine {
int CModelCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}
namespace NRadEngine {
void CModelCS::OnEnabledBeforeComponents() {}
}

namespace NRadEngine {
void CModelCS::OnDisabledAfterComponents() {}
}

namespace NRadEngine {
void CModelCS::OnComponentEnabled(SCompactPoolHandle hcomp) {
    SModelCI &ci = components.Get(hcomp);
    ci.model->SetVisible(ci.visible);
}
}

namespace NRadEngine {
void CModelCS::OnComponentDisabled(SCompactPoolHandle hcomp) {
    SModelCI &ci = components.Get(hcomp);
    ci.model->SetVisible(0);
}
}

namespace NRadEngine {
CModelCS::CModelCS(const CComponentSystemInit &init)
    : CComponentSystem(init), data(nullptr), components()
{
}
}

namespace NRadEngine {
CModelCS::~CModelCS() {}
}

namespace NRadEngine {
int CModelCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());

    SInitModelCI context;
    context.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
    if (!context.tcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cmodelcs.cpp", 368, RAD_SYM("RAD:CODE ERROR"),
                                          "CTransformCS not found in game space during CModelCS::Initialize");
    context.options.SetShouldActivatePhysics(0);
    RAD_CHECK_RETURN(InitializeComponentsFromData(data, components, &CModelCS::InitModelCI, &context));

    for (unsigned short i = 0; i < components.numitems; ++i) {
        const SModelCI &ci = components.entries[i];
        const SModelCD::SInitData &compdata = data->inittable[ci.dataidx];
        const SComponentID compid = components.owners[i];
        if (compdata.attachmode != 1)
            continue;
        const SCompactPoolHandle hattachmodel = Component(compid.actor, compdata.attachmodel);
        if (!hattachmodel.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Model '%s' on actor '%s' couldn't find model '%s' for attachment. The model will not be attached!",
                                    compid.componentname.String(), gamespace->ActorDisplayName(compid.actor),
                                    compdata.attachmodel != kEmptySymbol ? compdata.attachmodel.String() : Identity_().String());
            } while (0);
            continue;
        }
        if (compdata.attachname != kEmptySymbol) {
            unsigned __int64 attachidx = JointIndex(hattachmodel, compdata.attachname);
            if (attachidx == 0xffffffff) {
                attachidx = RefPointIndex(hattachmodel, compdata.attachname);
                if (attachidx == (unsigned __int64)-1) {
                    do {
                        NWriteLog::WriteLog(NWriteLog::eError, 0,
                                            "Model '%s' on actor '%s' couldn't find a joint or refpoint named %s on the model %s for attachement. The model will not be attached!",
                                            compid.componentname.String(), gamespace->ActorDisplayName(compid.actor), compdata.attachname.String(),
                                            compdata.attachmodel != kEmptySymbol ? compdata.attachmodel.String() : Identity_().String());
                    } while (0);
                    continue;
                }
                AttachToRefPoint(ci.model, hattachmodel, attachidx, 0);
            } else {
                AttachToJoint(ci.model, hattachmodel, (unsigned int)attachidx);
            }
        } else {
            AttachToModel(ci.model, hattachmodel);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CModelCS::RemoveReferences() {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        if (components.entries[i].model)
            components.entries[i].model->LinkToParent(0);
    }
    return CComponentSystem::RemoveReferences();
}
}

namespace NRadEngine {
int CModelCS::Shutdown()
{
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CModel *&model = components.entries[i].model;
        if (model) {
            if (model->Loaded()) {
                while (!model->ShutdownComplete()) {
                    RAD_RETURN_ON_ERROR(model->UnloadHeartbeat());
                    CFiber::Suspend(0);
                }
            }
            RAD_DELETE_IN_(*mspace, model);
            model = 0;
            CFiber::Suspend(0);
        }
    }
    components.Shutdown();
    data = 0;
    CFiber::Suspend(0);
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CModelCS::BindAnimation(CAnimationCS &animcs, SComponentID id)
{
    const CSymbol64 name = id.componentname == animcs.Identity() ? Identity() : id.componentname;
    CLocalComponentHandle<CModelCS> handle;
    handle.Find(gamespace, id.actor, name);
    if (handle.Valid()) {
        const SModelCI &ci = handle.compsys->components.Get(handle.comp);
        SCompactPoolHandle anim = animcs.Component(id.actor, id.componentname);
        animcs.BindFeature(anim, ci.model->Animation());
    }
}
}

namespace NRadEngine {
void CModelCS::BindPhysics(CPhysicsCS &physcs, SComponentID id)
{
    CLocalComponentHandle<CModelCS> handle;
    handle.Find(gamespace, id.actor, kEmptySymbol);
    if (handle.Valid()) {
        const SModelCI &ci = handle.compsys->components.Get(handle.comp);
        SCompactPoolHandle phys = physcs.Component(id.actor, id.componentname);
        CPhysicsNode *node = static_cast<CPhysicsNode *>(ci.model->parent);
        physcs.BindFeature(phys, node, ci.model->Physics());
    }
}
}

namespace NRadEngine {
CTransfQ CModelCS::TransfQ(SCompactPoolHandle component) const { return CTransfQ(components.Get(component).model->ToLocal()); }
}

namespace NRadEngine {
CBox CModelCS::LocalAABB(SCompactPoolHandle h) const
{
    SModelCI &ci = components.Get(h);
    const CTableXT<CGMesh> &meshtable = ci.model->Scene().Meshes();
    CBox bounds;
    for (unsigned __int64 i = 0; i < meshtable.Used(); ++i)
        bounds.Unite(meshtable[i].AABB());
    return bounds;
}
}

namespace NRadEngine {
CTransfQ CModelCS::ComputeLocalToWorldTransfQ(SCompactPoolHandle component) const { return CNode3D::ComputeLocalToWorldTransfQ(components.Get(component).model); }
}

namespace NRadEngine {
CTransfQ CModelCS::ComputeParentToWorldTransfQ(SCompactPoolHandle component) const { return CNode3D::ComputeParentToWorldTransfQ(components.Get(component).model); }
}

namespace NRadEngine {
CTransfQ CModelCS::ComputeHigherToLocalTransfQ(SCompactPoolHandle higher, SCompactPoolHandle local) const { return CNode3D::ComputeHigherToLocalTransfQ(components.Get(higher).model, components.Get(local).model); }
}

namespace NRadEngine {
CTransfQ CModelCS::ComputeJointToWorldTransfQ(SCompactPoolHandle component, unsigned int joint) const
{
    const SModelCI &ci = components.Get(component);
    const CAnimationFeature *anim = ci.model->Animation();
    const CTransfQ world = CNode3D::ComputeLocalToWorldTransfQ(ci.model);
    CTransfQ result;
    if (joint == anim->Skeleton().zerojointidx) {
        result = world;
    } else {
        anim->controller.CurrentPose().Joint(joint, result);
        result.Append(world);
    }
    return result;
}
}

namespace NRadEngine {
CTransfQ CModelCS::ComputeRefPointToWorldTransfQ(SCompactPoolHandle component, unsigned __int64 index) const
{
    const CTransformData *refpt = RefPoint(component, index);
    CTransfQ result;
    if (!refpt) {
        result = ComputeLocalToWorldTransfQ(component);
    } else if (refpt->parent == kEmptySymbol) {
        result = refpt->trans;
        result.Append(ComputeLocalToWorldTransfQ(component));
    } else {
        result = refpt->trans;
        result.Append(ComputeJointToWorldTransfQ(component, JointIndex(component, refpt->parent)));
    }
    return result;
}
}

namespace NRadEngine {
void CModelCS::SetVisible(SCompactPoolHandle component, unsigned int visible)
{
    SModelCI &ci = components.Get(component);
    ci.visible = visible;
    if (components.Enabled(component))
        ci.model->SetVisible(visible);
}
}

namespace NRadEngine {
void CModelCS::SetUseVisibility(SCompactPoolHandle component, unsigned int usevisibility) { components.Get(component).model->SetUseVisibility(usevisibility); }
}

namespace NRadEngine {
CQuaternion CModelCS::OffsetRotation(SCompactPoolHandle component) const { return components.Get(component).model->ToLocal().Q(); }
}

namespace NRadEngine {
void CModelCS::SetOffsetPosition(SCompactPoolHandle h, C3Vector p)
{
    auto* model = components.Get(h).model;
    model->scenegraph->ctrs[model->nodeidx].SetT(p);
}
}

namespace NRadEngine {
void CModelCS::SetOffsetRotation(SCompactPoolHandle component, CQuaternion rotation)
{
    components.Get(component).model->ToLocal().SetR(rotation);
}
}

namespace NRadEngine {
unsigned int CModelCS::Visible(SCompactPoolHandle component) const {
    return components.Get(component).model->Visible();
}
}

namespace NRadEngine {
unsigned int CModelCS::Visibility(SCompactPoolHandle h) const
{
    const CModel* model = components.Get(h).model;
    return model && model->status.True(1) && model->scene.actorvisibility.vpmask;
}
}

namespace NRadEngine {
unsigned int CModelCS::SceneVisible(SCompactPoolHandle component) const { return components.Get(component).model->Scene().IsVisible(); }
}

namespace NRadEngine {
unsigned int CModelCS::LookupSceneSetSet(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).model->Scene().Data().Sets().LookupSet(name); }
}

namespace NRadEngine {
unsigned int CModelCS::LookupSceneSetGroup(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).model->Scene().Data().Sets().LookupGroup(name); }
}

namespace NRadEngine {
unsigned int CModelCS::GetSceneSetActiveMaskBit(SCompactPoolHandle component, unsigned __int64 bit) const { return components.Get(component).model->Scene().SceneSets().IsSetActiveInViewports((unsigned int)bit, 0xffffffff); }
}

namespace NRadEngine {
void CModelCS::LockSceneSet(SCompactPoolHandle component, unsigned int index)
{
    Scene(component).LockSet(index);
}
}

namespace NRadEngine {
void CModelCS::UnlockSceneSet(SCompactPoolHandle component, unsigned int index)
{
    Scene(component).UnlockSet(index);
}
}

namespace NRadEngine {
unsigned int CModelCS::IsSceneSetLocked(SCompactPoolHandle hcomponent, unsigned int setidx) const { return Scene(hcomponent).IsSetLocked(setidx); }
}

namespace NRadEngine {
void CModelCS::ForceActivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask)
{
    Scene(component).ForceActivateGroup(group, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ForceActivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask)
{
    Scene(component).ForceActivateSet(set, exclusive, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ForceDeactivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask)
{
    Scene(component).ForceDeactivateGroup(group, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ForceDeactivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask)
{
    Scene(component).ForceDeactivateSet(set, exclusive, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ActivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask)
{
    Scene(component).ActivateGroup(group, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ActivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask)
{
    Scene(component).ActivateSet(set, exclusive, vpmask);
}
}

namespace NRadEngine {
void CModelCS::DeactivateSceneSetGroup(SCompactPoolHandle component, unsigned int group, unsigned int vpmask)
{
    Scene(component).DeactivateGroup(group, vpmask);
}
}

namespace NRadEngine {
void CModelCS::DeactivateSceneSet(SCompactPoolHandle component, unsigned int set, unsigned int exclusive, unsigned int vpmask)
{
    Scene(component).DeactivateSet(set, exclusive, vpmask);
}
}

namespace NRadEngine {
void CModelCS::ShowOutlineMeshesInSet(SCompactPoolHandle component, unsigned int set, unsigned int show) {
    Scene(component).ShowOutlineMeshesInSet(set, show);
}
}

namespace NRadEngine {
void CModelCS::SetLightEnabled(SCompactPoolHandle component, CSymbol64 name, unsigned int enable, unsigned int hex) {
    Scene(component).SetLightEnabled(name, enable, hex);
}
}

namespace NRadEngine {
void CModelCS::SetLightColor(SCompactPoolHandle component, CSymbol64 name, C3Vector color, unsigned int hex) {
    Scene(component).SetLightColor(name, color, hex);
}
}

namespace NRadEngine {
void CModelCS::SetLightIntensity(SCompactPoolHandle component, CSymbol64 name, float intensity, unsigned int hex) {
    Scene(component).SetLightIntensity(name, intensity, hex);
}
}

namespace NRadEngine {
void CModelCS::SetLightAttenuation(SCompactPoolHandle handle, CSymbol64 light, float attenuation, unsigned int flags) {
    Scene(handle).SetLightAttenuation(light, attenuation, flags);
}
}

namespace NRadEngine {
void CModelCS::FadeLights(SCompactPoolHandle component, CSymbol64 set, unsigned int on, float time) {
    Scene(component).FadeLightsInSceneSet(set, on, time);
}
}

namespace NRadEngine {
void CModelCS::OverrideTexture(SCompactPoolHandle comp, CSymbol64 name, const SGTexture *texture) {
    components.Get(comp).model->OverrideTexture(name, texture);
}
}

namespace NRadEngine {
void CModelCS::SetMaterialProperty(SCompactPoolHandle component, CSymbol64 matname, CSymbol64 propname, float val)
{
    CGScene &scene = Scene(component);
    CGMaterial *mat = scene.Material(matname);
    if (!mat) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find material %s on scene %s", matname.String(), scene.Name().String());
        } while (0);
        return;
    }
    if (!mat->SetMaterialProperty(propname, val))
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find property %s in material %s on scene %s. Did you mark it as animated?", propname.String(),
                                matname.String(), scene.Name().String());
        } while (0);
}
}

namespace NRadEngine {
void CModelCS::SetMaterialProperty(SCompactPoolHandle component, CSymbol64 matname, CSymbol64 propname, C4Vector val)
{
    CGScene &scene = Scene(component);
    CGMaterial *mat = scene.Material(matname);
    if (!mat) {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find material %s on scene %s", matname.String(), scene.Name().String());
        } while (0);
        return;
    }
    if (!mat->SetMaterialProperty(propname, val))
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find property %s in material %s on scene %s. Did you mark it as animated?", propname.String(),
                                matname.String(), scene.Name().String());
        } while (0);
}
}

namespace NRadEngine {
void CModelCS::SetPropertyOnMaterials(SCompactPoolHandle component, CSymbol64 name, C4Vector value) {
    CGScene &scene = Scene(component);
    CTableXT<CGMaterial> &mats = scene.Materials();
    for (unsigned __int64 i = 0; i < mats.Used(); ++i)
        mats[i].SetMaterialProperty(name, value);
}
}

namespace NRadEngine {
unsigned __int64 CModelCS::RefPointIndex(SCompactPoolHandle component, CSymbol64 name) const
{
    const CShapeList *shapelist = components.Get(component).model->ShapeList();
    if (!shapelist)
        return (unsigned __int64)-1;
    const unsigned __int64 index = shapelist->IndexOfName(name);
    if (index > shapelist->Count() || shapelist->Type(index) != 1)
        return (unsigned __int64)-1;
    return index;
}
}

namespace NRadEngine {
const CTransformData *CModelCS::RefPoint(SCompactPoolHandle component, unsigned __int64 id) const
{
    const CShapeList *shapes = &components.Get(component).model->scene.Data().ShapeList();
    if (shapes)
        return shapes->Transform(id);
    return nullptr;
}
}

namespace NRadEngine {
unsigned int CModelCS::JointIndex(SCompactPoolHandle component, CSymbol64 name) const
{
    const SModelCI &ci = components.Get(component);
    const CAnimationFeature *anim = ci.model->Animation();
    if (!anim)
        return 0xffffffff;
    return anim->JointIndex(name);
}
}

namespace NRadEngine {
C3Vector CModelCS::JointScale(SCompactPoolHandle component, unsigned int jntidx) const {
    const SModelCI &ci = components.Get(component);
    const CAnimationFeature *anim = ci.model->Animation();
    if (anim == nullptr) return C3Vector::zero;
    CTransfQS jointxform;
    anim->Joint(jntidx, jointxform);
    return jointxform.S();
}
}

namespace NRadEngine {
const SShapeLists &CModelCS::ShapeLists(SCompactPoolHandle hcomponent) const { return components.Get(hcomponent).model->Scene().ShapeLists(); }
}

namespace NRadEngine {
const CBox CModelCS::ActorBox(SCompactPoolHandle hcomponent) const { return Scene(hcomponent).ActorBox(); }
}

namespace NRadEngine {
void CModelCS::AttachModelToJoint(SCompactPoolHandle child, SCompactPoolHandle parent, unsigned int joint)
{
    auto* node = components.Get(child).model;
    components.Get(parent).model->Attachments()->AttachToJoint(joint, *node);
}
}

namespace NRadEngine {
void CModelCS::AttachToModel(CNode3D * childnode, SCompactPoolHandle component)
{
    childnode->LinkToParent(components.Get(component).model);
}
}

namespace NRadEngine {
void CModelCS::AttachToJoint(CNode3D* node, SCompactPoolHandle hparent, unsigned int joint)
{
    SModelCI &parent = components.Get(hparent);
    parent.model->Attachments()->AttachToJoint(joint, *node);
}
}

namespace NRadEngine {
void CModelCS::AttachToRefPoint(CNode3D *childnode, SCompactPoolHandle component, unsigned __int64 index, unsigned int appendtolocalxform)
{
    const CTransformData *refpt = RefPoint(component, index);
    CTransfQS trans;
    if (appendtolocalxform) {
        trans = childnode->ToLocal();
        if (refpt)
            trans.Append(refpt->trans);
    } else if (refpt) {
        trans = CTransfQS(refpt->trans);
    }
    childnode->SetS(trans.S());
    childnode->SetT(trans.T());
    childnode->SetQ(trans.R());
    if (!refpt || refpt->parent == kEmptySymbol)
        AttachToModel(childnode, component);
    else
        AttachToJoint(childnode, component, JointIndex(component, refpt->parent));
}
}

namespace NRadEngine {
void CModelCS::DetachFromJoint(CNode3D *node, SCompactPoolHandle component) {
    components.Get(component).model->Attachments()->DetachFromJoint(*node);
}
}

namespace NRadEngine {
unsigned int CModelCS::GetSceneSetActiveViewportMask(SCompactPoolHandle component, unsigned __int64 sceneset) const
{
    return Scene(component).SceneSets().GetActiveViewportMask((unsigned int)sceneset);
}
}
