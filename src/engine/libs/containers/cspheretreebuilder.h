#pragma once

#include "engine/libs/containers/cspheretree.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
class CSphereTreeBuilder {
public:
    struct SBuilderNode;
    struct SBuilderNode {
    public:
        ::NRadEngine::CSphere sphere;
        ::NRadEngine::CBox box;
        unsigned int userid;
        unsigned int nodeid;
        ::NRadEngine::CTable<::NRadEngine::CSphereTreeBuilder::SBuilderNode*> children;
        SBuilderNode();
        ~SBuilderNode();
        void Reset();
    };
    ::NRadEngine::CSphereTreeBuilder::SBuilderNode root;
    unsigned int finalized;
    ::NRadEngine::SPad<4> pad_;
    CSphereTreeBuilder();
    virtual ~CSphereTreeBuilder();
    virtual void Reset();
    int AddObject(unsigned int, const ::NRadEngine::CSphere &);
    int Finalize(::NRadEngine::CTable<::NRadEngine::CSphereTree::SNode> &);
};
}
static_assert(sizeof(::NRadEngine::CSphereTreeBuilder) == 120, "sizeof NRadEngine::CSphereTreeBuilder");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder, root) == 8, "offsetof NRadEngine::CSphereTreeBuilder::root");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder, finalized) == 112, "offsetof NRadEngine::CSphereTreeBuilder::finalized");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder, pad_) == 116, "offsetof NRadEngine::CSphereTreeBuilder::pad_");
static_assert(sizeof(::NRadEngine::CSphereTreeBuilder::SBuilderNode) == 104, "sizeof NRadEngine::CSphereTreeBuilder::SBuilderNode");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder::SBuilderNode, sphere) == 0, "offsetof NRadEngine::CSphereTreeBuilder::SBuilderNode::sphere");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder::SBuilderNode, box) == 16, "offsetof NRadEngine::CSphereTreeBuilder::SBuilderNode::box");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder::SBuilderNode, userid) == 40, "offsetof NRadEngine::CSphereTreeBuilder::SBuilderNode::userid");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder::SBuilderNode, nodeid) == 44, "offsetof NRadEngine::CSphereTreeBuilder::SBuilderNode::nodeid");
static_assert(offsetof(::NRadEngine::CSphereTreeBuilder::SBuilderNode, children) == 48, "offsetof NRadEngine::CSphereTreeBuilder::SBuilderNode::children");
