#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14ApplySettingNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14ApplySettingNodeData {
public:
    enum EValueType : unsigned __int64 { eUint = 0, eReal = 1 };
    ::NRadEngine::CSymbol64 categoryname;
    ::NRadEngine::CSymbol64 settingname;
    ::NRadEngine::NRadGame::SR14ApplySettingNodeData::EValueType valuetype;
    unsigned int uintvalue;
    float realvalue;
    SR14ApplySettingNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(categoryname);
        RAD_INSPECT(settingname);
        RAD_INSPECT(valuetype);
        RAD_INSPECT(uintvalue);
        RAD_INSPECT(realvalue);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14ApplySettingNodeData) == 32, "sizeof NRadEngine::NRadGame::SR14ApplySettingNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplySettingNodeData, categoryname) == 0, "offsetof NRadEngine::NRadGame::SR14ApplySettingNodeData::categoryname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplySettingNodeData, settingname) == 8, "offsetof NRadEngine::NRadGame::SR14ApplySettingNodeData::settingname");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplySettingNodeData, valuetype) == 16, "offsetof NRadEngine::NRadGame::SR14ApplySettingNodeData::valuetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplySettingNodeData, uintvalue) == 24, "offsetof NRadEngine::NRadGame::SR14ApplySettingNodeData::uintvalue");
static_assert(offsetof(::NRadEngine::NRadGame::SR14ApplySettingNodeData, realvalue) == 28, "offsetof NRadEngine::NRadGame::SR14ApplySettingNodeData::realvalue");
namespace NRadEngine { namespace NRadGame {
class CR14ApplySettingNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14ApplySettingNode();
    void Enter(const ::NRadEngine::NRadGame::SR14ApplySettingNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14ApplySettingNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14ApplySettingNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14ApplySettingNode) == 8, "sizeof NRadEngine::NRadGame::CR14ApplySettingNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14ApplySettingNodeData::SR14ApplySettingNodeData() { categoryname = ::NRadEngine::kEmptySymbol; settingname = ::NRadEngine::kEmptySymbol; valuetype = (::NRadEngine::NRadGame::SR14ApplySettingNodeData::EValueType)0; uintvalue = 0; realvalue = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
}}
