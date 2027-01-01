#pragma once

#include "engine/libs/script/nodes/cscriptnode.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/components/ccomponenthandle.h"
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine {
class CComponentScriptNode : public ::NRadEngine::CScriptNode {
public:
    CncaGameSpace::MT *GameSpaceMT(CSymbol64 name) const { return SComponentNodeUtils::GameSpaceMT(*context, name); }
    unsigned int Actor(::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT * &, ::NRadEngine::SActor &) const;
    ::NRadEngine::SComponentID ScriptComponentID() const;
    template <class T> typename T::MT * ComponentSystemMT() const;
protected:
    template <class T> void RegisterExclusiveUpdate(void (T::*)(), ::NRadEngine::EExclusiveUpdatePriority);
public:
    template <class T> void ComponentHandle(CComponentHandle<T> &handle, CSymbol64 actor, CSymbol64 component) const {
        SComponentNodeUtils::ComponentHandle<T>(*context, handle, actor, component);
    }
};
}
static_assert(sizeof(::NRadEngine::CComponentScriptNode) == 8, "sizeof NRadEngine::CComponentScriptNode");
namespace NRadEngine { extern const unsigned __int64 kOutputEventsToConsole; }

namespace NRadEngine {
inline unsigned int CComponentScriptNode::Actor(CSymbol64 name, CncaGameSpace::MT *&gamespace, SActor &actor) const {
    return SComponentNodeUtils::Actor(*context, name, gamespace, actor);
}
inline SComponentID CComponentScriptNode::ScriptComponentID() const { return SComponentNodeUtils::ScriptComponentID(*context); }
template <class T> typename T::MT *CComponentScriptNode::ComponentSystemMT() const { return SComponentNodeUtils::ComponentSystemMT<T>(*context); }
template <class T> void CComponentScriptNode::RegisterExclusiveUpdate(void (T::*method)(), EExclusiveUpdatePriority priority) {
    CScriptCS::MT *scriptcs = SComponentNodeUtils::ScriptComponentSystemMT(*context);
    scriptcs->RegisterScriptNodeExclusiveUpdate(this, static_cast<void (CComponentScriptNode::*)()>(method), priority);
}
}
