#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/clinearramp.h"
#include <stddef.h>
namespace NRadEngine { class CLinearBlend; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAnimationCS; }
namespace NRadEngine { template <class T0> class CLinearRamp; }
namespace NRadEngine {
class CCharacterBlender {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CLinearBlend * blender;
    float val;
    ::NRadEngine::CLinearRamp<float> ramp;
    unsigned int manual;
    int disabledcnt;
    CCharacterBlender();
    void Initialize(::NRadEngine::CSymbol64, ::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void CleanUp(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void Reset(::NRadEngine::CLocalComponentHandle<::NRadEngine::CAnimationCS> &);
    void Update(float);
    void StartBlend(float, float);
    unsigned int IsBlending() const;
    unsigned int Manual() const;
    unsigned int Disabled() const;
    float BlendValue() const;
    const ::NRadEngine::CLinearBlend & Blender() const;
    ::NRadEngine::CLinearBlend & Blender();
    const ::NRadEngine::CLinearRamp<float> & Ramp() const;
    ::NRadEngine::CLinearRamp<float> & Ramp();
    void SetBlendValue(float);
    void SetManual(unsigned int);
    void SetDisabled(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CCharacterBlender) == 40, "sizeof NRadEngine::CCharacterBlender");
static_assert(offsetof(::NRadEngine::CCharacterBlender, name) == 0, "offsetof NRadEngine::CCharacterBlender::name");
static_assert(offsetof(::NRadEngine::CCharacterBlender, blender) == 8, "offsetof NRadEngine::CCharacterBlender::blender");
static_assert(offsetof(::NRadEngine::CCharacterBlender, val) == 16, "offsetof NRadEngine::CCharacterBlender::val");
static_assert(offsetof(::NRadEngine::CCharacterBlender, ramp) == 20, "offsetof NRadEngine::CCharacterBlender::ramp");
static_assert(offsetof(::NRadEngine::CCharacterBlender, manual) == 32, "offsetof NRadEngine::CCharacterBlender::manual");
static_assert(offsetof(::NRadEngine::CCharacterBlender, disabledcnt) == 36, "offsetof NRadEngine::CCharacterBlender::disabledcnt");

namespace NRadEngine {
inline CLinearBlend &CCharacterBlender::Blender() { return *blender; }
inline const CLinearBlend &CCharacterBlender::Blender() const { return *blender; }
}

namespace NRadEngine {
inline unsigned int CCharacterBlender::Disabled() const { return disabledcnt > 0; }
inline void CCharacterBlender::SetManual(unsigned int m) {
    if (manual && !m && !Disabled())
        ramp.Reset(val);
    manual = m;
}
}

inline float NRadEngine::CCharacterBlender::BlendValue() const { return val; }
inline unsigned int NRadEngine::CCharacterBlender::Manual() const { return manual; }
inline ::NRadEngine::CLinearRamp<float> & NRadEngine::CCharacterBlender::Ramp() { return ramp; }
