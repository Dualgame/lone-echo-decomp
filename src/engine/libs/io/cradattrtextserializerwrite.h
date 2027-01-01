#pragma once

#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/io/cstreamserializer.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CRadAttrTextSerializerWrite : public ::NRadEngine::CStreamSerializer {
public:
    ::NRadEngine::CStack<char const *,::NRadEngine::CTable> contexts;
    unsigned int tabslen;
    ::NRadEngine::SPad<4> pad_;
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
    int WriteString(const char *);
    int WriteInt(__int64);
    int WriteUInt(unsigned __int64);
public:
    virtual unsigned int PushContext(::NRadEngine::CSymbol64);
    virtual void PopContext();
    unsigned int PushElement(::NRadEngine::CSymbol64);
    void PopElement();
    CRadAttrTextSerializerWrite(::NRadEngine::CStream &);
    int TabsCount() const;
};
}
static_assert(sizeof(::NRadEngine::CRadAttrTextSerializerWrite) == 88, "sizeof NRadEngine::CRadAttrTextSerializerWrite");
static_assert(offsetof(::NRadEngine::CRadAttrTextSerializerWrite, contexts) == 24, "offsetof NRadEngine::CRadAttrTextSerializerWrite::contexts");
static_assert(offsetof(::NRadEngine::CRadAttrTextSerializerWrite, tabslen) == 80, "offsetof NRadEngine::CRadAttrTextSerializerWrite::tabslen");
static_assert(offsetof(::NRadEngine::CRadAttrTextSerializerWrite, pad_) == 84, "offsetof NRadEngine::CRadAttrTextSerializerWrite::pad_");
