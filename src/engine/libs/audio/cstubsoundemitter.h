#pragma once

#include "engine/libs/audio/csoundemitter.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine {
class CStubSoundEmitter : public ::NRadEngine::CSoundEmitter {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundEmitter::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) {
        if (!depth) {
            category = ::NRadEngine::CSoundEmitter::Category_();
            identity = ::NRadEngine::CSoundEmitter::Identity_();
        } else
            ::NRadEngine::CSoundEmitter::StaticParentInfo(category, identity, depth - 1);
    }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CStubSoundEmitter(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CStubSoundEmitter();
    virtual void OnSimulationAfter(float);
};
}
static_assert(sizeof(::NRadEngine::CStubSoundEmitter) == 504, "sizeof NRadEngine::CStubSoundEmitter");

namespace NRadEngine {
inline CStubSoundEmitter::~CStubSoundEmitter() {}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CStubSoundEmitter::Category_() { return ::NRadEngine::CSoundEmitter::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CStubSoundEmitter::Identity_() { return RAD_SYM("CStubSoundEmitter"); }

namespace NRadEngine {
inline unsigned int CStubSoundEmitter::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
}
