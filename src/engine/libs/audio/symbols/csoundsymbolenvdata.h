#pragma once

#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CSoundSymbolEnvirnoment {
public:
    unsigned int (* computecb)(const char *);
    const char * (* resolvecb)(unsigned int);
    static ::NRadEngine::CSymbol64 ID();
    CSoundSymbolEnvirnoment();
    void SetComputeCB(unsigned int (*)(const char *));
    void SetResolveCB(const char * (*)(unsigned int));
    unsigned int Compute(const char *);
    const char * Resolve(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CSoundSymbolEnvirnoment) == 16, "sizeof NRadEngine::CSoundSymbolEnvirnoment");
static_assert(offsetof(::NRadEngine::CSoundSymbolEnvirnoment, computecb) == 0, "offsetof NRadEngine::CSoundSymbolEnvirnoment::computecb");
static_assert(offsetof(::NRadEngine::CSoundSymbolEnvirnoment, resolvecb) == 8, "offsetof NRadEngine::CSoundSymbolEnvirnoment::resolvecb");

inline void NRadEngine::CSoundSymbolEnvirnoment::SetComputeCB(unsigned int (*callback)(const char *)) { computecb = callback; }

namespace NRadEngine {
inline unsigned int CSoundSymbolEnvirnoment::Compute(const char *str) { return computecb ? computecb(str) : 1; }
inline const char *CSoundSymbolEnvirnoment::Resolve(unsigned int value) { return resolvecb ? resolvecb(value) : nullptr; }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundSymbolEnvirnoment::ID() { return RAD_SYM("CSoundSymbolEnvirnoment"); }
