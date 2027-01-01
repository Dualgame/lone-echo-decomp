#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine {
class CProfiler {
public:
    struct SScope {
    public:
    };
    ::NRadEngine::CTimer timer;
    unsigned int depth;
    unsigned int frame;
    ::NRadEngine::CTable<::NRadEngine::CFixedStringT<1024> > events;
    void Initialize();
    void Shutdown();
    void BeginFrame();
    void EndFrame();
    void Marker(const char *, const char *, unsigned __int64);
    void BeginSection(const char *, const char *, unsigned __int64);
    void EndSection();
};
}
static_assert(sizeof(::NRadEngine::CProfiler) == 96, "sizeof NRadEngine::CProfiler");
static_assert(offsetof(::NRadEngine::CProfiler, timer) == 0, "offsetof NRadEngine::CProfiler::timer");
static_assert(offsetof(::NRadEngine::CProfiler, depth) == 32, "offsetof NRadEngine::CProfiler::depth");
static_assert(offsetof(::NRadEngine::CProfiler, frame) == 36, "offsetof NRadEngine::CProfiler::frame");
static_assert(offsetof(::NRadEngine::CProfiler, events) == 40, "offsetof NRadEngine::CProfiler::events");
static_assert(sizeof(::NRadEngine::CProfiler::SScope) == 1, "sizeof NRadEngine::CProfiler::SScope");
namespace NRadEngine {
class CProfilerScope {
public:
    CProfilerScope(const char *, const char *, unsigned __int64);
    ~CProfilerScope();
};
}
static_assert(sizeof(::NRadEngine::CProfilerScope) == 1, "sizeof NRadEngine::CProfilerScope");
