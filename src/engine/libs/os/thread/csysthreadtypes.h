#pragma once

#include <stddef.h>
namespace NRadEngine {
struct TSysThreadSrwLock {
public:
    void *value;
};
}
static_assert(sizeof(::NRadEngine::TSysThreadSrwLock) == 8, "sizeof NRadEngine::TSysThreadSrwLock");
static_assert(offsetof(::NRadEngine::TSysThreadSrwLock, value) == 0, "offsetof NRadEngine::TSysThreadSrwLock::value");
