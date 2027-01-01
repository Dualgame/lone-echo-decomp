#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/dyndata/cdynarray.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/resource/cassetid.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class Cint8Array; }
namespace NRadEngine { class Cint8Wrapper; }
namespace NRadEngine { class Cint16Array; }
namespace NRadEngine { class Cint16Wrapper; }
namespace NRadEngine { class Cint32Array; }
namespace NRadEngine { class Cint32Wrapper; }
namespace NRadEngine { class Cint64Array; }
namespace NRadEngine { class Cint64Wrapper; }
namespace NRadEngine { class Cuint8Array; }
namespace NRadEngine { class Cuint8Wrapper; }
namespace NRadEngine { class Cuint16Array; }
namespace NRadEngine { class Cuint16Wrapper; }
namespace NRadEngine { class Cuint32Array; }
namespace NRadEngine { class Cuint32Wrapper; }
namespace NRadEngine { class Cuint64Array; }
namespace NRadEngine { class Cuint64Wrapper; }
namespace NRadEngine { class CbyteArray; }
namespace NRadEngine { class CbyteWrapper; }
namespace NRadEngine { class CrealArray; }
namespace NRadEngine { class CrealWrapper; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class CC2VectorArray; }
namespace NRadEngine { class CC2VectorWrapper; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CC3VectorArray; }
namespace NRadEngine { class CC3VectorWrapper; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CC4VectorArray; }
namespace NRadEngine { class CC4VectorWrapper; }
namespace NRadEngine { class CsymbolArray; }
namespace NRadEngine { class CsymbolWrapper; }
namespace NRadEngine { class CsymbolSortArray; }
namespace NRadEngine { template <class T0> class CDynTarget; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CsoundsymbolArray; }
namespace NRadEngine { class CsoundsymbolWrapper; }
namespace NRadEngine { class CAssetNameArray; }
namespace NRadEngine { class CAssetNameWrapper; }
namespace NRadEngine { class CAssetID; }
namespace NRadEngine { class CAssetIDArray; }
namespace NRadEngine { class CAssetIDWrapper; }
namespace NRadEngine {
class Cint8Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    char data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cint8Wrapper::CDef & Definition();
    Cint8Wrapper(const ::NRadEngine::Cint8Wrapper::CDef &, unsigned short);
    Cint8Wrapper();
    operator char &();
    operator const char &() const;
};
}
static_assert(sizeof(::NRadEngine::Cint8Wrapper) == 1, "sizeof NRadEngine::Cint8Wrapper");
static_assert(offsetof(::NRadEngine::Cint8Wrapper, data) == 0, "offsetof NRadEngine::Cint8Wrapper::data");
static_assert(sizeof(::NRadEngine::Cint8Wrapper::CDef) == 32, "sizeof NRadEngine::Cint8Wrapper::CDef");
namespace NRadEngine {
class Cint8Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cint8Array(const ::NRadEngine::Cint8Array &);
public:
    Cint8Array(const ::NRadEngine::Cint8Array::CDef &, unsigned __int64);
    Cint8Array();
private:
    const ::NRadEngine::Cint8Array & operator=(const ::NRadEngine::Cint8Array &);
public:
    static const ::NRadEngine::Cint8Array::CDef & Definition();
    const ::NRadEngine::Cint8Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cint8Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cint8Array) == 16, "sizeof NRadEngine::Cint8Array");
static_assert(sizeof(::NRadEngine::Cint8Array::CDef) == 48, "sizeof NRadEngine::Cint8Array::CDef");
namespace NRadEngine {
class Cint16Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    short data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cint16Wrapper::CDef & Definition();
    Cint16Wrapper(const ::NRadEngine::Cint16Wrapper::CDef &, unsigned short);
    Cint16Wrapper();
    operator short &();
    operator const short &() const;
};
}
static_assert(sizeof(::NRadEngine::Cint16Wrapper) == 2, "sizeof NRadEngine::Cint16Wrapper");
static_assert(offsetof(::NRadEngine::Cint16Wrapper, data) == 0, "offsetof NRadEngine::Cint16Wrapper::data");
static_assert(sizeof(::NRadEngine::Cint16Wrapper::CDef) == 32, "sizeof NRadEngine::Cint16Wrapper::CDef");
namespace NRadEngine {
class Cint16Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cint16Array(const ::NRadEngine::Cint16Array &);
public:
    Cint16Array(const ::NRadEngine::Cint16Array::CDef &, unsigned __int64);
    Cint16Array();
private:
    const ::NRadEngine::Cint16Array & operator=(const ::NRadEngine::Cint16Array &);
public:
    static const ::NRadEngine::Cint16Array::CDef & Definition();
    const ::NRadEngine::Cint16Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cint16Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cint16Array) == 16, "sizeof NRadEngine::Cint16Array");
