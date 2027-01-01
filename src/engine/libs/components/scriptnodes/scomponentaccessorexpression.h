#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/scriptnodes/scomponentnodeutils.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/script/scriptutils.h"

namespace NRadEngine {
template <class T, class C, T (C::*Method)(SCompactPoolHandle) const>
struct SComponentAccessorExpression {
    CSymbol64 actor;
    CSymbol64 component;
    struct SOutput {
        T output;
        template <class I> int Inspect(I &inspector) {
            RAD_TRACE_SCOPE();
            RAD_INSPECT(output);
            return 0;
        }
    };
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
    void operator()(SOutput &out, SScriptThread &thread) const;
};

template <class T, class C, T (C::*Method)(SCompactPoolHandle) const>
void SComponentAccessorExpression<T, C, Method>::operator()(SOutput &out, SScriptThread &thread) const {
    CComponentHandle<C> hcomponent;
    SComponentNodeUtils::ComponentHandle<C>(thread, hcomponent, actor, component);
    if (hcomponent.Valid()) {
        T (C::*method)(SCompactPoolHandle) const = Method;
        typename C::MT *cs = hcomponent.template ComponentSystem<C>();
        out.output = (cs->*method)(hcomponent.Component());
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    thread.script->name.String(), "ComponentAccessor", thread.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
}

template <class T, class R, class C, R (C::*Method)(SCompactPoolHandle) const>
struct SComponentAccessorCastExpression {
    CSymbol64 actor;
    CSymbol64 component;
    struct SOutput {
        T output;
        template <class I> int Inspect(I &inspector) {
            RAD_TRACE_SCOPE();
            RAD_INSPECT(output);
            return 0;
        }
    };
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(actor);
        RAD_INSPECT(component);
        return 0;
    }
    void operator()(SOutput &out, SScriptThread &thread) const;
};

template <class T, class R, class C, R (C::*Method)(SCompactPoolHandle) const>
void SComponentAccessorCastExpression<T, R, C, Method>::operator()(SOutput &out, SScriptThread &thread) const {
    CComponentHandle<C> hcomponent;
    SComponentNodeUtils::ComponentHandle<C>(thread, hcomponent, actor, component);
    if (hcomponent.Valid()) {
        R (C::*method)(SCompactPoolHandle) const = Method;
        typename C::MT *cs = hcomponent.template ComponentSystem<C>();
        out.output = (T)(cs->*method)(hcomponent.Component());
    } else {
        do {
            CFixedStringT<256> actorname_(actor.String());
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0,
                                    "~ Scriptnode can't find actor/component ~\n\tScript:           %s\n\tNode Type:        %s\n\tNode UUID:        %08llx\n\tTarget Actor:     %s\n\tTarget Component: %s\n",
                                    thread.script->name.String(), "ComponentAccessor", thread.currentnode,
                                    actorname_.SubString(actorname_.IndexOf("~~", 1, 0) + 1, (unsigned __int64)-1).Ascii(), component.String());
            } while (0);
        } while (0);
    }
}

template <class T, class C, T (C::*Method)() const>
struct SComponentSystemAccessorExpression {
    struct SOutput {
        T output;
        template <class I> int Inspect(I &inspector) {
            RAD_TRACE_SCOPE();
            RAD_INSPECT(output);
            return 0;
        }
    };
    template <class I> int Inspect(I &) { return 0; }
    void operator()(SOutput &out, SScriptThread &thread) const;
};

template <class T, class C, T (C::*Method)() const>
void SComponentSystemAccessorExpression<T, C, Method>::operator()(SOutput &out, SScriptThread &thread) const {
    typename C::MT *cs = SComponentNodeUtils::ComponentSystemMT<C>(thread);
    if (cs) {
        T (C::*method)() const = Method;
        out.output = (cs->*method)();
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eError, 0,
                                "~ Expression couldn't find component system ~\n\tScript:           %s\n\tNode UUID:        %08llx\n\tComponent System: %s\n",
                                thread.script->name.String(), thread.currentnode, C::Identity_().String());
        } while (0);
    }
}
}
