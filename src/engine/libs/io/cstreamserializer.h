#pragma once
#include "essentials/cstream.h"
#include "io/cserializer.h"

namespace NRadEngine {

class CStreamSerializer : public CSerializer {
public:
    CStream &stream;
protected:
    CStreamSerializer(CStream &s, ESerializeMode m) : CSerializer(m), stream(s) {}
    int WriteBuffer(unsigned __int64 n, const char *p) { return stream.Write(n, p); }
    int ReadBuffer(unsigned __int64 n, char *p) { return stream.Read(n, p, 1); }
    int AttachBuffer(unsigned __int64 n, char *&p) { return stream.Attach(p, n); }
public:
    CStream &Stream() const { return stream; }
};
static_assert(sizeof(::NRadEngine::CStreamSerializer) == 24, "sizeof NRadEngine::CStreamSerializer");
static_assert(sizeof(CStreamSerializer) == 24, "sizeof CStreamSerializer");

}