static_assert(sizeof(::NRadEngine::Cint16Array::CDef) == 48, "sizeof NRadEngine::Cint16Array::CDef");
namespace NRadEngine {
class Cint32Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    int data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cint32Wrapper::CDef & Definition();
    Cint32Wrapper(const ::NRadEngine::Cint32Wrapper::CDef &, unsigned short);
    Cint32Wrapper();
    operator int &();
    operator const int &() const;
};
}
static_assert(sizeof(::NRadEngine::Cint32Wrapper) == 4, "sizeof NRadEngine::Cint32Wrapper");
static_assert(offsetof(::NRadEngine::Cint32Wrapper, data) == 0, "offsetof NRadEngine::Cint32Wrapper::data");
static_assert(sizeof(::NRadEngine::Cint32Wrapper::CDef) == 32, "sizeof NRadEngine::Cint32Wrapper::CDef");
namespace NRadEngine {
class Cint32Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cint32Array(const ::NRadEngine::Cint32Array &);
public:
    Cint32Array(const ::NRadEngine::Cint32Array::CDef &, unsigned __int64);
    Cint32Array();
private:
    const ::NRadEngine::Cint32Array & operator=(const ::NRadEngine::Cint32Array &);
public:
    static const ::NRadEngine::Cint32Array::CDef & Definition();
    const ::NRadEngine::Cint32Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cint32Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cint32Array) == 16, "sizeof NRadEngine::Cint32Array");
static_assert(sizeof(::NRadEngine::Cint32Array::CDef) == 48, "sizeof NRadEngine::Cint32Array::CDef");
namespace NRadEngine {
class Cint64Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    __int64 data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cint64Wrapper::CDef & Definition();
    Cint64Wrapper(const ::NRadEngine::Cint64Wrapper::CDef &, unsigned short);
    Cint64Wrapper();
    operator __int64 &();
    operator const __int64 &() const;
};
}
static_assert(sizeof(::NRadEngine::Cint64Wrapper) == 8, "sizeof NRadEngine::Cint64Wrapper");
static_assert(offsetof(::NRadEngine::Cint64Wrapper, data) == 0, "offsetof NRadEngine::Cint64Wrapper::data");
static_assert(sizeof(::NRadEngine::Cint64Wrapper::CDef) == 32, "sizeof NRadEngine::Cint64Wrapper::CDef");
namespace NRadEngine {
class Cint64Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cint64Array(const ::NRadEngine::Cint64Array &);
public:
    Cint64Array(const ::NRadEngine::Cint64Array::CDef &, unsigned __int64);
    Cint64Array();
private:
    const ::NRadEngine::Cint64Array & operator=(const ::NRadEngine::Cint64Array &);
public:
    static const ::NRadEngine::Cint64Array::CDef & Definition();
    const ::NRadEngine::Cint64Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cint64Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cint64Array) == 16, "sizeof NRadEngine::Cint64Array");
static_assert(sizeof(::NRadEngine::Cint64Array::CDef) == 48, "sizeof NRadEngine::Cint64Array::CDef");
namespace NRadEngine {
class Cuint8Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    unsigned char data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cuint8Wrapper::CDef & Definition();
    Cuint8Wrapper(const ::NRadEngine::Cuint8Wrapper::CDef &, unsigned short);
    Cuint8Wrapper();
    operator unsigned char &();
    operator const unsigned char &() const;
};
}
static_assert(sizeof(::NRadEngine::Cuint8Wrapper) == 1, "sizeof NRadEngine::Cuint8Wrapper");
static_assert(offsetof(::NRadEngine::Cuint8Wrapper, data) == 0, "offsetof NRadEngine::Cuint8Wrapper::data");
static_assert(sizeof(::NRadEngine::Cuint8Wrapper::CDef) == 32, "sizeof NRadEngine::Cuint8Wrapper::CDef");
namespace NRadEngine {
class Cuint8Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cuint8Array(const ::NRadEngine::Cuint8Array &);
public:
    Cuint8Array(const ::NRadEngine::Cuint8Array::CDef &, unsigned __int64);
    Cuint8Array();
private:
    const ::NRadEngine::Cuint8Array & operator=(const ::NRadEngine::Cuint8Array &);
public:
    static const ::NRadEngine::Cuint8Array::CDef & Definition();
    const ::NRadEngine::Cuint8Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cuint8Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cuint8Array) == 16, "sizeof NRadEngine::Cuint8Array");
