#pragma once

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CGuiInspector; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CImVector; }
namespace NRadEngine {
class CScopedGuiHeader {
public:
    ::NRadEngine::CGuiInspector & inspector;
    unsigned int valid;
    unsigned int pushed;
    CScopedGuiHeader(::NRadEngine::CGuiInspector &, const char *);
    ~CScopedGuiHeader();
    unsigned int Valid() const;
    operator bool() const;
};
}
static_assert(sizeof(::NRadEngine::CScopedGuiHeader) == 16, "sizeof NRadEngine::CScopedGuiHeader");
static_assert(offsetof(::NRadEngine::CScopedGuiHeader, valid) == 8, "offsetof NRadEngine::CScopedGuiHeader::valid");
static_assert(offsetof(::NRadEngine::CScopedGuiHeader, pushed) == 12, "offsetof NRadEngine::CScopedGuiHeader::pushed");
namespace NRadEngine {
class CGuiInspector {
public:
    bool changed;
    ::NRadEngine::SPad<7> pad;
    CGuiInspector();
    ~CGuiInspector();
    unsigned int PushContext(const char *, unsigned int &);
    void PopContext();
    int Inspect(__int64 &, const char *);
    int Inspect(unsigned __int64 &, const char *);
    int Inspect(int &, const char *);
    int Inspect(unsigned int &, const char *);
    int Inspect(short &, const char *);
    int Inspect(unsigned short &, const char *);
    int Inspect(char &, const char *);
    int Inspect(unsigned char &, const char *);
    int Inspect(float &, const char *);
    int Inspect(::NRadEngine::CSymbol64 &, const char *);
    int Inspect(::NRadEngine::CSoundSymbol &, const char *);
    int Inspect(::NRadEngine::CString &, const char *);
    int Inspect(::NRadEngine::C2Vector &, const char *);
    int Inspect(::NRadEngine::C3Vector &, const char *);
    int Inspect(::NRadEngine::C4Vector &, const char *);
    int Inspect(::NRadEngine::CImVector &, const char *);
    template <class T> bool Output(T &value);
};
}
static_assert(sizeof(::NRadEngine::CGuiInspector) == 8, "sizeof NRadEngine::CGuiInspector");
static_assert(offsetof(::NRadEngine::CGuiInspector, changed) == 0, "offsetof NRadEngine::CGuiInspector::changed");
static_assert(offsetof(::NRadEngine::CGuiInspector, pad) == 1, "offsetof NRadEngine::CGuiInspector::pad");

namespace NRadEngine {
inline CGuiInspector::CGuiInspector() : changed(false) {}
}

inline unsigned int NRadEngine::CScopedGuiHeader::Valid() const { return valid; }
