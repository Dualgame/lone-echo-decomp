#pragma once

#include "engine/libs/profile/ctimer.h"
#include "engine/libs/resource/cassetcontext.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine {
class CFiber {
public:
    struct SContext;
    struct SContext {
    public:
        ::NRadEngine::CAllocator * allocator;
        ::NRadEngine::CAssetContext assetctxt;
        void Get();
        void Set() const;
        void Init() const;
    };
    void *fiberid;
    ::NRadEngine::CFiber::SContext context;
    unsigned int begun;
    unsigned int complete;
    float runduration;
    unsigned int synccount;
    ::NRadEngine::CProfileTimer runtimer;
protected:
    static void StaticRun(void *);
    virtual void Run();
    static unsigned int disabled;
    void SuspendFiber(unsigned int);
public:
    CFiber();
    virtual ~CFiber();
    virtual void Initialize();
    virtual void Shutdown();
    static void SetSync();
    static void SetAsync();
    static unsigned int SuspendDisabled();
    static void SetSuspendDisabled(unsigned int);
    static void Suspend(unsigned int);
    void Resume();
    void RunForDuration(float);
    void *FiberID() const;
    unsigned int Initialized() const;
    unsigned int Started() const;
    unsigned int Complete() const;
};
}
static_assert(sizeof(::NRadEngine::CFiber) == 72, "sizeof NRadEngine::CFiber");
static_assert(offsetof(::NRadEngine::CFiber, fiberid) == 8, "offsetof NRadEngine::CFiber::fiberid");
static_assert(offsetof(::NRadEngine::CFiber, context) == 16, "offsetof NRadEngine::CFiber::context");
static_assert(offsetof(::NRadEngine::CFiber, begun) == 48, "offsetof NRadEngine::CFiber::begun");
static_assert(offsetof(::NRadEngine::CFiber, complete) == 52, "offsetof NRadEngine::CFiber::complete");
static_assert(offsetof(::NRadEngine::CFiber, runduration) == 56, "offsetof NRadEngine::CFiber::runduration");
static_assert(offsetof(::NRadEngine::CFiber, synccount) == 60, "offsetof NRadEngine::CFiber::synccount");
static_assert(offsetof(::NRadEngine::CFiber, runtimer) == 64, "offsetof NRadEngine::CFiber::runtimer");
static_assert(sizeof(::NRadEngine::CFiber::SContext) == 32, "sizeof NRadEngine::CFiber::SContext");
static_assert(offsetof(::NRadEngine::CFiber::SContext, allocator) == 0, "offsetof NRadEngine::CFiber::SContext::allocator");
static_assert(offsetof(::NRadEngine::CFiber::SContext, assetctxt) == 8, "offsetof NRadEngine::CFiber::SContext::assetctxt");

inline unsigned int NRadEngine::CFiber::Complete() const { return complete; }
inline unsigned int NRadEngine::CFiber::Started() const { return begun; }
inline void NRadEngine::CFiber::SContext::Init() const {}
