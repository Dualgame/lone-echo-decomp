#include "engine/libs/audio/cstubsound.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/audio/cstubsoundemitter.h"
#include "engine/libs/audio/cstubsoundplayer.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

namespace NRadEngine {
void CStubSoundPlayer::InstallFactories() {
    CSoundPlayer::InstallFactories();
    stubsoundemitterfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryOverrideInstaller<CStubSoundEmitter, CSoundEmitter, CFactory>))) CFactoryOverrideInstaller<CStubSoundEmitter, CSoundEmitter, CFactory>;
    stubsoundplayerfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryOverrideInstaller<CStubSoundPlayer, CSoundPlayer, CFactory>))) CFactoryOverrideInstaller<CStubSoundPlayer, CSoundPlayer, CFactory>;
    stubsoundfactory = new (CMemoryContext::Current().Alloc(sizeof(CFactoryOverrideInstaller<CStubSound, CSound, CFactory>))) CFactoryOverrideInstaller<CStubSound, CSound, CFactory>;
}
}

namespace NRadEngine {
void CStubSoundPlayer::UninstallFactories() {
    if (stubsoundemitterfactory) {
        RAD_DELETE(stubsoundemitterfactory);
        stubsoundemitterfactory = 0;
    }
    if (stubsoundplayerfactory) {
        RAD_DELETE(stubsoundplayerfactory);
        stubsoundplayerfactory = 0;
    }
    if (stubsoundfactory) {
        RAD_DELETE(stubsoundfactory);
        stubsoundfactory = 0;
    }
    CSoundPlayer::UninstallFactories();
}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/audio/csoundemitter.h"
#include "engine/libs/presence/cpresencefactory.h"
namespace NRadEngine {
int CStubSoundPlayer::Initialize(CFlagsT<unsigned int, 1> flags) {
    RAD_CHECK_RETURN(CSoundPlayer::Initialize(flags));
    const char *name = 0;
    emitter2d = CCachedTarget<CSoundEmitter>(CreatePresence<CSoundEmitter>(CSoundEmitter::Identity_(), 0));
    emitter2d->Initialize(name, 0, 1);
    return 0;
}
}

namespace NRadEngine {
int CStubSoundPlayer::Shutdown() {
    if (emitter2d.Valid()) {
        emitter2d->Shutdown();
        ReleasePresence(emitter2d.Instance());
        emitter2d = CCachedTarget<CSoundEmitter>();
    }
    return CSoundPlayer::Shutdown();
}
}

namespace NRadEngine {
int CStubSoundPlayer::Update(float dt) {
    int result = CSoundPlayer::Update(dt);
    if (result) {
        return result;
    }
    emitter2d->Update();
    return 0;
}
}

namespace NRadEngine {
SSoundHandle *CStubSoundPlayer::Play2DSound(CSoundSymbol name, float rampin, unsigned int restart)
{
    if (!emitter2d.Valid())
        return 0;
    SSoundHandle *handle = emitter2d->CreateSound(name, 1);
    handle->sound->Play(rampin, restart, 0, 0);
    return handle;
}
}

namespace NRadEngine {
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSoundEmitter,::NRadEngine::CSoundEmitter,::NRadEngine::CFactory> * CStubSoundPlayer::stubsoundemitterfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSoundPlayer,::NRadEngine::CSoundPlayer,::NRadEngine::CFactory> * CStubSoundPlayer::stubsoundplayerfactory;
::NRadEngine::CFactoryOverrideInstaller<::NRadEngine::CStubSound,::NRadEngine::CSound,::NRadEngine::CFactory> * CStubSoundPlayer::stubsoundfactory;
}
