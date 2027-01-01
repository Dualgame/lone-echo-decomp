#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetLevelVisibleNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SShowLevelDesc {
public:
    ::NRadEngine::CSymbol64 levelname = ::NRadEngine::kEmptySymbol;
    unsigned int show = 1;
    ::NRadEngine::SPad<4> pad_;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SShowLevelDesc) == 16, "sizeof NRadEngine::NRadGame::SShowLevelDesc");
static_assert(offsetof(::NRadEngine::NRadGame::SShowLevelDesc, levelname) == 0, "offsetof NRadEngine::NRadGame::SShowLevelDesc::levelname");
static_assert(offsetof(::NRadEngine::NRadGame::SShowLevelDesc, show) == 8, "offsetof NRadEngine::NRadGame::SShowLevelDesc::show");
static_assert(offsetof(::NRadEngine::NRadGame::SShowLevelDesc, pad_) == 12, "offsetof NRadEngine::NRadGame::SShowLevelDesc::pad_");
namespace NRadEngine { namespace NRadGame {
struct SR14SetLevelVisibleNodeData {
public:
    ::NRadEngine::CFixedTable<::NRadEngine::NRadGame::SShowLevelDesc,14> levels;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData) == 232, "sizeof NRadEngine::NRadGame::SR14SetLevelVisibleNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData, levels) == 0, "offsetof NRadEngine::NRadGame::SR14SetLevelVisibleNodeData::levels");
namespace NRadEngine { namespace NRadGame {
class CR14SetLevelVisibleNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetLevelVisibleNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetLevelVisibleNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetLevelVisibleNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetLevelVisibleNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SShowLevelDesc::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(levelname);
    RAD_INSPECT(show);
    RAD_INSPECT(pad_);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14SetLevelVisibleNodeData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT_TABLE(levels, "levels");
    return 0;
}
}}
