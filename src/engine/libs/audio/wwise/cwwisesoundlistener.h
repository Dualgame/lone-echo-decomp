#pragma once

#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CEvent; }
namespace NRadEngine { class CEventParms; }
namespace NRadEngine {
class CWwiseSoundListener : public ::NRadEngine::CSoundListener {
public:
    unsigned int index;
    unsigned int framestointerpolate;
    ::NRadEngine::CTransfQ previoustransform;
    ::NRadEngine::CSpring<::NRadEngine::C3Vector> positionspring;
    ::NRadEngine::CSpringQ orientationspring;
    ::NRadEngine::SPad<4> pad;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundListener::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) {
        if (!depth) {
            category = ::NRadEngine::CSoundListener::Category_();
            identity = ::NRadEngine::CSoundListener::Identity_();
        } else
            ::NRadEngine::CSoundListener::StaticParentInfo(category, identity, depth - 1);
    }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CWwiseSoundListener(const ::NRadEngine::CPresenceTaggedInit &);
    virtual void Initialize();
    virtual void Shutdown();
    virtual void Event(const ::NRadEngine::CEvent &, const ::NRadEngine::CEventParms &, ::NRadEngine::CSymbol64);
    virtual void OnSimulationAfter(float);
    void InitializeAs2D();
    void RemoveSpatialization();
    virtual unsigned int GetIndex() { return index; }
};
}
static_assert(sizeof(::NRadEngine::CWwiseSoundListener) == 360, "sizeof NRadEngine::CWwiseSoundListener");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, index) == 224, "offsetof NRadEngine::CWwiseSoundListener::index");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, framestointerpolate) == 228, "offsetof NRadEngine::CWwiseSoundListener::framestointerpolate");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, previoustransform) == 232, "offsetof NRadEngine::CWwiseSoundListener::previoustransform");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, positionspring) == 264, "offsetof NRadEngine::CWwiseSoundListener::positionspring");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, orientationspring) == 304, "offsetof NRadEngine::CWwiseSoundListener::orientationspring");
static_assert(offsetof(::NRadEngine::CWwiseSoundListener, pad) == 356, "offsetof NRadEngine::CWwiseSoundListener::pad");

namespace NRadEngine {
inline unsigned int CWwiseSoundListener::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundListener::Category_() { return ::NRadEngine::CSoundListener::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundListener::Identity_() { return RAD_SYM("CWwiseSoundListener"); }
