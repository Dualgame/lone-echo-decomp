#pragma once

namespace NRadEngine {
class CPhysicsResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CPhysicsResources) == 1, "sizeof NRadEngine::CPhysicsResources");
