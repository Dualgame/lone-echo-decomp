#pragma once

#include "engine/libs/animation/data/animtypes.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/ctarget.h"
#include <stddef.h>
namespace NRadEngine { class CTarget; }
namespace NRadEngine { class CAnimSampleMask; }
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine {
struct SPlayAnimSpec {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animset;
    __int64 startutime;
    __int64 endutime;
    ::NRadEngine::STransitionParms transitionparms;
    float startprogress;
    ::NRadEngine::CTarget parenttree;
    ::NRadEngine::EAnimTreeMode treemode;
    float timescale;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::EAttachmentMode attachmode;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CSymbol64 parentnode;
    ::NRadEngine::CTarget * newtree;
    ::NRadEngine::CAnimSampleMask * mask;
    ::NRadEngine::CGScene * scene;
    void Init(CSymbol64 animset_, unsigned __int64 transutime) {
        animset = animset_;
        transitionparms = STransitionParms(0);
        transitionparms = STransitionParms(transutime);
        startutime = 0;
        startprogress = 0.0f;
        parenttree = CTarget(0);
        parentnode = kEmptySymbol;
        treemode = ePlayDefault;
        timescale = 1.0f;
        flags = 0;
        attachmode = eAttachTransition;
        mask = 0;
        newtree = 0;
        scene = 0;
    }
    SPlayAnimSpec(CSymbol64 animset_ = ::NRadEngine::kEmptySymbol, unsigned __int64 transutime = 0) : transitionparms(0) { Init(animset_, transutime); }
    unsigned int NoRestart() const;
    unsigned int ContinueAnim() const;
    unsigned int ResumeAnim() const;
    unsigned int NoTransOverride() const;
    unsigned int ClonedAnimation() const;
    void SetNoRestart(unsigned int);
    void SetContinueAnim(unsigned int);
    void SetResumeAnim(unsigned int);
    void SetNoTransOverride(unsigned int);
    void SetClonedAnimation(unsigned int);
    unsigned int operator==(const ::NRadEngine::SPlayAnimSpec &);
    unsigned int operator!=(const ::NRadEngine::SPlayAnimSpec &);
    SPlayAnimSpec &operator=(const SPlayAnimSpec &rhs) {
        name = rhs.name;
        animset = rhs.animset;
        transitionparms = rhs.transitionparms;
        startutime = rhs.startutime;
        endutime = rhs.endutime;
        startprogress = rhs.startprogress;
        parenttree = rhs.parenttree;
        parentnode = rhs.parentnode;
        treemode = rhs.treemode;
        timescale = rhs.timescale;
        flags = rhs.flags;
        newtree = rhs.newtree;
        attachmode = rhs.attachmode;
        mask = rhs.mask;
        scene = rhs.scene;
        return *this;
    }
    static __int64 Compare(const ::NRadEngine::SPlayAnimSpec &, const ::NRadEngine::SPlayAnimSpec &);
};
}
static_assert(sizeof(::NRadEngine::SPlayAnimSpec) == 192, "sizeof NRadEngine::SPlayAnimSpec");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, name) == 0, "offsetof NRadEngine::SPlayAnimSpec::name");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, animset) == 8, "offsetof NRadEngine::SPlayAnimSpec::animset");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, startutime) == 16, "offsetof NRadEngine::SPlayAnimSpec::startutime");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, endutime) == 24, "offsetof NRadEngine::SPlayAnimSpec::endutime");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, transitionparms) == 32, "offsetof NRadEngine::SPlayAnimSpec::transitionparms");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, startprogress) == 128, "offsetof NRadEngine::SPlayAnimSpec::startprogress");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, parenttree) == 132, "offsetof NRadEngine::SPlayAnimSpec::parenttree");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, treemode) == 140, "offsetof NRadEngine::SPlayAnimSpec::treemode");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, timescale) == 144, "offsetof NRadEngine::SPlayAnimSpec::timescale");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, flags) == 148, "offsetof NRadEngine::SPlayAnimSpec::flags");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, attachmode) == 152, "offsetof NRadEngine::SPlayAnimSpec::attachmode");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, padding) == 156, "offsetof NRadEngine::SPlayAnimSpec::padding");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, parentnode) == 160, "offsetof NRadEngine::SPlayAnimSpec::parentnode");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, newtree) == 168, "offsetof NRadEngine::SPlayAnimSpec::newtree");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, mask) == 176, "offsetof NRadEngine::SPlayAnimSpec::mask");
static_assert(offsetof(::NRadEngine::SPlayAnimSpec, scene) == 184, "offsetof NRadEngine::SPlayAnimSpec::scene");

namespace NRadEngine {
inline unsigned int SPlayAnimSpec::NoRestart() const { return flags.True(0x1); }
inline void SPlayAnimSpec::SetNoRestart(unsigned int norestart) { flags.SetTo(0x1, norestart); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

inline unsigned int NRadEngine::SPlayAnimSpec::ContinueAnim() const { return flags.True(2); }
inline unsigned int NRadEngine::SPlayAnimSpec::ResumeAnim() const { return flags.True(4); }
inline void NRadEngine::SPlayAnimSpec::SetClonedAnimation(unsigned int a0) { flags.SetTo(16, a0); }
inline void NRadEngine::SPlayAnimSpec::SetResumeAnim(unsigned int a0) { flags.SetTo(4, a0); }
