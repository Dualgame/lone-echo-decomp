#pragma once

namespace NRadEngine {
class CUI2Resources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CUI2Resources) == 1, "sizeof NRadEngine::CUI2Resources");
