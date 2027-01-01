#pragma once

#include "io/cstreamserializer.h"
#include "essentials/csymbol64.h"
namespace NRadEngine {
class CSoundSymbol;
class CString;
struct uint24;
template <int N> class CBinaryStreamSerializerAttach : public CStreamSerializer {
    int SerializeAndSwap16(unsigned short *primitive);
    int SerializeAndSwap24(uint24 *primitive);
    int SerializeAndSwap32(unsigned int *primitive);
    int SerializeAndSwap64(unsigned __int64 *primitive);
    virtual int Serialize(unsigned __int64 length, char *&primitive);
    virtual int Serialize(CSymbol64 &primitive);
    virtual int Serialize(CSoundSymbol &primitive);
    virtual int Serialize(__int64 &primitive);
    virtual int Serialize(unsigned __int64 &primitive);
    virtual int Serialize(int &primitive);
    virtual int Serialize(unsigned int &primitive);
    virtual int Serialize(uint24 &primitive);
    virtual int Serialize(short &primitive);
    virtual int Serialize(unsigned short &primitive);
    virtual int Serialize(char &primitive);
    virtual int Serialize(unsigned char &primitive);
    virtual int Serialize(float &primitive);
    virtual int Serialize(CString &primitive);
    virtual int SerializeFlag(unsigned int &primitive);
    virtual int SerializePad(unsigned __int64 numbytes);
    virtual int SerializeArraySize(unsigned int &size);
public:
    CBinaryStreamSerializerAttach(CStream &s) : CStreamSerializer(s, eAttach) {
        SetSupportBulkSerialize(1);
        SetBulkSerialize(1);
    }
};
}
