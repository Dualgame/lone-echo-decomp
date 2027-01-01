#pragma once

namespace NRadEngine {
class Ci18nResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::Ci18nResources) == 1, "sizeof NRadEngine::Ci18nResources");
