#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14LoadGameNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14LoadGameNodeData {
public:
    const char * slot;
    const char * filename;
    SR14LoadGameNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(slot);
        RAD_INSPECT(filename);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14LoadGameNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14LoadGameNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadGameNodeData, slot) == 0, "offsetof NRadEngine::NRadGame::SR14LoadGameNodeData::slot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14LoadGameNodeData, filename) == 8, "offsetof NRadEngine::NRadGame::SR14LoadGameNodeData::filename");
namespace NRadEngine { namespace NRadGame {
class CR14LoadGameNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CFixedStringT<64> slot;
    ::NRadEngine::CFixedStringT<64> filename;
    unsigned __int64 executed;
    CR14LoadGameNode();
    void Enter(const ::NRadEngine::NRadGame::SR14LoadGameNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14LoadGameNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14LoadGameNodeData &);
    void UpdateExclusive();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14LoadGameNode) == 144, "sizeof NRadEngine::NRadGame::CR14LoadGameNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LoadGameNode, slot) == 8, "offsetof NRadEngine::NRadGame::CR14LoadGameNode::slot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LoadGameNode, filename) == 72, "offsetof NRadEngine::NRadGame::CR14LoadGameNode::filename");
static_assert(offsetof(::NRadEngine::NRadGame::CR14LoadGameNode, executed) == 136, "offsetof NRadEngine::NRadGame::CR14LoadGameNode::executed");
namespace NRadEngine { namespace NRadGame {
inline SR14LoadGameNodeData::SR14LoadGameNodeData() { slot = ""; filename = ""; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
