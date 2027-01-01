#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include <stddef.h>
namespace NRadEngine { struct SDebug3DTextNodeData; }
namespace NRadEngine {
struct SDebug3DTextNodeData {
public:
    const char * message;
    float red;
    float green;
    float blue;
    float offsetx;
    float offsety;
    float x;
    float y;
    float z;
    SDebug3DTextNodeData();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(message);
        RAD_INSPECT(red);
        RAD_INSPECT(green);
        RAD_INSPECT(blue);
        RAD_INSPECT(offsetx);
        RAD_INSPECT(offsety);
        RAD_INSPECT(x);
        RAD_INSPECT(y);
        RAD_INSPECT(z);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SDebug3DTextNodeData) == 40, "sizeof NRadEngine::SDebug3DTextNodeData");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, message) == 0, "offsetof NRadEngine::SDebug3DTextNodeData::message");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, red) == 8, "offsetof NRadEngine::SDebug3DTextNodeData::red");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, green) == 12, "offsetof NRadEngine::SDebug3DTextNodeData::green");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, blue) == 16, "offsetof NRadEngine::SDebug3DTextNodeData::blue");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, offsetx) == 20, "offsetof NRadEngine::SDebug3DTextNodeData::offsetx");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, offsety) == 24, "offsetof NRadEngine::SDebug3DTextNodeData::offsety");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, x) == 28, "offsetof NRadEngine::SDebug3DTextNodeData::x");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, y) == 32, "offsetof NRadEngine::SDebug3DTextNodeData::y");
static_assert(offsetof(::NRadEngine::SDebug3DTextNodeData, z) == 36, "offsetof NRadEngine::SDebug3DTextNodeData::z");
namespace NRadEngine {
class CDebug3DTextNode : public ::NRadEngine::CScriptNode {
public:
    CDebug3DTextNode();
    void Enter(const ::NRadEngine::SDebug3DTextNodeData &);
    void Exit(const ::NRadEngine::SDebug3DTextNodeData &);
    unsigned int Update(const ::NRadEngine::SDebug3DTextNodeData &);
};
}
static_assert(sizeof(::NRadEngine::CDebug3DTextNode) == 8, "sizeof NRadEngine::CDebug3DTextNode");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline SDebug3DTextNodeData::SDebug3DTextNodeData() { message = "empty message"; red = 1.0f; green = 1.0f; blue = 1.0f; offsetx = 0.0f; offsety = 0.0f; x = 0.0f; y = 0.0f; z = 0.0f; }
}
