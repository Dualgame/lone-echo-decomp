#pragma once

#include "engine/libs/containers/cgraph.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { enum EConnectionType : int; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
struct SNodeGraph {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CGraphT<::NRadEngine::CVertex,::NRadEngine::CEdge> graph;
    ::NRadEngine::CTable<unsigned int> roots;
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned __int64> lookup;
    ::NRadEngine::CTable<unsigned int> types;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> names;
    unsigned int Handle(::NRadEngine::CSymbol64) const;
    unsigned int Contains(unsigned int) const;
    unsigned int Contains(::NRadEngine::CSymbol64) const;
    unsigned __int64 Index(unsigned int) const;
    unsigned __int64 Index(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 NodeID(unsigned int) const;
    ::NRadEngine::EConnectionType Type(unsigned int) const;
    ::NRadEngine::EConnectionType Type(::NRadEngine::CSymbol64) const;
    unsigned int Parent(unsigned int) const;
    ::NRadEngine::CSymbol64 Parent(::NRadEngine::CSymbol64) const;
    void Children(unsigned int, ::NRadEngine::CTable<unsigned int> &) const;
    void Children(::NRadEngine::CSymbol64, ::NRadEngine::CTable<::NRadEngine::CSymbol64> &) const;
    ::NRadEngine::CSymbol64 BFS(const ::NRadEngine::CTable<unsigned int> &, ::NRadEngine::EConnectionType, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Search(::NRadEngine::EConnectionType, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Search(::NRadEngine::EConnectionType, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    void Detach();
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SNodeGraph) == 656, "sizeof NRadEngine::SNodeGraph");
static_assert(offsetof(::NRadEngine::SNodeGraph, graph) == 0, "offsetof NRadEngine::SNodeGraph::graph");
static_assert(offsetof(::NRadEngine::SNodeGraph, roots) == 424, "offsetof NRadEngine::SNodeGraph::roots");
static_assert(offsetof(::NRadEngine::SNodeGraph, lookup) == 480, "offsetof NRadEngine::SNodeGraph::lookup");
static_assert(offsetof(::NRadEngine::SNodeGraph, types) == 544, "offsetof NRadEngine::SNodeGraph::types");
static_assert(offsetof(::NRadEngine::SNodeGraph, names) == 600, "offsetof NRadEngine::SNodeGraph::names");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SNodeGraph::Inspect(I &inspector) {
    RAD_INSPECT(graph);
    RAD_INSPECT_TABLE(roots, "roots");
    RAD_INSPECT(lookup);
    RAD_INSPECT_TABLE(types, "types");
    RAD_INSPECT_TABLE(names, "names");
    return 0;
}
}

#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
inline unsigned int SNodeGraph::Handle(CSymbol64 id) const { return uint32_(lookup.FindKey(id)); }
inline unsigned int SNodeGraph::Contains(unsigned int handle) const { return (unsigned __int64)handle < lookup.Used(); }
inline unsigned int SNodeGraph::Contains(CSymbol64 id) const { return Contains(Handle(id)); }
inline CSymbol64 SNodeGraph::NodeID(unsigned int handle) const { return lookup[handle].ID(); }
}