static_assert(sizeof(::NRadEngine::Cuint8Array::CDef) == 48, "sizeof NRadEngine::Cuint8Array::CDef");
namespace NRadEngine {
class Cuint16Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    unsigned short data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cuint16Wrapper::CDef & Definition();
    Cuint16Wrapper(const ::NRadEngine::Cuint16Wrapper::CDef &, unsigned short);
    Cuint16Wrapper();
    operator unsigned short &();
    operator const unsigned short &() const;
};
}
static_assert(sizeof(::NRadEngine::Cuint16Wrapper) == 2, "sizeof NRadEngine::Cuint16Wrapper");
static_assert(offsetof(::NRadEngine::Cuint16Wrapper, data) == 0, "offsetof NRadEngine::Cuint16Wrapper::data");
static_assert(sizeof(::NRadEngine::Cuint16Wrapper::CDef) == 32, "sizeof NRadEngine::Cuint16Wrapper::CDef");
namespace NRadEngine {
class Cuint16Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cuint16Array(const ::NRadEngine::Cuint16Array &);
public:
    Cuint16Array(const ::NRadEngine::Cuint16Array::CDef &, unsigned __int64);
    Cuint16Array();
private:
    const ::NRadEngine::Cuint16Array & operator=(const ::NRadEngine::Cuint16Array &);
public:
    static const ::NRadEngine::Cuint16Array::CDef & Definition();
    const ::NRadEngine::Cuint16Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cuint16Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cuint16Array) == 16, "sizeof NRadEngine::Cuint16Array");
static_assert(sizeof(::NRadEngine::Cuint16Array::CDef) == 48, "sizeof NRadEngine::Cuint16Array::CDef");
namespace NRadEngine {
class Cuint32Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    unsigned int data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cuint32Wrapper::CDef & Definition();
    Cuint32Wrapper(const ::NRadEngine::Cuint32Wrapper::CDef &, unsigned short);
    Cuint32Wrapper();
    operator unsigned int &();
    operator const unsigned int &() const;
};
}
static_assert(sizeof(::NRadEngine::Cuint32Wrapper) == 4, "sizeof NRadEngine::Cuint32Wrapper");
static_assert(offsetof(::NRadEngine::Cuint32Wrapper, data) == 0, "offsetof NRadEngine::Cuint32Wrapper::data");
static_assert(sizeof(::NRadEngine::Cuint32Wrapper::CDef) == 32, "sizeof NRadEngine::Cuint32Wrapper::CDef");
namespace NRadEngine {
class Cuint32Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cuint32Array(const ::NRadEngine::Cuint32Array &);
public:
    Cuint32Array(const ::NRadEngine::Cuint32Array::CDef &, unsigned __int64);
    Cuint32Array();
private:
    const ::NRadEngine::Cuint32Array & operator=(const ::NRadEngine::Cuint32Array &);
public:
    static const ::NRadEngine::Cuint32Array::CDef & Definition();
    const ::NRadEngine::Cuint32Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cuint32Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cuint32Array) == 16, "sizeof NRadEngine::Cuint32Array");
