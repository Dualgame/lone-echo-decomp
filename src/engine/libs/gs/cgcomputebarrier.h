#pragma once

#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine {
template <class T0> class CGComputeBarrierT {
public:
    T0 &context;
    const SGBufferOutput *buffers;
    const SGTextureOutput *textures;
    unsigned int numbuffers;
    unsigned int numtextures;
    CGComputeBarrierT(T0 &context_, const SGBufferOutput &buffer)
        : context(context_), buffers(&buffer), textures(NULL), numbuffers(1), numtextures(0) {
        CGRawInterface::BeginComputeTarget(context, buffer);
    }
    CGComputeBarrierT(T0 &context_, const SGTextureOutput &texture)
        : context(context_), buffers(NULL), textures(&texture), numbuffers(0), numtextures(1) {
        CGRawInterface::BeginComputeTarget(context, texture);
    }
    CGComputeBarrierT(T0 &context_, const SGBufferOutput *buffers_, unsigned int numbuffers_, const SGTextureOutput *textures_ = NULL,
                      unsigned int numtextures_ = 0)
        : context(context_), buffers(buffers_), textures(textures_), numbuffers(numbuffers_), numtextures(numtextures_) {
        CGRawInterface::BeginComputeTargets(context, buffers, numbuffers, textures, numtextures);
    }
    ~CGComputeBarrierT() { CGRawInterface::EndComputeTargets(context, buffers, numbuffers, textures, numtextures); }
    void SyncBetweenComputeAndCompute() {
        CGRawInterface::SyncBetweenComputeAndCompute(context, buffers, numbuffers, textures, numtextures);
    }
};
}
static_assert(sizeof(::NRadEngine::CGComputeBarrierT<::NRadEngine::CGSComputeContext>) == 32, "sizeof NRadEngine::CGComputeBarrierT<CGSComputeContext>");
static_assert(sizeof(::NRadEngine::CGComputeBarrierT<::NRadEngine::SGThreadContext>) == 32, "sizeof NRadEngine::CGComputeBarrierT<SGThreadContext>");
