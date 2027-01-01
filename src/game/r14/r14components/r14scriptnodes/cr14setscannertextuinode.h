#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetScannerTextUINodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetScannerTextUINodeData {
public:
    ::NRadEngine::CSymbol64 actorname;
    ::NRadEngine::CSymbol64 componentname;
    ::NRadEngine::CSymbol64 uiheader;
    ::NRadEngine::CSymbol64 uidescription;
    SR14SetScannerTextUINodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actorname);
        RAD_INSPECT(componentname);
        RAD_INSPECT(uiheader);
        RAD_INSPECT(uidescription);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetScannerTextUINodeData) == 32, "sizeof NRadEngine::NRadGame::SR14SetScannerTextUINodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetScannerTextUINodeData, actorname) == 0, "offsetof NRadEngine::NRadGame::SR14SetScannerTextUINodeData::actorname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetScannerTextUINodeData, componentname) == 8, "offsetof NRadEngine::NRadGame::SR14SetScannerTextUINodeData::componentname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetScannerTextUINodeData, uiheader) == 16, "offsetof NRadEngine::NRadGame::SR14SetScannerTextUINodeData::uiheader");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetScannerTextUINodeData, uidescription) == 24, "offsetof NRadEngine::NRadGame::SR14SetScannerTextUINodeData::uidescription");
namespace NRadEngine { namespace NRadGame {
class CR14SetScannerTextUINode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetScannerTextUINode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetScannerTextUINodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetScannerTextUINodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetScannerTextUINodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetScannerTextUINode) == 8, "sizeof NRadEngine::NRadGame::CR14SetScannerTextUINode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetScannerTextUINodeData::SR14SetScannerTextUINodeData() { actorname = ::NRadEngine::kEmptySymbol; componentname = ::NRadEngine::kEmptySymbol; uiheader = ::NRadEngine::kEmptySymbol; uidescription = ::NRadEngine::kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
}}
