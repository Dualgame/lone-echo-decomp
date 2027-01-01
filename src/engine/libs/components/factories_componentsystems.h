#pragma once

namespace NRadEngine {
class CComponentSystems {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CComponentSystems) == 1, "sizeof NRadEngine::CComponentSystems");
