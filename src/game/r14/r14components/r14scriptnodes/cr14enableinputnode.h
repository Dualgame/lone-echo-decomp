#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14EnableInputNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14EnableInputNodeData {
public:
    unsigned int enable;
    unsigned int inputall;
    unsigned int inputgrableft;
    unsigned int inputgrabright;
    unsigned int inputironmanleft;
    unsigned int inputironmanright;
    unsigned int inputanalogleft;
    unsigned int inputanalogright;
    unsigned int inputsync;
    unsigned int inputdetach;
    unsigned int inputbumpers;
    unsigned int inputspeedboost;
    unsigned int inputbrake;
    ::NRadEngine::SPad<4> pad_;
    unsigned __int64 disablecategory;
    SR14EnableInputNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(enable);
        RAD_INSPECT(inputall);
        RAD_INSPECT(inputgrableft);
        RAD_INSPECT(inputgrabright);
        RAD_INSPECT(inputironmanleft);
        RAD_INSPECT(inputironmanright);
        RAD_INSPECT(inputanalogleft);
        RAD_INSPECT(inputanalogright);
        RAD_INSPECT(inputsync);
        RAD_INSPECT(inputdetach);
        RAD_INSPECT(inputbumpers);
        RAD_INSPECT(inputspeedboost);
        RAD_INSPECT(inputbrake);
        RAD_INSPECT(pad_);
        RAD_INSPECT(disablecategory);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14EnableInputNodeData) == 64, "sizeof NRadEngine::NRadGame::SR14EnableInputNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, enable) == 0, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::enable");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputall) == 4, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputall");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputgrableft) == 8, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputgrableft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputgrabright) == 12, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputgrabright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputironmanleft) == 16, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputironmanleft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputironmanright) == 20, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputironmanright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputanalogleft) == 24, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputanalogleft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputanalogright) == 28, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputanalogright");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputsync) == 32, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputsync");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputdetach) == 36, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputdetach");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputbumpers) == 40, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputbumpers");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputspeedboost) == 44, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputspeedboost");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, inputbrake) == 48, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::inputbrake");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, pad_) == 52, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14EnableInputNodeData, disablecategory) == 56, "offsetof NRadEngine::NRadGame::SR14EnableInputNodeData::disablecategory");
namespace NRadEngine { namespace NRadGame {
class CR14EnableInputNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14EnableInputNode();
    void Enter(const ::NRadEngine::NRadGame::SR14EnableInputNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14EnableInputNodeData &);
    unsigned int Update(const ::NRadEngine::NRadGame::SR14EnableInputNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14EnableInputNode) == 8, "sizeof NRadEngine::NRadGame::CR14EnableInputNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

inline NRadEngine::NRadGame::SR14EnableInputNodeData::SR14EnableInputNodeData() {
    enable = 1;
    inputall = inputgrableft = inputgrabright = inputironmanleft = inputironmanright = 0;
    inputanalogleft = inputanalogright = inputsync = inputdetach = inputbumpers = 0;
    inputspeedboost = inputbrake = 0;
    disablecategory = 1;
}
