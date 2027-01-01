#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/io/cstreamserializer.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CTextStreamSerializerWrite : public ::NRadEngine::CStreamSerializer {
public:
    ::NRadEngine::CStack<char const *,::NRadEngine::CTable> contexts;
    ::NRadEngine::CFixedStringT<256> currentcontext;
    unsigned int addformatting;
    unsigned int padding;
protected:
    virtual int Serialize(unsigned __int64, char *&);
    virtual int Serialize(::NRadEngine::CSymbol64 &);
    virtual int Serialize(::NRadEngine::CSoundSymbol &);
    virtual int Serialize(__int64 &);
    virtual int Serialize(unsigned __int64 &);
    virtual int Serialize(int &);
    virtual int Serialize(unsigned int &);
    virtual int Serialize(short &);
    virtual int Serialize(unsigned short &);
    virtual int Serialize(char &);
    virtual int Serialize(unsigned char &);
    virtual int Serialize(float &);
    virtual int Serialize(::NRadEngine::CString &);
    virtual unsigned int PushContext(::NRadEngine::CSymbol64);
    virtual void PopContext();
    virtual void NextContext();
    const char * ContextString() const;
    int WriteString(const char *);
    int WriteInt(int);
public:
    CTextStreamSerializerWrite(::NRadEngine::CStream &, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CTextStreamSerializerWrite) == 344, "sizeof NRadEngine::CTextStreamSerializerWrite");
static_assert(offsetof(::NRadEngine::CTextStreamSerializerWrite, contexts) == 24, "offsetof NRadEngine::CTextStreamSerializerWrite::contexts");
static_assert(offsetof(::NRadEngine::CTextStreamSerializerWrite, currentcontext) == 80, "offsetof NRadEngine::CTextStreamSerializerWrite::currentcontext");
static_assert(offsetof(::NRadEngine::CTextStreamSerializerWrite, addformatting) == 336, "offsetof NRadEngine::CTextStreamSerializerWrite::addformatting");
static_assert(offsetof(::NRadEngine::CTextStreamSerializerWrite, padding) == 340, "offsetof NRadEngine::CTextStreamSerializerWrite::padding");

inline const char * NRadEngine::CTextStreamSerializerWrite::ContextString() const { return currentcontext.Ascii(); }
