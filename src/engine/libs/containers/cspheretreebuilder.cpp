#include "error/errormacros.h"
#include <new>
#include "essentials/csymbol64.h"
#include "containers/cstack.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "essentials/padding.h"
#include "essentials/callocator.h"
#include "error/cerrmsg.h"
#include "essentials/cmemorycontext.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/csphere.h"
#include "essentials/utils.h"
#include "containers/cspheretree.h"
#include "containers/cspheretreebuilder.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/containers/cspheretreebuilder.cpp"

namespace NRadEngine {
CSphereTreeBuilder::SBuilderNode::SBuilderNode()
    : sphere(C3Vector::zero, 0.0f), box(), userid((unsigned int)-1), nodeid((unsigned int)-1)
{
}
}

namespace NRadEngine {
CSphereTreeBuilder::SBuilderNode::~SBuilderNode()
{
    Reset();
}
}

namespace NRadEngine {
void CSphereTreeBuilder::SBuilderNode::Reset()
{
    box.Set(C3Vector(HUGE_VALF), C3Vector(-HUGE_VALF));
    sphere.Set(C3Vector::zero, -HUGE_VALF);
    userid = nodeid = (unsigned int)-1;
    const unsigned __int64 numchildren = children.Used();
    for (unsigned __int64 i = 0; i < numchildren; ++i)
        RAD_DELETE(children[i]);
    children.Reset();
}
}

namespace NRadEngine {
CSphereTreeBuilder::CSphereTreeBuilder()
    : finalized(0), pad_(0)
{
}
}

namespace NRadEngine {
CSphereTreeBuilder::~CSphereTreeBuilder()
{
    Reset();
}
}

namespace NRadEngine {
void CSphereTreeBuilder::Reset()
{
    root.Reset();
    finalized = 0;
}
}

namespace NRadEngine {

namespace {
template <unsigned __int64 axis> class CSortSphereNodesAlongAxis {
public:
    static __int64 Compare(CSphereTreeBuilder::SBuilderNode *const &a, CSphereTreeBuilder::SBuilderNode *const &b) {
        return CompareSimpleTypes<float, float>::Compare(a->box.Center()[axis], b->box.Center()[axis]);
    }
};
}

int CSphereTreeBuilder::AddObject(unsigned int userid, const CSphere &sphere)
{
    if (finalized)
        return CErrMsg::CreateAndAddError(RAD_SRC, 105, RAD_SYM("RAD:CODE ERROR"),
                                          "CSphereTreeBuilder::AddObject called for a finalized CSphereTreeBuilder");
    SBuilderNode *node = RAD_NEW(SBuilderNode);
    node->sphere = sphere;
    const float hr = sphere.r * 0.5f;
    node->box = CBox(sphere.c - C3Vector(hr), sphere.c + C3Vector(hr));
    node->userid = userid;
    root.children.Grow(node);
    return 0;
}

int CSphereTreeBuilder::Finalize(CTable<CSphereTree::SNode> &nodes)
{
    if (finalized)
        return CErrMsg::CreateAndAddError(RAD_SRC, 126, RAD_SYM("RAD:CODE ERROR"),
                                          "CSphereTreeBuilder::Finalize called for a finalized CSphereTreeBuilder");
    if (root.children.Used() > 0xffffffff)
        return CErrMsg::CreateAndAddError(RAD_SRC, 132, RAD_SYM("RAD:DATA ERROR"),
                                          "Attempting to build box tree with more that kUInt32Max nodes!");
    if (root.children.Used()) {
        CStack<SBuilderNode *, CTable> splitnodes;
        splitnodes.Push(&root);
        SBuilderNode *splitnode;
        while (splitnodes.Pop(splitnode)) {
            const unsigned __int64 numchildren = splitnode->children.Used();
            if (!numchildren)
                continue;
            if (numchildren == 1) {
                SBuilderNode *childnode = splitnode->children[0];
                splitnode->box = childnode->box;
                splitnode->sphere = childnode->sphere;
                splitnode->userid = childnode->userid;
                splitnode->nodeid = childnode->nodeid;
                splitnode->children.Reset();
                RAD_DELETE(childnode);
            } else if (numchildren == 2) {
                splitnode->box = CBox::Union(splitnode->children[0]->box, splitnode->children[1]->box);
            } else {
                splitnode->box.Set(C3Vector(HUGE_VALF), C3Vector(-HUGE_VALF));
                for (unsigned __int64 i = 0; i < numchildren; ++i)
                    splitnode->box.Add(splitnode->children[i]->box);
                const C3Vector diag = splitnode->box.Diagonal();
                if (diag.x > diag.y) {
                    if (diag.x > diag.z)
                        splitnode->children.Sort<CSortSphereNodesAlongAxis<0> >();
                    else
                        splitnode->children.Sort<CSortSphereNodesAlongAxis<2> >();
                } else {
                    if (diag.y > diag.z)
                        splitnode->children.Sort<CSortSphereNodesAlongAxis<1> >();
                    else
                        splitnode->children.Sort<CSortSphereNodesAlongAxis<2> >();
                }
                const unsigned __int64 childacount = numchildren >> 1;
                const unsigned __int64 childbcount = numchildren - childacount;
                SBuilderNode *childa = RAD_NEW(SBuilderNode);
                SBuilderNode *childb = RAD_NEW(SBuilderNode);
                childa->children.Swap(splitnode->children);
                childb->children.Reset(childbcount, childbcount);
                CMemory::Copy(childb->children.Get(), &childa->children[childacount],
                              childbcount * sizeof(SBuilderNode *));
                childa->children.Remove(childacount, childbcount);
                splitnode->children.Reset(2, 2);
                splitnode->children[0] = childa;
                splitnode->children[1] = childb;
                splitnodes.Push(childa);
                splitnodes.Push(childb);
            }
        }
        root.nodeid = 0;
        nodes.Grow();
        CStack<SBuilderNode *, CTable> buildnodes;
        buildnodes.Push(&root);
        SBuilderNode *buildnode;
        while (buildnodes.Pop(buildnode)) {
            CSphereTree::SNode &node = nodes[buildnode->nodeid];
            if (buildnode->children.Used()) {
                node.sphere = CSphere(buildnode->box.Center(), buildnode->box.DiagonalMag() * 0.5f);
                RAD_ASSERT(buildnode->children.Used() == 2);
                const unsigned int nodecount = (unsigned int)nodes.Used();
                node.childa = nodecount;
                node.childb = nodecount + 1;
                buildnode->children[0]->nodeid = node.childa;
                buildnode->children[1]->nodeid = node.childb;
                nodes.Grow((const CSphereTree::SNode *)0, 2);
                buildnodes.Push(buildnode->children[0]);
                buildnodes.Push(buildnode->children[1]);
            } else {
                node.sphere = buildnode->sphere;
                node.isinternal = 0;
                node.userid = buildnode->userid;
            }
        }
    }
    return 0;
}

}
