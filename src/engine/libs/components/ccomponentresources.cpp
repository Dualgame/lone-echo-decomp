#include "components/ccomponentresources.h"
#include "engine/libs/components/cactordataresource.h"
#include "engine/libs/components/ccomponentspaceresource.h"
#include "engine/libs/resource/cresourceinstaller.h"
#include <stddef.h>
#include "engine/libs/components/ccomponentresource.h"
namespace NRadEngine {
class CComponentResourceInstallers {
public:
    ::NRadEngine::CResourceInstaller<::NRadEngine::CActorDataResource> CActorDataResourcefactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CComponentSpaceResource> CComponentSpaceResourcefactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CAnimationCR> CAnimationCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CBillboardCR> CBillboardCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CCharacterAnimationCR> CCharacterAnimationCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CCheckpointCR> CCheckpointCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CComponentLODCR> CComponentLODCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CDialogue2CR> CDialogue2CRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CDialogueSceneCR> CDialogueSceneCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CDialogueUICR> CDialogueUICRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CEventCR> CEventCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CIKCR> CIKCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CInputCR> CInputCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CInstanceModelCR> CInstanceModelCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CLevelLoadEventCR> CLevelLoadEventCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CLightCR> CLightCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CModelCR> CModelCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CParticleCR> CParticleCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CParticleForceCR> CParticleForceCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CPhysicsCR> CPhysicsCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CPluginCR> CPluginCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CScriptCR> CScriptCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CSimpleFullBodyCR> CSimpleFullBodyCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CSoundCR> CSoundCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CSyncCR> CSyncCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CTestModelCR> CTestModelCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CTransformCR> CTransformCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CForceFieldCR> CForceFieldCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CTransformAutoScaleCR> CTransformAutoScaleCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CComponentLODZoneCR> CComponentLODZoneCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CActorLODCR> CActorLODCRfactoryinst;
    ::NRadEngine::CResourceInstaller<::NRadEngine::CCanvasUICR> CCanvasUICRfactoryinst;
};
}
static_assert(sizeof(::NRadEngine::CComponentResourceInstallers) == 512, "sizeof NRadEngine::CComponentResourceInstallers");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CActorDataResourcefactoryinst) == 0, "offsetof NRadEngine::CComponentResourceInstallers::CActorDataResourcefactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CComponentSpaceResourcefactoryinst) == 16, "offsetof NRadEngine::CComponentResourceInstallers::CComponentSpaceResourcefactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CAnimationCRfactoryinst) == 32, "offsetof NRadEngine::CComponentResourceInstallers::CAnimationCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CBillboardCRfactoryinst) == 48, "offsetof NRadEngine::CComponentResourceInstallers::CBillboardCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CCharacterAnimationCRfactoryinst) == 64, "offsetof NRadEngine::CComponentResourceInstallers::CCharacterAnimationCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CCheckpointCRfactoryinst) == 80, "offsetof NRadEngine::CComponentResourceInstallers::CCheckpointCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CComponentLODCRfactoryinst) == 96, "offsetof NRadEngine::CComponentResourceInstallers::CComponentLODCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CDialogue2CRfactoryinst) == 112, "offsetof NRadEngine::CComponentResourceInstallers::CDialogue2CRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CDialogueSceneCRfactoryinst) == 128, "offsetof NRadEngine::CComponentResourceInstallers::CDialogueSceneCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CDialogueUICRfactoryinst) == 144, "offsetof NRadEngine::CComponentResourceInstallers::CDialogueUICRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CEventCRfactoryinst) == 160, "offsetof NRadEngine::CComponentResourceInstallers::CEventCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CIKCRfactoryinst) == 176, "offsetof NRadEngine::CComponentResourceInstallers::CIKCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CInputCRfactoryinst) == 192, "offsetof NRadEngine::CComponentResourceInstallers::CInputCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CInstanceModelCRfactoryinst) == 208, "offsetof NRadEngine::CComponentResourceInstallers::CInstanceModelCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CLevelLoadEventCRfactoryinst) == 224, "offsetof NRadEngine::CComponentResourceInstallers::CLevelLoadEventCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CLightCRfactoryinst) == 240, "offsetof NRadEngine::CComponentResourceInstallers::CLightCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CModelCRfactoryinst) == 256, "offsetof NRadEngine::CComponentResourceInstallers::CModelCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CParticleCRfactoryinst) == 272, "offsetof NRadEngine::CComponentResourceInstallers::CParticleCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CParticleForceCRfactoryinst) == 288, "offsetof NRadEngine::CComponentResourceInstallers::CParticleForceCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CPhysicsCRfactoryinst) == 304, "offsetof NRadEngine::CComponentResourceInstallers::CPhysicsCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CPluginCRfactoryinst) == 320, "offsetof NRadEngine::CComponentResourceInstallers::CPluginCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CScriptCRfactoryinst) == 336, "offsetof NRadEngine::CComponentResourceInstallers::CScriptCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CSimpleFullBodyCRfactoryinst) == 352, "offsetof NRadEngine::CComponentResourceInstallers::CSimpleFullBodyCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CSoundCRfactoryinst) == 368, "offsetof NRadEngine::CComponentResourceInstallers::CSoundCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CSyncCRfactoryinst) == 384, "offsetof NRadEngine::CComponentResourceInstallers::CSyncCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CTestModelCRfactoryinst) == 400, "offsetof NRadEngine::CComponentResourceInstallers::CTestModelCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CTransformCRfactoryinst) == 416, "offsetof NRadEngine::CComponentResourceInstallers::CTransformCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CForceFieldCRfactoryinst) == 432, "offsetof NRadEngine::CComponentResourceInstallers::CForceFieldCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CTransformAutoScaleCRfactoryinst) == 448, "offsetof NRadEngine::CComponentResourceInstallers::CTransformAutoScaleCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CComponentLODZoneCRfactoryinst) == 464, "offsetof NRadEngine::CComponentResourceInstallers::CComponentLODZoneCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CActorLODCRfactoryinst) == 480, "offsetof NRadEngine::CComponentResourceInstallers::CActorLODCRfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentResourceInstallers, CCanvasUICRfactoryinst) == 496, "offsetof NRadEngine::CComponentResourceInstallers::CCanvasUICRfactoryinst");
#include "essentials/cmemorycontext.h"
#include "engine/libs/components/ccomponentresourceloadcallbacks.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/components/canimationcs.h"
#include "engine/libs/components/cbillboardcs.h"
#include "engine/libs/components/ccharacteranimationcs.h"
#include "engine/libs/components/ccheckpointcs.h"
#include "engine/libs/components/ccomponentlodcs.h"
#include "engine/libs/components/cdialoguecs2.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/cdialogueuics.h"
#include "engine/libs/components/ceventcs.h"
#include "engine/libs/components/cikcs.h"
#include "engine/libs/components/cinputcs.h"
#include "engine/libs/components/cinstancemodelcs.h"
#include "engine/libs/components/clevelloadeventcs.h"
#include "engine/libs/components/clightcs.h"
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cparticlecs.h"
#include "engine/libs/components/cparticleforcecs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/cplugincs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/components/csynccs.h"
#include "engine/libs/components/ctestmodelcs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/components/cforcefieldcs.h"
#include "engine/libs/components/ctransformautoscalecs.h"
#include "engine/libs/components/ccomponentlodzonecs.h"
#include "engine/libs/components/cactorlodcs.h"
#include "engine/libs/components/ccanvasuics.h"
namespace NRadEngine {
static CComponentResourceInstallers *installers;
}

