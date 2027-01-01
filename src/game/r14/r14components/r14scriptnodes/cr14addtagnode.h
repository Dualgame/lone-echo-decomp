#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14AddTagNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14AddTagNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 tag;
    SR14AddTagNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(tag);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14AddTagNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14AddTagNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddTagNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14AddTagNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddTagNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14AddTagNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14AddTagNodeData, tag) == 16, "offsetof NRadEngine::NRadGame::SR14AddTagNodeData::tag");
namespace NRadEngine { namespace NRadGame {
class CR14AddTagNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14AddTagNode();
    void Enter(const ::NRadEngine::NRadGame::SR14AddTagNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14AddTagNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14AddTagNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14AddTagNode) == 8, "sizeof NRadEngine::NRadGame::CR14AddTagNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14AddTagNodeData::SR14AddTagNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; tag = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
