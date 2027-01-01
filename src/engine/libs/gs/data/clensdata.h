#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/dyndata/cdynbase.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynfixed.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { class CLensData; }
namespace NRadEngine { class CLensDataRoot; }
namespace NRadEngine {
class CLensData : public ::NRadEngine::CDynFixed {
public:
    class CDef : public ::NRadEngine::CDynFixed::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
    static const ::NRadEngine::CLensData::CDef & Definition();
    CLensData(const ::NRadEngine::CLensData::CDef &, unsigned short);
    CLensData();
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float fov;
    float focusdistsmoothtime;
    ::NRadEngine::CDOFParams dof;
    ::NRadEngine::CDistortionParams distortion;
    ::NRadEngine::CChromAberParams ca;
    ::NRadEngine::CVignetteParams vignette;
    ::NRadEngine::CLensBokehParams lensbokeh;
    ::NRadEngine::CLensFlareAssetParams lensflareasset;
    void Initialize();
    void ApplyFSFX(::NRadEngine::CGFullScreenEffectSettings &) const;
    void Interpolate(float, const ::NRadEngine::CLensData &, const ::NRadEngine::CLensData &);
    unsigned int UseProportionalDOF() const;
    void SetUseProportionalDOF(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CLensData) == 128, "sizeof NRadEngine::CLensData");
static_assert(offsetof(::NRadEngine::CLensData, flags) == 0, "offsetof NRadEngine::CLensData::flags");
static_assert(offsetof(::NRadEngine::CLensData, fov) == 4, "offsetof NRadEngine::CLensData::fov");
static_assert(offsetof(::NRadEngine::CLensData, focusdistsmoothtime) == 8, "offsetof NRadEngine::CLensData::focusdistsmoothtime");
static_assert(offsetof(::NRadEngine::CLensData, dof) == 12, "offsetof NRadEngine::CLensData::dof");
static_assert(offsetof(::NRadEngine::CLensData, distortion) == 48, "offsetof NRadEngine::CLensData::distortion");
static_assert(offsetof(::NRadEngine::CLensData, ca) == 52, "offsetof NRadEngine::CLensData::ca");
static_assert(offsetof(::NRadEngine::CLensData, vignette) == 88, "offsetof NRadEngine::CLensData::vignette");
static_assert(offsetof(::NRadEngine::CLensData, lensbokeh) == 96, "offsetof NRadEngine::CLensData::lensbokeh");
static_assert(offsetof(::NRadEngine::CLensData, lensflareasset) == 112, "offsetof NRadEngine::CLensData::lensflareasset");
static_assert(sizeof(::NRadEngine::CLensData::CDef) == 32, "sizeof NRadEngine::CLensData::CDef");
namespace NRadEngine {
class CLensDataRoot : public ::NRadEngine::CDynDataRoot {
public:
    class CDef : public ::NRadEngine::CDynDataRoot::CDef {
    public:
        CDef(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
        CDef();
        virtual const ::NRadEngine::CDynBase::CDef * Parent() const;
        virtual unsigned __int64 Count() const;
        virtual unsigned int IsValidType(unsigned __int64, ::NRadEngine::CSymbol64) const;
    };
    static ::NRadEngine::CSymbol64 ClassName();
    static ::NRadEngine::CSymbol64 Type();
private:
    CLensDataRoot(const ::NRadEngine::CLensDataRoot &);
public:
    CLensDataRoot(const ::NRadEngine::CLensDataRoot::CDef &, unsigned __int64);
    CLensDataRoot();
private:
    const ::NRadEngine::CLensDataRoot & operator=(const ::NRadEngine::CLensDataRoot &);
public:
    static const ::NRadEngine::CLensDataRoot::CDef & Definition();
    unsigned int LensDataValid() const;
    ::NRadEngine::CSymbol64 LensDataType() const;
    const ::NRadEngine::CLensData & LensData() const;
    ::NRadEngine::CLensData & LensData();
    unsigned int LensDataIsA(::NRadEngine::CSymbol64) const;
};
}
static_assert(sizeof(::NRadEngine::CLensDataRoot) == 16, "sizeof NRadEngine::CLensDataRoot");
static_assert(sizeof(::NRadEngine::CLensDataRoot::CDef) == 32, "sizeof NRadEngine::CLensDataRoot::CDef");
