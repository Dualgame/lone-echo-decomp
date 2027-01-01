#pragma once

namespace NRadEngine {
template <class T, __int64 N> class CThreadSelect {
protected:
    static __declspec(thread) T *current;
public:
    static T *Instance() { return current; }
    static void SelectInstance(T *inst) { current = inst; }
};
template <class T, __int64 N> __declspec(thread) T *CThreadSelect<T, N>::current;
}
