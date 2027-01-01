#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/essentials/celephantallocator.h"
#include <stddef.h>
struct AkInitSettings;
struct AkPlatformInitSettings;
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CWWiseSoundBankResource; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
class CWwiseEngine {
public:
    ::NRadEngine::CElephantAllocator allocator;
    unsigned int nextgameobjectid;
    ::NRadEngine::CFlagsT<unsigned int,1> activelisteners;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int languageid;
    volatile __int64 asyncloadcount;
    volatile __int64 asyncunloadcount;
protected:
    int InitMemory();
    int ShutdownMemory();
    int InitStreaming();
    int ShutdownStreaming();
public:
    static const unsigned int kMaxListeners;
    static const unsigned int kMax3DListeners;
    static const unsigned int k2DListenerIndex;
    static const unsigned int k2DListenerMask;
    CWwiseEngine();
    ~CWwiseEngine();
    int Initialize(::NRadEngine::CFlagsT<unsigned int,1>);
    int Shutdown();
    int ApplySettings(::AkInitSettings &, ::AkPlatformInitSettings &);
    int ApplyPlatformSettings(::AkPlatformInitSettings &);
    unsigned int NextGameObjectId();
    unsigned int GrabListenerIndex();
    void ReleaseListenerIndex(unsigned int);
    unsigned int ActiveListenerMask() const;
    static unsigned int ComputeSoundHash(const char *);
    int RegisterPlugins();
    int LoadOculusSpatializerPlugin();
    ::NRadEngine::CAllocator & Allocator();
    void SetLanguage(unsigned int);
    __int64 AsyncUnloadCount() const;
    int LoadBank(::NRadEngine::CWWiseSoundBankResource &, ::NRadEngine::CMemBlockA<16> *);
    int UnloadBank(::NRadEngine::CWWiseSoundBankResource &, ::NRadEngine::CMemBlockA<16> *);
    int PostSoundEvent(::NRadEngine::CSoundSymbol, unsigned int, ::NRadEngine::CFlagsT<unsigned int,1>, void (*)(int, void *), void *, unsigned int, unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CWwiseEngine) == 136, "sizeof NRadEngine::CWwiseEngine");
static_assert(offsetof(::NRadEngine::CWwiseEngine, allocator) == 0, "offsetof NRadEngine::CWwiseEngine::allocator");
static_assert(offsetof(::NRadEngine::CWwiseEngine, nextgameobjectid) == 104, "offsetof NRadEngine::CWwiseEngine::nextgameobjectid");
static_assert(offsetof(::NRadEngine::CWwiseEngine, activelisteners) == 108, "offsetof NRadEngine::CWwiseEngine::activelisteners");
static_assert(offsetof(::NRadEngine::CWwiseEngine, flags) == 112, "offsetof NRadEngine::CWwiseEngine::flags");
static_assert(offsetof(::NRadEngine::CWwiseEngine, languageid) == 116, "offsetof NRadEngine::CWwiseEngine::languageid");
static_assert(offsetof(::NRadEngine::CWwiseEngine, asyncloadcount) == 120, "offsetof NRadEngine::CWwiseEngine::asyncloadcount");
static_assert(offsetof(::NRadEngine::CWwiseEngine, asyncunloadcount) == 128, "offsetof NRadEngine::CWwiseEngine::asyncunloadcount");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
__declspec(selectany) const unsigned int CWwiseEngine::kMax3DListeners = 7;
__declspec(selectany) const unsigned int CWwiseEngine::k2DListenerMask = 0x80;
inline unsigned int CWwiseEngine::NextGameObjectId() { RAD_ASSERT(nextgameobjectid < 0xffffffffu); return nextgameobjectid++; }
inline void CWwiseEngine::ReleaseListenerIndex(unsigned int index) {
    if (index < kMax3DListeners)
        activelisteners.Clear(1 << index);
}
inline __int64 CWwiseEngine::AsyncUnloadCount() const { return asyncunloadcount; }
inline CAllocator &CWwiseEngine::Allocator() { return allocator; }
}
