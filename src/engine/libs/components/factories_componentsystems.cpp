#include "components/cforcefieldcs.h"
#include "components/ccomponentlodcs.h"
#include "components/ctransformautoscalecs.h"
#include "components/ccanvasuics.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
#include "components/cactorlodcs.h"
#include "components/canimationcs.h"
#include "components/cbillboardcs.h"
#include "components/ccharacteranimationcs.h"
#include "components/ccheckpointcs.h"
#include "components/cdialoguecs2.h"
#include "components/cdialoguescenecs.h"
#include "components/cdialogueuics.h"
#include "components/cikcs.h"
#include "components/cinputcs.h"
#include "components/cinstancemodelcs.h"
#include "components/clevelloadeventcs.h"
#include "components/clightcs.h"
#include "components/cparticlecs.h"
#include "components/cparticleforcecs.h"
#include "components/cphysicscs.h"
#include "components/cplugincs.h"
#include "components/cscriptcs.h"
#include "components/csimplefullbodycs.h"
#include "engine/libs/components/csoundcs.h"
#include "components/csynccs.h"
#include "components/ctestmodelcs.h"
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { class CBillboardCS; }
namespace NRadEngine { class CCharacterAnimationCS; }
namespace NRadEngine { class CCheckpointCS; }
namespace NRadEngine { class CComponentLODCS; }
namespace NRadEngine { class CDialogue2CS; }
namespace NRadEngine { class CDialogueSceneCS; }
namespace NRadEngine { class CDialogueUICS; }
namespace NRadEngine { class CEventCS; }
namespace NRadEngine { class CIKCS; }
namespace NRadEngine { class CInputCS; }
namespace NRadEngine { class CInstanceModelCS; }
namespace NRadEngine { class CLevelLoadEventCS; }
namespace NRadEngine { class CLightCS; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CParticleCS; }
namespace NRadEngine { class CParticleForceCS; }
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { class CPluginCS; }
namespace NRadEngine { class CScriptCS; }
namespace NRadEngine { class CSimpleFullBodyCS; }
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { class CSyncCS; }
namespace NRadEngine { class CTestModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CForceFieldCS; }
namespace NRadEngine { class CTransformAutoScaleCS; }
namespace NRadEngine { class CComponentLODZoneCS; }
namespace NRadEngine { class CActorLODCS; }
namespace NRadEngine { class CCanvasUICS; }
namespace NRadEngine {
class CComponentSystemInstallers {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CAnimationCS,::NRadEngine::CFactory> CAnimationCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CBillboardCS,::NRadEngine::CFactory> CBillboardCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CCharacterAnimationCS,::NRadEngine::CFactory> CCharacterAnimationCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CCheckpointCS,::NRadEngine::CFactory> CCheckpointCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CComponentLODCS,::NRadEngine::CFactory> CComponentLODCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CDialogue2CS,::NRadEngine::CFactory> CDialogue2CSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CDialogueSceneCS,::NRadEngine::CFactory> CDialogueSceneCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CDialogueUICS,::NRadEngine::CFactory> CDialogueUICSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CEventCS,::NRadEngine::CFactory> CEventCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CIKCS,::NRadEngine::CFactory> CIKCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CInputCS,::NRadEngine::CFactory> CInputCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CInstanceModelCS,::NRadEngine::CFactory> CInstanceModelCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CLevelLoadEventCS,::NRadEngine::CFactory> CLevelLoadEventCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CLightCS,::NRadEngine::CFactory> CLightCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CModelCS,::NRadEngine::CFactory> CModelCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CParticleCS,::NRadEngine::CFactory> CParticleCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CParticleForceCS,::NRadEngine::CFactory> CParticleForceCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CPhysicsCS,::NRadEngine::CFactory> CPhysicsCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CPluginCS,::NRadEngine::CFactory> CPluginCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CScriptCS,::NRadEngine::CFactory> CScriptCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CSimpleFullBodyCS,::NRadEngine::CFactory> CSimpleFullBodyCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CSoundCS,::NRadEngine::CFactory> CSoundCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CSyncCS,::NRadEngine::CFactory> CSyncCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CTestModelCS,::NRadEngine::CFactory> CTestModelCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CTransformCS,::NRadEngine::CFactory> CTransformCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CForceFieldCS,::NRadEngine::CFactory> CForceFieldCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CTransformAutoScaleCS,::NRadEngine::CFactory> CTransformAutoScaleCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CComponentLODZoneCS,::NRadEngine::CFactory> CComponentLODZoneCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CActorLODCS,::NRadEngine::CFactory> CActorLODCSfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CCanvasUICS,::NRadEngine::CFactory> CCanvasUICSfactoryinst;
};
}
static_assert(sizeof(::NRadEngine::CComponentSystemInstallers) == 480, "sizeof NRadEngine::CComponentSystemInstallers");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CAnimationCSfactoryinst) == 0, "offsetof NRadEngine::CComponentSystemInstallers::CAnimationCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CBillboardCSfactoryinst) == 16, "offsetof NRadEngine::CComponentSystemInstallers::CBillboardCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CCharacterAnimationCSfactoryinst) == 32, "offsetof NRadEngine::CComponentSystemInstallers::CCharacterAnimationCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CCheckpointCSfactoryinst) == 48, "offsetof NRadEngine::CComponentSystemInstallers::CCheckpointCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CComponentLODCSfactoryinst) == 64, "offsetof NRadEngine::CComponentSystemInstallers::CComponentLODCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CDialogue2CSfactoryinst) == 80, "offsetof NRadEngine::CComponentSystemInstallers::CDialogue2CSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CDialogueSceneCSfactoryinst) == 96, "offsetof NRadEngine::CComponentSystemInstallers::CDialogueSceneCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CDialogueUICSfactoryinst) == 112, "offsetof NRadEngine::CComponentSystemInstallers::CDialogueUICSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CEventCSfactoryinst) == 128, "offsetof NRadEngine::CComponentSystemInstallers::CEventCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CIKCSfactoryinst) == 144, "offsetof NRadEngine::CComponentSystemInstallers::CIKCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CInputCSfactoryinst) == 160, "offsetof NRadEngine::CComponentSystemInstallers::CInputCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CInstanceModelCSfactoryinst) == 176, "offsetof NRadEngine::CComponentSystemInstallers::CInstanceModelCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CLevelLoadEventCSfactoryinst) == 192, "offsetof NRadEngine::CComponentSystemInstallers::CLevelLoadEventCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CLightCSfactoryinst) == 208, "offsetof NRadEngine::CComponentSystemInstallers::CLightCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CModelCSfactoryinst) == 224, "offsetof NRadEngine::CComponentSystemInstallers::CModelCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CParticleCSfactoryinst) == 240, "offsetof NRadEngine::CComponentSystemInstallers::CParticleCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CParticleForceCSfactoryinst) == 256, "offsetof NRadEngine::CComponentSystemInstallers::CParticleForceCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CPhysicsCSfactoryinst) == 272, "offsetof NRadEngine::CComponentSystemInstallers::CPhysicsCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CPluginCSfactoryinst) == 288, "offsetof NRadEngine::CComponentSystemInstallers::CPluginCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CScriptCSfactoryinst) == 304, "offsetof NRadEngine::CComponentSystemInstallers::CScriptCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CSimpleFullBodyCSfactoryinst) == 320, "offsetof NRadEngine::CComponentSystemInstallers::CSimpleFullBodyCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CSoundCSfactoryinst) == 336, "offsetof NRadEngine::CComponentSystemInstallers::CSoundCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CSyncCSfactoryinst) == 352, "offsetof NRadEngine::CComponentSystemInstallers::CSyncCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CTestModelCSfactoryinst) == 368, "offsetof NRadEngine::CComponentSystemInstallers::CTestModelCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CTransformCSfactoryinst) == 384, "offsetof NRadEngine::CComponentSystemInstallers::CTransformCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CForceFieldCSfactoryinst) == 400, "offsetof NRadEngine::CComponentSystemInstallers::CForceFieldCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CTransformAutoScaleCSfactoryinst) == 416, "offsetof NRadEngine::CComponentSystemInstallers::CTransformAutoScaleCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CComponentLODZoneCSfactoryinst) == 432, "offsetof NRadEngine::CComponentSystemInstallers::CComponentLODZoneCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CActorLODCSfactoryinst) == 448, "offsetof NRadEngine::CComponentSystemInstallers::CActorLODCSfactoryinst");
static_assert(offsetof(::NRadEngine::CComponentSystemInstallers, CCanvasUICSfactoryinst) == 464, "offsetof NRadEngine::CComponentSystemInstallers::CCanvasUICSfactoryinst");
#include "engine/libs/components/factories_componentsystems.h"
#include "engine/libs/essentials/cmemorycontext.h"

namespace NRadEngine {
static CComponentSystemInstallers *installers;

void CComponentSystems::InstallFactories() {
    installers = RAD_NEW_IN_(::NRadEngine::CMemoryContext::Current(), CComponentSystemInstallers)();
}
}

namespace NRadEngine {
void CComponentSystems::UninstallFactories() {
    if (installers) {
        RAD_DELETE(installers);
        installers = nullptr;
    }
}
}
