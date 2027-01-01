#include "components/cplugincs.h"
#include <stddef.h>
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { namespace  {
struct SInitPluginCI {
public:
    ::NRadEngine::CAnimationCS * acs;
    ::NRadEngine::CModelCS * mcs;
};
}}
static_assert(sizeof(::NRadEngine::SInitPluginCI) == 16, "sizeof NRadEngine::SInitPluginCI");
static_assert(offsetof(::NRadEngine::SInitPluginCI, acs) == 0, "offsetof NRadEngine::SInitPluginCI::acs");
static_assert(offsetof(::NRadEngine::SInitPluginCI, mcs) == 8, "offsetof NRadEngine::SInitPluginCI::mcs");

namespace NRadEngine {
int CPluginCS::InitPluginCI(SPluginCI &ci, const SPluginCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    const SInitPluginCI *compinit = static_cast<const SInitPluginCI *>(context);

    ci.pluginmodel = compinit->mcs->Component(compid);
    ci.pluginanim = compinit->acs->Component(compid);
    SComponentID parentid = SComponentID(compid.actor, kEmptySymbol);
    ci.parentmodel = compinit->mcs->Component(parentid);
    ci.parentanim.Find(gamespace, compid.actor, kEmptySymbol);

    if (!compinit->mcs->IsComponentValid(ci.pluginmodel))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x2f, RAD_SYM("RAD:CODE ERROR"), "Invalid plugin model component %s for actor %s",
                                          cd.lookup.name.String(), gamespace->ActorName(cd.lookup.actorid).String());
    if (!compinit->mcs->IsComponentValid(ci.parentmodel))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x32, RAD_SYM("RAD:DATA ERROR"), "Invalid parent model component for actor %s",
                                          gamespace->ActorName(cd.lookup.actorid).String());
    if (!compinit->acs->IsComponentValid(ci.pluginanim))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x36, RAD_SYM("RAD:CODE ERROR"), "Invalid plugin anim component %s for actor %s",
                                          cd.lookup.name.String(), gamespace->ActorName(cd.lookup.actorid).String());
    if (!ci.parentanim.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x39, RAD_SYM("RAD:DATA ERROR"), "Invalid parent anim component for actor %s",
                                          gamespace->ActorName(cd.lookup.actorid).String());

    unsigned __int64 n = cd.commonbones.Used();
    if (n > 16)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x40, RAD_SYM("RAD:DATA ERROR"), "Actor %s has too many bones in plugin %s. Increase the amount!",
                                          cd.lookup.name.String(), compid.componentname.String());
    ci.commonbones.Init(16, 0, mspace);
    ci.commonbones.SetUsed(n);
    CAnimationCS *parentacs = ci.parentanim.ComponentSystem<CAnimationCS>();
    for (unsigned __int64 i = 0; i < n; ++i) {
        CSymbol64 bonename = cd.commonbones[i];
        unsigned int parentidx = parentacs->JointIndex(ci.parentanim.Component(), bonename);
        unsigned int pluginidx = compinit->acs->JointIndex(ci.pluginanim, bonename);
        if (parentidx == (unsigned int)-1 || pluginidx == (unsigned int)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x4e, RAD_SYM("RAD:DATA ERROR"), "Missing bone %s from plugin %s or base model on actor %s",
                                              bonename.String(), cd.lookup.name.String(), gamespace->ActorName(cd.lookup.actorid).String());
        ci.commonbones[i].parentidx = parentidx;
        ci.commonbones[i].pluginidx = pluginidx;
    }

    n = cd.commonrootbones.Used();
    if (n > 16)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x59, RAD_SYM("RAD:DATA ERROR"), "Actor %s has too many root bones in plugin %s. Increase the amount!",
                                          cd.lookup.name.String(), compid.componentname.String());
    ci.commonrootbones.Init(16, 0, mspace);
    ci.commonrootbones.SetUsed(n);
    for (unsigned __int64 i = 0; i < n; ++i) {
        CSymbol64 bonename = cd.commonrootbones[i];
        unsigned int parentidx = parentacs->JointIndex(ci.parentanim.Component(), bonename);
        unsigned int pluginidx = compinit->acs->JointIndex(ci.pluginanim, bonename);
        if (parentidx == (unsigned int)-1 || pluginidx == (unsigned int)-1)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 0x65, RAD_SYM("RAD:DATA ERROR"), "Missing bone %s from plugin %s or base model on actor %s",
                                              bonename.String(), cd.lookup.name.String(), gamespace->ActorName(cd.lookup.actorid).String());
        ci.commonrootbones[i].parentidx = parentidx;
        ci.commonrootbones[i].pluginidx = pluginidx;
    }

    for (unsigned __int64 i = 0, count = cd.commonblenders.Used(); i < count; ++i) {
        CSymbol64 blendername = cd.commonblenders[i];
        CBlender *tgtblender = compinit->acs->FindBlender(ci.pluginanim, blendername);
        CBlender *blender = parentacs->FindBlender(ci.parentanim.Component(), blendername);
        if (blender == tgtblender)
            continue;
        if (!blender) {
            compinit->acs->UnregisterBlender(ci.pluginanim, blendername);
        } else if (!tgtblender) {
            compinit->acs->RegisterBlender(ci.pluginanim, blendername, blender);
        } else {
            compinit->acs->UnregisterBlender(ci.pluginanim, blendername);
            compinit->acs->RegisterBlender(ci.pluginanim, blendername, blender);
        }
    }

    if (cd.ikanimid.Valid()) {
        SPlayAnimSpec spec;
        cd.ikanimid.FillSpec(spec);
        compinit->acs->SetIKChain(ci.pluginanim, spec, 0);
    }

    if ((__int64)cd.attachjoint != (__int64)kEmptySymbol) {
        unsigned int idx = parentacs->JointIndex(ci.parentanim.Component(), cd.attachjoint);
        compinit->mcs->AttachModelToJoint(ci.pluginmodel, ci.parentmodel, idx);
    }
    return 0;
}
}

