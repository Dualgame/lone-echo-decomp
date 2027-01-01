#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/csphere.h"
#include <stddef.h>
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSphereTree; }
namespace NRadEngine {
class CSphereTree {
public:
    struct SNode {
    public:
        ::NRadEngine::CSphere sphere;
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
        template <class T0> int Inspect(T0 &);
    };
    ::NRadEngine::CTable<::NRadEngine::CSphereTree::SNode> nodes;
    CSphereTree();
    ~CSphereTree();
    void Reset();
    void Detach();
    int Build(const ::NRadEngine::CTable<unsigned int> &, const ::NRadEngine::CTable<::NRadEngine::CSphere> &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    void Replace(const ::NRadEngine::CSphereTree &);
    unsigned int IsEmpty() const;
    const ::NRadEngine::CTable<::NRadEngine::CSphereTree::SNode> & Nodes() const;
    template <class T0> unsigned __int64 Query(const T0 &shape, CTable<unsigned int> &out) const {
        if (!nodes.Used())
            return 0;
        out.RemoveAll();
        const CMemParmsT<unsigned __int64> parms(0, 0x400, CThreadData<CStackAllocator, 0>::Instance());
        CStack<unsigned int, CTable> partial(parms);
        CStack<unsigned int, CTable> full(parms);
        partial.Push(0);
        unsigned int idx;
        while (partial.Pop(idx)) {
            const SNode &node = nodes[idx];
            if (!shape.Intersects(node.sphere))
                continue;
            if (node.isinternal) {
                if (shape.Encloses(node.sphere)) {
                    full.Push(node.childa);
                    full.Push(node.childb);
                } else {
                    partial.Push(node.childa);
                    partial.Push(node.childb);
                }
            } else {
                out.Grow(node.userid);
            }
        }
        while (full.Pop(idx)) {
            const SNode &node = nodes[idx];
            if (node.isinternal) {
                full.Push(node.childa);
                full.Push(node.childb);
            } else {
                out.Grow(node.userid);
            }
        }
        return out.Used();
    }
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::CSphereTree) == 56, "sizeof NRadEngine::CSphereTree");
static_assert(offsetof(::NRadEngine::CSphereTree, nodes) == 0, "offsetof NRadEngine::CSphereTree::nodes");
static_assert(sizeof(::NRadEngine::CSphereTree::SNode) == 24, "sizeof NRadEngine::CSphereTree::SNode");
static_assert(offsetof(::NRadEngine::CSphereTree::SNode, sphere) == 0, "offsetof NRadEngine::CSphereTree::SNode::sphere");
static_assert(offsetof(::NRadEngine::CSphereTree::SNode, childa) == 16, "offsetof NRadEngine::CSphereTree::SNode::childa");
static_assert(offsetof(::NRadEngine::CSphereTree::SNode, isinternal) == 16, "offsetof NRadEngine::CSphereTree::SNode::isinternal");
static_assert(offsetof(::NRadEngine::CSphereTree::SNode, childb) == 20, "offsetof NRadEngine::CSphereTree::SNode::childb");
static_assert(offsetof(::NRadEngine::CSphereTree::SNode, userid) == 20, "offsetof NRadEngine::CSphereTree::SNode::userid");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int CSphereTree::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(nodes, "nodes");
    return 0;
}
}
namespace NRadEngine {
template <class I> int CSphereTree::SNode::Inspect(I &inspector) {
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, sphere, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, childa, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(inspector, childb, ::NRadEngine::SInspectNameOf<I>::Get("", ::NRadEngine::kEmptySymbol)));
    return 0;
}
}

#include "engine/libs/containers/cstack.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
namespace NRadEngine {
}

inline void NRadEngine::CSphereTree::Detach() { nodes.Detach(); }
