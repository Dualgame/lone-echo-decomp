#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cscriptcs.h"
namespace NRadEngine { struct SComponentScriptNodeContext; }
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { class CScriptCS; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine {
struct SComponentNodeUtils {
private:
    static const ::NRadEngine::SComponentScriptNodeContext * ComponentScriptNodeContext(const ::NRadEngine::SScriptThread &);
public:
    static ::NRadEngine::CScriptCS * ScriptComponentSystem(const ::NRadEngine::SScriptThread &);
    static ::NRadEngine::CScriptCS::MT * ScriptComponentSystemMT(const ::NRadEngine::SScriptThread &);
    static ::NRadEngine::SComponentID ScriptComponentID(const ::NRadEngine::SScriptThread &);
    template <class T> static typename T::MT *ComponentSystemMT(const SScriptThread &thread) {
        return GameSpaceMT(thread, kEmptySymbol)->template FindComponentSystemMT<T>();
    }
    static CncaGameSpace::MT *GameSpaceMT(const SScriptThread &thread, CSymbol64 name) {
        CncaGameSpace::MT *gamespace = ScriptComponentSystemMT(thread)->GameSpaceMT();
        return name == kEmptySymbol ? gamespace : gamespace->GameSpaceMT(name);
    }
    static unsigned int Actor(const ::NRadEngine::SScriptThread &, ::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace::MT *&, ::NRadEngine::SActor &);
    static void ScriptComponentHandle(const ::NRadEngine::SScriptThread &, ::NRadEngine::CComponentHandle<::NRadEngine::CScriptCS> &);
    template <class T> static void ComponentHandle(const SScriptThread &thread, CComponentHandle<T> &out, CSymbol64 actorname, CSymbol64 compname) {
        SActor actor;
        CncaGameSpace::MT *gs;
        typename T::MT *cs = 0;
        SCompactPoolHandle h;
        if (Actor(thread, actorname, gs, actor)) {
            const CTable<CComponentSystem *> *systems = gs->FindComponentSystemsOfTypeMT(T::Identity_());
            if (systems) {
                for (unsigned __int64 i = 0; i < systems->Count(); ++i) {
                    cs = (typename T::MT *)(*systems)[i];
                    h = cs->Component(actor, compname);
                    if (cs->IsComponentValid(h))
                        break;
                    cs = 0;
                }
            }
        }
        out.Set(cs, h);
    }
};
}
static_assert(sizeof(::NRadEngine::SComponentNodeUtils) == 1, "sizeof NRadEngine::SComponentNodeUtils");
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/script/scriptutils.h"

namespace NRadEngine {
inline const SComponentScriptNodeContext *SComponentNodeUtils::ComponentScriptNodeContext(const SScriptThread &thread) {
    return static_cast<const SComponentScriptNodeContext *>(thread.script->lookupcontext);
}
inline CScriptCS *SComponentNodeUtils::ScriptComponentSystem(const SScriptThread &thread) { return ComponentScriptNodeContext(thread)->scriptcs; }
inline CScriptCS::MT *SComponentNodeUtils::ScriptComponentSystemMT(const SScriptThread &thread) { return ScriptComponentSystem(thread)->GetMT(); }
inline SComponentID SComponentNodeUtils::ScriptComponentID(const SScriptThread &thread) { return ComponentScriptNodeContext(thread)->componentid; }
inline unsigned int SComponentNodeUtils::Actor(const SScriptThread &thread, CSymbol64 name, CncaGameSpace::MT *&gs, SActor &actor) {
    const SActor self = ScriptComponentID(thread).actor;
    if (name == kEmptySymbol) {
        gs = GameSpaceMT(thread, kEmptySymbol);
        actor = self;
        return 1;
    }
    if (GameSpaceMT(thread, kEmptySymbol)->ActorMT(name, gs, actor))
        return 1;
    if (GameSpaceMT(thread, kEmptySymbol)->PooledActorMT(name, gs, actor) && actor.idx == self.idx) {
        actor.poolidx = self.poolidx;
        actor.genidx = self.genidx;
        return 1;
    }
    return 0;
}
}
