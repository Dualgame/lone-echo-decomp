#pragma once

namespace NRadEngine {
class CProfilerUI {
public:
    virtual ~CProfilerUI();
    virtual const char * Name() const = 0;
    virtual void DrawProfilerUI() = 0;
};
}
static_assert(sizeof(::NRadEngine::CProfilerUI) == 8, "sizeof NRadEngine::CProfilerUI");
