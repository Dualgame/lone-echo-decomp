#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { struct SGVertexBuffer; }
namespace NRadEngine { struct SGVBBinding; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine {
class CGVBBinding {
public:
    ::NRadEngine::SGVBBinding data;
    CGVBBinding();
    void Bind(const ::NRadEngine::CGVertexFormat &, const ::NRadEngine::SGVertexBuffer *, unsigned __int64 *, unsigned __int64 *);
    const ::NRadEngine::SGVBBinding & Internal() const;
    int Serialize(::NRadEngine::CSerializer &);
};
}
static_assert(sizeof(::NRadEngine::CGVBBinding) == 8, "sizeof NRadEngine::CGVBBinding");
static_assert(offsetof(::NRadEngine::CGVBBinding, data) == 0, "offsetof NRadEngine::CGVBBinding::data");
