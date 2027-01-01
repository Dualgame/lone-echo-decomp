#pragma once
#include "essentials/cstream.h"
#include "error/cerrmsg.h"
#include "engine/libs/containers/carrayview.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/network/tls.h"

#include <stddef.h>
namespace NRadEngine { template <__int64 N0> class CBinaryStreamInspector; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSymbol64; }
typedef ::NRadEngine::CBinaryStreamInspector<0> NRadEngine_CBinaryStreamInspector_0;
namespace NRadEngine {
template <> class CBinaryStreamInspector<0> {
public:
    ::NRadEngine::CStream & stream;
    CBinaryStreamInspector(::NRadEngine::CStream &);
    const ::NRadEngine::CStream & Stream() const;
    int Write(unsigned __int64, const char *);
    int Write(unsigned __int64, const unsigned char *);
    int Read(unsigned __int64, char *);
    int Read(unsigned __int64, unsigned char *);
    int Attach(unsigned __int64, char *&);
    template <class T0> int Write(unsigned __int64, const T0 *, void * = 0);
    template <class T0> int Write(const T0 &);
    template <class T0> int Read(unsigned __int64, T0 *, void * = 0);
    template <class T0> int Read(T0 &);
    template <class T0> int Attach(unsigned __int64, T0 *&);
};
}
static_assert(sizeof(::NRadEngine_CBinaryStreamInspector_0) == 8, "sizeof NRadEngine_CBinaryStreamInspector_0");
namespace NRadEngine {
class CTlsStreamInspectorWrite : public ::NRadEngine::CBinaryStreamInspector<0> {
public:
    CTlsStreamInspectorWrite(::NRadEngine::CStream &);
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, T1 &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, ::NRadEngine::CTable<T1> &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, __int64 N1 = 0> int InspectTlsFixedArray(const T0 &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::uint24 &value, ::NRadEngine::CSymbol64) { return Write(value); }
    template <class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { return Write(value); }
    template <class T, typename std::enable_if<!std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { return value.Inspect(*this); }
};
}
static_assert(sizeof(::NRadEngine::CTlsStreamInspectorWrite) == 8, "sizeof NRadEngine::CTlsStreamInspectorWrite");
namespace NRadEngine {
inline CBinaryStreamInspector<0>::CBinaryStreamInspector(CStream &s) : stream(s) {}
inline int CBinaryStreamInspector<0>::Write(unsigned __int64 size, const char *buffer) { return stream.Write(size, buffer); }
inline int CBinaryStreamInspector<0>::Write(unsigned __int64 size, const unsigned char *buffer) { return Write(size, (const char *)buffer); }
inline int CBinaryStreamInspector<0>::Read(unsigned __int64 size, char *buffer) { return stream.Read(size, buffer, 1); }
inline int CBinaryStreamInspector<0>::Read(unsigned __int64 size, unsigned char *buffer) { return Read(size, (char *)buffer); }
inline int CBinaryStreamInspector<0>::Attach(unsigned __int64 size, char *&buffer) { return stream.Attach(buffer, size); }
template <class T0> int CBinaryStreamInspector<0>::Write(unsigned __int64 count, const T0 *items, void *) {
    CTempArray<T0, 0> swappedbuffer(count);
    for (unsigned __int64 i = 0; i < count; ++i)
        swappedbuffer[i] = BFlip_U(items[i]);
    return Write(swappedbuffer.Size(), swappedbuffer.GetString());
}
template <class T0> int CBinaryStreamInspector<0>::Write(const T0 &value) { return Write(1, &value); }
template <class T0> int CBinaryStreamInspector<0>::Read(unsigned __int64 count, T0 *items, void *) {
    RAD_RETURN_ON_ERROR(stream.Read(count, items));
    for (unsigned __int64 i = 0; i < count; ++i)
        BFlip_XU(items[i]);
    return 0;
}
template <class T0> int CBinaryStreamInspector<0>::Read(T0 &value) { return Read(1, &value); }
template <class T0> int CBinaryStreamInspector<0>::Attach(unsigned __int64 count, T0 *&items) { return stream.Attach(count, items); }
inline CTlsStreamInspectorWrite::CTlsStreamInspectorWrite(CStream &s) : CBinaryStreamInspector<0>(s) {}
}

namespace NRadEngine {
template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorWrite::InspectTlsDynamicArray(T0 maxsize, T1 & container, unsigned int optional, CSymbol64 name) {
    if (optional && container.Used() == 0)
        return 0;
    if (container.UsedSize() > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorwrite.h", 137,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    if (stream.GetPos() + container.UsedSize() >= stream.GetSize())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorwrite.h", 139,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is past the end of the stream");
    const T0 size = (T0)container.UsedSize();
    RAD_RETURN_ON_ERROR(Write(size));
    RAD_RETURN_ON_ERROR(Write(container.UsedSize(), container.GetString()));
    return 0;
}
}

#include "engine/libs/network/ctlsstreaminspectorcomputesize.h"
namespace NRadEngine {
template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorWrite::InspectTlsDynamicArray(T0 maxsize, CTable<T1> &container, unsigned int optional, CSymbol64 name) {
    if (optional && container.Used() == 0)
        return 0;
    CTlsStreamInspectorComputeSize sizeinspector;
    for (unsigned __int64 i = 0; i < container.Used(); i++)
        RAD_RETURN_ON_ERROR(container[i].Inspect(sizeinspector));
    if (sizeinspector.Size() > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorwrite.h", 167,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    if (stream.GetPos() + sizeinspector.Size() >= stream.GetSize())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorwrite.h", 169,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is past the end of the stream");
    RAD_RETURN_ON_ERROR(Write((T0)sizeinspector.Size()));
    const unsigned __int64 endpos = stream.GetPos() + sizeinspector.Size();
    for (unsigned __int64 i = 0; i < container.Used(); i++)
        RAD_RETURN_ON_ERROR(container[i].Inspect(*this));
    if (stream.GetPos() > endpos)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorwrite.h", 183,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array overflow");
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1> int CTlsStreamInspectorWrite::InspectTlsFixedArray(const T0 &container, CSymbol64 name) {
    return Write(container.Used(), container.Get());
}
}
