#pragma once

namespace NRadEngine {
class CPropertyListInspector {
public:
    virtual ~CPropertyListInspector() = 0;
};
}
static_assert(sizeof(::NRadEngine::CPropertyListInspector) == 8, "sizeof NRadEngine::CPropertyListInspector");
