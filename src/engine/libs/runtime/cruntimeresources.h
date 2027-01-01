#pragma once

namespace NRadEngine {
class CRuntimeResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CRuntimeResources) == 1, "sizeof NRadEngine::CRuntimeResources");
