#include "engine/libs/components/cforcefieldcs.h"
#include "engine/libs/components/ccomponentlodzonecs.h"
#include "engine/libs/components/ccomponentdataregistry.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/ccomponentlodcs.h"
#include "engine/libs/components/ctransformautoscalecs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/components/ccomponentdatafactory.h"
#include "engine/libs/components/cactorlodcs.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/ceventcs.h"
#include "engine/libs/components/ccheckpointcs.h"
#include "engine/libs/components/cdialoguecs2.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/cdialogueuics.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/clevelloadeventcs.h"
#include "engine/libs/components/clightcs.h"
#include "engine/libs/components/cparticlecs.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cplugincs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/ctestmodelcs.h"
#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
void CComponentDataRegistry::InstallFactories()
{
#define RAD_INSTALL_COMPONENT_DATA_FACTORY(cs)                \
    {                                                         \
        CComponentDataFactory factory;                        \
        factory.SetCreateFunction(cs::CreateDataS);           \
        factory.SetDestroyFunction(cs::DestroyDataS);         \
        factory.SetCloneFunction(cs::CloneDataS);             \
        factory.SetSaveLoadFunction(cs::SaveLoadDataS);       \
        factories.AddKey(cs::Identity_(), factory);           \
    }

    RAD_INSTALL_COMPONENT_DATA_FACTORY(CAnimationCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CBillboardCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CCharacterAnimationCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CCheckpointCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CComponentLODCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CDialogue2CS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CDialogueSceneCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CDialogueUICS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CEventCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CIKCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CInputCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CInstanceModelCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CLevelLoadEventCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CLightCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CModelCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CParticleCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CParticleForceCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CPhysicsCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CPluginCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CScriptCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CSimpleFullBodyCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CSoundCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CSyncCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CTestModelCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CTransformCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CForceFieldCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CTransformAutoScaleCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CComponentLODZoneCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CActorLODCS)
    RAD_INSTALL_COMPONENT_DATA_FACTORY(CCanvasUICS)

#undef RAD_INSTALL_COMPONENT_DATA_FACTORY

    factories.Prepare();
}
}

namespace NRadEngine {
void CComponentDataRegistry::UninstallFactories() { factories.RemoveAllKeys(); }
}

void NRadEngine::CComponentDataRegistry::RegisterFactory(::NRadEngine::CSymbol64 a0, const ::NRadEngine::CComponentDataFactory &a1) { factories.AddKeySorted(a0, a1); }

namespace NRadEngine {
CComponentDataFactory *CComponentDataRegistry::Factory(CSymbol64 name) const {
    CComponentDataFactory *factory = 0;
    unsigned __int64 index = (unsigned __int64)-1;
    if (factories.FindKey(name, index))
        factory = &factories.GetValue(index);
    return factory;
}
}

namespace NRadEngine {
template <> void CTableXT<SInstanceModelCD::SProperties>::Grow(const SInstanceModelCD::SProperties *entry) {
    CTableA<SInstanceModelCD::SProperties, 0>::Grow((const SInstanceModelCD::SProperties *)0);
    unsigned __int64 at = this->iused - 1;
    {
        CAllocatorSelect select(this->allocator);
        CMemory::Construct<SInstanceModelCD::SProperties>(this->Item_(at));
    }
    if (entry)
        this->SetEntry(at, entry);
}
}