static_assert(sizeof(::NRadEngine::Cuint32Array::CDef) == 48, "sizeof NRadEngine::Cuint32Array::CDef");
namespace NRadEngine {
class Cuint64Wrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    unsigned __int64 data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::Cuint64Wrapper::CDef & Definition();
    Cuint64Wrapper(const ::NRadEngine::Cuint64Wrapper::CDef &, unsigned short);
    Cuint64Wrapper();
    operator unsigned __int64 &();
    operator const unsigned __int64 &() const;
};
}
static_assert(sizeof(::NRadEngine::Cuint64Wrapper) == 8, "sizeof NRadEngine::Cuint64Wrapper");
static_assert(offsetof(::NRadEngine::Cuint64Wrapper, data) == 0, "offsetof NRadEngine::Cuint64Wrapper::data");
static_assert(sizeof(::NRadEngine::Cuint64Wrapper::CDef) == 32, "sizeof NRadEngine::Cuint64Wrapper::CDef");
namespace NRadEngine {
class Cuint64Array : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    Cuint64Array(const ::NRadEngine::Cuint64Array &);
public:
    Cuint64Array(const ::NRadEngine::Cuint64Array::CDef &, unsigned __int64);
    Cuint64Array();
private:
    const ::NRadEngine::Cuint64Array & operator=(const ::NRadEngine::Cuint64Array &);
public:
    static const ::NRadEngine::Cuint64Array::CDef & Definition();
    const ::NRadEngine::Cuint64Wrapper & operator[](unsigned __int64) const;
    ::NRadEngine::Cuint64Wrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::Cuint64Array) == 16, "sizeof NRadEngine::Cuint64Array");
static_assert(sizeof(::NRadEngine::Cuint64Array::CDef) == 48, "sizeof NRadEngine::Cuint64Array::CDef");
namespace NRadEngine {
class CbyteWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    unsigned char data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CbyteWrapper::CDef & Definition();
    CbyteWrapper(const ::NRadEngine::CbyteWrapper::CDef &, unsigned short);
    CbyteWrapper();
    operator unsigned char &();
    operator const unsigned char &() const;
};
}
static_assert(sizeof(::NRadEngine::CbyteWrapper) == 1, "sizeof NRadEngine::CbyteWrapper");
static_assert(offsetof(::NRadEngine::CbyteWrapper, data) == 0, "offsetof NRadEngine::CbyteWrapper::data");
static_assert(sizeof(::NRadEngine::CbyteWrapper::CDef) == 32, "sizeof NRadEngine::CbyteWrapper::CDef");
namespace NRadEngine {
class CbyteArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CbyteArray(const ::NRadEngine::CbyteArray &);
public:
    CbyteArray(const ::NRadEngine::CbyteArray::CDef &, unsigned __int64);
    CbyteArray();
private:
    const ::NRadEngine::CbyteArray & operator=(const ::NRadEngine::CbyteArray &);
public:
    static const ::NRadEngine::CbyteArray::CDef & Definition();
    const ::NRadEngine::CbyteWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CbyteWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CbyteArray) == 16, "sizeof NRadEngine::CbyteArray");
static_assert(sizeof(::NRadEngine::CbyteArray::CDef) == 48, "sizeof NRadEngine::CbyteArray::CDef");
namespace NRadEngine {
class CrealWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    float data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CrealWrapper::CDef & Definition();
    CrealWrapper(const ::NRadEngine::CrealWrapper::CDef &, unsigned short);
    CrealWrapper();
    operator float &();
    operator const float &() const;
};
}
static_assert(sizeof(::NRadEngine::CrealWrapper) == 4, "sizeof NRadEngine::CrealWrapper");
static_assert(offsetof(::NRadEngine::CrealWrapper, data) == 0, "offsetof NRadEngine::CrealWrapper::data");
static_assert(sizeof(::NRadEngine::CrealWrapper::CDef) == 32, "sizeof NRadEngine::CrealWrapper::CDef");
namespace NRadEngine {
class CrealArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CrealArray(const ::NRadEngine::CrealArray &);
public:
    CrealArray(const ::NRadEngine::CrealArray::CDef &, unsigned __int64);
    CrealArray();
private:
    const ::NRadEngine::CrealArray & operator=(const ::NRadEngine::CrealArray &);
public:
    static const ::NRadEngine::CrealArray::CDef & Definition();
    const ::NRadEngine::CrealWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CrealWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CrealArray) == 16, "sizeof NRadEngine::CrealArray");
