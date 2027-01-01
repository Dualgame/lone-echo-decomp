#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
template <class T> struct STypeTraits;
template <> struct STypeTraits<char> { static char NeverIndex() { return -1; } };
template <> struct STypeTraits<unsigned char> {
    static unsigned int IsNeverIndex(unsigned char i) { return i == 0xff; }
    static unsigned char NeverIndex() { return 0xff; }
};
template <> struct STypeTraits<unsigned short> {
    static unsigned int IsNeverIndex(unsigned short i) { return i == 0xffff; }
    static unsigned short NeverIndex() { return 0xffff; }
};
template <> struct STypeTraits<int> {
    static unsigned int IsNeverIndex(int i) { return i == -1; }
    static int NeverIndex() { return -1; }
};
template <> struct STypeTraits<unsigned int> {
    static unsigned int IsNeverIndex(unsigned int i) { return i == 0xffffffffu; }
    static unsigned int NeverIndex() { return 0xffffffffu; }
};
template <> struct STypeTraits<__int64> {
    static unsigned int IsNeverIndex(__int64 i) { return i == -1; }
    static __int64 NeverIndex() { return -1; }
};
template <> struct STypeTraits<unsigned __int64> {
    static unsigned int IsNeverIndex(unsigned __int64 i) { return i == 0xffffffffffffffffull; }
    static unsigned __int64 NeverIndex() { return 0xffffffffffffffffull; }
};
inline char int8_(const int i) { RAD_ASSERT(STypeTraits<char>::SameSignInRange(i) || STypeTraits<int>::IsNeverIndex(i)); return STypeTraits<int>::IsNeverIndex(i) ? STypeTraits<char>::NeverIndex() : (char)i; }
inline unsigned char uint8_(const int i) { RAD_ASSERT(STypeTraits<unsigned char>::SameSignInRange(i) || STypeTraits<int>::IsNeverIndex(i)); return STypeTraits<int>::IsNeverIndex(i) ? STypeTraits<unsigned char>::NeverIndex() : (unsigned char)i; }
inline unsigned char uint8_(const unsigned int i) { RAD_ASSERT(STypeTraits<unsigned char>::SameSignInRange(i) || STypeTraits<unsigned int>::IsNeverIndex(i)); return STypeTraits<unsigned int>::IsNeverIndex(i) ? STypeTraits<unsigned char>::NeverIndex() : (unsigned char)i; }
inline unsigned short uint16_(const int i) { RAD_ASSERT(STypeTraits<unsigned short>::SameSignInRange(i) || STypeTraits<int>::IsNeverIndex(i)); return STypeTraits<int>::IsNeverIndex(i) ? STypeTraits<unsigned short>::NeverIndex() : (unsigned short)i; }
inline unsigned short uint16_(const unsigned int i) { RAD_ASSERT(STypeTraits<unsigned short>::SameSignInRange(i) || STypeTraits<unsigned int>::IsNeverIndex(i)); return STypeTraits<unsigned int>::IsNeverIndex(i) ? STypeTraits<unsigned short>::NeverIndex() : (unsigned short)i; }
inline unsigned short uint16_(const unsigned __int64 i) { RAD_ASSERT(STypeTraits<unsigned short>::SameSignInRange(i) || STypeTraits<unsigned __int64>::IsNeverIndex(i)); return STypeTraits<unsigned __int64>::IsNeverIndex(i) ? STypeTraits<unsigned short>::NeverIndex() : (unsigned short)i; }
inline int int32_(const unsigned short i) { RAD_ASSERT(STypeTraits<int>::SameSignInRange(i) || STypeTraits<unsigned short>::IsNeverIndex(i)); return STypeTraits<unsigned short>::IsNeverIndex(i) ? STypeTraits<int>::NeverIndex() : (int)i; }
inline int int32_(const unsigned int i) { RAD_ASSERT(STypeTraits<int>::SameSignInRange(i) || STypeTraits<unsigned int>::IsNeverIndex(i)); return STypeTraits<unsigned int>::IsNeverIndex(i) ? STypeTraits<int>::NeverIndex() : (int)i; }
inline int int32_(const __int64 i) { RAD_ASSERT(STypeTraits<int>::SameSignInRange(i) || STypeTraits<__int64>::IsNeverIndex(i)); return STypeTraits<__int64>::IsNeverIndex(i) ? STypeTraits<int>::NeverIndex() : (int)i; }
inline int int32_(const unsigned __int64 i) { RAD_ASSERT(STypeTraits<int>::SameSignInRange(i) || STypeTraits<unsigned __int64>::IsNeverIndex(i)); return STypeTraits<unsigned __int64>::IsNeverIndex(i) ? STypeTraits<int>::NeverIndex() : (int)i; }
inline unsigned int uint32_(const int i) { RAD_ASSERT(STypeTraits<unsigned int>::SameSignInRange(i) || STypeTraits<int>::IsNeverIndex(i)); return STypeTraits<int>::IsNeverIndex(i) ? STypeTraits<unsigned int>::NeverIndex() : (unsigned int)i; }
inline unsigned int uint32_(const __int64 i) { RAD_ASSERT(STypeTraits<unsigned int>::SameSignInRange(i) || STypeTraits<__int64>::IsNeverIndex(i)); return STypeTraits<__int64>::IsNeverIndex(i) ? STypeTraits<unsigned int>::NeverIndex() : (unsigned int)i; }
inline unsigned int uint32_(const unsigned __int64 i) { RAD_ASSERT(STypeTraits<unsigned int>::SameSignInRange(i) || STypeTraits<unsigned __int64>::IsNeverIndex(i)); return STypeTraits<unsigned __int64>::IsNeverIndex(i) ? STypeTraits<unsigned int>::NeverIndex() : (unsigned int)i; }
inline __int64 int64_(const unsigned short i) { RAD_ASSERT(STypeTraits<__int64>::SameSignInRange(i) || STypeTraits<unsigned short>::IsNeverIndex(i)); return STypeTraits<unsigned short>::IsNeverIndex(i) ? STypeTraits<__int64>::NeverIndex() : (__int64)i; }
inline __int64 int64_(const unsigned int i) { RAD_ASSERT(STypeTraits<__int64>::SameSignInRange(i) || STypeTraits<unsigned int>::IsNeverIndex(i)); return STypeTraits<unsigned int>::IsNeverIndex(i) ? STypeTraits<__int64>::NeverIndex() : (__int64)i; }
inline __int64 int64_(const unsigned __int64 i) { RAD_ASSERT(STypeTraits<__int64>::SameSignInRange(i) || STypeTraits<unsigned __int64>::IsNeverIndex(i)); return STypeTraits<unsigned __int64>::IsNeverIndex(i) ? STypeTraits<__int64>::NeverIndex() : (__int64)i; }
inline unsigned __int64 uint64_(const int i) { RAD_ASSERT(STypeTraits<unsigned __int64>::SameSignInRange(i) || STypeTraits<int>::IsNeverIndex(i)); return STypeTraits<int>::IsNeverIndex(i) ? STypeTraits<unsigned __int64>::NeverIndex() : (unsigned __int64)i; }
inline unsigned __int64 uint64_(const unsigned int i) { RAD_ASSERT(STypeTraits<unsigned __int64>::SameSignInRange(i) || STypeTraits<unsigned int>::IsNeverIndex(i)); return STypeTraits<unsigned int>::IsNeverIndex(i) ? STypeTraits<unsigned __int64>::NeverIndex() : (unsigned __int64)i; }
inline unsigned __int64 uint64_(const __int64 i) { RAD_ASSERT(STypeTraits<unsigned __int64>::SameSignInRange(i) || STypeTraits<__int64>::IsNeverIndex(i)); return STypeTraits<__int64>::IsNeverIndex(i) ? STypeTraits<unsigned __int64>::NeverIndex() : (unsigned __int64)i; }
inline unsigned short uint16_(const unsigned short i) { return i; }
inline unsigned int uint32_(const unsigned int i) { return i; }
inline __int64 int64_(const __int64 i) { return i; }
inline unsigned __int64 uint64_(const unsigned __int64 i) { return i; }
}

#define stcast_ static_cast
