#include "engine/libs/audio/csoundstructure.h"
#include "audio/csoundstructure.h"
#include "audio/csoundobject.h"
#include "essentials/csymbol64.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/presence/cpresencereg.h"

namespace NRadEngine {
CSoundStructure::CSoundStructure(const CPresenceTaggedInit &data)
    : CNode3D(data), leveloffset(0.0f), pad(0) {
    name = kEmptySymbol;
}
}

namespace NRadEngine {
CSoundStructure::~CSoundStructure()
{
}
}

namespace NRadEngine {
void CSoundStructure::CalculateLevelOffset()
{
    leveloffset = level.Instance()->Model()->FlattenedWorldTransform().Row3();
}
}

namespace NRadEngine {
inline void CSoundObject::SetSoundStructure(CSoundStructure *structure) { soundstructure = structure; }
void CSoundStructure::Shutdown() {
    const unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; i++) {
        if (soundobjects[i].Valid()) {
            CSoundObject *object = soundobjects[i].Instance();
            CSoundStructure *structure = object->GetSoundStructure();
            if (structure && structure == this)
                object->SetSoundStructure(0);
        }
    }
}
}

namespace NRadEngine {
void CSoundStructure::AddSoundObject(CSoundObject *object)
{
    soundobjects.Grow(CCachedTarget<CSoundObject>(object));
}
}

namespace NRadEngine {
void CSoundStructure::RemoveSoundObject(CSoundObject *object)
{
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; i++)
    {
        if (soundobjects[i].cache == object)
        {
            soundobjects.Remove(i, 1);
            break;
        }
    }
}
}

void NRadEngine::CSoundStructure::CleanupSoundStructure() { ClearSoundObjects(); }

namespace NRadEngine {
void CSoundStructure::PrintDebugInfo() {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "        Sound Objects:"); } while (0);
    unsigned __int64 numsoundobjects = soundobjects.Used();
    for (unsigned __int64 i = 0; i < numsoundobjects; ++i) {
        CSymbol64 name = soundobjects[i].Instance()->name;
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "            Name: %s", name.String()); } while (0);
    }
}
}

namespace NRadEngine {
void CSoundStructure::SetLevel(CLevel *l)
{
    level = CCachedTarget<CLevel>(l);
}
}
