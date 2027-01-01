#pragma once

#include "engine/libs/containers/cstack.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/properties/cpropertylistinspector.h"
#include <stddef.h>
namespace NRadEngine { class CPropertyListInspectorRead; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPropertyListReadArrayIter; }
namespace NRadEngine { class CPropertyList; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CPropertyListReadParentIter; }
namespace NRadEngine {
class CPropertyListReadContext {
public:
    ::NRadEngine::CPropertyListInspectorRead & inspector;
    unsigned __int64 pushed;
    CPropertyListReadContext(::NRadEngine::CPropertyListInspectorRead &, unsigned __int64);
    CPropertyListReadContext(::NRadEngine::CPropertyListInspectorRead &, ::NRadEngine::CSymbol64);
    ~CPropertyListReadContext();
    unsigned int Valid() const;
    operator bool() const;
};
}
static_assert(sizeof(::NRadEngine::CPropertyListReadContext) == 16, "sizeof NRadEngine::CPropertyListReadContext");
static_assert(offsetof(::NRadEngine::CPropertyListReadContext, pushed) == 8, "offsetof NRadEngine::CPropertyListReadContext::pushed");
namespace NRadEngine {
class CPropertyListReadArrayIter : public ::NRadEngine::CPropertyListReadContext {
public:
    CPropertyListReadArrayIter(::NRadEngine::CPropertyListInspectorRead &);
    void Advance();
    ::NRadEngine::CPropertyListReadArrayIter & operator++();
};
}
static_assert(sizeof(::NRadEngine::CPropertyListReadArrayIter) == 16, "sizeof NRadEngine::CPropertyListReadArrayIter");
namespace NRadEngine {
class CPropertyListInspectorRead : public ::NRadEngine::CPropertyListInspector {
public:
    struct SContextFrame {
    public:
        unsigned __int64 index;
        ::NRadEngine::CSymbol64 name;
    };
private:
    CPropertyListInspectorRead(const ::NRadEngine::CPropertyListInspectorRead &);
public:
    CPropertyListInspectorRead(const ::NRadEngine::CPropertyList &, unsigned __int64);
private:
    ::NRadEngine::CPropertyListInspectorRead & operator=(const ::NRadEngine::CPropertyListInspectorRead &);
public:
    const ::NRadEngine::CPropertyList & properties;
    ::NRadEngine::CStack<::NRadEngine::CPropertyListInspectorRead::SContextFrame,::NRadEngine::CTable> contextstack;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> excludemeta;
protected:
    unsigned int ShouldSkip(unsigned __int64) const;
    virtual void AppendToErrorMessage(::NRadEngine::CString &) const;
public:
    virtual ~CPropertyListInspectorRead();
    const ::NRadEngine::CPropertyList & Properties() const;
    unsigned __int64 Context() const;
    unsigned int ContextValid() const;
    unsigned __int64 BaseObject(unsigned __int64) const;
    ::NRadEngine::CSymbol64 ObjectType(unsigned __int64) const;
    ::NRadEngine::CSymbol64 ObjectType() const;
    ::NRadEngine::CSymbol64 ObjectName(unsigned __int64) const;
    ::NRadEngine::CSymbol64 ObjectName() const;
    unsigned __int64 ArrayCount();
    unsigned int PushContext(unsigned __int64);
    unsigned int PushContext(::NRadEngine::CSymbol64);
    void PopContext();
    unsigned int NextContext();
    void AddMetaExclusion(::NRadEngine::CSymbol64);
    int Inspect(__int64 &, ::NRadEngine::CSymbol64);
    int Inspect(float &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSoundSymbol &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned __int64 &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned int &, ::NRadEngine::CSymbol64);
    int Inspect(int &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned short &, ::NRadEngine::CSymbol64);
    int Inspect(short &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned char &, ::NRadEngine::CSymbol64);
    int Inspect(char &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CString &, ::NRadEngine::CSymbol64);
    int InspectMemSize(unsigned __int64 &, ::NRadEngine::CSymbol64);
    int Failure(const char *, ...) const;
};
}
static_assert(sizeof(::NRadEngine::CPropertyListInspectorRead) == 128, "sizeof NRadEngine::CPropertyListInspectorRead");
static_assert(offsetof(::NRadEngine::CPropertyListInspectorRead, contextstack) == 16, "offsetof NRadEngine::CPropertyListInspectorRead::contextstack");
static_assert(offsetof(::NRadEngine::CPropertyListInspectorRead, excludemeta) == 72, "offsetof NRadEngine::CPropertyListInspectorRead::excludemeta");
static_assert(sizeof(::NRadEngine::CPropertyListInspectorRead::SContextFrame) == 16, "sizeof NRadEngine::CPropertyListInspectorRead::SContextFrame");
static_assert(offsetof(::NRadEngine::CPropertyListInspectorRead::SContextFrame, index) == 0, "offsetof NRadEngine::CPropertyListInspectorRead::SContextFrame::index");
static_assert(offsetof(::NRadEngine::CPropertyListInspectorRead::SContextFrame, name) == 8, "offsetof NRadEngine::CPropertyListInspectorRead::SContextFrame::name");
namespace NRadEngine {
class CPropertyListReadParentIter {
public:
    const ::NRadEngine::CPropertyListInspectorRead & inspector;
    unsigned __int64 current;
    CPropertyListReadParentIter(const ::NRadEngine::CPropertyListInspectorRead &);
    unsigned int Valid() const;
    operator bool() const;
    ::NRadEngine::CSymbol64 Type() const;
    void Advance();
    ::NRadEngine::CPropertyListReadParentIter & operator++();
};
}
static_assert(sizeof(::NRadEngine::CPropertyListReadParentIter) == 16, "sizeof NRadEngine::CPropertyListReadParentIter");
static_assert(offsetof(::NRadEngine::CPropertyListReadParentIter, current) == 8, "offsetof NRadEngine::CPropertyListReadParentIter::current");