static_assert(sizeof(::NRadEngine::CrealArray::CDef) == 48, "sizeof NRadEngine::CrealArray::CDef");
namespace NRadEngine {
class CC2VectorWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::C2Vector data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CC2VectorWrapper::CDef & Definition();
    CC2VectorWrapper(const ::NRadEngine::CC2VectorWrapper::CDef &, unsigned short);
    CC2VectorWrapper();
    operator ::NRadEngine::C2Vector &();
    operator const ::NRadEngine::C2Vector &() const;
};
}
static_assert(sizeof(::NRadEngine::CC2VectorWrapper) == 8, "sizeof NRadEngine::CC2VectorWrapper");
static_assert(offsetof(::NRadEngine::CC2VectorWrapper, data) == 0, "offsetof NRadEngine::CC2VectorWrapper::data");
static_assert(sizeof(::NRadEngine::CC2VectorWrapper::CDef) == 32, "sizeof NRadEngine::CC2VectorWrapper::CDef");
namespace NRadEngine {
class CC2VectorArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CC2VectorArray(const ::NRadEngine::CC2VectorArray &);
public:
    CC2VectorArray(const ::NRadEngine::CC2VectorArray::CDef &, unsigned __int64);
    CC2VectorArray();
private:
    const ::NRadEngine::CC2VectorArray & operator=(const ::NRadEngine::CC2VectorArray &);
public:
    static const ::NRadEngine::CC2VectorArray::CDef & Definition();
    const ::NRadEngine::CC2VectorWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CC2VectorWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CC2VectorArray) == 16, "sizeof NRadEngine::CC2VectorArray");
static_assert(sizeof(::NRadEngine::CC2VectorArray::CDef) == 48, "sizeof NRadEngine::CC2VectorArray::CDef");
namespace NRadEngine {
class CC3VectorWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::C3Vector data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CC3VectorWrapper::CDef & Definition();
    CC3VectorWrapper(const ::NRadEngine::CC3VectorWrapper::CDef &, unsigned short);
    CC3VectorWrapper();
    operator ::NRadEngine::C3Vector &();
    operator const ::NRadEngine::C3Vector &() const;
};
}
static_assert(sizeof(::NRadEngine::CC3VectorWrapper) == 12, "sizeof NRadEngine::CC3VectorWrapper");
static_assert(offsetof(::NRadEngine::CC3VectorWrapper, data) == 0, "offsetof NRadEngine::CC3VectorWrapper::data");
static_assert(sizeof(::NRadEngine::CC3VectorWrapper::CDef) == 32, "sizeof NRadEngine::CC3VectorWrapper::CDef");
namespace NRadEngine {
class CC3VectorArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CC3VectorArray(const ::NRadEngine::CC3VectorArray &);
public:
    CC3VectorArray(const ::NRadEngine::CC3VectorArray::CDef &, unsigned __int64);
    CC3VectorArray();
private:
    const ::NRadEngine::CC3VectorArray & operator=(const ::NRadEngine::CC3VectorArray &);
public:
    static const ::NRadEngine::CC3VectorArray::CDef & Definition();
    const ::NRadEngine::CC3VectorWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CC3VectorWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CC3VectorArray) == 16, "sizeof NRadEngine::CC3VectorArray");
static_assert(sizeof(::NRadEngine::CC3VectorArray::CDef) == 48, "sizeof NRadEngine::CC3VectorArray::CDef");
namespace NRadEngine {
class CC4VectorWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::C4Vector data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CC4VectorWrapper::CDef & Definition();
    CC4VectorWrapper(const ::NRadEngine::CC4VectorWrapper::CDef &, unsigned short);
    CC4VectorWrapper();
    operator ::NRadEngine::C4Vector &();
    operator const ::NRadEngine::C4Vector &() const;
};
}
static_assert(sizeof(::NRadEngine::CC4VectorWrapper) == 16, "sizeof NRadEngine::CC4VectorWrapper");
static_assert(offsetof(::NRadEngine::CC4VectorWrapper, data) == 0, "offsetof NRadEngine::CC4VectorWrapper::data");
static_assert(sizeof(::NRadEngine::CC4VectorWrapper::CDef) == 32, "sizeof NRadEngine::CC4VectorWrapper::CDef");
namespace NRadEngine {
class CC4VectorArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CC4VectorArray(const ::NRadEngine::CC4VectorArray &);
public:
    CC4VectorArray(const ::NRadEngine::CC4VectorArray::CDef &, unsigned __int64);
    CC4VectorArray();
private:
    const ::NRadEngine::CC4VectorArray & operator=(const ::NRadEngine::CC4VectorArray &);
public:
    static const ::NRadEngine::CC4VectorArray::CDef & Definition();
    const ::NRadEngine::CC4VectorWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CC4VectorWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CC4VectorArray) == 16, "sizeof NRadEngine::CC4VectorArray");
