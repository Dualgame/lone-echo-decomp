#pragma once

#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CComponentSystemPriorities {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,unsigned short> priorities;
    unsigned short defaultpriority;
    ::NRadEngine::SPad<6> pad_;
    CComponentSystemPriorities()
        : priorities(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())), pad_(0) {
        defaultpriority = 0xffff;
    }
    ~CComponentSystemPriorities();
    unsigned short Priority(NRadEngine::CSymbol64 id) const
    {
        unsigned __int64 index;
        if (priorities.FindKey(id, index) != 0)
            return priorities.GetValue(index);
        return defaultpriority;
    }
    unsigned short DefaultPriority() const;
    void SetPriority(CSymbol64 name, unsigned short priority) {
        unsigned __int64 index;
        priorities.FindKey(name, index);
        priorities.AddKeyAtIndex(name, priority, index);
    }
    void SetDefaultPriority(unsigned short);
    void ClearPriorities();
};
}
static_assert(sizeof(::NRadEngine::CComponentSystemPriorities) == 72, "sizeof NRadEngine::CComponentSystemPriorities");
static_assert(offsetof(::NRadEngine::CComponentSystemPriorities, priorities) == 0, "offsetof NRadEngine::CComponentSystemPriorities::priorities");
static_assert(offsetof(::NRadEngine::CComponentSystemPriorities, defaultpriority) == 64, "offsetof NRadEngine::CComponentSystemPriorities::defaultpriority");
static_assert(offsetof(::NRadEngine::CComponentSystemPriorities, pad_) == 66, "offsetof NRadEngine::CComponentSystemPriorities::pad_");
#include "engine/libs/nodes/clevel.h"
namespace NRadEngine {
inline CComponentSystemPriorities::~CComponentSystemPriorities() {}
inline void CComponentSystemPriorities::SetDefaultPriority(unsigned short priority) { defaultpriority = priority; }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}
