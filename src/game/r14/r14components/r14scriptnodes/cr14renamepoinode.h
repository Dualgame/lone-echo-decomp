#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14RenamePOINodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14RenamePOINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CFixedStringT<64> text;
    SR14RenamePOINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(text);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RenamePOINodeData) == 80, "sizeof NRadEngine::NRadGame::SR14RenamePOINodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RenamePOINodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14RenamePOINodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RenamePOINodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14RenamePOINodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RenamePOINodeData, text) == 16, "offsetof NRadEngine::NRadGame::SR14RenamePOINodeData::text");
namespace NRadEngine { namespace NRadGame {
class CR14RenamePOINode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CDeferredMethodMarker marker;
    CR14RenamePOINode();
    void Enter(const ::NRadEngine::NRadGame::SR14RenamePOINodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14RenamePOINodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14RenamePOINodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RenamePOINode) == 24, "sizeof NRadEngine::NRadGame::CR14RenamePOINode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RenamePOINode, marker) == 8, "offsetof NRadEngine::NRadGame::CR14RenamePOINode::marker");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SR14RenamePOINodeData::SR14RenamePOINodeData() {
    actorname = kEmptySymbol;
    componentname = kEmptySymbol;
    text = "";
}
}}
