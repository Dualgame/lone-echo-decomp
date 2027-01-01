#include "engine/libs/io/cserializer.h"
#include "game/data/snodegraph.h"

#include "engine/libs/game/data/snodegraph.h"
#include "engine/libs/io/cbinarystreamserializerattach.h"

namespace NRadEngine {
unsigned int SNodeGraph::Parent(unsigned int vhandle) const {
    CGraphT<CVertex, CEdge>::CIterator iter = graph.BeginIter(graph.Vertex(vhandle), CGraphT<CVertex, CEdge>::eSourceIterator);
    if (iter != CGraphT<CVertex, CEdge>::EndIter())
        return iter->ID();
    return (unsigned int)-1;
}
}
#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {
CSymbol64 SNodeGraph::Parent(CSymbol64 nodeid) const {
    unsigned __int64 idx;
    if (lookup.FindKey(nodeid, idx)) {
        CGraphT<CVertex, CEdge>::CIterator iter = graph.BeginIter(graph.Vertex(uint32_(idx)), CGraphT<CVertex, CEdge>::eSourceIterator);
        if (iter != CGraphT<CVertex, CEdge>::EndIter()) {
            const unsigned int handle = iter->ID();
            return NodeID(handle);
        }
    }
    return kEmptySymbol;
}
}
namespace NRadEngine {
void SNodeGraph::Detach() {
    graph.Detach();
    roots.Detach();
    lookup.Detach();
    types.Detach();
    names.Detach();
}
}

namespace NRadEngine {
int SNodeGraph::Serialize(CSerializer &serializer) {
    int erval;
    {
        CSerializerContext context(&serializer, RAD_SYM("graph"));
        erval = graph.Serialize(serializer);
    }
    if (erval != 0)
        return erval;
    {
        CSerializerContext context(&serializer, RAD_SYM("roots"));
        erval = roots.Serialize(serializer);
    }
    if (erval != 0)
        return erval;
    {
        CSerializerContext context(&serializer, RAD_SYM("lookup"));
        erval = lookup.Serialize(serializer);
    }
    if (erval != 0)
        return erval;
    {
        CSerializerContext context(&serializer, RAD_SYM("types"));
        erval = types.Serialize(serializer);
    }
    if (erval != 0)
        return erval;
    {
        CSerializerContext context(&serializer, RAD_SYM("names"));
        erval = names.Serialize(serializer);
    }
    return erval;
}
}
namespace NRadEngine {
int SNodeGraph::AttachToStream(CStream &s)
{
    CBinaryStreamSerializerAttach<1> attach(s);
    return Serialize(attach);
}
}
