#include "animation/canimposestack.h"
#include "engine/libs/animation/cskeletonresource.h"
#include "animation/canimtree.h"
#include "engine/libs/animation/clightquantizeranimtrigger.h"
#include "engine/libs/nodes/canimationsystem.h"
#include "nodes/canimationsystem.h"
#include "essentials/cmemorycontext.h"

#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
#include "io/cfiletypes.h"
#include "animation/canimsetresource.h"
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "engine/libs/animation/canimtrigger.h"
#include "engine/libs/essentials/callocator.h"

namespace NRadEngine { class CSkeletonResource; }
namespace NRadEngine { class CAnimSetResource; }
namespace NRadEngine { class CAnimTrigger; }
namespace NRadEngine { class CLightQuantizerAnimTrigger; }
namespace NRadEngine {
class CAnimationFactories {
public:
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CSkeletonResource,::NRadEngine::CFactory> CSkeletonResourcefactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CAnimSetResource,::NRadEngine::CFactory> CAnimSetResourcefactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CAnimTrigger,::NRadEngine::CFactory> CAnimTriggerfactoryinst;
    ::NRadEngine::CFactoryInstaller<::NRadEngine::CLightQuantizerAnimTrigger,::NRadEngine::CFactory> CLightQuantizerAnimTriggerfactoryinst;
};
}
static_assert(sizeof(::NRadEngine::CAnimationFactories) == 64, "sizeof NRadEngine::CAnimationFactories");
static_assert(offsetof(::NRadEngine::CAnimationFactories, CSkeletonResourcefactoryinst) == 0, "offsetof NRadEngine::CAnimationFactories::CSkeletonResourcefactoryinst");
static_assert(offsetof(::NRadEngine::CAnimationFactories, CAnimSetResourcefactoryinst) == 16, "offsetof NRadEngine::CAnimationFactories::CAnimSetResourcefactoryinst");
static_assert(offsetof(::NRadEngine::CAnimationFactories, CAnimTriggerfactoryinst) == 32, "offsetof NRadEngine::CAnimationFactories::CAnimTriggerfactoryinst");
static_assert(offsetof(::NRadEngine::CAnimationFactories, CLightQuantizerAnimTriggerfactoryinst) == 48, "offsetof NRadEngine::CAnimationFactories::CLightQuantizerAnimTriggerfactoryinst");
namespace NRadEngine {
static CAnimationFactories *kAnimFactories = 0;
}

namespace NRadEngine {
void CAnimationSystem::InstallFactories()
{
    kAnimFactories = new (CMemoryContext::Current().Alloc(sizeof(CAnimationFactories))) CAnimationFactories();
    CGlobal<CFileTypes, 0> filetypes(0);
    CSkeletonResource::RegisterResourceType();
    CAnimSetResource::RegisterResourceType();
}
}

namespace NRadEngine {

void CAnimationSystem::UninstallFactories()
{
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CSkeletonResource::Identity_());
    CGlobal<CFileTypes, 0>::Instance()->UnregisterType(CAnimSetResource::Identity_());
    RAD_DELETE(kAnimFactories);
    kAnimFactories = 0;
}
}

namespace NRadEngine {
extern const unsigned __int64 kAnimPoseStackScratchMemory;

int CAnimationSystem::Initialize() {
    CAnimPoseStack::AllocateScratchMemory(CMemoryContext::System(), kAnimPoseStackScratchMemory);
    CAnimTree::InitializeAnimTreeMemory();
    InstallFactories();
    animopts.Set(0xf0);
    timescale = 1.0f;
    return 0;
}
}

namespace NRadEngine {
int CAnimationSystem::Shutdown()
{
    UninstallFactories();
    CAnimPoseStack::FreeScratchMemory();
    CAnimTree::ShutdownAnimTreeMemory();
    return 0;
}
}
void NRadEngine::CAnimationSystem::StartFrame() {}

namespace NRadEngine {
void CAnimationSystem::EndFrame()
{
    CAnimPoseStack::ResetScratchMemory();
}
}

namespace NRadEngine {
void CSkeletonResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