namespace NRadEngine {
void CComponentResources::InstallFactories()
{
    installers = RAD_NEW(CComponentResourceInstallers)();
}
}

namespace NRadEngine {

void CComponentResources::UninstallFactories()
{
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}

namespace NRadEngine {
int CComponentResources::InstallLoadCallbacks(CComponentResourceLoadCallbacks &loadcbs)
{
    RAD_CHECK_RETURN(loadcbs.Register(CAnimationCS::Identity_(), LoadResource<CAnimationCRI, CAnimationCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CBillboardCS::Identity_(), LoadResource<CBillboardCRI, CBillboardCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CCharacterAnimationCS::Identity_(), LoadResource<CCharacterAnimationCRI, CCharacterAnimationCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CCheckpointCS::Identity_(), LoadResource<CCheckpointCRI, CCheckpointCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CComponentLODCS::Identity_(), LoadResource<CComponentLODCRI, CComponentLODCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CDialogue2CS::Identity_(), LoadResource<CDialogue2CRI, CDialogue2CS>));
    RAD_CHECK_RETURN(loadcbs.Register(CDialogueSceneCS::Identity_(), LoadResource<CDialogueSceneCRI, CDialogueSceneCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CDialogueUICS::Identity_(), LoadResource<CDialogueUICRI, CDialogueUICS>));
    RAD_CHECK_RETURN(loadcbs.Register(CEventCS::Identity_(), LoadResource<CEventCRI, CEventCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CIKCS::Identity_(), LoadResource<CIKCRI, CIKCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CInputCS::Identity_(), LoadResource<CInputCRI, CInputCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CInstanceModelCS::Identity_(), LoadResource<CInstanceModelCRI, CInstanceModelCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CLevelLoadEventCS::Identity_(), LoadResource<CLevelLoadEventCRI, CLevelLoadEventCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CLightCS::Identity_(), LoadResource<CLightCRI, CLightCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CModelCS::Identity_(), LoadResource<CModelCRI, CModelCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CParticleCS::Identity_(), LoadResource<CParticleCRI, CParticleCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CParticleForceCS::Identity_(), LoadResource<CParticleForceCRI, CParticleForceCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CPhysicsCS::Identity_(), LoadResource<CPhysicsCRI, CPhysicsCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CPluginCS::Identity_(), LoadResource<CPluginCRI, CPluginCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CScriptCS::Identity_(), LoadResource<CScriptCRI, CScriptCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CSimpleFullBodyCS::Identity_(), LoadResource<CSimpleFullBodyCRI, CSimpleFullBodyCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CSoundCS::Identity_(), LoadResource<CSoundCRI, CSoundCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CSyncCS::Identity_(), LoadResource<CSyncCRI, CSyncCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CTestModelCS::Identity_(), LoadResource<CTestModelCRI, CTestModelCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CTransformCS::Identity_(), LoadResource<CTransformCRI, CTransformCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CForceFieldCS::Identity_(), LoadResource<CForceFieldCRI, CForceFieldCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CTransformAutoScaleCS::Identity_(), LoadResource<CTransformAutoScaleCRI, CTransformAutoScaleCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CComponentLODZoneCS::Identity_(), LoadResource<CComponentLODZoneCRI, CComponentLODZoneCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CActorLODCS::Identity_(), LoadResource<CActorLODCRI, CActorLODCS>));
    RAD_CHECK_RETURN(loadcbs.Register(CCanvasUICS::Identity_(), LoadResource<CCanvasUICRI, CCanvasUICS>));
    return 0;
}
}
