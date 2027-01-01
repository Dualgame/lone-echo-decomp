#pragma once

#include "engine/libs/io/cbinarystreaminspector.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine { class CStream; }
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
class CBinaryStreamInspectorAttach : public ::NRadEngine::CBinaryStreamInspector<1> {
public:
    class CPointerFixupInspector : public ::NRadEngine::CBinaryStreamInspector<1> {
    public:
        CPointerFixupInspector(::NRadEngine::CStream &);
        int Inspect(char &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(unsigned char &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(short &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(unsigned short &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(int &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(unsigned int &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(__int64 &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(unsigned __int64 &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(float &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(::NRadEngine::CSoundSymbol &, ::NRadEngine::CSymbol64) { return 0; }
        int Inspect(::NRadEngine::CMemBlock &, ::NRadEngine::CSymbol64);
        int Inspect(::NRadEngine::CMemBlockAttach &, ::NRadEngine::CSymbol64);
        int Inspect(::NRadEngine::CString &, ::NRadEngine::CSymbol64);
    protected:
        template <class T0> int InspectTable(T0 &table) {
            RAD_RETURN_ON_ERROR(table.Inspect(*this));
            const unsigned __int64 used = table.Used();
            table.Set_(0, used, used, table.Expansion(), 0, CMemoryContext::CurrentPtr());
            if (used == 0)
                return 0;
            decltype(table.GetEntry(0)) items = 0;
            RAD_RETURN_ON_ERROR(Attach(used, items));
            table.SetExternalReadOnly(items, used);
            for (unsigned __int64 i = 0; i < used; i++)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], SInspectName<CSymbol64>::Get("table[i]", RAD_SYM("table[i]"))));
            return 0;
        }
        template <class T0> int InspectMemBlock(T0 &block) {
            RAD_RETURN_ON_ERROR(block.Inspect(*this));
            const unsigned __int64 size = block.Size();
            block.Set_(0, 0, CMemoryContext::CurrentPtr());
            if (size == 0)
                return 0;
            char *memory = 0;
            RAD_RETURN_ON_ERROR(Attach(size, memory));
            block.Attach(memory, size, block.Allocator());
            return 0;
        }
    public:
        template <class T> int Inspect(::NRadEngine::CTable<T> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
        template <class T> int Inspect(::NRadEngine::CTableXT<T> &table, ::NRadEngine::CSymbol64) { return InspectTableXT(table); }
        template <unsigned __int64 N> int Inspect(::NRadEngine::SPad<N> &, ::NRadEngine::CSymbol64) { return 0; }
        template <class T> int Inspect(::NRadEngine::CFlagsT<T, 1> &, ::NRadEngine::CSymbol64) { return 0; }
        template <class T> int InspectFlagBit(T &, T, ::NRadEngine::CSymbol64) { return 0; }
        template <class T> int Inspect(const T &value, ::NRadEngine::CSymbol64 name, void * = 0) { return Inspect(const_cast<T &>(value), name); }
        template <class T> int Inspect(::NRadEngine::CSet<T, ::NRadEngine::CTable> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
        template <class K, class V> int Inspect(::NRadEngine::CMap<K, V> &table, ::NRadEngine::CSymbol64) { return InspectTable(table); }
        template <class K, class V> int Inspect(::NRadEngine::CMapXT<K, V> &table, ::NRadEngine::CSymbol64) { return InspectTableXT(table); }
        template <class T> int Inspect(::NRadEngine::CSimpleTable<T> &table, ::NRadEngine::CSymbol64) { return InspectSimpleTable(table); }
        template <class T, unsigned __int64 N> int Inspect(T (&items)[N], ::NRadEngine::CSymbol64) {
            for (unsigned __int64 i = 0; i < N; i++)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, items[i], RAD_SYM("items[i]")));
            return 0;
        }
        template <unsigned __int64 N> int Inspect(char (&)[N], ::NRadEngine::CSymbol64) { return 0; }
        template <unsigned __int64 N> int Inspect(unsigned int (&)[N], ::NRadEngine::CSymbol64) { return 0; }
        template <unsigned __int64 N> int Inspect(float (&)[N], ::NRadEngine::CSymbol64) { return 0; }
        template <unsigned __int64 N> int Inspect(::NRadEngine::CSymbol64 (&)[N], ::NRadEngine::CSymbol64) { return 0; }
        template <int N, class T> int Inspect(T *const &, ::NRadEngine::CSymbol64, void * = 0) { return 0; }
        template <::NRadEngine::ETimeUnits U, class T> int InspectTime(T &, ::NRadEngine::CSymbol64) { return 0; }
        template <class T0> int Inspect(T0 &value, CSymbol64, void * = 0) {
            RAD_RETURN_ON_ERROR(value.Inspect(*this));
            return 0;
        }
    protected:
        template <class T0> int InspectTableXT(T0 &table) {
            RAD_RETURN_ON_ERROR(table.Inspect(*this));
            const unsigned __int64 used = table.Used();
            table.Set_(0, used, used, table.Expansion(), 0, CMemoryContext::CurrentPtr());
            if (used == 0)
                return 0;
            decltype(table.GetEntry(0)) items = 0;
            RAD_RETURN_ON_ERROR(Attach(used, items));
            table.T0::CTableA::SetExternalReadOnly(items, used);
            for (unsigned __int64 i = 0; i < used; i++)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], SInspectName<CSymbol64>::Get("table[i]", RAD_SYM("table[i]"))));
            return 0;
        }
        template <class T0> int InspectSimpleTable(T0 &);
    };
    CBinaryStreamInspectorAttach(::NRadEngine::CStream &);
    template <class T> int Fixup(T *&p) {
        RAD_RETURN_ON_ERROR(Attach(1, p));
        CPointerFixupInspector fixup(stream);
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(fixup, *p, RAD_SYM("*itemptr")));
        unsigned __int64 pos = stream.GetPos();
        unsigned __int64 size = stream.GetSize();
        if (pos != size)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\io/cbinarystreaminspectorattach.h", 283,
                                              RAD_SYM("RAD:CODE ERROR"), "Attach size (%llu) doesn't match stream size (%llu)", pos, size);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::CBinaryStreamInspectorAttach) == 8, "sizeof NRadEngine::CBinaryStreamInspectorAttach");
static_assert(sizeof(::NRadEngine::CBinaryStreamInspectorAttach::CPointerFixupInspector) == 8, "sizeof NRadEngine::CBinaryStreamInspectorAttach::CPointerFixupInspector");
namespace NRadEngine {
inline CBinaryStreamInspector<1>::CBinaryStreamInspector(CStream &s) : stream(s) {}
inline CBinaryStreamInspectorAttach::CBinaryStreamInspectorAttach(CStream &s) : CBinaryStreamInspector<1>(s) {}
inline int CBinaryStreamInspector<1>::Write(unsigned __int64 size, const char *buffer) { return stream.Write(size, buffer); }
inline int CBinaryStreamInspector<1>::Write(unsigned __int64 size, const unsigned char *buffer) { return Write(size, (const char *)buffer); }
inline int CBinaryStreamInspector<1>::Read(unsigned __int64 size, char *buffer) { return stream.Read(size, buffer, 1); }
inline int CBinaryStreamInspector<1>::Read(unsigned __int64 size, unsigned char *buffer) { return Read(size, (char *)buffer); }
inline int CBinaryStreamInspector<1>::Attach(unsigned __int64 n, char *&p) { return stream.Attach(p, (__int64)n); }
inline CBinaryStreamInspectorAttach::CPointerFixupInspector::CPointerFixupInspector(CStream &s) : CBinaryStreamInspector<1>(s) {}

inline int CBinaryStreamInspectorAttach::CPointerFixupInspector::Inspect(CMemBlock &block, CSymbol64) { return InspectMemBlock(block); }

template <class T0> int CBinaryStreamInspectorAttach::CPointerFixupInspector::InspectSimpleTable(T0 &table) {
    RAD_RETURN_ON_ERROR(table.Inspect(*this));
    const unsigned __int64 used = table.Used();
    if (used == 0)
        return 0;
    char *memory = 0;
    RAD_RETURN_ON_ERROR(Attach(used * sizeof(table[0]), memory));
    table.Attach(memory, used * sizeof(table[0]));
    for (unsigned __int64 i = 0; i < used; i++)
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(*this, table[i], SInspectName<CSymbol64>::Get("table[i]", RAD_SYM("table[i]"))));
    return 0;
}

}
