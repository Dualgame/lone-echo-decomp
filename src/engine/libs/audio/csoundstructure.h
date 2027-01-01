#pragma once

#include "engine/libs/presence/ccachedtarget.h"

#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSoundObject; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CLevel; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CSoundStructure : public ::NRadEngine::CNode3D {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CSoundStructure(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundStructure();
    virtual void Shutdown();
    virtual void RemoveSoundObject(::NRadEngine::CSoundObject *);
    void AddSoundObject(::NRadEngine::CSoundObject *);
    void CleanupSoundStructure();
    void ClearSoundObjects();
    void CalculateLevelOffset();
    ::NRadEngine::CSymbol64 GetName() const;
    const ::NRadEngine::CLevel * GetLevel() const;
    const ::NRadEngine::C3Vector & GetLevelOffset() const;
    void SetLevel(::NRadEngine::CLevel *);
    virtual void PrintDebugInfo();
    ::NRadEngine::C3Vector leveloffset;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CCachedTarget<::NRadEngine::CLevel> level;
    ::NRadEngine::CTableXT<::NRadEngine::CCachedTarget<::NRadEngine::CSoundObject> > soundobjects;
};
}
static_assert(sizeof(::NRadEngine::CSoundStructure) == 248, "sizeof NRadEngine::CSoundStructure");
static_assert(offsetof(::NRadEngine::CSoundStructure, leveloffset) == 152, "offsetof NRadEngine::CSoundStructure::leveloffset");
static_assert(offsetof(::NRadEngine::CSoundStructure, pad) == 164, "offsetof NRadEngine::CSoundStructure::pad");
static_assert(offsetof(::NRadEngine::CSoundStructure, name) == 168, "offsetof NRadEngine::CSoundStructure::name");
static_assert(offsetof(::NRadEngine::CSoundStructure, level) == 176, "offsetof NRadEngine::CSoundStructure::level");
static_assert(offsetof(::NRadEngine::CSoundStructure, soundobjects) == 192, "offsetof NRadEngine::CSoundStructure::soundobjects");

namespace NRadEngine {
inline const CLevel *CSoundStructure::GetLevel() const { return level.Instance(); }
}

namespace NRadEngine {
inline CSymbol64 CSoundStructure::Category_() { return CNode3D::Category_(); }
inline CSymbol64 CSoundStructure::Identity_() { return RAD_SYM("CSoundStructure"); }
}

namespace NRadEngine {
inline void CSoundStructure::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CSoundStructure::ClearSoundObjects() { soundobjects.Reset(); }
inline const ::NRadEngine::C3Vector & NRadEngine::CSoundStructure::GetLevelOffset() const { return leveloffset; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundStructure::GetName() const { return name; }
inline void NRadEngine::CSoundStructure::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
