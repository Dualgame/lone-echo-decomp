#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetObjectiveDescriptionNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetObjectiveDescriptionNodeData {
public:
    ::NRadEngine::CSymbol64 objectivename;
    ::NRadEngine::CFixedStringT<64> newdescription;
    SR14SetObjectiveDescriptionNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(objectivename);
        RAD_INSPECT(newdescription);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData) == 72, "sizeof NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData, objectivename) == 0, "offsetof NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData::objectivename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData, newdescription) == 8, "offsetof NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData::newdescription");
namespace NRadEngine { namespace NRadGame {
class CR14SetObjectiveDescriptionNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetObjectiveDescriptionNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14SetObjectiveDescriptionNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetObjectiveDescriptionNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetObjectiveDescriptionNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetObjectiveDescriptionNodeData::SR14SetObjectiveDescriptionNodeData() { objectivename = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
