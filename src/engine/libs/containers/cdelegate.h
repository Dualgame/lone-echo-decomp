#pragma once
#include "engine/libs/essentials/cmemory.h"

namespace NRadEngine {
template <class R, class... A> class CDelegateProxy;
template <class R, class... A> class CDelegate;
template <class R> class CDelegateProxy<R> {
public:
    template <int N> struct SMemFn {
        unsigned __int64 ptr[N];
        SMemFn(decltype(nullptr)) { CMemory::Fill(ptr, 0, sizeof(ptr)); }
        template <class T, class M> SMemFn(R (T::*fn)(M)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            CMemory::Copy(ptr, &fn, sizeof(fn));
        }
        SMemFn &operator=(decltype(nullptr)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            return *this;
        }
        unsigned int operator==(decltype(nullptr)) const;
        unsigned int operator!=(decltype(nullptr)) const {
            static const unsigned __int64 null[N] = {};
            return CMemory::Compare(ptr, null, sizeof(ptr)) != 0;
        }
    };
    void *inst;
    SMemFn<2> mthd;
    R (*pxfn)(void *, const void *);
    CDelegateProxy(decltype(nullptr)) : inst(0), mthd(nullptr), pxfn(0) {}
    template <class T, class M> CDelegateProxy(T *i, R (T::*fn)(M), R (*px)(void *, const void *)) : inst(i), mthd(fn), pxfn(px) {}
    CDelegateProxy &operator=(decltype(nullptr)) {
        inst = 0;
        mthd = nullptr;
        pxfn = 0;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return inst != 0 && mthd != nullptr && pxfn != 0; }
    const void *Instance() const;
    R operator()() const { return pxfn(inst, &mthd); }
};
template <class R> class CDelegate<R> {
public:
    CDelegateProxy<R> proxy;
    CDelegate(decltype(nullptr)) : proxy(nullptr) {}
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return proxy != nullptr; }
    const void *Instance() const;
    R operator()() const { return proxy(); }
protected:
    template <class T> static R ProxyFn(void *, const void *);
};
template <class R, class A0> class CDelegateProxy<R, A0> {
public:
    template <int N> struct SMemFn {
        unsigned __int64 ptr[N];
        SMemFn(decltype(nullptr)) { CMemory::Fill(ptr, 0, sizeof(ptr)); }
        template <class T, class M> SMemFn(R (T::*fn)(M)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            CMemory::Copy(ptr, &fn, sizeof(fn));
        }
        SMemFn &operator=(decltype(nullptr)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            return *this;
        }
        unsigned int operator==(decltype(nullptr)) const;
        unsigned int operator!=(decltype(nullptr)) const {
            static const unsigned __int64 null[N] = {};
            return CMemory::Compare(ptr, null, sizeof(ptr)) != 0;
        }
    };
    void *inst;
    SMemFn<2> mthd;
    R (*pxfn)(void *, const void *, A0);
    CDelegateProxy(decltype(nullptr)) : inst(0), mthd(nullptr), pxfn(0) {}
    template <class T, class M> CDelegateProxy(T *i, R (T::*fn)(M), R (*px)(void *, const void *, A0)) : inst(i), mthd(fn), pxfn(px) {}
    CDelegateProxy &operator=(decltype(nullptr)) {
        inst = 0;
        mthd = nullptr;
        pxfn = 0;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return inst != 0 && mthd != nullptr && pxfn != 0; }
    const void *Instance() const;
    R operator()(A0 a0) const { return pxfn(inst, &mthd, a0); }
};
template <class R, class A0> class CDelegate<R, A0> {
public:
    CDelegateProxy<R, A0> proxy;
    CDelegate(decltype(nullptr)) : proxy(nullptr) {}
    template <class T, class C> CDelegate(T *i, R (C::*fn)(A0)) : proxy(i, fn, &CDelegate::template ProxyFn<T>) {}
    CDelegate &operator=(decltype(nullptr)) {
        proxy = nullptr;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return proxy != nullptr; }
    const void *Instance() const;
    R operator()(A0 a0) const { return proxy(a0); }
protected:
    template <class T> static R ProxyFn(void *inst, const void *mthd, A0 a0) {
        return (static_cast<T *>(inst)->**static_cast<R (T::*const *)(A0)>(mthd))(a0);
    }
};
template <class R, class A0, class A1> class CDelegateProxy<R, A0, A1> {
public:
    template <int N> struct SMemFn {
        unsigned __int64 ptr[N];
        SMemFn(decltype(nullptr)) { CMemory::Fill(ptr, 0, sizeof(ptr)); }
        template <class T, class M0, class M1> SMemFn(R (T::*fn)(M0, M1)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            CMemory::Copy(ptr, &fn, sizeof(fn));
        }
        SMemFn &operator=(decltype(nullptr)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            return *this;
        }
        unsigned int operator==(decltype(nullptr)) const;
        unsigned int operator!=(decltype(nullptr)) const {
            static const unsigned __int64 null[N] = {};
            return CMemory::Compare(ptr, null, sizeof(ptr)) != 0;
        }
    };
    void *inst;
    SMemFn<2> mthd;
    R (*pxfn)(void *, const void *, A0, A1);
    CDelegateProxy(decltype(nullptr)) : inst(0), mthd(nullptr), pxfn(0) {}
    template <class T, class M0, class M1> CDelegateProxy(T *i, R (T::*fn)(M0, M1), R (*px)(void *, const void *, A0, A1)) : inst(i), mthd(fn), pxfn(px) {}
    CDelegateProxy &operator=(decltype(nullptr)) {
        inst = 0;
        mthd = nullptr;
        pxfn = 0;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return inst != 0 && mthd != nullptr && pxfn != 0; }
    const void *Instance() const;
    R operator()(A0 a0, A1 a1) const { return pxfn(inst, &mthd, a0, a1); }
};
template <class R, class A0, class A1> class CDelegate<R, A0, A1> {
public:
    CDelegateProxy<R, A0, A1> proxy;
    CDelegate(decltype(nullptr)) : proxy(nullptr) {}
    template <class T, class C> CDelegate(T *i, R (C::*fn)(A0, A1)) : proxy(i, static_cast<R (T::*)(A0, A1)>(fn), &CDelegate::template ProxyFn<T>) {}
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return proxy != nullptr; }
    const void *Instance() const;
    R operator()(A0 a0, A1 a1) const { return proxy(a0, a1); }
