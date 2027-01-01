#pragma once
#include "animation/splayanimspec.h"

#include "engine/libs/animation/data/sanimiddata.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { struct SAnimSpecData; }
namespace NRadEngine { struct SPlayAnimSpec; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SAnimSpecData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 parentnode;
    unsigned __int64 transutime;
    unsigned __int64 transutimeout;
    unsigned __int64 startutime;
    unsigned __int64 endutime;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float transsmoothin;
    float transsmoothout;
    ::NRadEngine::SPad<4> padding;
    ::NRadEngine::CSymbol64 blendcurvestyle;
    float blendcurvep;
    float blendcurves;
    ::NRadEngine::SAnimIdData animid;
    unsigned int operator==(const ::NRadEngine::SAnimSpecData &) const;
    unsigned int operator!=(const ::NRadEngine::SAnimSpecData &) const;
    const ::NRadEngine::SAnimSpecData & operator=(const ::NRadEngine::SAnimSpecData &);
    void FillSpec(SPlayAnimSpec &spec) const
    {
        spec.name = animid.name;
        spec.animset = animid.animset;
        spec.parentnode = parentnode;
        spec.transitionparms = STransitionParms(transutime);
        spec.transitionparms.udurationout = transutimeout;
        spec.startutime = startutime;
        spec.endutime = endutime;
        spec.flags.SetTo(4, flags.True(1));
        spec.flags.SetTo(1, flags.True(2));
        spec.transitionparms.smoothin = transsmoothin;
        spec.transitionparms.smoothout = transsmoothout;
        spec.transitionparms.ignoretransout = flags.True(4);
        SetBlendCurves(blendcurvestyle, spec.transitionparms.blendcurvep, spec.transitionparms.blendcurves, blendcurvep, blendcurves);
    }
    static void SetBlendCurves(CSymbol64 style, float &blendcurvep, float &blendcurves, float customp, float customs)
    {
        if (style == RAD_SYM("Linear")) {
            blendcurvep = 0.0f;
            blendcurves = 0.0f;
        } else if (style == RAD_SYM("Ease In")) {
            blendcurvep = 1.0f;
            blendcurves = 0.5f;
        } else if (style == RAD_SYM("Ease Out")) {
            blendcurvep = 0.0f;
            blendcurves = 0.5f;
        } else if (style == RAD_SYM("Ease In/Out")) {
            blendcurvep = 0.5f;
            blendcurves = 0.5f;
        } else if (style == RAD_SYM("Custom")) {
            blendcurvep = customp;
            blendcurves = customs;
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[ANIMATION] SetBlendCurves has invalid blend curve style %s. Using default value (linear).", style.String()); } while (0);
            blendcurvep = 0.0f;
            blendcurves = 0.0f;
        }
    }
    unsigned int Valid() const;
    unsigned int ResumeAnim() const;
    unsigned int NoRestart() const;
    unsigned int IgnoreTransOut() const;
    void SetResumeAnim(unsigned int);
    void SetNoRestart(unsigned int);
    void SetIgnoreTransOut(unsigned int);
    SAnimSpecData();
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_AS(parentnode, "Layer");
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectTime<::NRadEngine::eMicroseconds>(inspector, transutime, RAD_INSPECT_NAME("TransTime")));
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectTime<::NRadEngine::eMicroseconds>(inspector, transutimeout, RAD_INSPECT_NAME("TransOutTime")));
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectTime<::NRadEngine::eMicroseconds>(inspector, startutime, RAD_INSPECT_NAME("StartTime")));
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectTime<::NRadEngine::eMicroseconds>(inspector, endutime, RAD_INSPECT_NAME("EndTime")));
        RAD_INSPECT(flags);
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x1u, RAD_INSPECT_NAME("ResumeAnim")));
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x2u, RAD_INSPECT_NAME("NoRestart")));
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectFlagBit(inspector, flags.flags[0], 0x4u, RAD_INSPECT_NAME("IgnoreTransOut")));
        RAD_INSPECT(transsmoothin);
        RAD_INSPECT(transsmoothout);
        RAD_INSPECT(padding);
        RAD_INSPECT(blendcurvestyle);
        RAD_INSPECT(blendcurvep);
        RAD_INSPECT(blendcurves);
        RAD_INSPECT(animid);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SAnimSpecData) == 88, "sizeof NRadEngine::SAnimSpecData");
