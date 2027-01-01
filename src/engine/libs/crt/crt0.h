#pragma once

namespace NRadEngine {
enum EMemoryConstructorType : int { eElephantConstructor = 0, eMemoryMTConstructor = 1 };
}
namespace NRadEngine {
class CRT0 {
public:
    static void InitPlatform();
    static void Init();
    static void Exit(__int64);
};
}
static_assert(sizeof(::NRadEngine::CRT0) == 1, "sizeof NRadEngine::CRT0");
