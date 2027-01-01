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
class CSoundListener : public ::NRadEngine::CSoundObject {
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
    CSoundListener(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundListener();
    virtual void Initialize();
    virtual void Shutdown();
    virtual unsigned int GetIndex() { return (unsigned int)-1; }
    virtual ::NRadEngine::SUpdateIdx AddToUpdateList();
    virtual void OnSimulationAfter(float);
    void SetListenerPosition(const ::NRadEngine::C3Vector &);
    void ClearListenerPositionOverride();
    virtual const ::NRadEngine::C3Vector & GetPosition() const;
};
}
static_assert(sizeof(::NRadEngine::CSoundListener) == 224, "sizeof NRadEngine::CSoundListener");
static_assert(offsetof(::NRadEngine::CSoundListener, pos) == 208, "offsetof NRadEngine::CSoundListener::pos");
static_assert(offsetof(::NRadEngine::CSoundListener, pad) == 220, "offsetof NRadEngine::CSoundListener::pad");

namespace NRadEngine {
inline CSymbol64 CSoundListener::Category_() { return CSoundObject::Category_(); }
inline CSymbol64 CSoundListener::Identity_() { return RAD_SYM("CSoundListener"); }
}

namespace NRadEngine {
inline void CSoundListener::ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
inline unsigned int CSoundListener::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline const C3Vector &CSoundListener::GetPosition() const {
    if (flags.True(4))
        return pos;
    return CSoundObject::GetPosition();
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CSoundListener::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundObject::Category_(); a1 = ::NRadEngine::CSoundObject::Identity_(); } else ::NRadEngine::CSoundObject::StaticParentInfo(a0, a1, a2 - 1); }
