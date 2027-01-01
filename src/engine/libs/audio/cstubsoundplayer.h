#pragma once

#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/csoundstructure.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/presence/cfactoryinstaller.h"
#include <stddef.h>
namespace NRadEngine { class CStubSoundEmitter; }
namespace NRadEngine { class CSoundEmitter; }
namespace NRadEngine { class CStubSoundPlayer; }
namespace NRadEngine { class CSoundPlayer; }
namespace NRadEngine { class CStubSound; }
namespace NRadEngine { class CSound; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTaggedInit; }
namespace NRadEngine { struct SSoundHandle; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine {
class CStubSoundPlayer : public ::NRadEngine::CSoundPlayer {
protected:
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSoundEmitter,::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * stubsoundemitterfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSoundPlayer,::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * stubsoundplayerfactory;
    static ::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSound,::NRadEngine::CSound,::NRadEngine::CFactory> * stubsoundfactory;
public:
    ::NRadEngine::CCachedTarget<::NRadEngine::CSoundEmitter> emitter2d;
    static void InstallFactories();
    static void UninstallFactories();
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 type) {
        if (category == ::NRadEngine::CStubSoundPlayer::Category_() && type == ::NRadEngine::CStubSoundPlayer::Identity_())
            return 1;
        return ::NRadEngine::CSoundPlayer::StaticIsA(category, type);
    }
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) {
        if (!depth) {
            category = ::NRadEngine::CSoundPlayer::Category_();
            identity = ::NRadEngine::CSoundPlayer::Identity_();
        } else
            ::NRadEngine::CSoundPlayer::StaticParentInfo(category, identity, depth - 1);
    }
    virtual void ParentInfo(CSymbol64 &cat, CSymbol64 &id, unsigned __int64 depth) const { StaticParentInfo(cat, id, depth); }
    static const CPresenceTaggedInit &DefaultInit() {
        static CPresenceTaggedInit init(Category_(), Identity_());
        return init;
    }
    CStubSoundPlayer(const ::NRadEngine::CPresenceTaggedInit &);
    virtual int Initialize(::NRadEngine::CFlagsT<unsigned int,1>);
    virtual int Shutdown();
    virtual int Update(float);
    virtual ::NRadEngine::SSoundHandle * Play2DSound(::NRadEngine::CSoundSymbol, float, unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CStubSoundPlayer) == 1072, "sizeof NRadEngine::CStubSoundPlayer");
static_assert(offsetof(::NRadEngine::CStubSoundPlayer, emitter2d) == 1056, "offsetof NRadEngine::CStubSoundPlayer::emitter2d");

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CStubSoundPlayer::IsA(::NRadEngine::CSymbol64 category, ::NRadEngine::CSymbol64 identity) const { return StaticIsA(category, identity); }
}

namespace NRadEngine {
inline CStubSoundPlayer::CStubSoundPlayer(const CPresenceTaggedInit &init) : CSoundPlayer(init) {}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CStubSoundPlayer::Category_() { return RAD_SYM("CStubSoundPlayer"); }
inline ::NRadEngine::CSymbol64 NRadEngine::CStubSoundPlayer::Identity_() { return RAD_SYM("CStubSoundPlayer"); }
