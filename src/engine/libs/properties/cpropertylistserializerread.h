#pragma once

#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/io/cserializer.h"
#include <stddef.h>
namespace NRadEngine { class CPropertyList; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CPropertyListSerializerRead; }
namespace NRadEngine {
class CPropertyListSerializerRead : public ::NRadEngine::CSerializer {
public:
    struct SContextFrame {
    public:
        unsigned __int64 index;
        ::NRadEngine::CSymbol64 name;
        SContextFrame(unsigned __int64, ::NRadEngine::CSymbol64);
    };
    const ::NRadEngine::CPropertyList & properties;
    ::NRadEngine::CStack<::NRadEngine::CPropertyListSerializerRead::SContextFrame,::NRadEngine::CTable> contextstack;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> excludemeta;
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
    virtual int SerializeFlag(unsigned int &);
    virtual int SerializeArraySize(unsigned int &);
    unsigned int ShouldSkip(unsigned __int64) const;
public:
    virtual unsigned int PushContext(::NRadEngine::CSymbol64);
    virtual void PopContext();
    virtual void NextContext();
    virtual unsigned int ContextValid() const;
    virtual unsigned int ChildContextValid();
    virtual unsigned __int64 Context() const;
    virtual unsigned __int64 BaseObject(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 ObjectType(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 ObjectName(unsigned __int64);
    CPropertyListSerializerRead(const ::NRadEngine::CPropertyListSerializerRead &);
    CPropertyListSerializerRead(const ::NRadEngine::CPropertyList &, unsigned __int64);
    virtual ~CPropertyListSerializerRead();
    const ::NRadEngine::CPropertyList & Properties() const;
    void AddMetaExclusion(::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CPropertyListSerializerRead) == 136, "sizeof NRadEngine::CPropertyListSerializerRead");
static_assert(offsetof(::NRadEngine::CPropertyListSerializerRead, contextstack) == 24, "offsetof NRadEngine::CPropertyListSerializerRead::contextstack");
static_assert(offsetof(::NRadEngine::CPropertyListSerializerRead, excludemeta) == 80, "offsetof NRadEngine::CPropertyListSerializerRead::excludemeta");
static_assert(sizeof(::NRadEngine::CPropertyListSerializerRead::SContextFrame) == 16, "sizeof NRadEngine::CPropertyListSerializerRead::SContextFrame");
static_assert(offsetof(::NRadEngine::CPropertyListSerializerRead::SContextFrame, index) == 0, "offsetof NRadEngine::CPropertyListSerializerRead::SContextFrame::index");
static_assert(offsetof(::NRadEngine::CPropertyListSerializerRead::SContextFrame, name) == 8, "offsetof NRadEngine::CPropertyListSerializerRead::SContextFrame::name");
