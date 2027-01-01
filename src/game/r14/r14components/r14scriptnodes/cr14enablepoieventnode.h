#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnablePOIEventNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnablePOIEventNodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    unsigned int enable;
    ::NRadEngine::SPad<4> pad_;
    SR14EnablePOIEventNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(enable);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnablePOIEventNodeData) == 24, "sizeof NRadEngine::NRadGame::SR14EnablePOIEventNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnablePOIEventNodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14EnablePOIEventNodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnablePOIEventNodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14EnablePOIEventNodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnablePOIEventNodeData, enable) == 16, "offsetof NRadEngine::NRadGame::SR14EnablePOIEventNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnablePOIEventNodeData, pad_) == 20, "offsetof NRadEngine::NRadGame::SR14EnablePOIEventNodeData::pad_");
namespace NRadEngine { namespace NRadGame {
class CR14EnablePOIEventNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnablePOIEventNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnablePOIEventNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnablePOIEventNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnablePOIEventNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnablePOIEventNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnablePOIEventNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14EnablePOIEventNodeData::SR14EnablePOIEventNodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; enable = 1; }
}}
namespace NRadEngine { namespace NRadGame {
}}