static_assert(offsetof(::NRadEngine::SAnimSpecData, parentnode) == 0, "offsetof NRadEngine::SAnimSpecData::parentnode");
static_assert(offsetof(::NRadEngine::SAnimSpecData, transutime) == 8, "offsetof NRadEngine::SAnimSpecData::transutime");
static_assert(offsetof(::NRadEngine::SAnimSpecData, transutimeout) == 16, "offsetof NRadEngine::SAnimSpecData::transutimeout");
static_assert(offsetof(::NRadEngine::SAnimSpecData, startutime) == 24, "offsetof NRadEngine::SAnimSpecData::startutime");
static_assert(offsetof(::NRadEngine::SAnimSpecData, endutime) == 32, "offsetof NRadEngine::SAnimSpecData::endutime");
static_assert(offsetof(::NRadEngine::SAnimSpecData, flags) == 40, "offsetof NRadEngine::SAnimSpecData::flags");
static_assert(offsetof(::NRadEngine::SAnimSpecData, transsmoothin) == 44, "offsetof NRadEngine::SAnimSpecData::transsmoothin");
static_assert(offsetof(::NRadEngine::SAnimSpecData, transsmoothout) == 48, "offsetof NRadEngine::SAnimSpecData::transsmoothout");
static_assert(offsetof(::NRadEngine::SAnimSpecData, padding) == 52, "offsetof NRadEngine::SAnimSpecData::padding");
static_assert(offsetof(::NRadEngine::SAnimSpecData, blendcurvestyle) == 56, "offsetof NRadEngine::SAnimSpecData::blendcurvestyle");
static_assert(offsetof(::NRadEngine::SAnimSpecData, blendcurvep) == 64, "offsetof NRadEngine::SAnimSpecData::blendcurvep");
static_assert(offsetof(::NRadEngine::SAnimSpecData, blendcurves) == 68, "offsetof NRadEngine::SAnimSpecData::blendcurves");
static_assert(offsetof(::NRadEngine::SAnimSpecData, animid) == 72, "offsetof NRadEngine::SAnimSpecData::animid");
namespace NRadEngine {
struct SAnimSchemeData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CTableXT<::NRadEngine::SAnimSpecData> anims;
    ::NRadEngine::CSymbol64 progressnode;
    SAnimSchemeData();
};
}
static_assert(sizeof(::NRadEngine::SAnimSchemeData) == 64, "sizeof NRadEngine::SAnimSchemeData");
static_assert(offsetof(::NRadEngine::SAnimSchemeData, anims) == 0, "offsetof NRadEngine::SAnimSchemeData::anims");
static_assert(offsetof(::NRadEngine::SAnimSchemeData, progressnode) == 56, "offsetof NRadEngine::SAnimSchemeData::progressnode");

namespace NRadEngine {
inline const SAnimSpecData &SAnimSpecData::operator=(const SAnimSpecData &rhs) {
    animid = rhs.animid;
    parentnode = rhs.parentnode;
    transutime = rhs.transutime;
    transutimeout = rhs.transutimeout;
    startutime = rhs.startutime;
    endutime = rhs.endutime;
    flags = rhs.flags;
    transsmoothin = rhs.transsmoothin;
    transsmoothout = rhs.transsmoothout;
    blendcurvestyle = rhs.blendcurvestyle;
    blendcurvep = rhs.blendcurvep;
    blendcurves = rhs.blendcurves;
    return *this;
}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline SAnimSpecData::SAnimSpecData() : padding(0) {
    parentnode = kEmptySymbol;
    transutime = 0;
    transutimeout = 0;
    startutime = 0;
    endutime = 0;
    flags = 0;
    transsmoothin = 0.0f;
    transsmoothout = 0.0f;
    blendcurvestyle = RAD_SYM("linear");
    blendcurvep = 0.0f;
    blendcurves = 0.0f;
}
}

inline unsigned int NRadEngine::SAnimSpecData::IgnoreTransOut() const { return flags.True(4); }
inline unsigned int NRadEngine::SAnimSpecData::NoRestart() const { return flags.True(2); }
inline unsigned int NRadEngine::SAnimSpecData::ResumeAnim() const { return flags.True(1); }
