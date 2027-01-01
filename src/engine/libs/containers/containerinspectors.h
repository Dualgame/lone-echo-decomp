#pragma once

#include "engine/libs/containers/cmemparms.h"
#include <stddef.h>
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { template <class T> class CTable; }
namespace NRadEngine { template <class T> class CTableXT; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CContainerInspector {
public:
};
}
static_assert(sizeof(::NRadEngine::CContainerInspector) == 1, "sizeof NRadEngine::CContainerInspector");
namespace NRadEngine {
class CContainerAppendInspector : public ::NRadEngine::CContainerInspector {
public:
    char *self;
    const char * other;
protected:
    CContainerAppendInspector(char *, const char *);
public:
    int Inspect(::NRadEngine::CBitMap &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CContainerAppendInspector) == 16, "sizeof NRadEngine::CContainerAppendInspector");
static_assert(offsetof(::NRadEngine::CContainerAppendInspector, self) == 0, "offsetof NRadEngine::CContainerAppendInspector::self");
static_assert(offsetof(::NRadEngine::CContainerAppendInspector, other) == 8, "offsetof NRadEngine::CContainerAppendInspector::other");
namespace NRadEngine {
class CContainerSetupInspector : public ::NRadEngine::CContainerInspector {
public:
    const ::NRadEngine::CMemParmsT<unsigned __int64> mp;
    CContainerSetupInspector(const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    int Inspect(::NRadEngine::CBitMap &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(T &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTable<T> &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTableXT<T> &, ::NRadEngine::CSymbol64);
protected:
    template <class T> int InspectContainer(T &);
    template <class T> int InspectContainer(::NRadEngine::CTableXT<T> &);
};
}
static_assert(sizeof(::NRadEngine::CContainerSetupInspector) == 24, "sizeof NRadEngine::CContainerSetupInspector");
static_assert(offsetof(::NRadEngine::CContainerSetupInspector, mp) == 0, "offsetof NRadEngine::CContainerSetupInspector::mp");
namespace NRadEngine {
class CContainerResetInspector : public ::NRadEngine::CContainerInspector {
public:
    CContainerResetInspector();
    int Inspect(::NRadEngine::CBitMap &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(T &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTable<T> &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTableXT<T> &, ::NRadEngine::CSymbol64);
protected:
    template <class T> int InspectContainer(T &);
};
}
static_assert(sizeof(::NRadEngine::CContainerResetInspector) == 1, "sizeof NRadEngine::CContainerResetInspector");
namespace NRadEngine {
class CContainerDetachInspector : public ::NRadEngine::CContainerInspector {
public:
    CContainerDetachInspector();
    int Inspect(::NRadEngine::CBitMap &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(T &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTable<T> &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTableXT<T> &, ::NRadEngine::CSymbol64);
protected:
    template <class T> int InspectContainer(T &);
};
}
static_assert(sizeof(::NRadEngine::CContainerDetachInspector) == 1, "sizeof NRadEngine::CContainerDetachInspector");
namespace NRadEngine {
class CContainerOptimizeInspector : public ::NRadEngine::CContainerInspector {
public:
    CContainerOptimizeInspector();
    int Inspect(::NRadEngine::CBitMap &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CContainerOptimizeInspector) == 1, "sizeof NRadEngine::CContainerOptimizeInspector");

namespace NRadEngine {
inline CContainerResetInspector::CContainerResetInspector() {}
}
namespace NRadEngine {
inline CContainerDetachInspector::CContainerDetachInspector() {}
}

#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline CContainerSetupInspector::CContainerSetupInspector(const CMemParmsT<unsigned __int64> &parms) : mp(parms) {}

template <class T> int CContainerSetupInspector::InspectContainer(T &container) {
    container.Setup(mp);
    return 0;
}
template <class T> int CContainerSetupInspector::InspectContainer(CTableXT<T> &container) {
    container.Setup(mp, 0);
    return 0;
}
inline int CContainerSetupInspector::Inspect(CBitMap &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerSetupInspector::Inspect(T &, CSymbol64) { return 0; }
template <class T> int CContainerSetupInspector::Inspect(CTable<T> &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerSetupInspector::Inspect(CTableXT<T> &value, CSymbol64) { return InspectContainer(value); }

template <class T> int CContainerResetInspector::InspectContainer(T &container) {
    container.Reset();
    return 0;
}
inline int CContainerResetInspector::Inspect(CBitMap &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerResetInspector::Inspect(T &, CSymbol64) { return 0; }
template <class T> int CContainerResetInspector::Inspect(CTable<T> &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerResetInspector::Inspect(CTableXT<T> &value, CSymbol64) { return InspectContainer(value); }

template <class T> int CContainerDetachInspector::InspectContainer(T &container) {
    container.Detach();
    return 0;
}
inline int CContainerDetachInspector::Inspect(CBitMap &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerDetachInspector::Inspect(T &, CSymbol64) { return 0; }
template <class T> int CContainerDetachInspector::Inspect(CTable<T> &value, CSymbol64) { return InspectContainer(value); }
template <class T> int CContainerDetachInspector::Inspect(CTableXT<T> &value, CSymbol64) { return InspectContainer(value); }
}
