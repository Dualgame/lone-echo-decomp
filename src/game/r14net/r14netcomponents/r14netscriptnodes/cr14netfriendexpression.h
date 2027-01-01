#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { namespace NRadGame {
class CR14NetFriendExpression {
public:
    struct SOutput {
    public:
        ::NRadEngine::CSymbol64 id;
        ::NRadEngine::CFixedStringT<64> name;
        ::NRadEngine::CFixedStringT<64> status;
        ::NRadEngine::SPad<3> pad;
        bool invitable;
        unsigned int invitableuserindex;
        template <class T0> int Inspect(T0 &);
    };
    unsigned int index = 0xffffffff;
    void operator()(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput &, ::NRadEngine::SScriptThread &) const;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFriendExpression) == 4, "sizeof NRadEngine::NRadGame::CR14NetFriendExpression");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression, index) == 0, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::index");
static_assert(sizeof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput) == 144, "sizeof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, id) == 0, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::id");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, name) == 8, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::name");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, status) == 72, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::status");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, pad) == 136, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::pad");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, invitable) == 139, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::invitable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14NetFriendExpression::SOutput, invitableuserindex) == 140, "offsetof NRadEngine::NRadGame::CR14NetFriendExpression::SOutput::invitableuserindex");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFriendExpression::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(index);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int CR14NetFriendExpression::SOutput::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(id);
    RAD_INSPECT(name);
    RAD_INSPECT(status);
    RAD_INSPECT(invitable);
    RAD_INSPECT(invitableuserindex);
    return 0;
}
}}