static_assert(sizeof(::NRadEngine::CC4VectorArray::CDef) == 48, "sizeof NRadEngine::CC4VectorArray::CDef");
namespace NRadEngine {
class CsymbolWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CSymbol64 data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CsymbolWrapper::CDef & Definition();
    CsymbolWrapper(const ::NRadEngine::CsymbolWrapper::CDef &, unsigned short);
    CsymbolWrapper();
    operator ::NRadEngine::CSymbol64 &();
    operator const ::NRadEngine::CSymbol64 &() const;
};
}
static_assert(sizeof(::NRadEngine::CsymbolWrapper) == 8, "sizeof NRadEngine::CsymbolWrapper");
static_assert(offsetof(::NRadEngine::CsymbolWrapper, data) == 0, "offsetof NRadEngine::CsymbolWrapper::data");
static_assert(sizeof(::NRadEngine::CsymbolWrapper::CDef) == 32, "sizeof NRadEngine::CsymbolWrapper::CDef");
namespace NRadEngine {
class CsymbolArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CsymbolArray(const ::NRadEngine::CsymbolArray &);
public:
    CsymbolArray(const ::NRadEngine::CsymbolArray::CDef &, unsigned __int64);
    CsymbolArray();
private:
    const ::NRadEngine::CsymbolArray & operator=(const ::NRadEngine::CsymbolArray &);
public:
    static const ::NRadEngine::CsymbolArray::CDef & Definition();
    const ::NRadEngine::CsymbolWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CsymbolWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CsymbolArray) == 16, "sizeof NRadEngine::CsymbolArray");
static_assert(sizeof(::NRadEngine::CsymbolArray::CDef) == 48, "sizeof NRadEngine::CsymbolArray::CDef");
namespace NRadEngine {
class CsymbolSortArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CsymbolSortArray(const ::NRadEngine::CsymbolSortArray &);
public:
    CsymbolSortArray(const ::NRadEngine::CsymbolSortArray::CDef &, unsigned __int64);
    CsymbolSortArray();
private:
    const ::NRadEngine::CsymbolSortArray & operator=(const ::NRadEngine::CsymbolSortArray &);
public:
    static const ::NRadEngine::CsymbolSortArray::CDef & Definition();
    const ::NRadEngine::CsymbolWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CsymbolWrapper & operator[](unsigned __int64);
    static __int64 Compare(const ::NRadEngine::CsymbolWrapper &, ::NRadEngine::CSymbol64);
    static __int64 Compare(const ::NRadEngine::CsymbolWrapper &, const ::NRadEngine::CsymbolWrapper &);
    void Sort();
    unsigned __int64 IndexOf(::NRadEngine::CSymbol64) const;
    unsigned int InsertIndex(::NRadEngine::CSymbol64, unsigned __int64 &) const;
    const ::NRadEngine::CsymbolWrapper * Find(::NRadEngine::CSymbol64) const;
    unsigned int Find(const ::NRadEngine::CsymbolWrapper * &, ::NRadEngine::CSymbol64) const;
    unsigned int Find(::NRadEngine::CDynTarget<::NRadEngine::CsymbolWrapper> &, ::NRadEngine::CSymbol64);
    unsigned int FindOrAdd(::NRadEngine::CDynTarget<::NRadEngine::CsymbolWrapper> &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CsymbolSortArray) == 16, "sizeof NRadEngine::CsymbolSortArray");
static_assert(sizeof(::NRadEngine::CsymbolSortArray::CDef) == 48, "sizeof NRadEngine::CsymbolSortArray::CDef");
namespace NRadEngine {
class CsoundsymbolWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CSoundSymbol data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CsoundsymbolWrapper::CDef & Definition();
    CsoundsymbolWrapper(const ::NRadEngine::CsoundsymbolWrapper::CDef &, unsigned short);
    CsoundsymbolWrapper();
    operator ::NRadEngine::CSoundSymbol &();
    operator const ::NRadEngine::CSoundSymbol &() const;
};
}
static_assert(sizeof(::NRadEngine::CsoundsymbolWrapper) == 4, "sizeof NRadEngine::CsoundsymbolWrapper");
static_assert(offsetof(::NRadEngine::CsoundsymbolWrapper, data) == 0, "offsetof NRadEngine::CsoundsymbolWrapper::data");
static_assert(sizeof(::NRadEngine::CsoundsymbolWrapper::CDef) == 32, "sizeof NRadEngine::CsoundsymbolWrapper::CDef");
namespace NRadEngine {
class CsoundsymbolArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CsoundsymbolArray(const ::NRadEngine::CsoundsymbolArray &);
public:
    CsoundsymbolArray(const ::NRadEngine::CsoundsymbolArray::CDef &, unsigned __int64);
    CsoundsymbolArray();
private:
    const ::NRadEngine::CsoundsymbolArray & operator=(const ::NRadEngine::CsoundsymbolArray &);
public:
    static const ::NRadEngine::CsoundsymbolArray::CDef & Definition();
    const ::NRadEngine::CsoundsymbolWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CsoundsymbolWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CsoundsymbolArray) == 16, "sizeof NRadEngine::CsoundsymbolArray");
