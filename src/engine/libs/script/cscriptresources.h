#pragma once

namespace NRadEngine {
class CScriptResources {
public:
    static void InstallFactories();
    static void UninstallFactories();
};
}
static_assert(sizeof(::NRadEngine::CScriptResources) == 1, "sizeof NRadEngine::CScriptResources");