namespace NRadEngine {
void CPluginCS::OnComponentRecycled(SCompactPoolHandle component) {
    SPluginCI &ci = components.Get(component);
    ++ci.parentanim.comp.generation;
    ++ci.pluginmodel.generation;
    ++ci.pluginanim.generation;
    ++ci.parentmodel.generation;
}
}

namespace NRadEngine {
int CPluginCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval)
        return erval;

    SInitPluginCI compinit;
    compinit.acs = gamespace->GetST()->FindComponentSystem<CAnimationCS>();
    if (!compinit.acs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 173,
                                          RAD_SYM("RAD:CODE ERROR"), "CAnimationCS not found in game space during CPluginCS::Initialize");
    compinit.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
    if (!compinit.mcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cplugincs.cpp", 177,
                                          RAD_SYM("RAD:CODE ERROR"), "CModelCS not found in game space during CPluginCS::Initialize");

    return InitializeComponentsFromData(datatable, components, &CPluginCS::InitPluginCI, &compinit);
}
}

namespace NRadEngine {
int CPluginCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CPluginCS::Update()
{
    CAnimationCS *acs = gamespace->FindComponentSystemMT<CAnimationCS>()->GetST();
    CModelCS::MT *mcs = gamespace->FindComponentSystemMT<CModelCS>();
    for (unsigned __int64 i = 0, iused = components.numenabled; i < iused; ++i) {
        SPluginCI &ci = components.entries[i];
        CTransfQ basetoplugin = mcs->ComputeHigherToLocalTransfQ(ci.parentmodel, ci.pluginmodel);
        CAnimationCS::MT *parentacs = ci.parentanim.ComponentSystem<CAnimationCS>();

        unsigned __int64 used = ci.commonrootbones.Used();
        for (unsigned __int64 i = 0; i < used; ++i) {
            const SCommonBone &bone = ci.commonrootbones[i];
            CTransfQ trans = parentacs->Joint(ci.parentanim.Component(), bone.parentidx);
            trans.Append(basetoplugin);
            trans.R().Normalize();
            acs->SetJointAndChildren(ci.pluginanim, bone.pluginidx, trans);
        }

        used = ci.commonbones.Used();
        for (unsigned __int64 i = 0; i < used; ++i) {
            const SCommonBone &bone = ci.commonbones[i];
            CTransfQ trans = parentacs->Joint(ci.parentanim.Component(), bone.parentidx);
            trans.Append(basetoplugin);
            trans.R().Normalize();
            acs->SetJoint(ci.pluginanim, bone.pluginidx, trans);
        }
    }
}
}