protected:
    template <class T> static R ProxyFn(void *inst, const void *mthd, A0 a0, A1 a1) {
        return (static_cast<T *>(inst)->**static_cast<R (T::*const *)(A0, A1)>(mthd))(a0, a1);
    }
};
template <class R, class A0, class A1, class A2> class CDelegateProxy<R, A0, A1, A2> {
public:
    template <int N> struct SMemFn {
        unsigned __int64 ptr[N];
        SMemFn(decltype(nullptr)) { CMemory::Fill(ptr, 0, sizeof(ptr)); }
        template <class T, class M> SMemFn(R (T::*fn)(M)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            CMemory::Copy(ptr, &fn, sizeof(fn));
        }
        SMemFn &operator=(decltype(nullptr)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            return *this;
        }
        unsigned int operator==(decltype(nullptr)) const;
        unsigned int operator!=(decltype(nullptr)) const {
            static const unsigned __int64 null[N] = {};
            return CMemory::Compare(ptr, null, sizeof(ptr)) != 0;
        }
    };
    void *inst;
    SMemFn<2> mthd;
    R (*pxfn)(void *, const void *, A0, A1, A2);
    CDelegateProxy(decltype(nullptr)) : inst(0), mthd(nullptr), pxfn(0) {}
    template <class T, class M> CDelegateProxy(T *i, R (T::*fn)(M), R (*px)(void *, const void *, A0, A1, A2)) : inst(i), mthd(fn), pxfn(px) {}
    CDelegateProxy &operator=(decltype(nullptr)) {
        inst = 0;
        mthd = nullptr;
        pxfn = 0;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return inst != 0 && mthd != nullptr && pxfn != 0; }
    const void *Instance() const { return inst; }
    R operator()(A0 a0, A1 a1, A2 a2) const { return pxfn(inst, &mthd, a0, a1, a2); }
};
template <class R, class A0, class A1, class A2> class CDelegate<R, A0, A1, A2> {
public:
    CDelegateProxy<R, A0, A1, A2> proxy;
    CDelegate(decltype(nullptr)) : proxy(nullptr) {}
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return proxy != nullptr; }
    const void *Instance() const;
    R operator()(A0 a0, A1 a1, A2 a2) const { return proxy(a0, a1, a2); }
protected:
    template <class T> static R ProxyFn(void *, const void *, A0, A1, A2);
};
template <class R, class A0, class A1, class A2, class A3> class CDelegateProxy<R, A0, A1, A2, A3> {
public:
    template <int N> struct SMemFn {
        unsigned __int64 ptr[N];
        SMemFn(decltype(nullptr)) { CMemory::Fill(ptr, 0, sizeof(ptr)); }
        template <class T, class M> SMemFn(R (T::*fn)(M)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            CMemory::Copy(ptr, &fn, sizeof(fn));
        }
        SMemFn &operator=(decltype(nullptr)) {
            CMemory::Fill(ptr, 0, sizeof(ptr));
            return *this;
        }
        unsigned int operator==(decltype(nullptr)) const;
        unsigned int operator!=(decltype(nullptr)) const {
            static const unsigned __int64 null[N] = {};
            return CMemory::Compare(ptr, null, sizeof(ptr)) != 0;
        }
    };
    void *inst;
    SMemFn<2> mthd;
    R (*pxfn)(void *, const void *, A0, A1, A2, A3);
    CDelegateProxy(decltype(nullptr)) : inst(0), mthd(nullptr), pxfn(0) {}
    template <class T, class M> CDelegateProxy(T *i, R (T::*fn)(M), R (*px)(void *, const void *, A0, A1, A2, A3)) : inst(i), mthd(fn), pxfn(px) {}
    CDelegateProxy &operator=(decltype(nullptr)) {
        inst = 0;
        mthd = nullptr;
        pxfn = 0;
        return *this;
    }
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return inst != 0 && mthd != nullptr && pxfn != 0; }
    const void *Instance() const { return inst; }
    R operator()(A0 a0, A1 a1, A2 a2, A3 a3) const { return pxfn(inst, &mthd, a0, a1, a2, a3); }
};
template <class R, class A0, class A1, class A2, class A3> class CDelegate<R, A0, A1, A2, A3> {
public:
    CDelegateProxy<R, A0, A1, A2, A3> proxy;
    CDelegate(decltype(nullptr)) : proxy(nullptr) {}
    unsigned int operator==(decltype(nullptr)) const;
    unsigned int operator!=(decltype(nullptr)) const { return proxy != nullptr; }
    const void *Instance() const;
    R operator()(A0 a0, A1 a1, A2 a2, A3 a3) const { return proxy(a0, a1, a2, a3); }
protected:
    template <class T> static R ProxyFn(void *, const void *, A0, A1, A2, A3);
};
}
static_assert(sizeof(::NRadEngine::CDelegate<void>) == 32, "CDelegate<void>");
static_assert(sizeof(::NRadEngine::CDelegateProxy<void, const void *, unsigned __int64, unsigned __int64, int>) == 32, "arity-4 proxy");
