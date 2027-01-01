#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/cbox.h"
#include <stddef.h>
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CBoxTree {
public:
    struct SNode {
    public:
        ::NRadEngine::CBox box;
        union {
            unsigned int childa;
            unsigned int isinternal;
        };
        union {
            unsigned int childb;
            unsigned int userid;
        };
        SNode();
        int Serialize(::NRadEngine::CSerializer &);
    };
    ::NRadEngine::CTable<::NRadEngine::CBoxTree::SNode> nodes;
    CBoxTree();
    virtual ~CBoxTree();
    virtual void Reset();
    virtual void Detach();
    unsigned __int64 Query(const ::NRadEngine::CBox &, ::NRadEngine::CTable<unsigned int> &) const;
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned int IsEmpty() const;
};
}
static_assert(sizeof(::NRadEngine::CBoxTree) == 64, "sizeof NRadEngine::CBoxTree");
static_assert(offsetof(::NRadEngine::CBoxTree, nodes) == 8, "offsetof NRadEngine::CBoxTree::nodes");
static_assert(sizeof(::NRadEngine::CBoxTree::SNode) == 32, "sizeof NRadEngine::CBoxTree::SNode");
static_assert(offsetof(::NRadEngine::CBoxTree::SNode, box) == 0, "offsetof NRadEngine::CBoxTree::SNode::box");
static_assert(offsetof(::NRadEngine::CBoxTree::SNode, childa) == 24, "offsetof NRadEngine::CBoxTree::SNode::childa");
static_assert(offsetof(::NRadEngine::CBoxTree::SNode, isinternal) == 24, "offsetof NRadEngine::CBoxTree::SNode::isinternal");
static_assert(offsetof(::NRadEngine::CBoxTree::SNode, childb) == 28, "offsetof NRadEngine::CBoxTree::SNode::childb");
static_assert(offsetof(::NRadEngine::CBoxTree::SNode, userid) == 28, "offsetof NRadEngine::CBoxTree::SNode::userid");

inline unsigned int NRadEngine::CBoxTree::IsEmpty() const { return nodes.Used() == 0; }
