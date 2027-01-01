#pragma once

#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine {
class CPhInternalConstraints : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    float k;
    unsigned int pad0_;
    ::NRadEngine::CPhBody * b;
protected:
    void UpdateTransientData() const;
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhInternalConstraints(::NRadEngine::CSymbol64);
    void Destruct_();
    void Setup(const ::NRadEngine::CPhTarget &);
    ::NRadEngine::CPhTarget Body() const;
    float Strength() const;
    void SetStrength(float);
    void Revert();
    void Freeze();
};
}
static_assert(sizeof(::NRadEngine::CPhInternalConstraints) == 72, "sizeof NRadEngine::CPhInternalConstraints");
static_assert(offsetof(::NRadEngine::CPhInternalConstraints, k) == 56, "offsetof NRadEngine::CPhInternalConstraints::k");
static_assert(offsetof(::NRadEngine::CPhInternalConstraints, pad0_) == 60, "offsetof NRadEngine::CPhInternalConstraints::pad0_");
static_assert(offsetof(::NRadEngine::CPhInternalConstraints, b) == 64, "offsetof NRadEngine::CPhInternalConstraints::b");

#include "numerics/cmath.h"
namespace NRadEngine {
inline void CPhInternalConstraints::SetStrength(float v) { k = CMath::Saturate(v); }
}

namespace NRadEngine {
inline CPhTarget CPhInternalConstraints::Body() const { return Controller(); }
}
