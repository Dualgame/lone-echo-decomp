#pragma once

#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine {
class CSysModule {
public:
    static const unsigned __int64 kInvalidModuleHandle;
    static unsigned __int64 Load(const ::NRadEngine::CFixedStringT<512> &, void *, unsigned int, unsigned int);
    static void Unload(unsigned __int64, unsigned int);
    static char *FindMethod(unsigned __int64, const char *);
    template <class F> static unsigned int FindMethod(F &method, unsigned __int64 module, const char *name) { method = (F)FindMethod(module, name); return method != 0; }
    static unsigned __int64 FindModule(const char *);
    static void GetModuleFile(unsigned __int64, ::NRadEngine::CFixedStringT<512> &);
    static void GetModuleDirectory(unsigned __int64, ::NRadEngine::CFixedStringT<512> &);
    static void GetModuleName(unsigned __int64, ::NRadEngine::CFixedStringT<512> &);
    static void SetCurrentModuleHandle(unsigned __int64);
    static unsigned __int64 CurrentModuleHandle();
};
}
static_assert(sizeof(::NRadEngine::CSysModule) == 1, "sizeof NRadEngine::CSysModule");
namespace NRadEngine {
class CRadPluginMainName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginMainName) == 1, "sizeof NRadEngine::CRadPluginMainName");
namespace NRadEngine {
class CRadPluginShutdownName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginShutdownName) == 1, "sizeof NRadEngine::CRadPluginShutdownName");

namespace NRadEngine {
inline const char *CRadPluginMainName::Ascii() { return "RadPluginMain"; }
inline const char *CRadPluginShutdownName::Ascii() { return "RadPluginShutdown"; }
}
