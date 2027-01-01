#pragma once

namespace NRadEngine {
class CGameResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CGameResources) == 1, "sizeof NRadEngine::CGameResources");
