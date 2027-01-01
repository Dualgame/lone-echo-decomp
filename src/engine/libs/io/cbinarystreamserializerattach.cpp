#include "essentials/cstream.h"
#include "io/cserializer.h"
#include "io/cstreamserializer.h"
#include "io/cbinarystreamserializerattach.h"
#include "essentials/csymbol64.h"
#include "audio/symbols/csoundsymbol.h"
#include "numerics/uint24.h"
#include "containers/ctable.h"
#include "containers/cstring.h"

namespace NRadEngine {

template <int N> inline int CBinaryStreamSerializerAttach<N>::SerializeAndSwap16(unsigned short *primitive) {
    int erval = ReadBuffer(2, (char *)primitive);
    if (erval != 0)
        goto done;
    erval = 0;
done:
    return erval;
}
template <int N> inline int CBinaryStreamSerializerAttach<N>::SerializeAndSwap24(uint24 *primitive) {
    int erval = ReadBuffer(3, (char *)primitive);
    if (erval != 0)
        goto done;
    erval = 0;
done:
    return erval;
}
template <int N> inline int CBinaryStreamSerializerAttach<N>::SerializeAndSwap32(unsigned int *primitive) {
    int erval = ReadBuffer(4, (char *)primitive);
    if (erval != 0)
        goto done;
    erval = 0;
done:
    return erval;
}
template <int N> inline int CBinaryStreamSerializerAttach<N>::SerializeAndSwap64(unsigned __int64 *primitive) {
    int erval = ReadBuffer(8, (char *)primitive);
    if (erval != 0)
        goto done;
    erval = 0;
done:
    return erval;
}

template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(unsigned __int64 length, char *&primitive) {
    return AttachBuffer(length, primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(CSymbol64 &primitive) {
    return SerializeAndSwap64((unsigned __int64 *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(CSoundSymbol &primitive) {
    return SerializeAndSwap32((unsigned int *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(__int64 &primitive) {
    return SerializeAndSwap64((unsigned __int64 *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(unsigned __int64 &primitive) {
    return SerializeAndSwap64(&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(int &primitive) {
    return SerializeAndSwap32((unsigned int *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(unsigned int &primitive) {
    return SerializeAndSwap32(&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(uint24 &primitive) {
    return SerializeAndSwap24(&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(short &primitive) {
    return SerializeAndSwap16((unsigned short *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(unsigned short &primitive) {
    return SerializeAndSwap16(&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(char &primitive) {
    return ReadBuffer(1, &primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(unsigned char &primitive) {
    return ReadBuffer(1, (char *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(float &primitive) {
    return SerializeAndSwap32((unsigned int *)&primitive);
}
template <int N> int CBinaryStreamSerializerAttach<N>::Serialize(CString &primitive) {
    unsigned int length = 0;
    int erval = SerializeAndSwap32(&length);
    if (erval != 0) return erval;
    primitive.Reset(length + 1, 0);
    char *buffer = primitive.GetString();
    erval = ReadBuffer(length, buffer);
    if (erval != 0) return erval;
    buffer[length] = 0;
    return 0;
}
template <int N> int CBinaryStreamSerializerAttach<N>::SerializeFlag(unsigned int &primitive) {
    return SerializeAndSwap32(&primitive);
}

template class CBinaryStreamSerializerAttach<1>;

}

namespace NRadEngine {
template <int N> int CBinaryStreamSerializerAttach<N>::SerializePad(unsigned __int64 numbytes) {
    return Stream().SetPos(CStream::eFromCurrent, numbytes);
}
}

namespace NRadEngine {
template <int N> int CBinaryStreamSerializerAttach<N>::SerializeArraySize(unsigned int &size) {
    return Serialize(size);
}
}
