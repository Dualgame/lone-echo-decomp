#pragma once

#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { class CStringTable; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CCSVReader {
public:
    ::NRadEngine::CTableXT<::NRadEngine::CStringTable> lines;
protected:
    void FindNextCommaPosition(unsigned __int64 &, unsigned __int64 &, unsigned __int64, unsigned __int64);
    unsigned __int64 FindEndIndex(const ::NRadEngine::CString &, unsigned __int64, unsigned __int64);
    void SanitizePhrase(::NRadEngine::CString &);
public:
    static const unsigned __int64 kReaderVersion;
    unsigned int Read(const ::NRadEngine::CString &);
    const ::NRadEngine::CTableXT<::NRadEngine::CStringTable> & Lines() const;
};
}
static_assert(sizeof(::NRadEngine::CCSVReader) == 56, "sizeof NRadEngine::CCSVReader");
static_assert(offsetof(::NRadEngine::CCSVReader, lines) == 0, "offsetof NRadEngine::CCSVReader::lines");
