#pragma once

namespace NRadEngine {

#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
template <class T, __int64 N> class CFlagsT {
public:
    T flags[N];
protected:
    static unsigned __int64 BitsPerField() { return sizeof(T) * 8; }
    static unsigned __int64 FieldIndex(unsigned __int64 bit) { return bit / BitsPerField(); }
    static T Mask(unsigned __int64 bit) { return (T)((T)1 << (bit % BitsPerField())); }
    static unsigned int InRange(unsigned __int64 bit) { return FieldIndex(bit) < N; }
public:
    CFlagsT(__int64 f = 0) {
        RAD_ASSERT((__int64)T(f) == f);
        for (unsigned __int64 i = 0; i < N; ++i)
            flags[i] = i == 0 ? T(f) : T(0);
    }
    template <class U> CFlagsT(U f) {
        RAD_ASSERT(U(T(f)) == f);
        for (unsigned __int64 i = 0; i < N; ++i)
            flags[i] = i == 0 ? T(f) : T(0);
    }
    CFlagsT(const CFlagsT &rhs) {
        for (unsigned __int64 i = 0; i < N; ++i)
            flags[i] = rhs.flags[i];
    }
    static unsigned __int64 Fields() { return N; }
    unsigned int operator==(const CFlagsT &rhs) const {
        for (unsigned __int64 i = 0; i < N; ++i)
            if (flags[i] != rhs.flags[i])
                return 0;
        return 1;
    }
    unsigned int operator!=(const CFlagsT &rhs) const { return !(*this == rhs); }
    template <class M> void Set(M mask, unsigned __int64 field = 0) { RAD_ASSERT(field < N); RAD_ASSERT(M(T(mask)) == mask); flags[field] |= (T)mask; }
    template <class M> void Clear(M mask, unsigned __int64 field = 0) { RAD_ASSERT(field < N); RAD_ASSERT(M(T(mask)) == mask); flags[field] &= ~(T)mask; }
    template <class M> void Toggle(M mask, unsigned __int64 field = 0) { flags[field] ^= (T)mask; }
    template <class M> void SetTo(M mask, unsigned int on, unsigned __int64 field = 0) {
        RAD_ASSERT(field < N);
        RAD_ASSERT(M(T(mask)) == mask);
        flags[field] = on ? (flags[field] | (T)mask) : (flags[field] & ~(T)mask);
    }
    void Set_(unsigned __int64 bit) { RAD_ASSERT(InRange(bit)); Set<T>(Mask(bit), FieldIndex(bit)); }
    void Clear_(unsigned __int64 bit) { RAD_ASSERT(InRange(bit)); Clear(Mask(bit), FieldIndex(bit)); }
    void Toggle_(unsigned __int64 bit) { flags[FieldIndex(bit)] ^= Mask(bit); }
    void SetTo_(unsigned __int64 bit, unsigned int on) { RAD_ASSERT(InRange(bit)); SetTo(Mask(bit), on, FieldIndex(bit)); }
    void SetF(const CFlagsT &rhs) {
        for (unsigned __int64 i = 0; i < N; ++i)
            Set(rhs.Flags(i), i);
    }
    void ClearF(const CFlagsT &rhs) {
        for (unsigned __int64 i = 0; i < N; ++i)
            Clear(rhs.Flags(i), i);
    }
    void ToggleF(const CFlagsT &rhs) {
        for (__int64 i = 0; i < N; ++i)
            flags[i] ^= rhs.flags[i];
    }
    void SetToF(const CFlagsT &rhs, unsigned int on) {
        if (on)
            SetF(rhs);
        else
            ClearF(rhs);
    }
    void SetField(unsigned int, unsigned int, unsigned __int64);
    void SetFlags(T v, unsigned __int64 field = 0) { RAD_ASSERT(field < N); flags[field] = v; }
    template <class M> unsigned int True(M mask, unsigned __int64 field = 0) const { RAD_ASSERT(field < N); RAD_ASSERT(M(T(mask)) == mask); return (flags[field] & (T)mask) != 0; }
    template <class M> unsigned int False(M mask, unsigned __int64 field = 0) const { RAD_ASSERT(field < N); RAD_ASSERT(M(T(mask)) == mask); return (flags[field] & (T)mask) == 0; }
    unsigned int True_(unsigned __int64 bit) const { RAD_ASSERT(InRange(bit)); return True(Mask(bit), FieldIndex(bit)); }
    unsigned int False_(unsigned __int64 bit) const { RAD_ASSERT(InRange(bit)); return False(Mask(bit), FieldIndex(bit)); }
    unsigned __int64 NextTrue(unsigned __int64 base) const
    {
        if (!InRange(base))
            return (unsigned __int64)-1;
        unsigned __int64 c = FieldIndex(base);
        T field = flags[c] & ~(Mask(base) - 1);
        while (field == 0 && c + 1 < N)
            field = flags[++c];
        if (field == 0)
            return (unsigned __int64)-1;
        unsigned __int64 result = BitsPerField() * c;
        while (!(field & 1)) {
            field >>= 1;
            ++result;
        }
        return result;
    }
    unsigned __int64 NextFalse(unsigned __int64) const;
    T Field(unsigned int mask, unsigned __int64 field) const { RAD_ASSERT(field < N); return (T)(flags[field] & mask); }
    T Flags(unsigned __int64 field = 0) const { RAD_ASSERT(field < N); return flags[field]; }
    T &Flags(unsigned __int64 field = 0) { RAD_ASSERT(field < N); return flags[field]; }
    void SwapBytes();
};

}
namespace NRadEngine { template <__int64 N0> class CFlagsN; }
typedef ::NRadEngine::CFlagsN<32> NRadEngine_CFlagsN_32;
namespace NRadEngine {
template <> class CFlagsN<32> : public ::NRadEngine::CFlagsT<unsigned int,1> {
public:
};
}
static_assert(sizeof(::NRadEngine_CFlagsN_32) == 4, "sizeof NRadEngine_CFlagsN_32");
