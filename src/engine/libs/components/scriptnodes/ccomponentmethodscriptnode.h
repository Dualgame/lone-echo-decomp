#pragma once

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine {
struct SComponentMethodScriptNode0 {
public:
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 component;
    SComponentMethodScriptNode0();
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SComponentMethodScriptNode0) == 16, "sizeof NRadEngine::SComponentMethodScriptNode0");
static_assert(offsetof(::NRadEngine::SComponentMethodScriptNode0, actor) == 0, "offsetof NRadEngine::SComponentMethodScriptNode0::actor");
static_assert(offsetof(::NRadEngine::SComponentMethodScriptNode0, component) == 8, "offsetof NRadEngine::SComponentMethodScriptNode0::component");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}
namespace NRadEngine {
inline SComponentMethodScriptNode0::SComponentMethodScriptNode0() { actor = ::NRadEngine::kEmptySymbol; component = ::NRadEngine::kEmptySymbol; }
}

#include "engine/libs/components/scriptnodes/ccomponentscriptnode.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/script/scriptutils.h"

namespace NRadEngine {
template <class A> struct SComponentMethodScriptNode1 : public SComponentMethodScriptNode0 {
    A arg1;
    SComponentMethodScriptNode1() : arg1(0.0f) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(SComponentMethodScriptNode0::Inspect(inspector));
        RAD_INSPECT(arg1);
        return 0;
    }
};

template <class A, class B> struct SComponentMethodScriptNode2 : public SComponentMethodScriptNode1<A> {
    B arg2;
    SComponentMethodScriptNode2() : arg2(0.0f) {}
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(SComponentMethodScriptNode1<A>::Inspect(inspector));
        RAD_INSPECT(arg2);
        return 0;
    }
};

template <class C, void (C::*Method)(SCompactPoolHandle)>
class CComponentMethodScriptNode0 : public CComponentScriptNode {
public:
    CComponentHandle<C> hcomponent;
    void Enter(const SComponentMethodScriptNode0 &data);
    void Exit(const SComponentMethodScriptNode0 &) {}
    unsigned int Update(const SComponentMethodScriptNode0 &data);
};

template <class C, void (C::*Method)(SCompactPoolHandle)>
void CComponentMethodScriptNode0<C, Method>::Enter(const SComponentMethodScriptNode0 &data) {
    ComponentHandle<C>(hcomponent, data.actor, data.component);
    if (!hcomponent.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CComponentMethodScriptNode0", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
}

template <class C, void (C::*Method)(SCompactPoolHandle)>
unsigned int CComponentMethodScriptNode0<C, Method>::Update(const SComponentMethodScriptNode0 &) {
    if (hcomponent.Valid()) {
        void (C::*method)(SCompactPoolHandle) = Method;
        typename C::MT *cs = hcomponent.template ComponentSystem<C>();
        (cs->*method)(hcomponent.Component());
    }
    return 0;
}

template <class C, class A, void (C::*Method)(SCompactPoolHandle, A)>
class CComponentMethodScriptNode1 : public CComponentScriptNode {
public:
    CComponentHandle<C> hcomponent;
    void Enter(const SComponentMethodScriptNode1<A> &data);
    void Exit(const SComponentMethodScriptNode1<A> &) {}
    unsigned int Update(const SComponentMethodScriptNode1<A> &data);
};

template <class C, class A, void (C::*Method)(SCompactPoolHandle, A)>
void CComponentMethodScriptNode1<C, A, Method>::Enter(const SComponentMethodScriptNode1<A> &data) {
    ComponentHandle<C>(hcomponent, data.actor, data.component);
    if (!hcomponent.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CComponentMethodScriptNode1", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
}

template <class C, class A, void (C::*Method)(SCompactPoolHandle, A)>
unsigned int CComponentMethodScriptNode1<C, A, Method>::Update(const SComponentMethodScriptNode1<A> &data) {
    if (hcomponent.Valid()) {
        void (C::*method)(SCompactPoolHandle, A) = Method;
        typename C::MT *cs = hcomponent.template ComponentSystem<C>();
        (cs->*method)(hcomponent.Component(), data.arg1);
    }
    return 0;
}

template <class C, class A, class B, void (C::*Method)(SCompactPoolHandle, A, B)>
class CComponentMethodScriptNode2 : public CComponentScriptNode {
public:
    CComponentHandle<C> hcomponent;
    void Enter(const SComponentMethodScriptNode2<A, B> &data);
    void Exit(const SComponentMethodScriptNode2<A, B> &) {}
    unsigned int Update(const SComponentMethodScriptNode2<A, B> &data);
};

template <class C, class A, class B, void (C::*Method)(SCompactPoolHandle, A, B)>
void CComponentMethodScriptNode2<C, A, B, Method>::Enter(const SComponentMethodScriptNode2<A, B> &data) {
    ComponentHandle<C>(hcomponent, data.actor, data.component);
    if (!hcomponent.Valid())
        do {
            CFixedStringT<256> actorname_(data.actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    context->script->name.String(), "CComponentMethodScriptNode2", context->currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), data.component.String());
            } while (0);
        } while (0);
}

template <class C, class A, class B, void (C::*Method)(SCompactPoolHandle, A, B)>
unsigned int CComponentMethodScriptNode2<C, A, B, Method>::Update(const SComponentMethodScriptNode2<A, B> &data) {
    if (hcomponent.Valid()) {
        void (C::*method)(SCompactPoolHandle, A, B) = Method;
        typename C::MT *cs = hcomponent.template ComponentSystem<C>();
        (cs->*method)(hcomponent.Component(), data.arg1, data.arg2);
    }
    return 0;
}
}
