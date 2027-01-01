#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CDebugTimingBars {
public:
    struct STimingBar {
    public:
        ::NRadEngine::CDebugTimingBars::STimer total;
        ::NRadEngine::CSimpleTable<::NRadEngine::CDebugTimingBars::STimer> subtimers;
    };
    struct SDrawOptions {
    public:
        unsigned int drawsubtimers;
        unsigned int drawmaxline;
        unsigned int drawpeakline;
        float maxtime;
        unsigned int numlines;
        SDrawOptions();
    };
    struct STimer {
    public:
        ::NRadEngine::CFixedStringT<64> name;
        float curtime;
        float maxtime;
        float peaktime;
        ::NRadEngine::SPad<4> _pad0;
        STimer(const char *);
    };
    ::NRadEngine::CSimpleTable<::NRadEngine::CDebugTimingBars::STimingBar> bars;
    ::NRadEngine::CTimer maxresettimer;
    unsigned __int64 maxsubtimers;
    ::NRadEngine::CAllocator * alloc;
    CDebugTimingBars();
    ~CDebugTimingBars();
    void Initialize(unsigned __int64, unsigned __int64, ::NRadEngine::CAllocator *);
    void Shutdown();
    unsigned __int64 AddTimingBar(const char *);
    unsigned __int64 AddSubTimer(const char *, unsigned __int64);
    void RemoveAllTimingBars();
    void BeginUpdate(unsigned int);
    void AddTime(unsigned __int64, float);
    void AddTime(unsigned __int64, unsigned __int64, float);
    void EndUpdate();
    void SetName(unsigned __int64, unsigned __int64, ::NRadEngine::CSymbol64);
    unsigned int Initialized() const;
    const ::NRadEngine::CDebugTimingBars::STimer & GetTimer(unsigned __int64, unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CDebugTimingBars) == 80, "sizeof NRadEngine::CDebugTimingBars");
static_assert(offsetof(::NRadEngine::CDebugTimingBars, bars) == 0, "offsetof NRadEngine::CDebugTimingBars::bars");
static_assert(offsetof(::NRadEngine::CDebugTimingBars, maxresettimer) == 32, "offsetof NRadEngine::CDebugTimingBars::maxresettimer");
static_assert(offsetof(::NRadEngine::CDebugTimingBars, maxsubtimers) == 64, "offsetof NRadEngine::CDebugTimingBars::maxsubtimers");
static_assert(offsetof(::NRadEngine::CDebugTimingBars, alloc) == 72, "offsetof NRadEngine::CDebugTimingBars::alloc");
static_assert(sizeof(::NRadEngine::CDebugTimingBars::STimer) == 80, "sizeof NRadEngine::CDebugTimingBars::STimer");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimer, name) == 0, "offsetof NRadEngine::CDebugTimingBars::STimer::name");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimer, curtime) == 64, "offsetof NRadEngine::CDebugTimingBars::STimer::curtime");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimer, maxtime) == 68, "offsetof NRadEngine::CDebugTimingBars::STimer::maxtime");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimer, peaktime) == 72, "offsetof NRadEngine::CDebugTimingBars::STimer::peaktime");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimer, _pad0) == 76, "offsetof NRadEngine::CDebugTimingBars::STimer::_pad0");
static_assert(sizeof(::NRadEngine::CDebugTimingBars::SDrawOptions) == 20, "sizeof NRadEngine::CDebugTimingBars::SDrawOptions");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::SDrawOptions, drawsubtimers) == 0, "offsetof NRadEngine::CDebugTimingBars::SDrawOptions::drawsubtimers");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::SDrawOptions, drawmaxline) == 4, "offsetof NRadEngine::CDebugTimingBars::SDrawOptions::drawmaxline");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::SDrawOptions, drawpeakline) == 8, "offsetof NRadEngine::CDebugTimingBars::SDrawOptions::drawpeakline");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::SDrawOptions, maxtime) == 12, "offsetof NRadEngine::CDebugTimingBars::SDrawOptions::maxtime");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::SDrawOptions, numlines) == 16, "offsetof NRadEngine::CDebugTimingBars::SDrawOptions::numlines");
static_assert(sizeof(::NRadEngine::CDebugTimingBars::STimingBar) == 112, "sizeof NRadEngine::CDebugTimingBars::STimingBar");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimingBar, total) == 0, "offsetof NRadEngine::CDebugTimingBars::STimingBar::total");
static_assert(offsetof(::NRadEngine::CDebugTimingBars::STimingBar, subtimers) == 80, "offsetof NRadEngine::CDebugTimingBars::STimingBar::subtimers");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CDebugTimingBars::SDrawOptions::SDrawOptions() : drawsubtimers(1), drawmaxline(1), drawpeakline(1), maxtime(10.0f), numlines(11) {}
