#pragma once

#include <stddef.h>
namespace NRadEngine { class CJson; }
namespace NRadEngine { class CJsonTraversal; }
namespace NRadEngine {
class CJsonTraversal {
public:
    ::NRadEngine::CJson *output = nullptr;
    const ::NRadEngine::CJson *input = nullptr;
    union {
        unsigned __int64 bits = 0;
        struct {
            unsigned __int64 suspend : 1;
            unsigned __int64 : 63;
        };
    };
protected:
    virtual void ProcessBoolean(const char *, const char *);
    virtual void ProcessInt(const char *, const char *);
    virtual void ProcessReal(const char *, const char *);
    virtual void ProcessString(const char *, const char *);
    virtual void ProcessNull(const char *, const char *);
    virtual void ProcessArray(const char *, const char *);
    virtual void ProcessObject(const char *, const char *);
    void Process(const char *, const char *);
public:
    void Traverse(::NRadEngine::CJson &, const ::NRadEngine::CJson &, const char *, const char *);
    void Traverse(::NRadEngine::CJson &, const char *, const char *);
    void Traverse(::NRadEngine::CJson &, const ::NRadEngine::CJson &, const char *);
    void Traverse(::NRadEngine::CJson &, const char *);
    ::NRadEngine::CJsonTraversal & WithSuspend(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CJsonTraversal) == 32, "sizeof NRadEngine::CJsonTraversal");
static_assert(offsetof(::NRadEngine::CJsonTraversal, output) == 8, "offsetof NRadEngine::CJsonTraversal::output");
static_assert(offsetof(::NRadEngine::CJsonTraversal, input) == 16, "offsetof NRadEngine::CJsonTraversal::input");
static_assert(offsetof(::NRadEngine::CJsonTraversal, bits) == 24, "offsetof NRadEngine::CJsonTraversal::bits");
namespace NRadEngine {
class CJsonOverwriteTraversal : public ::NRadEngine::CJsonTraversal {
public:
protected:
    virtual void ProcessObject(const char *, const char *);
};
}
static_assert(sizeof(::NRadEngine::CJsonOverwriteTraversal) == 32, "sizeof NRadEngine::CJsonOverwriteTraversal");
namespace NRadEngine {
class CJsonAccumulator : public ::NRadEngine::CJsonTraversal {
public:
protected:
    virtual void ProcessInt(const char *, const char *);
    virtual void ProcessReal(const char *, const char *);
    virtual void ProcessBoolean(const char *, const char *);
    virtual void ProcessString(const char *, const char *);
    template <class T0> void Accumulate(const char *, const char *);
};
}
static_assert(sizeof(::NRadEngine::CJsonAccumulator) == 32, "sizeof NRadEngine::CJsonAccumulator");
namespace NRadEngine {
class CJsonAddIfMissing : public ::NRadEngine::CJsonTraversal {
public:
protected:
    virtual void ProcessInt(const char *, const char *);
    virtual void ProcessReal(const char *, const char *);
    virtual void ProcessBoolean(const char *, const char *);
    virtual void ProcessString(const char *, const char *);
};
}
static_assert(sizeof(::NRadEngine::CJsonAddIfMissing) == 32, "sizeof NRadEngine::CJsonAddIfMissing");
namespace NRadEngine {
class CJsonOptimizeArrays : public ::NRadEngine::CJsonTraversal {
public:
protected:
    virtual void ProcessArray(const char *, const char *);
};
}
static_assert(sizeof(::NRadEngine::CJsonOptimizeArrays) == 32, "sizeof NRadEngine::CJsonOptimizeArrays");
