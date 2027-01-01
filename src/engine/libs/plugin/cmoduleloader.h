#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine {
class CModuleLoader {
public:
    static void InitMemoryStatics(unsigned __int64);
    static void InitNonMemoryStatics(unsigned __int64);
    static unsigned __int64 Load(::NRadEngine::CFixedStringT<512>, const void *);
    static unsigned __int64 LoadExplicit(::NRadEngine::CFixedStringT<512>, const void *);
    static unsigned __int64 EnsureLoaded(::NRadEngine::CFixedStringT<512>);
    static void Unload(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CModuleLoader) == 1, "sizeof NRadEngine::CModuleLoader");
namespace NRadEngine {
class CScopedModuleLoader {
public:
    unsigned __int64 *lib;
    CScopedModuleLoader(const ::NRadEngine::CFixedStringT<512> &, unsigned __int64 &);
    CScopedModuleLoader();
    ~CScopedModuleLoader();
    void Load(const ::NRadEngine::CFixedStringT<512> &, unsigned __int64 &);
    void Unload();
};
}
static_assert(sizeof(::NRadEngine::CScopedModuleLoader) == 8, "sizeof NRadEngine::CScopedModuleLoader");
static_assert(offsetof(::NRadEngine::CScopedModuleLoader, lib) == 0, "offsetof NRadEngine::CScopedModuleLoader::lib");
