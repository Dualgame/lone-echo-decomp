#pragma once

#include <stddef.h>
namespace NRadEngine {
struct SGShadowKey {
public:
    unsigned int key;
    unsigned int _pad0;
    SGShadowKey();
    unsigned int IsDirectional() const;
    unsigned int IsLight() const;
    unsigned int GetDirectionalIndex() const;
    unsigned int GetLightIndex() const;
    void SetDirectionalIndex();
    void SetLightIndex(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SGShadowKey) == 8, "sizeof NRadEngine::SGShadowKey");
static_assert(offsetof(::NRadEngine::SGShadowKey, key) == 0, "offsetof NRadEngine::SGShadowKey::key");
static_assert(offsetof(::NRadEngine::SGShadowKey, _pad0) == 4, "offsetof NRadEngine::SGShadowKey::_pad0");
