#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/error/errormacros.h"
#include <stddef.h>
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { class CMemBlockAttach; }
namespace NRadEngine { class CString; }

namespace NRadEngine {
template <class T0, template <class> class C0> class CSet;
template <class K, class V> class CMap;
template <class K, class V> class CMapXT;
template <class T> class CSimpleTable;
template <class T> class CTable;
class CGameSaveStreamInspector {
public:
    ::NRadEngine::CGameSaveStream & stream;
    unsigned int allowallocation;
    ::NRadEngine::SPad<4> pad_;
    CGameSaveStreamInspector(::NRadEngine::CGameSaveStream &);
    unsigned int AllowAllocation() const;
    void SetAllowAllocation(unsigned int);
    int Inspect(char &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned char &, ::NRadEngine::CSymbol64);
    int Inspect(short &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned short &, ::NRadEngine::CSymbol64);
    int Inspect(int &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned int &, ::NRadEngine::CSymbol64);
    int Inspect(__int64 &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned __int64 &, ::NRadEngine::CSymbol64);
    int Inspect(float &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSoundSymbol &, ::NRadEngine::CSymbol64);
    template <unsigned __int64 N> int Inspect(::NRadEngine::SPad<N> &, ::NRadEngine::CSymbol64) { return 0; }
    int Inspect(::NRadEngine::CMemBlock &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CMemBlockAttach &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CString &, ::NRadEngine::CSymbol64);
    template <class T> int Inspect(::NRadEngine::CTable<T> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
    template <class T> int Inspect(::NRadEngine::CTableXT<T> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
    template <class T, __int64 N> int Inspect(::NRadEngine::CFlagsT<T, N> &, ::NRadEngine::CSymbol64);
    template <unsigned __int64 N> int Inspect(char (&)[N], ::NRadEngine::CSymbol64);
    template <unsigned __int64 N> int Inspect(::NRadEngine::CSymbol64 (&)[N], ::NRadEngine::CSymbol64);
    template <class T, __int64 N> int Inspect(T (&)[N], ::NRadEngine::CSymbol64);
    template <class T> int Inspect(const T &value, ::NRadEngine::CSymbol64 name) { return Inspect(const_cast<T &>(value), name); }
    template <class T> int Inspect(::NRadEngine::CSet<T, ::NRadEngine::CTable> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
    template <class K, class V> int Inspect(::NRadEngine::CMap<K, V> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
    template <class K, class V> int Inspect(::NRadEngine::CMapXT<K, V> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
    template <class T> int Inspect(::NRadEngine::CSimpleTable<T> &table, ::NRadEngine::CSymbol64) { return InspectSimpleTable(table); }
    template <class T> int Inspect(T &value, ::NRadEngine::CSymbol64, void * = 0) { return value.Inspect(*this); }
    template <::NRadEngine::ETimeUnits U, class T> int InspectTime(T &value, ::NRadEngine::CSymbol64 name) { return Inspect(value, name); }
    template <class T0> int InspectFlagBit(T0 &value, T0 mask, CSymbol64) {
        T0 &newvalue = value;
        T0 newmask = mask;
        stream.Copy(newvalue);
        stream.Copy(newmask);
        if (stream.Loading())
            value = (value & ~newmask) | (newvalue & newmask);
        return 0;
    }
protected:
    template <class T0> int InspectTable(T0 &table) {
        unsigned __int64 used = table.Used();
        unsigned __int64 maxused = table.Allocated();
        stream.Copy(used);
        if (stream.Loading()) {
            if (used > maxused && allowallocation) {
                table.Reserve(used - maxused);
                maxused = used;
            }
            unsigned __int64 newused = CMath::Min(used, maxused);
            table.SetUsed(0, 0);
            for (unsigned __int64 i = 0; i < newused; i++)
                table.Grow();
        }
        for (unsigned __int64 i = 0; i < used && i < maxused; i++) {
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], RAD_SYM("table[i]")));
        }
        for (unsigned __int64 i = maxused; i < used; i++) {
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[maxused - 1], RAD_SYM("table[maxused - 1]")));
        }
        return 0;
    }
    template <class T0> int InspectSimpleTable(T0 &table) {
        unsigned __int64 used = table.Used();
        unsigned __int64 maxused = table.Max();
        stream.Copy(used);
        if (stream.Loading()) {
            if (used > maxused && allowallocation) {
                table.Resize(used - maxused, 0);
                maxused = used;
            }
            table.SetUsed(CMath::Min(used, maxused));
        }
        for (unsigned __int64 i = 0; i < used && i < maxused; i++) {
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], RAD_SYM("table[i]")));
        }
        for (unsigned __int64 i = maxused; i < used; i++) {
            RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[maxused - 1], RAD_SYM("table[maxused - 1]")));
        }
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CGameSaveStreamInspector) == 16, "sizeof NRadEngine::CGameSaveStreamInspector");
static_assert(offsetof(::NRadEngine::CGameSaveStreamInspector, allowallocation) == 8, "offsetof NRadEngine::CGameSaveStreamInspector::allowallocation");
static_assert(offsetof(::NRadEngine::CGameSaveStreamInspector, pad_) == 12, "offsetof NRadEngine::CGameSaveStreamInspector::pad_");
#include "game/cgamesavestream.h"
namespace NRadEngine {
inline CGameSaveStreamInspector::CGameSaveStreamInspector(CGameSaveStream &s) : stream(s), allowallocation(0) {}
inline void CGameSaveStreamInspector::SetAllowAllocation(unsigned int allow) { allowallocation = allow; }

inline int CGameSaveStreamInspector::Inspect(char &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(unsigned char &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(short &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(unsigned short &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(int &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(unsigned int &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(__int64 &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(unsigned __int64 &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(float &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(CSymbol64 &value, CSymbol64) { stream.Copy(value); return 0; }
inline int CGameSaveStreamInspector::Inspect(CSoundSymbol &value, CSymbol64) { stream.Copy(value); return 0; }

template <class T, __int64 N> int CGameSaveStreamInspector::Inspect(CFlagsT<T, N> &value, CSymbol64) {
    stream.Copy(value);
    return 0;
}
template <unsigned __int64 N> int CGameSaveStreamInspector::Inspect(char (&value)[N], CSymbol64) {
    stream.CopyBuffer(value, N);
    return 0;
}
template <unsigned __int64 N> int CGameSaveStreamInspector::Inspect(CSymbol64 (&value)[N], CSymbol64) {
    stream.CopyBuffer(value, sizeof(value));
    return 0;
}
template <class T, __int64 N> int CGameSaveStreamInspector::Inspect(T (&items)[N], CSymbol64) {
    for (unsigned __int64 i = 0; i < N; ++i)
        RAD_RETURN_ON_ERROR(::NRadEngine::Inspect(*this, items[i], RAD_SYM("items[i]")));
    return 0;
}
}
