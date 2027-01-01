#pragma once

#include "engine/libs/audio/csound.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine {
class CStubSound : public ::NRadEngine::CSound {
public:
    float progress;
    unsigned int _pad;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CStubSound::Category_() && type == ::NRadEngine::CStubSound::Identity_())
            return 1;
        return ::NRadEngine::CSound::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = ::NRadEngine::CSound::Category_(); identity = ::NRadEngine::CSound::Identity_(); } else ::NRadEngine::CSound::StaticParentInfo(category, identity, depth - 1); }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CStubSound(const ::NRadEngine::CPresenceTaggedInit &);
    void SimulateEnd();
    void SetSimulatedPlayTime(float);
    virtual unsigned int GetPlayTime(float &t) { t = progress; return 1; }
};
}
static_assert(sizeof(::NRadEngine::CStubSound) == 144, "sizeof NRadEngine::CStubSound");
static_assert(offsetof(::NRadEngine::CStubSound, progress) == 136, "offsetof NRadEngine::CStubSound::progress");
static_assert(offsetof(::NRadEngine::CStubSound, _pad) == 140, "offsetof NRadEngine::CStubSound::_pad");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CStubSound::Category_() { return ::NRadEngine::CSound::Category_(); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CStubSound::Identity_() { return RAD_SYM("CStubSound"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline void NRadEngine::CStubSound::SimulateEnd() { FinishedNotification(); }

namespace NRadEngine {
inline unsigned int CStubSound::IsA(CSymbol64 category, CSymbol64 type) const { return StaticIsA(category, type); }
}
