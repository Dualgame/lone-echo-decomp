#pragma once

#include "engine/libs/io/cserializer.h"
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { struct uint24; }
namespace NRadEngine { class CString; }
namespace NRadEngine {
class CNullSerializer : public ::NRadEngine::CSerializer {
public:
    CNullSerializer(::NRadEngine::CSerializer::ESerializeMode);
    virtual int Serialize(unsigned __int64, char *&);
    virtual int Serialize(::NRadEngine::CSymbol64 &);
    virtual int Serialize(::NRadEngine::CSoundSymbol &);
    virtual int Serialize(__int64 &);
    virtual int Serialize(unsigned __int64 &);
    virtual int Serialize(int &);
    virtual int Serialize(unsigned int &);
    virtual int Serialize(::NRadEngine::uint24 &);
    virtual int Serialize(short &);
    virtual int Serialize(unsigned short &);
    virtual int Serialize(char &);
    virtual int Serialize(unsigned char &);
    virtual int Serialize(float &);
    virtual int Serialize(::NRadEngine::CString &);
    virtual int SerializePad(unsigned __int64);
    virtual int SerializeArraySize(unsigned int &);
};
}
static_assert(sizeof(::NRadEngine::CNullSerializer) == 16, "sizeof NRadEngine::CNullSerializer");
namespace NRadEngine {
class CNullSerializerRead : public ::NRadEngine::CNullSerializer {
public:
    CNullSerializerRead();
};
}
static_assert(sizeof(::NRadEngine::CNullSerializerRead) == 16, "sizeof NRadEngine::CNullSerializerRead");
namespace NRadEngine {
class CNullSerializerWrite : public ::NRadEngine::CNullSerializer {
public:
    CNullSerializerWrite();
};
}
static_assert(sizeof(::NRadEngine::CNullSerializerWrite) == 16, "sizeof NRadEngine::CNullSerializerWrite");

namespace NRadEngine {
inline CNullSerializerWrite::CNullSerializerWrite() : CNullSerializer(CSerializer::eWrite) {}
}
