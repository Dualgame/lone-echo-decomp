#pragma once

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SetIronManNodeData; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SetIronManNodeData {
public:
    unsigned int setmaxvelonehandl;
    unsigned int setmaxveltwohandl;
    unsigned int setaccell;
    unsigned int setmaxvelonehandr;
    unsigned int setmaxveltwohandr;
    unsigned int setaccelr;
    float maxvelonehandl;
    float maxveltwohandl;
    float accell;
    float maxvelonehandr;
    float maxveltwohandr;
    float accelr;
    SR14SetIronManNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(setmaxvelonehandl);
        RAD_INSPECT(setmaxveltwohandl);
        RAD_INSPECT(setaccell);
        RAD_INSPECT(setmaxvelonehandr);
        RAD_INSPECT(setmaxveltwohandr);
        RAD_INSPECT(setaccelr);
        RAD_INSPECT(maxvelonehandl);
        RAD_INSPECT(maxveltwohandl);
        RAD_INSPECT(accell);
        RAD_INSPECT(maxvelonehandr);
        RAD_INSPECT(maxveltwohandr);
        RAD_INSPECT(accelr);
        return 0;
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SetIronManNodeData) == 48, "sizeof NRadEngine::NRadGame::SR14SetIronManNodeData");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setmaxvelonehandl) == 0, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setmaxvelonehandl");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setmaxveltwohandl) == 4, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setmaxveltwohandl");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setaccell) == 8, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setaccell");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setmaxvelonehandr) == 12, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setmaxvelonehandr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setmaxveltwohandr) == 16, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setmaxveltwohandr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, setaccelr) == 20, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::setaccelr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, maxvelonehandl) == 24, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::maxvelonehandl");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, maxveltwohandl) == 28, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::maxveltwohandl");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, accell) == 32, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::accell");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, maxvelonehandr) == 36, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::maxvelonehandr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, maxveltwohandr) == 40, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::maxveltwohandr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SetIronManNodeData, accelr) == 44, "offsetof NRadEngine::NRadGame::SR14SetIronManNodeData::accelr");
namespace NRadEngine { namespace NRadGame {
class CR14SetIronManNode : public ::NRadEngine::CComponentScriptNode {
public:
    CR14SetIronManNode();
    void Enter(const ::NRadEngine::NRadGame::SR14SetIronManNodeData &);
    void Exit(const ::NRadEngine::NRadGame::SR14SetIronManNodeData &);
    __int64 Update(const ::NRadEngine::NRadGame::SR14SetIronManNodeData &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14SetIronManNode) == 8, "sizeof NRadEngine::NRadGame::CR14SetIronManNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
inline SR14SetIronManNodeData::SR14SetIronManNodeData() : setmaxvelonehandl(0), setmaxveltwohandl(0), setaccell(0), setmaxvelonehandr(0), setmaxveltwohandr(0), setaccelr(0), maxvelonehandl(0.0f), maxveltwohandl(0.0f), accell(0.0f), maxvelonehandr(0.0f), maxveltwohandr(0.0f), accelr(0.0f) {}
}}
namespace NRadEngine { namespace NRadGame {
}}
