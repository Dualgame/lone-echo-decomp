#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/properties/cpropertylistserializerread.h"
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CPropertyList; }
namespace NRadEngine { namespace NRadTools {
class CPropertyDataInit : public ::NRadEngine::CPropertyListSerializerRead {
public:
protected:
    void AppendPropertyPath(unsigned __int64, ::NRadEngine::CString &) const;
    virtual void AppendDescription(::NRadEngine::CString &) const;
    int BuildFlagArray(__int64 &);
    int LookupConst(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64, const char *, unsigned int &, __int64 &);
    int LookupInt(__int64 &);
    int LookupReal(float &);
    int LookupSymbol(::NRadEngine::CSymbol64 &);
    unsigned __int64 ConstPropIndex(::NRadEngine::CSymbol64);
    int GetInteger(__int64 &);
    int GetInteger(int &);
    int GetInteger(short &);
    int GetInteger(char &);
    int GetUInteger(unsigned __int64 &);
    int GetUInteger(unsigned int &);
    int GetUInteger(unsigned short &);
    int GetUInteger(unsigned char &);
    int GetReal(float &);
    int GetSymbol(::NRadEngine::CSymbol64 &);
    int GetSoundSymbol(::NRadEngine::CSoundSymbol &);
    int GetString(::NRadEngine::CString &);
public:
    CPropertyDataInit(const ::NRadEngine::CPropertyList &, unsigned __int64);
    virtual int Serialize(unsigned __int64, char *&);
    virtual int Serialize(::NRadEngine::CSymbol64 &);
    virtual int Serialize(::NRadEngine::CSoundSymbol &);
    virtual int Serialize(__int64 &);
    virtual int Serialize(unsigned __int64 &);
    virtual int Serialize(int &);
    virtual int Serialize(unsigned int &);
    virtual int Serialize(float &);
    virtual int Serialize(short &);
    virtual int Serialize(unsigned short &);
    virtual int Serialize(char &);
    virtual int Serialize(unsigned char &);
    virtual unsigned int PushContext(unsigned __int64);
    int GetAssetName(::NRadEngine::CSymbol64 &);
    int GetEventIn(::NRadEngine::CSymbol64 &, ::NRadEngine::CFlagsT<unsigned int,1> &, unsigned int);
    int GetEventOut(::NRadEngine::CSymbol64 &);
    virtual int Failure(const char *, ...);
};
}}
static_assert(sizeof(::NRadEngine::NRadTools::CPropertyDataInit) == 136, "sizeof NRadEngine::NRadTools::CPropertyDataInit");
