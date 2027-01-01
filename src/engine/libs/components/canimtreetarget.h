#pragma once

#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/components/canimtreehandle.h"
#include <stddef.h>
namespace NRadEngine { class CAnimTreeHandle; }
namespace NRadEngine { class CAnimTree; }
namespace NRadEngine { class CAnimTreeTarget; }
namespace NRadEngine {
class CAnimTreeTarget {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CAnimTreeHandle> handle;
    CAnimTreeTarget();
    CAnimTreeTarget(::NRadEngine::CAnimTreeHandle *);
    ~CAnimTreeTarget() {
        if (handle.Valid())
            handle->RemoveReference();
    }
    void Refresh() const;
    unsigned int Valid() const { return handle.Valid() && handle->Valid(); }
    ::NRadEngine::CAnimTree * operator->() const;
    ::NRadEngine::CAnimTree & operator*() const;
    ::NRadEngine::CAnimTree * Instance() const;
    operator unsigned int() const;
    CAnimTreeTarget &operator=(CAnimTreeHandle *newhandle) {
        if (handle.Valid()) {
            if (handle.Instance() == newhandle)
                return *this;
            handle->RemoveReference();
        }
        handle = CCachedTarget<CAnimTreeHandle>(newhandle);
        if (handle.Valid())
            handle->AddReference();
        return *this;
    }
    CAnimTreeTarget &operator=(const CAnimTreeTarget &other) {
        *this = other.handle.Instance();
        return *this;
    }
    void Swap(::NRadEngine::CAnimTreeTarget &);
};
}
static_assert(sizeof(::NRadEngine::CAnimTreeTarget) == 16, "sizeof NRadEngine::CAnimTreeTarget");
static_assert(offsetof(::NRadEngine::CAnimTreeTarget, handle) == 0, "offsetof NRadEngine::CAnimTreeTarget::handle");
namespace NRadEngine {
inline CAnimTreeTarget::CAnimTreeTarget() : handle(0) {}
}

namespace NRadEngine {
}

namespace NRadEngine {
inline CAnimTree *CAnimTreeHandle::Instance() const { return tree.Instance(); }
inline CAnimTree *CAnimTreeTarget::Instance() const {
    if (Valid())
        return handle->Instance();
    return 0;
}
inline CAnimTree *CAnimTreeTarget::operator->() const { return handle->Instance(); }
}

namespace NRadEngine {
inline CAnimTreeTarget::CAnimTreeTarget(CAnimTreeHandle *newhandle)
{
    handle = CCachedTarget<CAnimTreeHandle>(newhandle);
    if (handle.Valid())
        handle->AddReference();
}
}
