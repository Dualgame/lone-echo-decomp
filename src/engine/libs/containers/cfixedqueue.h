#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/essentials/padding.h"

namespace NRadEngine {
template <class T, __int64 maxsize> class CFixedQueue {
public:
    T data[maxsize];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    SPad<4> pad;

    CFixedQueue() : current(0), end(0), count(0), pad(0) {}
    void Enqueue(const T &val)
    {
        RAD_ASSERT_LOG(Full() == false);
        data[end] = val;
        end++;
        if (end == maxsize)
            end = 0;
        count++;
    }
    unsigned int Dequeue()
    {
        if (IsEmpty())
            return 0;
        current++;
        if (current == maxsize)
            current = 0;
        count--;
        return 1;
    }
    T &GetLast()
    {
        RAD_ASSERT_LOG(IsEmpty() == false);
        return data[GetLastIndex()];
    }
    const T &GetLast() const
    {
        RAD_ASSERT_LOG(IsEmpty() == false);
        return data[GetLastIndex()];
    }
    unsigned __int64 Used() const { return count; }
    unsigned int Full() const { return count == maxsize; }
    unsigned int IsEmpty() const { return count == 0; }
    unsigned int GetLastIndex() const
    {
        RAD_ASSERT_LOG(IsEmpty() == false);
        const unsigned int idx = end == 0 ? maxsize - 1 : end - 1;
        return idx;
    }
    unsigned int GetPrevIndex(unsigned int curridx) const
    {
        RAD_ASSERT_LOG(curridx < maxsize);
        if (curridx == current)
            return static_cast<unsigned int>(-1);
        if (curridx == 0)
            curridx = maxsize - 1;
        else
            curridx--;
        return curridx;
    }
    const T &GetEntry(unsigned int i) const
    {
        RAD_ASSERT_LOG(i < maxsize);
        return data[i];
    }
};
}
