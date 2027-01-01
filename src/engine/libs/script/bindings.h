#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
enum ENodeState : int { eNodeAllocate = 0, eNodeEnter = 1, eNodeUpdate = 2, eNodeExit = 3 };
}
namespace NRadEngine {
class CExpInspector {
public:
    void *nodedata;
    void (* getsetfunc)(void *, __int64, int, void *);
    CExpInspector(void *, void (*)(void *, __int64, int, void *));
    int Inspect(float &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::C2Vector &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::C3Vector &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::C4Vector &, ::NRadEngine::CSymbol64);
    int Inspect(int &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned short &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned int &, ::NRadEngine::CSymbol64);
    int Inspect(unsigned __int64 &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64);
    int Inspect(bool &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CSoundSymbol &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::CFixedStringT<64> &, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::CExpInspector) == 16, "sizeof NRadEngine::CExpInspector");
static_assert(offsetof(::NRadEngine::CExpInspector, nodedata) == 0, "offsetof NRadEngine::CExpInspector::nodedata");
static_assert(offsetof(::NRadEngine::CExpInspector, getsetfunc) == 8, "offsetof NRadEngine::CExpInspector::getsetfunc");

#include <new>
#include "error/errormacros.h"
#include "script/cbindingsoffsetofinspector.h"
#include "threading/cthreaddata.h"
#include "containers/cstackallocator.h"
#include "audio/symbols/csoundsymbol.h"
#include "script/scriptutils.h"
#include "script/nodes/cscriptnode.h"

#include "engine/libs/essentials/safecast.h"
namespace NRadEngine {

void ProxyHandleError(const int &);

#define RAD_LOOKUP_CHECK(call) do { CSuppressErrorBreakSelect sbs_(1); int erval = (call); RAD_HANDLE_ERROR(erval); } while (0)
#define RAD_LOOKUP_CASE(tag, T)                                                                          \
    case tag: {                                                                                          \
        CBindingsOffsetOfInspector<T> inspector(path, CThreadData<CStackAllocator, 0>::Instance_());     \
        inspector.offset = offset;                                                                       \
        inspector.function = function;                                                                   \
        D *data = nullptr;                                                                               \
        RAD_LOOKUP_CHECK(data->Inspect(inspector));                                                      \
    } break;

template <class D>
void LookupDataBinding(CSymbol64 type, const char *path, int datatype, int *offset, void (**function)(void *, int, void *)) {
    switch (datatype) {
    RAD_LOOKUP_CASE(0, int)
    RAD_LOOKUP_CASE(1, float)
    RAD_LOOKUP_CASE(2, CSymbol64)
    RAD_LOOKUP_CASE(3, CSoundSymbol)
    RAD_LOOKUP_CASE(4, bool)
    RAD_LOOKUP_CASE(5, const char *)
    RAD_LOOKUP_CASE(6, CFixedStringT<64>)
    }
}
#undef RAD_LOOKUP_CASE

inline CExpInspector::CExpInspector(void *p, void (*fn)(void *, __int64, int, void *)) : nodedata(p), getsetfunc(fn) {}
inline int CExpInspector::Inspect(int &v, CSymbol64 name) { getsetfunc(nodedata, name, 0, &v); return 0; }
inline int CExpInspector::Inspect(float &v, CSymbol64 name) { getsetfunc(nodedata, name, 1, &v); return 0; }
inline int CExpInspector::Inspect(C2Vector &v, CSymbol64 name) { getsetfunc(nodedata, name, 1, &v); return 0; }
inline int CExpInspector::Inspect(C3Vector &v, CSymbol64 name) { getsetfunc(nodedata, name, 1, &v); return 0; }
inline int CExpInspector::Inspect(C4Vector &v, CSymbol64 name) { getsetfunc(nodedata, name, 1, &v); return 0; }
inline int CExpInspector::Inspect(CSymbol64 &v, CSymbol64 name) { getsetfunc(nodedata, name, 2, &v); return 0; }
inline int CExpInspector::Inspect(CSoundSymbol &v, CSymbol64 name) { getsetfunc(nodedata, name, 3, &v); return 0; }
inline int CExpInspector::Inspect(bool &v, CSymbol64 name) { getsetfunc(nodedata, name, 4, &v); return 0; }
inline int CExpInspector::Inspect(CFixedStringT<64> &v, CSymbol64 name) { getsetfunc(nodedata, name, 6, &v); return 0; }
inline int CExpInspector::Inspect(unsigned __int64 &v, CSymbol64 name) {
    int value = int32_(v);
    RAD_CHECK_RETURN(Inspect(value, name));
    v = uint64_(value);
    return 0;
}
inline int CExpInspector::Inspect(unsigned int &v, CSymbol64 name) {
    int value = int32_(v);
    RAD_CHECK_RETURN(Inspect(value, name));
    v = uint32_(value);
    return 0;
}
inline int CExpInspector::Inspect(unsigned short &v, CSymbol64 name) {
    int value = int32_(v);
    RAD_CHECK_RETURN(Inspect(value, name));
    v = uint16_(value);
    return 0;
}

template <class E>
void BindExpression(SScriptThread &c, void *p, void (*set)(void *, __int64, int, void *), void (*get)(void *, __int64, int, void *)) {
    CExpInspector input(p, get);
    CExpInspector output(p, set);
    E expr;
    RAD_LOOKUP_CHECK(expr.Inspect(input));
    typename E::SOutput out;
    expr(out, c);
    RAD_LOOKUP_CHECK(out.Inspect(output));
}
#undef RAD_LOOKUP_CHECK

template <class D, class N>
__int64 BindNode(SScriptThread &c) {
    char *data = c.nodebuffer;
    char *node = data + sizeof(D);
    D *d = reinterpret_cast<D *>(data);
    N *n = reinterpret_cast<N *>(node);
    switch (c.nodestate) {
    case 0:
        new (data) D;
        new (node) N;
        n->SetContext(&c);
        c.nodestate = 1;
        return -1;
    case 1:
        n->Enter(*d);
        c.nodestate = 2;
    case 2:
        if (c.endtime > 0) {
            n->Update(*d);
            if (c.script->gametime < c.endtime)
                return -1;
        } else if (n->Update(*d))
            return -1;
    case 3:
        n->Exit(*d);
        n->~N();
        d->~D();
        break;
    }
    return 0;
}

template <class D, class N>
__int64 BindBranchingNode(SScriptThread &c) {
    char *data = c.nodebuffer;
    char *node = data + sizeof(D);
    D *d = reinterpret_cast<D *>(data);
    N *n = reinterpret_cast<N *>(node);
    __int64 r = 0;
    switch (c.nodestate) {
    case 0:
        new (data) D;
        new (node) N;
        n->SetContext(&c);
        c.nodestate = 1;
        return -1;
    case 1:
        n->Enter(*d);
        c.nodestate = 2;
    case 2:
        if (c.endtime > 0) {
            r = n->Update(*d);
            if (c.script->gametime < c.endtime) {
                if (r == 0 || r == -1)
                    return -1;
            } else if (r == -1)
                r = 0;
        } else {
            r = n->Update(*d);
            if (r == -1)
                return -1;
        }
    case 3:
        n->Exit(*d);
        n->~N();
        d->~D();
        break;
    }
    return r;
}

}
