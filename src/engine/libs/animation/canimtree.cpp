#include "animation/canimtree.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "animation/crootevaluator.h"
#include "containers/csmallblockallocator.h"
#include "animation/canimsamplemask.h"
#include "animation/canimsetresource.h"
#include "animation/cevaluator.h"
#include "animation/data/skeletontypes.h"
#include "animation/splayanimspec.h"
#include "animation/ctransitionmanager.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "presence/cpresence.h"
#include "resource/cresourceinstance.h"

namespace NRadEngine {
extern const unsigned __int64 kAnimTreeSBAPageSize;
extern const unsigned __int64 kAnimTreeSBAMaxSize;
extern const unsigned __int64 kAnimTreeSBAGranularity;
extern const unsigned __int64 kAnimTreeSBAPreallocPages;
void CAnimTree::InitializeAnimTreeMemory() {
    treeallocator.Initialize(&CMemoryContext::System(), "Animation Trees SBA", kAnimTreeSBAPageSize, kAnimTreeSBAMaxSize, kAnimTreeSBAGranularity, kAnimTreeSBAPreallocPages, 0);
}
void CAnimTree::ShutdownAnimTreeMemory() { treeallocator.Shutdown(); }
}

namespace NRadEngine {
CSmallBlockAllocator CAnimTree::treeallocator;

int CAnimTree::Create(CSymbol64 name, SPlayAnimSpec &spec, const CSkeletonData &skeleton, CAnimBindings &bindings, SEvaluatorEnvironment &env, CAnimTree *&outtree)
{
    CResourceInstanceT<CAnimSetResource> animset;
    RAD_CHECK_RETURN(animset.LoadAndInit(spec.animset, 0));
    const CAnimSetResource *res = animset.Resource();
    const CAnimTreeDef &treedef = res->TreeData();
    const unsigned __int64 treeidx = treedef.LookupTree(name);
    if (treeidx == (unsigned __int64)-1) {
        OutputError(animset.UnloadAndShutdown(), NWriteLog::eError);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/animation/canimtree.cpp", 58, RAD_SYM("RAD:DATA ERROR"),
                                          "Unable to find animation tree '%s' in animset '%s' playing on rig '%s'", name.String(),
                                          spec.animset.String(), skeleton.Name().String());
    }
    CAllocatorSelect _s(&treeallocator);
    const unsigned __int64 masksize = CAnimSampleMask::RequiredMemory(skeleton);
    const unsigned __int64 treesize = treedef.TreeSize(treeidx, masksize);
    const unsigned __int64 memsize = treesize + sizeof(CAnimTree);
    char *mem = (char *)treeallocator.Alloc(memsize);
    RAD_ASSERT(mem != 0);
    CAnimTree *tree = CMemory::Construct<CAnimTree>(mem);
    animset.TransferTo(tree->ResourceInstance());
    char *treemem = mem + sizeof(CAnimTree);
    CEvaluator *root = 0;
    CEvaluatorInit init(&env, tree);
    tree->PreInitialize(spec);
    int erval = treedef.UnpackTree(treeidx, treemem, bindings, res->AnimTriggerDataList(), spec.scene, root, skeleton, init, treesize, masksize);
    if (erval) {
        OutputError(tree->ResourceInstance().UnloadAndShutdown(), NWriteLog::eError);
        treeallocator.Free(tree);
        return erval;
    }
    RAD_ASSERT(root != 0);
    CRootEvaluator *rootevaluator = static_cast<CRootEvaluator *>(root);
    rootevaluator->SetTreeName(spec.name);
    tree->Initialize(rootevaluator);
    outtree = tree;
    return 0;
}
}

namespace NRadEngine {
void CAnimTree::Delete(CAnimTree *tree)
{
    CAllocatorSelect _s(&treeallocator);
    CMemory::Destruct(tree->root);
    OutputError(tree->animset.UnloadAndShutdown(), NWriteLog::eError);
    CMemory::Destruct(tree);
    treeallocator.Free(tree);
}
}
