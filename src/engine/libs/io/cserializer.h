#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { template <unsigned __int64 N> class CFixedStringT; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { struct uint24; }
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CSerializerParentContextIter; }
namespace NRadEngine {
class CSerializer {
public:
    enum ESerializeMode : int { eRead = 0, eWrite = 1, eAttach = 2 };
    static ::NRadEngine::CSymbol64 kArrayElement;
    ::NRadEngine::CSerializer::ESerializeMode mode;
    ::NRadEngine::CFlagsT<unsigned int,1> options;
protected:
    static const ::NRadEngine::CSymbol64 kErrorCode;
    CSerializer(::NRadEngine::CSerializer::ESerializeMode);
public:
    virtual ~CSerializer();
    ::NRadEngine::CSerializer::ESerializeMode SerializeMode() const;
    unsigned int SupportsBulkSerialize() const;
    unsigned int BulkSerialize() const;
    unsigned int PropertyListSerializer() const;
    unsigned int SceneSerializer() const;
    unsigned int LuaSerializer() const;
    void SetSupportBulkSerialize(unsigned int);
    void SetBulkSerialize(unsigned int);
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
    virtual int SerializeFlag(unsigned int &);
    virtual int SerializePad(unsigned __int64);
    virtual int SerializeArraySize(unsigned int &);
    virtual unsigned int PushContext(::NRadEngine::CSymbol64);
    virtual unsigned int PushContext(unsigned __int64);
    virtual void PopContext();
    virtual void NextContext();
    virtual unsigned int ContextValid() const;
    virtual unsigned __int64 Context() const;
    virtual unsigned __int64 BaseObject(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 ObjectType(unsigned __int64);
    virtual ::NRadEngine::CSymbol64 ObjectName(unsigned __int64);
    static void IsolateContextName(const char *, ::NRadEngine::CFixedStringT<64> *);
    virtual int Failure(const char *, ...);
};
}
static_assert(sizeof(::NRadEngine::CSerializer) == 16, "sizeof NRadEngine::CSerializer");
static_assert(offsetof(::NRadEngine::CSerializer, mode) == 8, "offsetof NRadEngine::CSerializer::mode");
static_assert(offsetof(::NRadEngine::CSerializer, options) == 12, "offsetof NRadEngine::CSerializer::options");
namespace NRadEngine {
class CSerializerContext {
public:
    ::NRadEngine::CSerializer * __restrict serializer;
    unsigned __int64 pushed;
protected:
    void PushContext(::NRadEngine::CSymbol64);
    void PushContext(unsigned __int64);
    void PopContext();
public:
    CSerializerContext(::NRadEngine::CSerializer * __restrict, ::NRadEngine::CSymbol64);
    CSerializerContext(::NRadEngine::CSerializer * __restrict, unsigned __int64);
    ~CSerializerContext();
    void PopAllContexts();
    unsigned int Valid() const;
};
}
static_assert(sizeof(::NRadEngine::CSerializerContext) == 16, "sizeof NRadEngine::CSerializerContext");
static_assert(offsetof(::NRadEngine::CSerializerContext, serializer) == 0, "offsetof NRadEngine::CSerializerContext::serializer");
static_assert(offsetof(::NRadEngine::CSerializerContext, pushed) == 8, "offsetof NRadEngine::CSerializerContext::pushed");
namespace NRadEngine {
class CSerializerArrayIter : public ::NRadEngine::CSerializerContext {
public:
    CSerializerArrayIter(::NRadEngine::CSerializer * __restrict);
    CSerializerArrayIter(::NRadEngine::CSerializer * __restrict, ::NRadEngine::CSymbol64);
    void Advance();
};
}
static_assert(sizeof(::NRadEngine::CSerializerArrayIter) == 16, "sizeof NRadEngine::CSerializerArrayIter");
namespace NRadEngine {
class CSerializerParentContextIter {
public:
    ::NRadEngine::CSerializer * __restrict serializer;
    unsigned __int64 current;
    CSerializerParentContextIter(::NRadEngine::CSerializer * __restrict);
    ::NRadEngine::CSerializerParentContextIter & operator++();
    void Advance();
    unsigned int Valid() const;
    ::NRadEngine::CSymbol64 Type();
};
}
static_assert(sizeof(::NRadEngine::CSerializerParentContextIter) == 16, "sizeof NRadEngine::CSerializerParentContextIter");
static_assert(offsetof(::NRadEngine::CSerializerParentContextIter, serializer) == 0, "offsetof NRadEngine::CSerializerParentContextIter::serializer");
static_assert(offsetof(::NRadEngine::CSerializerParentContextIter, current) == 8, "offsetof NRadEngine::CSerializerParentContextIter::current");
namespace NRadEngine {
class CSerializerEnableBulk {
public:
    ::NRadEngine::CSerializer & serializer;
    unsigned int bulk;
    unsigned int padding;
    CSerializerEnableBulk(::NRadEngine::CSerializer &, unsigned int);
    ~CSerializerEnableBulk();
};
}
static_assert(sizeof(::NRadEngine::CSerializerEnableBulk) == 16, "sizeof NRadEngine::CSerializerEnableBulk");
static_assert(offsetof(::NRadEngine::CSerializerEnableBulk, bulk) == 8, "offsetof NRadEngine::CSerializerEnableBulk::bulk");
static_assert(offsetof(::NRadEngine::CSerializerEnableBulk, padding) == 12, "offsetof NRadEngine::CSerializerEnableBulk::padding");
namespace NRadEngine {

inline CSerializer::CSerializer(ESerializeMode m) : mode(m), options(0) {}
inline CSerializer::~CSerializer() {}

}
namespace NRadEngine {
inline void CSerializerContext::PopAllContexts() { while (pushed) PopContext(); }
}

namespace NRadEngine {
inline void CSerializerContext::PopContext() { if (pushed) { serializer->PopContext(); --pushed; } }
}

namespace NRadEngine {
inline void CSerializerContext::PushContext(CSymbol64 name) { if (serializer->PushContext(name)) ++pushed; }
inline CSerializerContext::CSerializerContext(CSerializer *__restrict s, CSymbol64 name) : serializer(s), pushed(0) { PushContext(name); }
inline CSerializerContext::~CSerializerContext() { PopAllContexts(); }
}

namespace NRadEngine {
inline unsigned int CSerializer::BulkSerialize() const { return options.True(2, 0); }
inline CSerializer::ESerializeMode CSerializer::SerializeMode() const { return mode; }
inline CSerializerArrayIter::CSerializerArrayIter(CSerializer *__restrict s) : CSerializerContext(s, CSerializer::kArrayElement) {}
inline void CSerializerArrayIter::Advance() { serializer->NextContext(); }
}
inline unsigned int NRadEngine::CSerializer::SupportsBulkSerialize() const { return options.True(1, 0); }
inline void NRadEngine::CSerializer::SetBulkSerialize(unsigned int v) { options.SetTo(2, v && SupportsBulkSerialize(), 0); }

namespace NRadEngine {
}

inline unsigned int NRadEngine::CSerializer::PropertyListSerializer() const { return options.True(4); }
inline void NRadEngine::CSerializer::SetSupportBulkSerialize(unsigned int a0) { options.SetTo(1, a0); }
