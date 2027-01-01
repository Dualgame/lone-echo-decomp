#pragma once

#include "engine/libs/animation/cblender.h"
#include "engine/libs/numerics/ctransf.h"
#include <stddef.h>
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine {
class CBlenderTransfQ : public ::NRadEngine::CBlender {
public:
    ::NRadEngine::CTransfQ data;
    virtual ~CBlenderTransfQ() {}
    virtual void AdvanceUTime(__int64);
    virtual float Evaluate() const { return 0.0f; }
    virtual void Evaluate(CTransfQ& q) const { q = data; }
    virtual void Set(const CTransfQ& q) { data = q; }
    const ::NRadEngine::CTransfQ & TransfQ() const;
    ::NRadEngine::CTransfQ & TransfQ();
};
}
static_assert(sizeof(::NRadEngine::CBlenderTransfQ) == 40, "sizeof NRadEngine::CBlenderTransfQ");
static_assert(offsetof(::NRadEngine::CBlenderTransfQ, data) == 8, "offsetof NRadEngine::CBlenderTransfQ::data");
namespace NRadEngine {
}

namespace NRadEngine {
inline const CTransfQ &CBlenderTransfQ::TransfQ() const { return data; }
inline CTransfQ &CBlenderTransfQ::TransfQ() { return data; }
}

namespace NRadEngine {
inline void CBlenderTransfQ::AdvanceUTime(__int64) {}
}

namespace NRadEngine {
}
