#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SaveGameNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SaveGameNodeData {
public:
    const char * title;
    unsigned int keysave;
    ::NRadEngine::SPad<4> pad_;
    SR14SaveGameNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(title);
        RAD_INSPECT(keysave);
        RAD_INSPECT(pad_);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SaveGameNodeData) == 16, "sizeof NRadEngine::NRadGame::SR14SaveGameNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveGameNodeData, title) == 0, "offsetof NRadEngine::NRadGame::SR14SaveGameNodeData::title");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveGameNodeData, keysave) == 8, "offsetof NRadEngine::NRadGame::SR14SaveGameNodeData::keysave");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveGameNodeData, pad_) == 12, "offsetof NRadEngine::NRadGame::SR14SaveGameNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14SaveGameNode : public ::NRadEngine::CComponentScriptNode {
public:
    ::NRadEngine::CFixedStringT<64> title;
    unsigned int keysave;
    unsigned int executed;
    CR14SaveGameNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SaveGameNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SaveGameNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SaveGameNodeData &);
    void UpdateExclusive();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SaveGameNode) == 80, "sizeof NRadEngine::NRadGame::CR14SaveGameNode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveGameNode, title) == 8, "offsetof NRadEngine::NRadGame::CR14SaveGameNode::title");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveGameNode, keysave) == 72, "offsetof NRadEngine::NRadGame::CR14SaveGameNode::keysave");
static_assert(offsetof(::NRadEngine::NRadGame::CR14SaveGameNode, executed) == 76, "offsetof NRadEngine::NRadGame::CR14SaveGameNode::executed");
namespace NRadEngine { namespace NRadGame {
inline SR14SaveGameNodeData::SR14SaveGameNodeData() { title = ""; keysave = 0; }
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
