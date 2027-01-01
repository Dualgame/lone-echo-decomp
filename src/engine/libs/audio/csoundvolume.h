#pragma once

#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include <stddef.h>
namespace NRadEngine { struct SSoundAmbientInfo; }
namespace NRadEngine { struct SSoundAuxSend; }
namespace NRadEngine { struct SSoundSwitch; }
namespace NRadEngine { struct SSoundShapeData; }
namespace NRadEngine { struct SSoundVolumeAdjacentInfo; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CSoundObject; }
namespace NRadEngine { struct SGSoundVolumeData; }
namespace NRadEngine { class CSoundVolume; }
namespace NRadEngine { class CSoundPortal; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine {
class CSoundVolume : public ::NRadEngine::CSoundStructure {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundStructure::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CSoundVolume::StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CSoundVolume(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundVolume();
    void Update();
    virtual void Shutdown();
    virtual void RemoveSoundObject(::NRadEngine::CSoundObject *);
    void Setup(const ::NRadEngine::SGSoundVolumeData &);
    void AddAdjacentInfo(::NRadEngine::SSoundVolumeAdjacentInfo &);
    void RemoveAdjacentInfo(::NRadEngine::CSoundVolume *);
    unsigned int IsConnectingPortal(::NRadEngine::CSoundPortal *, unsigned __int64 &, unsigned __int64 &);
    unsigned int IsAdjacentVolume(::NRadEngine::CSoundVolume *, unsigned __int64 &);
    void PlayAmbientSounds();
    void StopAmbientSounds();
    void BlendAmbientSounds(float);
    void InterpolateEmitters(::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, float);
    void RotateEmitters(::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    void SetSwitches(::NRadEngine::CSoundEmitter *, unsigned int);
    void SetReverbBusses(::NRadEngine::CSoundEmitter *, unsigned int, float);
    void SetPortalVolume(float, float);
    int GetPriority() const { return priority; }
    float GetPortalProgression() const;
    unsigned __int64 ReverbInfoCount() const;
    ::NRadEngine::CTableXT<::NRadEngine::SSoundVolumeAdjacentInfo> & GetAdjacentInfo();
    const ::NRadEngine::CTable<::NRadEngine::SSoundShapeData> & ShapeInfo() const;
    virtual void PrintDebugInfo();
    int priority;
    float portalprogression;
    ::NRadEngine::CTableXT<::NRadEngine::SSoundAmbientInfo> ambientinfo;
    ::NRadEngine::CTable<::NRadEngine::SSoundAuxSend> reverbinfo;
    ::NRadEngine::CTable<::NRadEngine::SSoundSwitch> switchinfo;
    ::NRadEngine::CTable<::NRadEngine::SSoundShapeData> shapeinfo;
    ::NRadEngine::CTableXT<::NRadEngine::SSoundVolumeAdjacentInfo> adjacentinfo;
};
}
static_assert(sizeof(::NRadEngine::CSoundVolume) == 536, "sizeof NRadEngine::CSoundVolume");
static_assert(offsetof(::NRadEngine::CSoundVolume, priority) == 248, "offsetof NRadEngine::CSoundVolume::priority");
static_assert(offsetof(::NRadEngine::CSoundVolume, portalprogression) == 252, "offsetof NRadEngine::CSoundVolume::portalprogression");
static_assert(offsetof(::NRadEngine::CSoundVolume, ambientinfo) == 256, "offsetof NRadEngine::CSoundVolume::ambientinfo");
static_assert(offsetof(::NRadEngine::CSoundVolume, reverbinfo) == 312, "offsetof NRadEngine::CSoundVolume::reverbinfo");
static_assert(offsetof(::NRadEngine::CSoundVolume, switchinfo) == 368, "offsetof NRadEngine::CSoundVolume::switchinfo");
static_assert(offsetof(::NRadEngine::CSoundVolume, shapeinfo) == 424, "offsetof NRadEngine::CSoundVolume::shapeinfo");
static_assert(offsetof(::NRadEngine::CSoundVolume, adjacentinfo) == 480, "offsetof NRadEngine::CSoundVolume::adjacentinfo");
namespace NRadEngine {
struct SSoundVolumeAdjacentInfo {
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundVolume> volume;
    ::NRadEngine::CTableXT<::NRadEngine::CCachedTarget<::NRadEngine::CSoundPortal> > portals;
};
}
static_assert(sizeof(::NRadEngine::SSoundVolumeAdjacentInfo) == 72, "sizeof NRadEngine::SSoundVolumeAdjacentInfo");
static_assert(offsetof(::NRadEngine::SSoundVolumeAdjacentInfo, volume) == 0, "offsetof NRadEngine::SSoundVolumeAdjacentInfo::volume");
static_assert(offsetof(::NRadEngine::SSoundVolumeAdjacentInfo, portals) == 16, "offsetof NRadEngine::SSoundVolumeAdjacentInfo::portals");

namespace NRadEngine {
inline CSymbol64 CSoundVolume::Category_() { return CSoundStructure::Category_(); }
inline CSymbol64 CSoundVolume::Identity_() { return RAD_SYM("CSoundVolume"); }
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CSoundVolume::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

#include "audio/soundtypes.h"
namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CTableXT<::NRadEngine::SSoundVolumeAdjacentInfo> & NRadEngine::CSoundVolume::GetAdjacentInfo() { return adjacentinfo; }
inline float NRadEngine::CSoundVolume::GetPortalProgression() const { return portalprogression; }
inline unsigned __int64 NRadEngine::CSoundVolume::ReverbInfoCount() const { return reverbinfo.Used(); }
inline const ::NRadEngine::CTable<::NRadEngine::SSoundShapeData> & NRadEngine::CSoundVolume::ShapeInfo() const { return shapeinfo; }
inline void NRadEngine::CSoundVolume::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CSoundStructure::Category_(); a1 = ::NRadEngine::CSoundStructure::Identity_(); } else ::NRadEngine::CSoundStructure::StaticParentInfo(a0, a1, a2 - 1); }
