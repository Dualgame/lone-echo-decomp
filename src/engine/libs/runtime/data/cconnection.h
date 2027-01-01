#pragma once

#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CConnection; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CConnectionArray; }
namespace NRadEngine { class CConnectionWrapper; }
namespace NRadEngine {
class CConnection {
public:
    ::NRadEngine::CSymbol64 nodeid;
    unsigned int value;
    ::NRadEngine::SPad<4> pad_;
    CConnection();
    CConnection(unsigned __int64, unsigned __int64);
    CConnection(const ::NRadEngine::CConnection &);
    ::NRadEngine::CSymbol64 NodeID() const;
    unsigned __int64 Type() const;
    unsigned __int64 LegacyIndex() const;
    unsigned __int64 Value() const;
    unsigned int Valid() const;
    unsigned int IndexValid() const;
    void SetType(unsigned __int64);
    void SetIndex(unsigned __int64);
    void SetValue(unsigned __int64);
    void SetNodeID(::NRadEngine::CSymbol64);
    int Serialize(::NRadEngine::CSerializer &);
    unsigned int operator==(const ::NRadEngine::CConnection &) const;
    unsigned int operator!=(const ::NRadEngine::CConnection &) const;
};
}
static_assert(sizeof(::NRadEngine::CConnection) == 16, "sizeof NRadEngine::CConnection");
static_assert(offsetof(::NRadEngine::CConnection, nodeid) == 0, "offsetof NRadEngine::CConnection::nodeid");
static_assert(offsetof(::NRadEngine::CConnection, value) == 8, "offsetof NRadEngine::CConnection::value");
static_assert(offsetof(::NRadEngine::CConnection, pad_) == 12, "offsetof NRadEngine::CConnection::pad_");
namespace NRadEngine {
class CConnectionWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CConnection connection;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CConnectionWrapper::CDef & Definition();
    CConnectionWrapper(const ::NRadEngine::CConnectionWrapper::CDef &, unsigned short);
    CConnectionWrapper();
    const ::NRadEngine::CConnection * operator->() const;
    ::NRadEngine::CConnection * operator->();
    const ::NRadEngine::CConnection & operator*() const;
    ::NRadEngine::CConnection & operator*();
    operator const ::NRadEngine::CConnection *() const;
    operator ::NRadEngine::CConnection *();
};
}
static_assert(sizeof(::NRadEngine::CConnectionWrapper) == 16, "sizeof NRadEngine::CConnectionWrapper");
static_assert(offsetof(::NRadEngine::CConnectionWrapper, connection) == 0, "offsetof NRadEngine::CConnectionWrapper::connection");
static_assert(sizeof(::NRadEngine::CConnectionWrapper::CDef) == 32, "sizeof NRadEngine::CConnectionWrapper::CDef");
namespace NRadEngine {
class CConnectionArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CConnectionArray(const ::NRadEngine::CConnectionArray &);
public:
    CConnectionArray(const ::NRadEngine::CConnectionArray::CDef &, unsigned __int64);
    CConnectionArray();
private:
    const ::NRadEngine::CConnectionArray & operator=(const ::NRadEngine::CConnectionArray &);
public:
    static const ::NRadEngine::CConnectionArray::CDef & Definition();
    const ::NRadEngine::CConnectionWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CConnectionWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CConnectionArray) == 16, "sizeof NRadEngine::CConnectionArray");
static_assert(sizeof(::NRadEngine::CConnectionArray::CDef) == 48, "sizeof NRadEngine::CConnectionArray::CDef");
inline unsigned __int64 NRadEngine::CConnection::Type() const { return (value & 0xff000000) >> 24; }
inline unsigned int NRadEngine::CConnection::Valid() const { return ((value & 0xff000000) >> 24) != 0xff; }

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CConnection::NodeID() const { return nodeid; }
