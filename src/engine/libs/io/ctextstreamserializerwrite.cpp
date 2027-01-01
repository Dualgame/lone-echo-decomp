#include "essentials/cstream.h"
#include "io/cstreamserializer.h"
#include "containers/cstack.h"
#include "containers/cfixedstring.h"
#include "essentials/csymbol64.h"
#include "error/errormacros.h"
#include "containers/cstring.h"
#include "audio/symbols/csoundsymbol.h"
#include "io/ctextstreamserializerwrite.h"
#include "os/csysstring.h"
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(unsigned __int64 size, char *&p) {
    if (!size) return 0;
    return WriteString(p);
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(CSymbol64 &v) {
    CFixedStringT<64> s;
    if (addformatting) s.SPrintF("%s: %#llx\n", ContextString(), v.value);
    else s.SPrintF("%#llx\n", v.value);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(CSoundSymbol &v) {
    CFixedStringT<64> s;
    const unsigned int h = v.value;
    if (addformatting) s.SPrintF("%s: %#x\n", ContextString(), h);
    else s.SPrintF("%#x\n", h);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(__int64 &v) {
    CFixedStringT<64> s;
    if (addformatting) s.SPrintF("%s: %lld\n", ContextString(), v);
    else s.SPrintF("%lld\n", v);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(unsigned __int64 &v) {
    CFixedStringT<64> s;
    if (addformatting) s.SPrintF("%s: %llu\n", ContextString(), v);
    else s.SPrintF("%llu\n", v);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(int &v) { return WriteInt(v); }
}
namespace NRadEngine {

int CTextStreamSerializerWrite::Serialize(unsigned int &v) {
    CFixedStringT<64> s;
    if (addformatting) s.SPrintF("%s: %u\n", ContextString(), v);
    else s.SPrintF("%u\n", v);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(short &v) { return WriteInt(v); }
}
namespace NRadEngine {

int CTextStreamSerializerWrite::Serialize(char &v) { return WriteInt(v); }
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(float &v) {
    CFixedStringT<64> s;
    if (addformatting) s.SPrintF("%s: %f\n", ContextString(), (double)v);
    else s.SPrintF("%f\n", (double)v);
    return WriteBuffer(s.Length(), s.Ascii());
}
}
namespace NRadEngine {
int CTextStreamSerializerWrite::Serialize(CString &v) { return WriteString(v.Ascii()); }
}

namespace NRadEngine {
unsigned int CTextStreamSerializerWrite::PushContext(CSymbol64 name) {
    contexts.Push(name.String());
    if (currentcontext.Length()) currentcontext.Append('\n');
    for (unsigned int i = 0; i < contexts.Used(); ++i) currentcontext.Append(' ');
    currentcontext.Append("- ");
    currentcontext.Append(name.String(), ~0ull);
    return 1;
}
}

namespace NRadEngine {
void CTextStreamSerializerWrite::PopContext() {
    contexts.Pop();
    currentcontext.FillWithZeros();
}
}

namespace NRadEngine {
void CTextStreamSerializerWrite::NextContext() {
    currentcontext.FillWithZeros();
    for (unsigned int i = 0; i < contexts.Used(); ++i) currentcontext.Append(' ');
    currentcontext.Append(":-");
}
}

namespace NRadEngine {
int CTextStreamSerializerWrite::WriteString(const char *str) {
    const char *ctx = ContextString();
    int r;
    if (addformatting) {
        r = WriteBuffer(CSysString::Length(ctx), ctx);
        if (r) return r;
        r = WriteBuffer(2, ": ");
        if (r) return r;
    }
    r = WriteBuffer(CSysString::Length(str), str);
    if (r) return r;
    return WriteBuffer(1, "\n");
}
}

namespace NRadEngine {
int CTextStreamSerializerWrite::WriteInt(int v) {
    CFixedStringT<128> s;
    if (addformatting) s.SPrintF("%s: %d\n", ContextString(), v);
    else s.SPrintF("%d\n", v);
    return WriteBuffer(s.Length(), s.Ascii());
}
}

namespace NRadEngine {

CTextStreamSerializerWrite::CTextStreamSerializerWrite(CStream &s, unsigned int format)
    : CStreamSerializer(s, CSerializer::eWrite), addformatting(format) {}
int CTextStreamSerializerWrite::Serialize(unsigned char &v) { return WriteInt(v); }
int CTextStreamSerializerWrite::Serialize(unsigned short &v) { return WriteInt(v); }

}
