#pragma once

#include "containers/csimpletable.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/os/csysstring.h"
#include "essentials/csymbol64.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "essentials/padding.h"

namespace NRadEngine {
class CAllocator;
class CSoundSymbol;
template <class T, class U> void SetNodeData(void *data, int offset, void *value) {
    U *member = (U *)((char *)data + offset);
    *member = (U)*(T *)value;
}
template <> inline void SetNodeData<const char *, CSymbol64>(void *data, int offset, void *value) {
    CSymbol64 *member = (CSymbol64 *)((char *)data + offset);
    *member = CSymbol64(CSymbol64::CalculateSymbolValue(*(const char **)value, -1, 1, (unsigned __int64)-1, 1));
}
template <> inline void SetNodeData<const char *, CSoundSymbol>(void *data, int offset, void *value) {
    CSoundSymbol *member = (CSoundSymbol *)((char *)data + offset);
    *member = CSoundSymbol(CSoundSymbol::CalculateSymbolValue(*(const char **)value));
}
template <> inline void SetNodeData<CFixedStringT<64>, const char *>(void *data, int offset, void *value) {
    const char * *member = (const char * *)((char *)data + offset);
    *member = ((CFixedStringT<64> *)value)->Ascii();
}
template <> inline void SetNodeData<CFixedStringT<64>, CSymbol64>(void *data, int offset, void *value) {
    CSymbol64 *member = (CSymbol64 *)((char *)data + offset);
    *member = CSymbol64(CSymbol64::CalculateSymbolValue(((CFixedStringT<64> *)value)->Ascii(), -1, 1, (unsigned __int64)-1, 1));
}
template <> inline void SetNodeData<CFixedStringT<64>, CSoundSymbol>(void *data, int offset, void *value) {
    CSoundSymbol *member = (CSoundSymbol *)((char *)data + offset);
    *member = CSoundSymbol(CSoundSymbol::CalculateSymbolValue(((CFixedStringT<64> *)value)->Ascii()));
}
#define RAD_NO_NODE_DATA(T, U) template <> inline void SetNodeData<T, U>(void *, int, void *) {}
#define RAD_NO_NODE_DATA_NUMBERS(T) \
    RAD_NO_NODE_DATA(T, float) RAD_NO_NODE_DATA(T, char) RAD_NO_NODE_DATA(T, short) RAD_NO_NODE_DATA(T, int) RAD_NO_NODE_DATA(T, __int64) \
    RAD_NO_NODE_DATA(T, unsigned char) RAD_NO_NODE_DATA(T, unsigned short) RAD_NO_NODE_DATA(T, unsigned int) RAD_NO_NODE_DATA(T, unsigned __int64)
#define RAD_NO_NODE_DATA_TEXT(T) \
    RAD_NO_NODE_DATA(T, CSymbol64) RAD_NO_NODE_DATA(T, CSoundSymbol) RAD_NO_NODE_DATA(T, const char *) RAD_NO_NODE_DATA(T, CFixedStringT<64>)
RAD_NO_NODE_DATA_NUMBERS(const char *)
RAD_NO_NODE_DATA_NUMBERS(CFixedStringT<64>)
RAD_NO_NODE_DATA(CSymbol64, const char *)
RAD_NO_NODE_DATA(CSymbol64, CSoundSymbol)
RAD_NO_NODE_DATA_NUMBERS(CSymbol64)
RAD_NO_NODE_DATA(CSymbol64, CFixedStringT<64>)
RAD_NO_NODE_DATA(CSoundSymbol, const char *)
RAD_NO_NODE_DATA(CSoundSymbol, CSymbol64)
RAD_NO_NODE_DATA_NUMBERS(CSoundSymbol)
RAD_NO_NODE_DATA(CSoundSymbol, CFixedStringT<64>)
RAD_NO_NODE_DATA_TEXT(int)
RAD_NO_NODE_DATA_TEXT(float)
RAD_NO_NODE_DATA_TEXT(bool)
#undef RAD_NO_NODE_DATA_TEXT
#undef RAD_NO_NODE_DATA_NUMBERS
#undef RAD_NO_NODE_DATA
template <class T> class CBindingsOffsetOfInspector {
public:
    CSimpleTable<CSymbol64> path;
    int *offset;
    void (**function)(void *, int, void *);
    CBindingsOffsetOfInspector(const char *, CAllocator &);
    int Inspect(char &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(unsigned char &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(short &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(unsigned short &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(int &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(unsigned int &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(__int64 &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(unsigned __int64 &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(float &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(CSymbol64 &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(CSoundSymbol &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    int Inspect(const char *&v, CSymbol64 name) { return InspectPrimitive(v, name); }
    template <unsigned __int64 N> int Inspect(CFixedStringT<N> &v, CSymbol64 name) { return InspectPrimitive(v, name); }
    template <unsigned __int64 N> int Inspect(SPad<N> &, CSymbol64) { return 0; }
    template <class U> int InspectFlagBit(U &, U, CSymbol64) { return 0; }
    template <ETimeUnits N, class U> int InspectTime(U &v, CSymbol64 name) { return Inspect(v, name); }
    template <class U> int Inspect(CFlagsT<U, 1> &, CSymbol64) { return 0; }
    template <class U> int Inspect(U &value, CSymbol64 name);
    template <class U, unsigned __int64 N> int Inspect(U (&value)[N], CSymbol64 name) {
        if (name == kEmptySymbol) {
            RAD_CHECK_RETURN(InspectArray(value));
        } else if (path.Used() < path.Max() && name == path.GetLast()) {
            path.Grow();
            RAD_CHECK_RETURN(InspectArray(value));
        }
        return 0;
    }

protected:
    template <class U, unsigned __int64 N> int InspectArray(U (&value)[N]) {
        CFixedStringT<16> name;
        for (unsigned int i = 0; i < N; ++i) {
            name.SPrintF("%u", i);
            RAD_CHECK_RETURN(Inspect(value[i], name.ToSymbol(1, 0)));
        }
        return 0;
    }
    template <class U> int InspectPrimitive(U &value, CSymbol64 name) {
        if (path.Used() == path.Max() && name == path.GetLast()) {
            *offset = (int)(__int64)&value;
            *function = &SetNodeData<T, U>;
        }
        return 0;
    }
};

template <class T> CBindingsOffsetOfInspector<T>::CBindingsOffsetOfInspector(const char *varname, CAllocator &alloc) {
    RAD_ASSERT(CSysString::Length(varname) > 0);
    path.Init(CSysString::Count(varname, '.', 0, 0, (unsigned __int64)-1) + 1, 0, &alloc);
    CSysString::Split(varname, '.', [this](const char *str, unsigned __int64 length) {
        path.Grow(CSymbol64(CSymbol64::CalculateSymbolValue(str, -1, 1, length, 1)));
    });
    path.SetUsed(1);
}

template <class T> template <class U> int CBindingsOffsetOfInspector<T>::Inspect(U &value, CSymbol64 name) {
    if (path.Used() < path.Max() && name == path.GetLast()) {
        path.Grow();
        RAD_CHECK_RETURN(value.Inspect(*this));
    }
    return 0;
}
}
