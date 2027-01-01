#include "engine/libs/audio/csoundobject.h"
#include "engine/libs/audio/csoundstructure.h"
#include "audio/csoundportal.h"

namespace NRadEngine {
CSoundObject::CSoundObject(const CPresenceTaggedInit& init) : CNode3D(init), flags(0) {
    name = kEmptySymbol;
    soundstructure = CCachedTarget<CSoundStructure>(0);
    soundstructureprev = CCachedTarget<CSoundStructure>(0);
    flags.SetFlags(0);
}
}

namespace NRadEngine {
CSoundObject::~CSoundObject() {
}
}
namespace NRadEngine {
void CSoundObject::Initialize() { flags.SetFlags(0, 0); }
}

namespace NRadEngine {
void CSoundObject::Update() {}
}

namespace NRadEngine {
void CSoundObject::Shutdown() {
    if (soundstructure.Valid())
        soundstructure->RemoveSoundObject(this);
    soundstructure = CCachedTarget<CSoundStructure>(0);
    soundstructureprev = CCachedTarget<CSoundStructure>(0);
}
}

namespace NRadEngine {
void CSoundObject::ResetSoundObject(unsigned int keepprev) {
    if (keepprev)
        soundstructureprev = soundstructure;
    soundstructure = CCachedTarget<CSoundStructure>(0);
}
}

namespace NRadEngine {
void CSoundObject::RestorePrevious(unsigned int force) {
    if (!force && soundstructure.Valid()) {
        return;
    }
    soundstructure = soundstructureprev;
    if (soundstructure.Valid()) {
        soundstructure->AddSoundObject(this);
    }
}
}

namespace NRadEngine {
void CSoundObject::UpdateNodePosition()
{
    nodeposition = FlattenedWorldTransform().Row3();
}
}

namespace NRadEngine {
unsigned int CSoundObject::InPortal() const {
    if (soundstructure.Valid() && soundstructure->IsType<CSoundPortal>())
        return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CSoundObject::InPortalPrev() const {
    if (soundstructureprev.Valid() && soundstructureprev->IsType<CSoundPortal>())
        return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CSoundObject::EnteredPortal() const {
    if (InPortal() && soundstructureprev.Valid() && soundstructureprev->IsType<CSoundPortal>() &&
        soundstructure.Instance() == soundstructureprev.Instance())
        return 0;
    return 1;
}
}

namespace NRadEngine {
unsigned int CSoundObject::EnteredVolume() const {
    if (!InPortal() && soundstructureprev.Valid() && soundstructureprev->IsType<CSoundVolume>() &&
        soundstructure.Instance() == soundstructureprev.Instance())
        return 0;
    return 1;
}
}