static_assert(sizeof(::NRadEngine::CsoundsymbolArray::CDef) == 48, "sizeof NRadEngine::CsoundsymbolArray::CDef");
namespace NRadEngine {
class CAssetNameWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CSymbol64 data;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CAssetNameWrapper::CDef & Definition();
    CAssetNameWrapper(const ::NRadEngine::CAssetNameWrapper::CDef &, unsigned short);
    CAssetNameWrapper();
    operator ::NRadEngine::CSymbol64 &();
    operator const ::NRadEngine::CSymbol64 &() const;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CAssetNameWrapper) == 8, "sizeof NRadEngine::CAssetNameWrapper");
static_assert(offsetof(::NRadEngine::CAssetNameWrapper, data) == 0, "offsetof NRadEngine::CAssetNameWrapper::data");
static_assert(sizeof(::NRadEngine::CAssetNameWrapper::CDef) == 32, "sizeof NRadEngine::CAssetNameWrapper::CDef");
namespace NRadEngine {
class CAssetNameArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAssetNameArray(const ::NRadEngine::CAssetNameArray &);
public:
    CAssetNameArray(const ::NRadEngine::CAssetNameArray::CDef &, unsigned __int64);
    CAssetNameArray();
private:
    const ::NRadEngine::CAssetNameArray & operator=(const ::NRadEngine::CAssetNameArray &);
public:
    static const ::NRadEngine::CAssetNameArray::CDef & Definition();
    const ::NRadEngine::CAssetNameWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CAssetNameWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CAssetNameArray) == 16, "sizeof NRadEngine::CAssetNameArray");
static_assert(sizeof(::NRadEngine::CAssetNameArray::CDef) == 48, "sizeof NRadEngine::CAssetNameArray::CDef");
namespace NRadEngine {
class CAssetIDWrapper : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    ::NRadEngine::CAssetID assetid;
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CAssetIDWrapper::CDef & Definition();
    CAssetIDWrapper(const ::NRadEngine::CAssetIDWrapper::CDef &, unsigned short);
    CAssetIDWrapper();
    operator ::NRadEngine::CAssetID &();
    operator const ::NRadEngine::CAssetID &() const;
    void Initialize();
};
}
static_assert(sizeof(::NRadEngine::CAssetIDWrapper) == 16, "sizeof NRadEngine::CAssetIDWrapper");
static_assert(offsetof(::NRadEngine::CAssetIDWrapper, assetid) == 0, "offsetof NRadEngine::CAssetIDWrapper::assetid");
static_assert(sizeof(::NRadEngine::CAssetIDWrapper::CDef) == 32, "sizeof NRadEngine::CAssetIDWrapper::CDef");
namespace NRadEngine {
class CAssetIDArray : public ::NRadEngine::CDynArray {
public:
    class CDef : public ::NRadEngine::CDynArray::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned __int64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CAssetIDArray(const ::NRadEngine::CAssetIDArray &);
public:
    CAssetIDArray(const ::NRadEngine::CAssetIDArray::CDef &, unsigned __int64);
    CAssetIDArray();
private:
    const ::NRadEngine::CAssetIDArray & operator=(const ::NRadEngine::CAssetIDArray &);
public:
    static const ::NRadEngine::CAssetIDArray::CDef & Definition();
    const ::NRadEngine::CAssetIDWrapper & operator[](unsigned __int64) const;
    ::NRadEngine::CAssetIDWrapper & operator[](unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CAssetIDArray) == 16, "sizeof NRadEngine::CAssetIDArray");
static_assert(sizeof(::NRadEngine::CAssetIDArray::CDef) == 48, "sizeof NRadEngine::CAssetIDArray::CDef");
