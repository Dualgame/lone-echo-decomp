#pragma once
#include "engine/libs/essentials/cstream.h"
#include <stddef.h>
namespace NRadEngine { template <__int64 N0> class CBinaryStreamInspector; }
typedef ::NRadEngine::CBinaryStreamInspector<1> NRadEngine_CBinaryStreamInspector_1;
namespace NRadEngine {
template <> class CBinaryStreamInspector<1> {
public:
    ::NRadEngine::CStream & stream;
    CBinaryStreamInspector(::NRadEngine::CStream &);
    const ::NRadEngine::CStream & Stream() const;
    int Write(unsigned __int64, const char *);
    int Write(unsigned __int64, const unsigned char *);
    int Read(unsigned __int64, char *);
    int Read(unsigned __int64, unsigned char *);
    int Attach(unsigned __int64, char *&);
    template <class T> int Attach(unsigned __int64 count, T *&items) { return stream.Attach(count, items); }
};
}
static_assert(sizeof(::NRadEngine_CBinaryStreamInspector_1) == 8, "sizeof NRadEngine_CBinaryStreamInspector_1");
