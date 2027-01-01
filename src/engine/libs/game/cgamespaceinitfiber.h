#pragma once

#include "engine/libs/components/sactordata.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/threading/cfiber.h"
#include <stddef.h>
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { struct SNodeGraph; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine {
class CGameSpaceInitFiber : public ::NRadEngine::CFiber {
public:
    ::NRadEngine::CncaGameSpace * gamespace;
    ::NRadEngine::CSymbol64 levelname;
    ::NRadEngine::CSymbol64 loaderlevelname;
    ::NRadEngine::CLevelLoadOptions options;
    const ::NRadEngine::CTable<::NRadEngine::SNodeGraph const *> * nodegraphs;
    const ::NRadEngine::SActorData::SResource * actordata;
    const ::NRadEngine::CTable<::NRadEngine::CSymbol64> * cs;
    const ::NRadEngine::CTable<void *> * csdata;
    ::NRadEngine::CArchiveResource * archive;
    void (* callback)(void *, ::NRadEngine::CncaGameSpace *, unsigned int);
    void *callbackcontext;
    float timeslice;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    virtual void Run();
    CGameSpaceInitFiber();
    unsigned int StartDisabled() const;
    void SetStartDisabled(unsigned int);
    unsigned int Failed() const;
    void SetFailed(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGameSpaceInitFiber) == 264, "sizeof NRadEngine::CGameSpaceInitFiber");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, gamespace) == 72, "offsetof NRadEngine::CGameSpaceInitFiber::gamespace");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, levelname) == 80, "offsetof NRadEngine::CGameSpaceInitFiber::levelname");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, loaderlevelname) == 88, "offsetof NRadEngine::CGameSpaceInitFiber::loaderlevelname");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, options) == 96, "offsetof NRadEngine::CGameSpaceInitFiber::options");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, nodegraphs) == 200, "offsetof NRadEngine::CGameSpaceInitFiber::nodegraphs");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, actordata) == 208, "offsetof NRadEngine::CGameSpaceInitFiber::actordata");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, cs) == 216, "offsetof NRadEngine::CGameSpaceInitFiber::cs");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, csdata) == 224, "offsetof NRadEngine::CGameSpaceInitFiber::csdata");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, archive) == 232, "offsetof NRadEngine::CGameSpaceInitFiber::archive");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, callback) == 240, "offsetof NRadEngine::CGameSpaceInitFiber::callback");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, callbackcontext) == 248, "offsetof NRadEngine::CGameSpaceInitFiber::callbackcontext");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, timeslice) == 256, "offsetof NRadEngine::CGameSpaceInitFiber::timeslice");
static_assert(offsetof(::NRadEngine::CGameSpaceInitFiber, flags) == 260, "offsetof NRadEngine::CGameSpaceInitFiber::flags");

inline unsigned int NRadEngine::CGameSpaceInitFiber::Failed() const { return flags.True(4); }
inline void NRadEngine::CGameSpaceInitFiber::SetFailed(unsigned int a0) { flags.SetTo(4, a0); }
inline void NRadEngine::CGameSpaceInitFiber::SetStartDisabled(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::CGameSpaceInitFiber::StartDisabled() const { return flags.True(1); }
