#pragma once

namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CBlender {
public:
    virtual ~CBlender() {
    }
    virtual void AdvanceUTime(__int64) = 0;
    virtual float Evaluate() const = 0;
    virtual void Evaluate(::NRadEngine::CTransfQ &) const;
    virtual void Set(const ::NRadEngine::CTransfQ &);
    virtual const float * RealWatch() const;
};
}
static_assert(sizeof(::NRadEngine::CBlender) == 8, "sizeof NRadEngine::CBlender");
namespace NRadEngine {
}

namespace NRadEngine {
inline const float *CBlender::RealWatch() const { return nullptr; }
inline void CBlender::Evaluate(::NRadEngine::CTransfQ &) const {}
inline void CBlender::Set(const ::NRadEngine::CTransfQ &) {}
}
