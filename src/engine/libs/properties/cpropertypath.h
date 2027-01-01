#pragma once

#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPropertyList; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CPropertyPath {
public:
    ::NRadEngine::CTable<::NRadEngine::CPair<::NRadEngine::CSymbol64,unsigned __int64> > hierarchy;
    CPropertyPath();
    CPropertyPath(const ::NRadEngine::CPropertyList &, unsigned __int64);
    CPropertyPath(const char *);
    void Push(::NRadEngine::CSymbol64);
    void Push(const char *);
    void Prepend(::NRadEngine::CSymbol64);
    void Prepend(const char *);
    unsigned __int64 GetPropertyIndex(const ::NRadEngine::CPropertyList &) const;
    unsigned __int64 GetPropertyIndexFrom(const ::NRadEngine::CPropertyList &, unsigned __int64) const;
    void GetString(::NRadEngine::CString &) const;
};
}
static_assert(sizeof(::NRadEngine::CPropertyPath) == 56, "sizeof NRadEngine::CPropertyPath");
static_assert(offsetof(::NRadEngine::CPropertyPath, hierarchy) == 0, "offsetof NRadEngine::CPropertyPath::hierarchy");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CPropertyPath::CPropertyPath() {}
