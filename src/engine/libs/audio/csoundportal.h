#pragma once

#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/audio/csoundvolume.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/runtime/cquantizerresource.h"
#include <stddef.h>
namespace NRadEngine { class CSoundPortal; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CSoundObject; }
namespace NRadEngine { struct SGSoundPortalData; }
namespace NRadEngine { class CSoundVolume; }
namespace NRadEngine { struct SSoundVolumeAdjacentInfo; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CQuantizerInstance; }
namespace NRadEngine {
class CSoundPortal : public ::NRadEngine::CSoundStructure {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundStructure::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSoundPortal(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundPortal();
    void Update();
    virtual void Shutdown();
    virtual void RemoveSoundObject(::NRadEngine::CSoundObject *);
    void Setup(const ::NRadEngine::SGSoundPortalData &);
    void ConnectVolume1(::NRadEngine::CSoundVolume *);
    void ConnectVolume2(::NRadEngine::CSoundVolume *);
    void AddPortal(::NRadEngine::CSoundPortal *);
    void RemovePortal(::NRadEngine::CSoundPortal *);
    unsigned int InPortalGroup(::NRadEngine::CSoundPortal *);
    void FillPortalGroup(::NRadEngine::SSoundVolumeAdjacentInfo &);
    void UpdateConnectionInPortalGroup(::NRadEngine::CSoundVolume *);
    void InterpolatePortalVolume(float);
    float CalculatePortalProgression(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    ::NRadEngine::COBB & GetOBB();
    const ::NRadEngine::COBB & GetOBB() const;
    ::NRadEngine::CSymbol64 GetVolume1Name() const;
    ::NRadEngine::CSymbol64 GetVolume2Name() const;
    ::NRadEngine::CSoundVolume * GetVolume1();
    ::NRadEngine::CSoundVolume * GetVolume2();
    ::NRadEngine::COBB obb;
    float percentage1;
    float percentage2;
    ::NRadEngine::CSymbol64 volume1name;
    ::NRadEngine::CSymbol64 volume2name;
    ::NRadEngine::CQuantizerInstance volume1ambienttransition;
    ::NRadEngine::CQuantizerInstance volume2ambienttransition;
    ::NRadEngine::CQuantizerInstance volume13dtransition;
    ::NRadEngine::CQuantizerInstance volume23dtransition;
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundVolume> volume1;
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundVolume> volume2;
    ::NRadEngine::CTableXT<::NRadEngine::CCachedTarget<::NRadEngine::CSoundPortal> > portals;
protected:
    float BlendWithQuantizer(float, ::NRadEngine::CQuantizerInstance &);
};
}
static_assert(sizeof(::NRadEngine::CSoundPortal) == 496, "sizeof NRadEngine::CSoundPortal");
static_assert(offsetof(::NRadEngine::CSoundPortal, obb) == 248, "offsetof NRadEngine::CSoundPortal::obb");
static_assert(offsetof(::NRadEngine::CSoundPortal, percentage1) == 288, "offsetof NRadEngine::CSoundPortal::percentage1");
static_assert(offsetof(::NRadEngine::CSoundPortal, percentage2) == 292, "offsetof NRadEngine::CSoundPortal::percentage2");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume1name) == 296, "offsetof NRadEngine::CSoundPortal::volume1name");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume2name) == 304, "offsetof NRadEngine::CSoundPortal::volume2name");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume1ambienttransition) == 312, "offsetof NRadEngine::CSoundPortal::volume1ambienttransition");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume2ambienttransition) == 336, "offsetof NRadEngine::CSoundPortal::volume2ambienttransition");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume13dtransition) == 360, "offsetof NRadEngine::CSoundPortal::volume13dtransition");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume23dtransition) == 384, "offsetof NRadEngine::CSoundPortal::volume23dtransition");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume1) == 408, "offsetof NRadEngine::CSoundPortal::volume1");
static_assert(offsetof(::NRadEngine::CSoundPortal, volume2) == 424, "offsetof NRadEngine::CSoundPortal::volume2");
static_assert(offsetof(::NRadEngine::CSoundPortal, portals) == 440, "offsetof NRadEngine::CSoundPortal::portals");

namespace NRadEngine {
inline CSymbol64 CSoundPortal::Category_() { return CSoundStructure::Category_(); }
inline CSymbol64 CSoundPortal::Identity_() { return RAD_SYM("CSoundPortal"); }
}

inline ::NRadEngine::CSoundVolume * NRadEngine::CSoundPortal::GetVolume1() { return volume1.Instance(); }
inline ::NRadEngine::CSoundVolume * NRadEngine::CSoundPortal::GetVolume2() { return volume2.Instance(); }

namespace NRadEngine {
inline void CSoundPortal::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
inline unsigned int CSoundPortal::IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::COBB & NRadEngine::CSoundPortal::GetOBB() { return obb; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundPortal::GetVolume1Name() const { return volume1name; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundPortal::GetVolume2Name() const { return volume2name; }
inline void NRadEngine::CSoundPortal::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundStructure::Category_(); a1 = ::NRadEngine::CSoundStructure::Identity_(); } else ::NRadEngine::CSoundStructure::StaticParentInfo(a0, a1, a2 - 1); }
