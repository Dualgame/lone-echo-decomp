#pragma once

#include "engine/libs/audio/csoundobject.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SUpdateIdx; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CSoundListenerLocator : public ::NRadEngine::CSoundObject {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::SPad<4> pad;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundObject::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSoundListenerLocator(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundListenerLocator();
    virtual void Initialize();
    virtual void Shutdown();
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    void OnSimulationAfter(float);
    void SetListenerPosition(const ::NRadEngine::C3Vector &);
    void ClearListenerPositionOverride();
    virtual const C3Vector &GetPosition() const {
        if (flags.True(4))
            return pos;
        return CSoundObject::GetPosition();
    }
};
}
static_assert(sizeof(::NRadEngine::CSoundListenerLocator) == 224, "sizeof NRadEngine::CSoundListenerLocator");
static_assert(offsetof(::NRadEngine::CSoundListenerLocator, pos) == 208, "offsetof NRadEngine::CSoundListenerLocator::pos");
static_assert(offsetof(::NRadEngine::CSoundListenerLocator, pad) == 220, "offsetof NRadEngine::CSoundListenerLocator::pad");

namespace NRadEngine {
inline CSymbol64 CSoundListenerLocator::Category_() { return CSoundObject::Category_(); }
inline CSymbol64 CSoundListenerLocator::Identity_() { return RAD_SYM("CSoundListenerLocator"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CSoundListenerLocator::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline unsigned int CSoundListenerLocator::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CSoundListenerLocator::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundObject::Category_(); a1 = ::NRadEngine::CSoundObject::Identity_(); } else ::NRadEngine::CSoundObject::StaticParentInfo(a0, a1, a2 - 1); }
