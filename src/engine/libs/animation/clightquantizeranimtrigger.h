#pragma once

#include "engine/libs/animation/canimtrigger.h"
#include <stddef.h>
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimTriggerInit; }
namespace NRadEngine { class CLightQuantizerAnimTriggerData; }
namespace NRadEngine {
class CLightQuantizerAnimTrigger : public ::NRadEngine::CAnimTrigger {
public:
    ::NRadEngine::CGLightInstance * light;
protected:
    virtual void Enter();
    virtual void Exit();
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
    static const CAnimTriggerInit &DefaultInit() {
        static CAnimTriggerInit init(Category_(), Identity_());
        return init;
    }
    virtual CSymbol64 Type() const { return RAD_SYM("LightQuantizerTrigger"); }
    const ::NRadEngine::CLightQuantizerAnimTriggerData & Data() const;
    CLightQuantizerAnimTrigger(const ::NRadEngine::CAnimTriggerInit &);
    virtual void Initialize(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CLightQuantizerAnimTrigger) == 104, "sizeof NRadEngine::CLightQuantizerAnimTrigger");
static_assert(offsetof(::NRadEngine::CLightQuantizerAnimTrigger, light) == 96, "offsetof NRadEngine::CLightQuantizerAnimTrigger::light");

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CLightQuantizerAnimTrigger::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CLightQuantizerAnimTrigger::Category_() { return ::NRadEngine::CAnimTrigger::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CLightQuantizerAnimTrigger::Identity_() { return ::NRadEngine::CLightQuantizerAnimTriggerData::Type(); }
inline unsigned int NRadEngine::CLightQuantizerAnimTrigger::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CLightQuantizerAnimTrigger::Category_() && a1 == ::NRadEngine::CLightQuantizerAnimTrigger::Identity_()) return 1; return ::NRadEngine::CAnimTrigger::StaticIsA(a0, a1); }
inline void NRadEngine::CLightQuantizerAnimTrigger::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CAnimTrigger::Category_(); a1 = ::NRadEngine::CAnimTrigger::Identity_(); } else ::NRadEngine::CAnimTrigger::StaticParentInfo(a0, a1, a2 - 1); }
