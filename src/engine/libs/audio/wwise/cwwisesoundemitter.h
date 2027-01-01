#pragma once

#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SReverbBusInfo; }
namespace NRadEngine { struct SSoundAuxSend; }
namespace NRadEngine {
class CWwiseSoundEmitter : public ::NRadEngine::CSoundEmitter {
protected:
    int RegisterGameObject(const char *, unsigned int);
    int UnregisterGameObject();
    virtual void OnAttach();
    virtual void ApplyEmitterState(const ::NRadEngine::C44Matrix &);
public:
    ::NRadEngine::CMap<::NRadEngine::CSoundSymbol,::NRadEngine::CSoundSymbol> switchvalues;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) { if (category == Category_() && identity == Identity_()) return 1; return CSoundEmitter::StaticIsA(category, identity); }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceTaggedInit &DefaultInit() { static ::NRadEngine::CPresenceTaggedInit init(Category_(), Identity_()); return init; }
    CWwiseSoundEmitter(const ::NRadEngine::CPresenceTaggedInit &);
    virtual void Initialize(const char *, unsigned int, unsigned int);
    virtual void Shutdown();
    virtual void OnSimulationAfter(float);
    virtual void InitializeAs2D();
    virtual unsigned int SetSwitch(::NRadEngine::CSoundSymbol, ::NRadEngine::CSoundSymbol);
    virtual ::NRadEngine::CSoundSymbol GetSwitch(::NRadEngine::CSoundSymbol) const;
    virtual unsigned int ResetSwitch(::NRadEngine::CSoundSymbol);
    virtual const CMap<CSoundSymbol, CSoundSymbol> &GetSwitchList() const { return switchvalues; }
    virtual unsigned int Trigger(::NRadEngine::CSoundSymbol);
    virtual unsigned int SetParameter(::NRadEngine::CSoundSymbol, float, float);
    virtual unsigned int ResetParameter(::NRadEngine::CSoundSymbol, float);
    virtual unsigned int SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SReverbBusInfo> &);
    virtual unsigned int SetAuxSendValues(const ::NRadEngine::CTable<::NRadEngine::SSoundAuxSend> &, unsigned int);
    virtual unsigned int ResetAuxSendValues();
    virtual unsigned int SetObstructionOcclusion(float, float);
    virtual unsigned int SetVolume(float);
    virtual int SetListenerMask(unsigned int);
    virtual unsigned int SendSoundEvent(::NRadEngine::CSoundSymbol, unsigned int);
    virtual unsigned int CanSkipSoundStructureInterpolation() const { return sounds.iused == 0; }
};
}
static_assert(sizeof(::NRadEngine::CWwiseSoundEmitter) == 568, "sizeof NRadEngine::CWwiseSoundEmitter");
static_assert(offsetof(::NRadEngine::CWwiseSoundEmitter, switchvalues) == 504, "offsetof NRadEngine::CWwiseSoundEmitter::switchvalues");

inline void NRadEngine::CWwiseSoundEmitter::StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) {
    if (!depth) {
        category = ::NRadEngine::CSoundEmitter::Category_();
        identity = ::NRadEngine::CSoundEmitter::Identity_();
    } else
        ::NRadEngine::CSoundEmitter::StaticParentInfo(category, identity, depth - 1);
}

namespace NRadEngine {
inline void CWwiseSoundEmitter::ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
inline unsigned int CWwiseSoundEmitter::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundEmitter::Category_() { return ::NRadEngine::CSoundEmitter::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseSoundEmitter::Identity_() { return RAD_SYM("CWwiseSoundEmitter"); }
