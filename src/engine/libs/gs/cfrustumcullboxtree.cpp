#include "engine/libs/gs/cfrustumcullboxtree.h"
#include "containers/csimplestack.h"
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
#include "gs/cfrustumculler.h"
#include "containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { class CFrustumCuller; }
namespace NRadEngine { class CBox; }
namespace NRadEngine {
struct SAABBVisibleFunctor {
public:
    static void AABBVisible(const ::NRadEngine::CFrustumCuller &, const ::NRadEngine::CBox &, unsigned int &, unsigned int &);
    static unsigned int AABBVisible(const ::NRadEngine::CFrustumCuller &, const ::NRadEngine::CBox &);
};
}
static_assert(sizeof(::NRadEngine::SAABBVisibleFunctor) == 1, "sizeof NRadEngine::SAABBVisibleFunctor");
namespace NRadEngine {
struct SAABBVisibleIgnoreNearZFunctor {
public:
    static void AABBVisible(const ::NRadEngine::CFrustumCuller &, const ::NRadEngine::CBox &, unsigned int &, unsigned int &);
    static unsigned int AABBVisible(const ::NRadEngine::CFrustumCuller &, const ::NRadEngine::CBox &);
};
}
static_assert(sizeof(::NRadEngine::SAABBVisibleIgnoreNearZFunctor) == 1, "sizeof NRadEngine::SAABBVisibleIgnoreNearZFunctor");

namespace NRadEngine {
inline void SAABBVisibleFunctor::AABBVisible(const CFrustumCuller &culler, const CBox &box, unsigned int &partial, unsigned int &full) { culler.AABBVisible(box, partial, full); }
inline unsigned int SAABBVisibleFunctor::AABBVisible(const CFrustumCuller &culler, const CBox &box) { return culler.AABBVisible(box); }
inline void SAABBVisibleIgnoreNearZFunctor::AABBVisible(const CFrustumCuller &culler, const CBox &box, unsigned int &partial, unsigned int &full) { culler.AABBVisibleIgnoreNearZ(box, partial, full); }
inline unsigned int SAABBVisibleIgnoreNearZFunctor::AABBVisible(const CFrustumCuller &culler, const CBox &box) { return culler.AABBVisibleIgnoreNearZ(box); }

template <class Functor>
void QueryVisibility_(const CFrustumCuller &culler, CSimpleTable<CFlagsT<unsigned int, 1>> &visstr, const CTable<CBoxTree::SNode> &nodes)
{
    const unsigned __int64 numvisstrfields = visstr.Used();
    for (unsigned __int64 i = 0; i < numvisstrfields; ++i)
        visstr[i] = 0;

    CSimpleStack<unsigned int> testids;
    CSimpleStack<unsigned int> fillids;
    CStackAllocator &alloc = CThreadData<CStackAllocator, 0>::Instance_();
    testids.AllocTemp(alloc, nodes.Used());
    fillids.AllocTemp(alloc, nodes.Used());

    unsigned int nodeid;
    testids.Push(0);
    while (testids.Pop(nodeid)) {
        const CBoxTree::SNode &node = nodes[nodeid];
        if (node.isinternal) {
            unsigned int partial, full;
            Functor::AABBVisible(culler, node.box, partial, full);
            if (full) {
                fillids.Push(node.childa);
                fillids.Push(node.childb);
            } else if (partial) {
                testids.Push(node.childa);
                testids.Push(node.childb);
            }
        } else {
            if (Functor::AABBVisible(culler, node.box))
                visstr[node.userid / 32].Set_(node.userid % 32);
        }
    }

    while (fillids.Pop(nodeid)) {
        const CBoxTree::SNode &node = nodes[nodeid];
        if (node.isinternal) {
            fillids.Push(node.childa);
            fillids.Push(node.childb);
        } else {
            visstr[node.userid / 32].Set_(node.userid % 32);
        }
    }

    testids.FreeTemp();
    fillids.FreeTemp();
}
}

NRadEngine::CFrustumCullBoxTree::CFrustumCullBoxTree() {}
namespace NRadEngine {
}

namespace NRadEngine {
CFrustumCullBoxTree::~CFrustumCullBoxTree() {}
}
namespace NRadEngine {

void CFrustumCullBoxTree::QueryVisibility(const CFrustumCuller &culler, CSimpleTable<CFlagsT<unsigned int, 1>> &visstr) const { QueryVisibility_<SAABBVisibleFunctor>(culler, visstr, nodes); }
}

namespace NRadEngine {

void CFrustumCullBoxTree::QueryVisibilityIgnoreNearZ(const CFrustumCuller &culler, CSimpleTable<CFlagsT<unsigned int, 1>> &visstr) const { QueryVisibility_<SAABBVisibleIgnoreNearZFunctor>(culler, visstr, nodes); }
}
