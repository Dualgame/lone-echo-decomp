#pragma once

#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSerializer; }
namespace NRadEngine { class CStream; }
namespace NRadEngine { struct SPlayVOSpec; }
namespace NRadEngine { struct SVoiceOver; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SVoiceOverVariation; }
namespace NRadEngine { struct SVoiceOverSwitchGroup; }
namespace NRadEngine { struct SVoiceOverEvent; }
namespace NRadEngine {
struct SVoiceOverId {
public:
    ::NRadEngine::CSymbol64 id;
    ::NRadEngine::CSymbol64 voset;
    SVoiceOverId();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOverId) == 16, "sizeof NRadEngine::SVoiceOverId");
static_assert(offsetof(::NRadEngine::SVoiceOverId, id) == 0, "offsetof NRadEngine::SVoiceOverId::id");
static_assert(offsetof(::NRadEngine::SVoiceOverId, voset) == 8, "offsetof NRadEngine::SVoiceOverId::voset");
namespace NRadEngine {
struct SVoiceOverAnim {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 animset;
    ::NRadEngine::CSymbol64 layer;
    ::NRadEngine::CSymbol64 model;
    SVoiceOverAnim();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOverAnim) == 32, "sizeof NRadEngine::SVoiceOverAnim");
static_assert(offsetof(::NRadEngine::SVoiceOverAnim, name) == 0, "offsetof NRadEngine::SVoiceOverAnim::name");
static_assert(offsetof(::NRadEngine::SVoiceOverAnim, animset) == 8, "offsetof NRadEngine::SVoiceOverAnim::animset");
static_assert(offsetof(::NRadEngine::SVoiceOverAnim, layer) == 16, "offsetof NRadEngine::SVoiceOverAnim::layer");
static_assert(offsetof(::NRadEngine::SVoiceOverAnim, model) == 24, "offsetof NRadEngine::SVoiceOverAnim::model");
namespace NRadEngine {
struct SPlayVOSpec {
public:
    ::NRadEngine::CSymbol64 id;
    ::NRadEngine::CSoundSymbol soundid;
    unsigned int sendevtondeath;
    ::NRadEngine::CSymbol64 tag;
    int priority;
    float range;
    ::NRadEngine::CSymbol64 subtitleid;
    ::NRadEngine::SVoiceOverAnim faceanim;
    ::NRadEngine::SVoiceOverAnim bodyanim;
    SPlayVOSpec();
};
}
static_assert(sizeof(::NRadEngine::SPlayVOSpec) == 104, "sizeof NRadEngine::SPlayVOSpec");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, id) == 0, "offsetof NRadEngine::SPlayVOSpec::id");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, soundid) == 8, "offsetof NRadEngine::SPlayVOSpec::soundid");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, sendevtondeath) == 12, "offsetof NRadEngine::SPlayVOSpec::sendevtondeath");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, tag) == 16, "offsetof NRadEngine::SPlayVOSpec::tag");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, priority) == 24, "offsetof NRadEngine::SPlayVOSpec::priority");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, range) == 28, "offsetof NRadEngine::SPlayVOSpec::range");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, subtitleid) == 32, "offsetof NRadEngine::SPlayVOSpec::subtitleid");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, faceanim) == 40, "offsetof NRadEngine::SPlayVOSpec::faceanim");
static_assert(offsetof(::NRadEngine::SPlayVOSpec, bodyanim) == 72, "offsetof NRadEngine::SPlayVOSpec::bodyanim");
namespace NRadEngine {
struct SVoiceOver {
public:
    ::NRadEngine::CSymbol64 switchname;
    ::NRadEngine::CSoundSymbol soundid;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CSymbol64 subtitleid;
    ::NRadEngine::SVoiceOverAnim faceanim;
    SVoiceOver();
    void FillSpec(::NRadEngine::SPlayVOSpec &) const;
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    static __int64 Compare(const ::NRadEngine::SVoiceOver &, const ::NRadEngine::SVoiceOver &);
    static __int64 Compare(const ::NRadEngine::SVoiceOver &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOver) == 56, "sizeof NRadEngine::SVoiceOver");
static_assert(offsetof(::NRadEngine::SVoiceOver, switchname) == 0, "offsetof NRadEngine::SVoiceOver::switchname");
static_assert(offsetof(::NRadEngine::SVoiceOver, soundid) == 8, "offsetof NRadEngine::SVoiceOver::soundid");
static_assert(offsetof(::NRadEngine::SVoiceOver, pad) == 12, "offsetof NRadEngine::SVoiceOver::pad");
static_assert(offsetof(::NRadEngine::SVoiceOver, subtitleid) == 16, "offsetof NRadEngine::SVoiceOver::subtitleid");
static_assert(offsetof(::NRadEngine::SVoiceOver, faceanim) == 24, "offsetof NRadEngine::SVoiceOver::faceanim");
namespace NRadEngine {
struct SVoiceOverVariation {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CTableXT<::NRadEngine::SVoiceOver> switches;
    SVoiceOverVariation();
    void Finalize();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    static __int64 Compare(const ::NRadEngine::SVoiceOverVariation &, const ::NRadEngine::SVoiceOverVariation &);
    static __int64 Compare(const ::NRadEngine::SVoiceOverVariation &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOverVariation) == 64, "sizeof NRadEngine::SVoiceOverVariation");
static_assert(offsetof(::NRadEngine::SVoiceOverVariation, name) == 0, "offsetof NRadEngine::SVoiceOverVariation::name");
static_assert(offsetof(::NRadEngine::SVoiceOverVariation, switches) == 8, "offsetof NRadEngine::SVoiceOverVariation::switches");
namespace NRadEngine {
struct SVoiceOverSwitchGroup {
public:
    ::NRadEngine::CTableXT<::NRadEngine::SVoiceOverVariation> variations;
    ::NRadEngine::CSymbol64 name;
    SVoiceOverSwitchGroup();
    void Finalize();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    static __int64 Compare(const ::NRadEngine::SVoiceOverSwitchGroup &, const ::NRadEngine::SVoiceOverSwitchGroup &);
    static __int64 Compare(const ::NRadEngine::SVoiceOverSwitchGroup &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOverSwitchGroup) == 64, "sizeof NRadEngine::SVoiceOverSwitchGroup");
static_assert(offsetof(::NRadEngine::SVoiceOverSwitchGroup, variations) == 0, "offsetof NRadEngine::SVoiceOverSwitchGroup::variations");
static_assert(offsetof(::NRadEngine::SVoiceOverSwitchGroup, name) == 56, "offsetof NRadEngine::SVoiceOverSwitchGroup::name");
namespace NRadEngine {
struct SVoiceOverEvent {
public:
    unsigned int flagformat;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSymbol64 id;
    ::NRadEngine::CSymbol64 tag;
    int priority;
    float range;
    ::NRadEngine::SVoiceOverAnim bodyanim;
    ::NRadEngine::CTableXT<::NRadEngine::SVoiceOverSwitchGroup> groups;
    SVoiceOverEvent();
    void FillSpec(::NRadEngine::SPlayVOSpec &) const;
    void Finalize();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    unsigned int IgnoreSwitchGroup() const;
    void SetIgnoreSwitchGroup(unsigned int);
    unsigned int SendFinishedEventOnDeath() const;
    void SetSendFinishedEventOnDeath(unsigned int);
    static __int64 Compare(const ::NRadEngine::SVoiceOverEvent &, const ::NRadEngine::SVoiceOverEvent &);
    static __int64 Compare(const ::NRadEngine::SVoiceOverEvent &, const ::NRadEngine::CSymbol64 &);
};
}
static_assert(sizeof(::NRadEngine::SVoiceOverEvent) == 120, "sizeof NRadEngine::SVoiceOverEvent");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, flagformat) == 0, "offsetof NRadEngine::SVoiceOverEvent::flagformat");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, flags) == 4, "offsetof NRadEngine::SVoiceOverEvent::flags");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, id) == 8, "offsetof NRadEngine::SVoiceOverEvent::id");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, tag) == 16, "offsetof NRadEngine::SVoiceOverEvent::tag");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, priority) == 24, "offsetof NRadEngine::SVoiceOverEvent::priority");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, range) == 28, "offsetof NRadEngine::SVoiceOverEvent::range");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, bodyanim) == 32, "offsetof NRadEngine::SVoiceOverEvent::bodyanim");
static_assert(offsetof(::NRadEngine::SVoiceOverEvent, groups) == 64, "offsetof NRadEngine::SVoiceOverEvent::groups");
namespace NRadEngine {
class CVOData {
public:
    ::NRadEngine::CTableXT<::NRadEngine::SVoiceOverEvent> events;
    void Finalize();
    unsigned int ValidateData(::NRadEngine::CString &);
    int Serialize(::NRadEngine::CSerializer &);
    int AttachToStream(::NRadEngine::CStream &);
    void Detach();
};
}
static_assert(sizeof(::NRadEngine::CVOData) == 56, "sizeof NRadEngine::CVOData");
static_assert(offsetof(::NRadEngine::CVOData, events) == 0, "offsetof NRadEngine::CVOData::events");

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SVoiceOverId::SVoiceOverId() { id = ::NRadEngine::kEmptySymbol; voset = ::NRadEngine::kEmptySymbol; }

inline unsigned int NRadEngine::SVoiceOverEvent::SendFinishedEventOnDeath() const { return flags.True(2); }
inline void NRadEngine::SVoiceOverEvent::SetIgnoreSwitchGroup(unsigned int a0) { flags.SetTo(1, a0); }
inline void NRadEngine::SVoiceOverEvent::SetSendFinishedEventOnDeath(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::SVoiceOverVariation::Finalize() { switches.Optimize(); }
