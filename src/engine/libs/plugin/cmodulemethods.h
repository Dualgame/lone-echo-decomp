#pragma once

namespace NRadEngine {
class CRadPluginSetPresenceFactoryName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetPresenceFactoryName) == 1, "sizeof NRadEngine::CRadPluginSetPresenceFactoryName");
namespace NRadEngine {
class CRadPluginSetFileTypesName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetFileTypesName) == 1, "sizeof NRadEngine::CRadPluginSetFileTypesName");
namespace NRadEngine {
class CRadPluginSetEnvironmentName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetEnvironmentName) == 1, "sizeof NRadEngine::CRadPluginSetEnvironmentName");
namespace NRadEngine {
class CRadPluginSetAllocatorName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetAllocatorName) == 1, "sizeof NRadEngine::CRadPluginSetAllocatorName");
namespace NRadEngine {
class CRadPluginSetEnvironmentMethodsName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetEnvironmentMethodsName) == 1, "sizeof NRadEngine::CRadPluginSetEnvironmentMethodsName");
namespace NRadEngine {
class CRadPluginSetSymbolDebugMethodsMethodName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginSetSymbolDebugMethodsMethodName) == 1, "sizeof NRadEngine::CRadPluginSetSymbolDebugMethodsMethodName");
namespace NRadEngine {
class CRadPluginInitMemoryStaticsName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginInitMemoryStaticsName) == 1, "sizeof NRadEngine::CRadPluginInitMemoryStaticsName");
namespace NRadEngine {
class CRadPluginInitNonMemoryStaticsName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginInitNonMemoryStaticsName) == 1, "sizeof NRadEngine::CRadPluginInitNonMemoryStaticsName");
namespace NRadEngine {
class CRadPluginInitName {
public:
    static const char * Ascii();
};
}
static_assert(sizeof(::NRadEngine::CRadPluginInitName) == 1, "sizeof NRadEngine::CRadPluginInitName");
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/os/csysmodule.h"
namespace NRadEngine {
template <class F, class NameT> class CModuleMethod {
public:
    F method;
    CModuleMethod(unsigned __int64 module) : method((F)CSysModule::FindMethod(module, NameT::Ascii())) {}
    ~CModuleMethod() {}
    unsigned int Valid() { return method != 0; }
    int operator()() {
        if (!method)
            return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\os/csysmodule.h", 83, RAD_SYM("CModuleMethod: error calling method")));
        return method();
    }
    template <class A> int operator()(A a) {
        if (!method)
            return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\os/csysmodule.h", 87, RAD_SYM("CModuleMethod: error calling method")));
        return method(a);
    }
    template <class A, class B> int operator()(A a, B b) {
        if (!method)
            return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\os/csysmodule.h", 91, RAD_SYM("CModuleMethod: error calling method")));
        return method(a, b);
    }
    template <class A, class B, class C, class D> int operator()(A a, B b, C c, D d) {
        if (!method)
            return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\os/csysmodule.h", 99, RAD_SYM("CModuleMethod: error calling method")));
        return method(a, b, c, d);
    }
};
}

namespace NRadEngine {
inline const char *CRadPluginSetPresenceFactoryName::Ascii() { return "RadPluginSetPresenceFactory"; }
inline const char *CRadPluginSetFileTypesName::Ascii() { return "RadPluginSetFileTypes"; }
inline const char *CRadPluginSetEnvironmentName::Ascii() { return "RadPluginSetEnvironment"; }
inline const char *CRadPluginSetAllocatorName::Ascii() { return "RadPluginSetAllocator"; }
inline const char *CRadPluginSetEnvironmentMethodsName::Ascii() { return "RadPluginSetEnvironmentMethods"; }
inline const char *CRadPluginSetSymbolDebugMethodsMethodName::Ascii() { return "RadPluginSetSymbolDebugMethodsMethod"; }
inline const char *CRadPluginInitName::Ascii() { return "RadPluginInit"; }
}
