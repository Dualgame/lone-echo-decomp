#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CFileSp {
public:
    ::NRadEngine::CFixedStringT<512> path;
protected:
    void ResolveSeparator();
public:
    CFileSp(const char *);
    CFileSp(const ::NRadEngine::CFixedStringT<512> &);
    CFileSp(const char *, ::NRadEngine::CSymbol64);
    CFileSp(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    ~CFileSp();
    const ::NRadEngine::CFixedStringT<512> & Path() const;
    ::NRadEngine::CFixedStringT<512> Extension() const;
    ::NRadEngine::CFixedStringT<512> FileName() const;
    ::NRadEngine::CFixedStringT<512> FilePath() const;
    ::NRadEngine::CFixedStringT<512> FileBase() const;
    ::NRadEngine::CFixedStringT<512> FileNameMinusExtension() const;
    unsigned int IsValid() const;
    unsigned int IsNetworkPath() const;
    static unsigned int IsNetworkPath(const ::NRadEngine::CFixedStringT<512> &);
    static void ResolvePathSeparator(::NRadEngine::CFixedStringT<512> &, char);
    static ::NRadEngine::CFixedStringT<512> PathExtension(const ::NRadEngine::CFixedStringT<512> &);
    static ::NRadEngine::CFixedStringT<512> PathFileName(const ::NRadEngine::CFixedStringT<512> &);
    static ::NRadEngine::CFixedStringT<512> PathFileNameMinusExtension(const ::NRadEngine::CFixedStringT<512> &, char);
    static ::NRadEngine::CFixedStringT<512> PathFilePath(const ::NRadEngine::CFixedStringT<512> &);
    static ::NRadEngine::CFixedStringT<512> PathFileBase(const ::NRadEngine::CFixedStringT<512> &);
    static ::NRadEngine::CFixedStringT<512> PathDrive(const ::NRadEngine::CFixedStringT<512> &);
    static void PathAppend(::NRadEngine::CFixedStringT<512> &, const char *);
    static char PathSeparator();
    static ::NRadEngine::CFixedStringT<512> PathChangeExtension(const ::NRadEngine::CFixedStringT<512> &, const ::NRadEngine::CFixedStringT<512> &);
    static unsigned int IsReserved(const char *);
    static unsigned int IsReserved(const ::NRadEngine::CFixedStringT<512> &);
};
}
static_assert(sizeof(::NRadEngine::CFileSp) == 512, "sizeof NRadEngine::CFileSp");
static_assert(offsetof(::NRadEngine::CFileSp, path) == 0, "offsetof NRadEngine::CFileSp::path");

namespace NRadEngine {
inline CFileSp::CFileSp(const CFixedStringT<512> &name) : path(name) { ResolveSeparator(); }
inline CFileSp::~CFileSp() {}
}

namespace NRadEngine {
inline CFileSp::CFileSp(const char *name) : path(name) { ResolveSeparator(); }
inline const CFixedStringT<512> &CFileSp::Path() const { return path; }
}
