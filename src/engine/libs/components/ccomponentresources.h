#pragma once

namespace NRadEngine { class CComponentResourceLoadCallbacks; }
namespace NRadEngine {
class CComponentResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
    static int InstallLoadCallbacks(::NRadEngine::CComponentResourceLoadCallbacks &);
};
}
static_assert(sizeof(::NRadEngine::CComponentResources) == 1, "sizeof NRadEngine::CComponentResources");
