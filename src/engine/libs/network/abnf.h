#pragma once

#include <stddef.h>
namespace NRadEngine { namespace ABNF {
struct SCaptureRecord {
public:
    unsigned __int64 start;
    unsigned __int64 end;
    SCaptureRecord();
    unsigned int Captured() const;
};
}}
static_assert(sizeof(::NRadEngine::ABNF::SCaptureRecord) == 16, "sizeof NRadEngine::ABNF::SCaptureRecord");
static_assert(offsetof(::NRadEngine::ABNF::SCaptureRecord, start) == 0, "offsetof NRadEngine::ABNF::SCaptureRecord::start");
static_assert(offsetof(::NRadEngine::ABNF::SCaptureRecord, end) == 8, "offsetof NRadEngine::ABNF::SCaptureRecord::end");

#include "engine/libs/containers/carrayview.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/os/csysstring.h"
namespace NRadEngine {
namespace ABNF {
inline unsigned int SCaptureRecord::Captured() const { return end != 0xffffffffffffffff ? 1 : 0; }

template <class Rule> unsigned int Parse(const char *string, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
    CArrayView<const unsigned char, 0> buffer(string, CSysString::Length(string, 0xffffffffffffffff));
    parseloc = 0;
    return Rule::Parse(buffer, captures, parseloc) && parseloc == buffer.Size() ? 1 : 0;
}

template <unsigned char Min, unsigned char Max> struct SValueRange {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        if (parseloc < buffer.Size() && buffer[parseloc] >= Min && buffer[parseloc] <= Max) {
            ++parseloc;
            return 1;
        }
        return 0;
    }
};

template <char Char> struct SChar {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        if (parseloc < buffer.Size() && CSysString::Compare(buffer[parseloc], Char, 0) == 0) {
            ++parseloc;
            return 1;
        }
        return 0;
    }
};

template <char... Chars> struct SCharSet {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) { return 0; }
};
template <char Char, char... Rest> struct SCharSet<Char, Rest...> {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        if (parseloc < buffer.Size() && CSysString::Compare(buffer[parseloc], Char, 0) == 0) {
            ++parseloc;
            return 1;
        }
        return SCharSet<Rest...>::Parse(buffer, captures, parseloc);
    }
};

template <char... Chars> struct SCharSequence {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) { return 1; }
};
template <char Char, char... Rest> struct SCharSequence<Char, Rest...> {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        if (parseloc < buffer.Size() && CSysString::Compare(buffer[parseloc], Char, 0) == 0) {
            ++parseloc;
            return SCharSequence<Rest...>::Parse(buffer, captures, parseloc);
        }
        return 0;
    }
};

template <class... Rules> struct SConcatenation {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) { return 1; }
};
template <class Rule1, class... Rest> struct SConcatenation<Rule1, Rest...> {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        if (Rule1::Parse(buffer, captures, parseloc) && SConcatenation<Rest...>::Parse(buffer, captures, parseloc))
            return 1;
        return 0;
    }
};

template <class... Rules> struct SAlternatives {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) { return 0; }
};
template <class Rule1, class... Rest> struct SAlternatives<Rule1, Rest...> {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        CTempArray<SCaptureRecord, 0> rule1captures(captures);
        unsigned __int64 rule1parseloc = parseloc;
        const unsigned int rule1success = Rule1::Parse(buffer, rule1captures, rule1parseloc);
        const unsigned int remsuccess = SAlternatives<Rest...>::Parse(buffer, captures, parseloc);
        if ((rule1success && !remsuccess) || (rule1success == remsuccess && rule1parseloc >= parseloc)) {
            CMemory::Copy(captures.Get(), rule1captures.Get(), captures.UsedSize());
            parseloc = rule1parseloc;
        }
        return (rule1success || remsuccess) ? 1 : 0;
    }
};

template <class... Rules> struct SRepetition {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        for (;;) {
            CTempArray<SCaptureRecord, 0> oldcaptures(captures);
            const unsigned __int64 oldparseloc = parseloc;
            if (SConcatenation<Rules...>::Parse(buffer, captures, parseloc))
                continue;
            CMemory::Copy(captures.Get(), oldcaptures.Get(), captures.Size());
            parseloc = oldparseloc;
            return 1;
        }
    }
};

template <__int64 Min, __int64 Max, class... Rules> struct SVariableRepetition {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        for (unsigned __int64 rep = 0; rep < (unsigned __int64)Max; ++rep) {
            CTempArray<SCaptureRecord, 0> oldcaptures(captures);
            const unsigned __int64 oldparseloc = parseloc;
            if (SConcatenation<Rules...>::Parse(buffer, captures, parseloc))
                continue;
            if (rep < (unsigned __int64)Min)
                return 0;
            CMemory::Copy(captures.Get(), oldcaptures.Get(), captures.Size());
            parseloc = oldparseloc;
            return 1;
        }
        return 1;
    }
};

template <unsigned __int64 Count, class... Rules> struct SFixedRepetition {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        for (unsigned __int64 rep = 0; rep < Count; ++rep) {
            if (SConcatenation<Rules...>::Parse(buffer, captures, parseloc))
                continue;
            return 0;
        }
        return 1;
    }
};

template <class... Rules> struct SOptional {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        CTempArray<SCaptureRecord, 0> oldcaptures(captures);
        const unsigned __int64 oldparseloc = parseloc;
        if (!SConcatenation<Rules...>::Parse(buffer, captures, parseloc)) {
            CMemory::Copy(captures.Get(), oldcaptures.Get(), captures.Size());
            parseloc = oldparseloc;
        }
        return 1;
    }
};

template <class Captures, Captures Index, class... Rules> struct SCapture {
    static unsigned int Parse(const CArrayView<const unsigned char, 0> &buffer, const CArrayView<SCaptureRecord, 0> &captures, unsigned __int64 &parseloc) {
        captures[Index].start = parseloc;
        if (SConcatenation<Rules...>::Parse(buffer, captures, parseloc)) {
            captures[Index].end = parseloc;
            return 1;
        }
        return 0;
    }
};

typedef SAlternatives<SValueRange<'A', 'Z'>, SValueRange<'a', 'z'>> ALPHA;
typedef SValueRange<'0', '9'> DIGIT;
typedef SAlternatives<DIGIT, SCharSet<'A', 'B', 'C', 'D', 'E', 'F'>> HEXDIG;
}
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::ABNF::SCaptureRecord::SCaptureRecord() : start(0xffffffffffffffff), end(0xffffffffffffffff) {}
