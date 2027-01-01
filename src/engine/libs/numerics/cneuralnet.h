#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine {
class CNeuralNet {
public:
    ::NRadEngine::CAllocator * allocator;
    unsigned __int64 numinputs;
    unsigned __int64 numhiddenlayers;
    unsigned __int64 *numhiddennodes;
    float ** * weights;
    float ** biases;
    float *logitweights;
    float logitbias;
    ::NRadEngine::SPad<4> pad_;
    CNeuralNet();
    ~CNeuralNet();
    void SetAllocator(::NRadEngine::CAllocator &);
    void Initialize(unsigned __int64, unsigned __int64, const unsigned __int64 *, const float *);
    void Shutdown();
    float Evaluate(const float *) const;
};
}
static_assert(sizeof(::NRadEngine::CNeuralNet) == 64, "sizeof NRadEngine::CNeuralNet");
static_assert(offsetof(::NRadEngine::CNeuralNet, allocator) == 0, "offsetof NRadEngine::CNeuralNet::allocator");
static_assert(offsetof(::NRadEngine::CNeuralNet, numinputs) == 8, "offsetof NRadEngine::CNeuralNet::numinputs");
static_assert(offsetof(::NRadEngine::CNeuralNet, numhiddenlayers) == 16, "offsetof NRadEngine::CNeuralNet::numhiddenlayers");
static_assert(offsetof(::NRadEngine::CNeuralNet, numhiddennodes) == 24, "offsetof NRadEngine::CNeuralNet::numhiddennodes");
static_assert(offsetof(::NRadEngine::CNeuralNet, weights) == 32, "offsetof NRadEngine::CNeuralNet::weights");
static_assert(offsetof(::NRadEngine::CNeuralNet, biases) == 40, "offsetof NRadEngine::CNeuralNet::biases");
static_assert(offsetof(::NRadEngine::CNeuralNet, logitweights) == 48, "offsetof NRadEngine::CNeuralNet::logitweights");
static_assert(offsetof(::NRadEngine::CNeuralNet, logitbias) == 56, "offsetof NRadEngine::CNeuralNet::logitbias");
static_assert(offsetof(::NRadEngine::CNeuralNet, pad_) == 60, "offsetof NRadEngine::CNeuralNet::pad_");

inline void NRadEngine::CNeuralNet::SetAllocator(CAllocator &a) { allocator = &a; }
