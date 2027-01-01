#pragma once

#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/nodes/cnode3d.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { class CSoundStructure; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine {
class CSoundObject : public ::NRadEngine::CNode3D {
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CNode3D::StaticIsA(category, identity); }
    virtual unsigned int IsA(CSymbol64 cat, CSymbol64 id) const { return StaticIsA(cat, id); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit & DefaultInit();
    CSoundObject(const ::NRadEngine::CPresenceTaggedInit &);
    virtual ~CSoundObject();
    virtual void Initialize();
    virtual void Update();
    virtual void Shutdown();
    virtual void ResetSoundObject(unsigned int);
    virtual void RestorePrevious(unsigned int);
    void UpdateNodePosition();
    ::NRadEngine::CSymbol64 GetName() const;
    ::NRadEngine::CSoundStructure * GetSoundStructure();
    ::NRadEngine::CSoundStructure * GetSoundStructurePrev();
    unsigned int MarkedForDeath() const;
    unsigned int IsStatic() const;
    unsigned int InPortal() const;
    unsigned int InPortalPrev() const;
    unsigned int EnteredPortal() const;
    unsigned int EnteredVolume() const;
    virtual const C3Vector &GetPosition() const { return nodeposition; }
    unsigned int CanSkipSoundStructureInterpolation() const;
    void SetSoundStructure(::NRadEngine::CSoundStructure *);
    void SetSoundStructurePrev(::NRadEngine::CSoundStructure *);
    void MarkForDeath();
    void SetIsStatic(unsigned int);
    ::NRadEngine::C3Vector nodeposition;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundStructure> soundstructure;
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundStructure> soundstructureprev;
};
}
static_assert(sizeof(::NRadEngine::CSoundObject) == 208, "sizeof NRadEngine::CSoundObject");
static_assert(offsetof(::NRadEngine::CSoundObject, nodeposition) == 152, "offsetof NRadEngine::CSoundObject::nodeposition");
static_assert(offsetof(::NRadEngine::CSoundObject, flags) == 164, "offsetof NRadEngine::CSoundObject::flags");
static_assert(offsetof(::NRadEngine::CSoundObject, name) == 168, "offsetof NRadEngine::CSoundObject::name");
static_assert(offsetof(::NRadEngine::CSoundObject, soundstructure) == 176, "offsetof NRadEngine::CSoundObject::soundstructure");
static_assert(offsetof(::NRadEngine::CSoundObject, soundstructureprev) == 192, "offsetof NRadEngine::CSoundObject::soundstructureprev");

namespace NRadEngine {
inline unsigned int CSoundObject::MarkedForDeath() const { return flags.True(1); }
}

#include "engine/libs/presence/ccachedtarget.h"
#include "engine/libs/audio/csoundstructure.h"
namespace NRadEngine {
inline CSoundStructure *CSoundObject::GetSoundStructure() { return soundstructure.Instance(); }
}

namespace NRadEngine {
inline void CSoundObject::ParentInfo(::NRadEngine::CSymbol64 & category, ::NRadEngine::CSymbol64 & identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CSoundObject::CanSkipSoundStructureInterpolation() const { return 0; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundObject::Category_() { return ::NRadEngine::CNode3D::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundObject::GetName() const { return name; }
inline ::NRadEngine::CSymbol64 NRadEngine::CSoundObject::Identity_() { return RAD_SYM("CSoundObject"); }
inline unsigned int NRadEngine::CSoundObject::IsStatic() const { return flags.True(2); }
inline void NRadEngine::CSoundObject::MarkForDeath() { flags.Set(1); }
inline void NRadEngine::CSoundObject::StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CNode3D::Category_(); a1 = ::NRadEngine::CNode3D::Identity_(); } else ::NRadEngine::CNode3D::StaticParentInfo(a0, a1, a2 - 1); }
