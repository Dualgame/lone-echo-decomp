#pragma once

#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { class CPresence; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CScriptNode {
public:
    ::NRadEngine::SScriptThread * context;
protected:
    ::NRadEngine::CPresence * Lookup_(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    float Time() const;
    __int64 TimeUS() const;
    float DeltaTime() const;
    __int64 DeltaTimeUS() const;
public:
    CScriptNode();
    void SetContext(::NRadEngine::SScriptThread *);
    const ::NRadEngine::SScriptThread * Context() const;
    void *LookupContext() const;
    protected: template <class T> T *Lookup(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CScriptNode) == 8, "sizeof NRadEngine::CScriptNode");
static_assert(offsetof(::NRadEngine::CScriptNode, context) == 0, "offsetof NRadEngine::CScriptNode::context");

#include "engine/libs/presence/cpresence.h"
namespace NRadEngine {
template <class T> T *CScriptNode::Lookup(CSymbol64 name, CSymbol64 attachment) const {
    CPresence *presence = Lookup_(name, attachment);
    if (presence == nullptr)
        return nullptr;
    return prcast_<T>(presence);
}
}

#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
inline __int64 CScriptNode::TimeUS() const { return context->script->gametime - context->starttime; }
inline float CScriptNode::Time() const { return TimeUS() * 0.000001f; }
}

#include "engine/libs/script/scriptutils.h"
namespace NRadEngine {
inline __int64 CScriptNode::DeltaTimeUS() const { return context->script->deltatime; }
inline float CScriptNode::DeltaTime() const { return context->script->deltatime * 0.000001f; }
}
