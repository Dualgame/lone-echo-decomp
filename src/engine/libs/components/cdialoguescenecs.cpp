#include "engine/libs/components/cdialoguescenecs.h"
#include "components/cdialoguescenecs.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "containers/cset.h"
#include "engine/libs/game/cgamesavestream.h"
#include "game/cncagamespace.h"
namespace NRadEngine { namespace  {
struct SInitDialogueCI {
public:
};
}}
static_assert(sizeof(::NRadEngine::SInitDialogueCI) == 1, "sizeof NRadEngine::SInitDialogueCI");

namespace NRadEngine {
extern const unsigned __int64 kDbgDialogueOutputToConsole;
static void DbgPrintSceneRequestAbort(const SDialogueScene &current, const SDialogueScene &scene) {
    if (kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] aborting %s (%s) since %s (%s) is currently enqueued or playing",
                            scene.scenename.String(), scene.scenetype.String(), current.scenename.String(), current.scenetype.String()); } while (0);
}
}

namespace NRadEngine {
static void DbgPrintSceneRequestInterruption(const SDialogueChannel &channel, const SDialogueScene &scene, const char *reason) {
    if (kDbgDialogueOutputToConsole) {
        if (channel.next.scenename != kEmptySymbol || !channel.queue.IsEmpty())
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] %s %s, aborting the following:", reason, scene.scenename.String()); } while (0);
        else
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] %s %s", reason, scene.scenename.String()); } while (0);
        if (channel.next.scenename != kEmptySymbol)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "   -- %s", channel.next.scenename.String()); } while (0);
        if (!channel.queue.IsEmpty()) {
            unsigned int i = channel.queue.GetFirstIndex();
            while (i != (unsigned int)-1) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "   -- %s", channel.queue.GetEntry(i).scenename.String()); } while (0);
                i = channel.queue.GetNextIndex(i);
            }
        }
    }
}
}
namespace NRadEngine {
int CDialogueSceneCS::InitDialogueCI(::NRadEngine::SDialogueSceneCI & ci, const ::NRadEngine::SDialogueSceneCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64 dataidx, void *) {
    ci.dataidx = dataidx;
    return 0;
}
}

namespace NRadEngine {
int CDialogueSceneCS::SaveLoadInternal(CGameSaveStream &s)
{
    s.Copy(history);
    s.Copy(choiceid);
    if (s.Loading()) {
        hbb.CommitWrite();
        hbb.CopyBackToReadBuffer();
    }

    unsigned __int64 numchannels = channels.Used();
    s.Copy(numchannels);
    channels.SetUsed(numchannels);
    for (unsigned __int64 i = 0; i < numchannels; ++i) {
        SDialogueChannel &channel = channels[i];
        s.Copy(channel.current);
        s.Copy(channel.next);
        unsigned __int64 numqueued = channel.queue.Used();
        s.Copy(numqueued);
        if (s.Loading()) {
            channel.queue.Reset();
            for (unsigned __int64 j = 0; j < numqueued; ++j) {
                SDialogueScene scene;
                s.Copy(scene);
                channel.queue.Enqueue(scene);
            }
        } else if (!channel.queue.IsEmpty()) {
            for (unsigned int idx = channel.queue.GetFirstIndex(); idx != (unsigned int)-1; idx = channel.queue.GetNextIndex(idx))
                s.Copy(channel.queue.GetEntry(idx));
        }
        if (s.Loading())
            channel.choices.RemoveAll();
    }
    return 0;
}
}

namespace NRadEngine {
CDialogueSceneCS::EInteraction CDialogueSceneCS::InteractionBehavior(const SDialogueScene &current, const SDialogueScene &incoming) const {
    if (current.scenetype == RAD_SYM("Normal") || current.scenetype == RAD_SYM("Objective"))
    {
        if (incoming.scenetype == RAD_SYM("Objective") || incoming.scenetype == RAD_SYM("Cinematic"))
            return eQueueScene;
        return eQueueLine;
    }
    else if (current.scenetype == RAD_SYM("Cinematic"))
    {
        return eInterrupt;
    }
    else if (current.scenetype == RAD_SYM("Urgent"))
    {
        if (incoming.scenetype == RAD_SYM("Objective") || incoming.scenetype == RAD_SYM("Cinematic") || incoming.scenetype == RAD_SYM("Urgent"))
            return eAbort;
        return eInterrupt;
    }
    else if (current.scenetype == RAD_SYM("Background") || current.scenetype == RAD_SYM("Nag"))
    {
        return eQueueScene;
    }
    return eAbort;
}
}

namespace NRadEngine {
CDialogueSceneCS::EEnqueue CDialogueSceneCS::EnqueueBehavior(const SDialogueScene &current, const SDialogueScene &incoming) const {
    if (current.scenetype == RAD_SYM("Normal") || current.scenetype == RAD_SYM("Urgent"))
    {
        if (incoming.scenetype == RAD_SYM("Objective") || incoming.scenetype == RAD_SYM("Cinematic") || incoming.scenetype == RAD_SYM("Urgent"))
            return eIgnore;
        return eReplace;
    }
    else if (current.scenetype == RAD_SYM("Objective") || current.scenetype == RAD_SYM("Cinematic"))
    {
        return eReplace;
    }
    else if (current.scenetype == RAD_SYM("Background"))
    {
        if (incoming.scenetype == RAD_SYM("Background"))
            return eEnqueue;
        return eIgnore;
    }
    else if (current.scenetype == RAD_SYM("Nag"))
    {
        if (incoming.scenetype == RAD_SYM("Normal"))
            return eEnqueue;
        if (incoming.scenetype == RAD_SYM("Nag") || incoming.scenetype == RAD_SYM("Systemic Update") || incoming.scenetype == RAD_SYM("Casual Reaction"))
            return eReplace;
        return eIgnore;
    }
    else if (current.scenetype == RAD_SYM("Systemic Update"))
    {
        if (incoming.scenetype == RAD_SYM("Systemic Update"))
            return eReplace;
        return eIgnore;
    }
    else if (current.scenetype == RAD_SYM("Casual Reaction"))
    {
        if (incoming.scenetype == RAD_SYM("Casual Reaction"))
            return eReplace;
        return eIgnore;
    }
    return eIgnore;
}
}
namespace NRadEngine {

void CDialogueSceneCS::AbortLevel(CSymbol64 levelname) {
    for (unsigned int i = 0, iused = static_cast<unsigned int>(channels.Used()); i < iused; ++i)
        AbortLevel(i, levelname);
}
}
namespace NRadEngine {
void CDialogueSceneCS::AbortLevel(unsigned int channel, CSymbol64 levelname) {
    if (channels[channel].current.levelname == levelname)
        channels[channel].current.scenename = kEmptySymbol;
    if (channels[channel].next.levelname == levelname)
        channels[channel].next.scenename = kEmptySymbol;
    CFixedQueue<SDialogueScene, 10> &queue = channels[channel].queue;
    if (!queue.IsEmpty()) {
        for (unsigned int i = queue.GetFirstIndex(); i != 0xffffffff; i = queue.GetNextIndex(i)) {
            if (queue.GetEntry(i).levelname == levelname)
                queue.GetEntry(i).scenename = kEmptySymbol;
        }
    }
}
}

void NRadEngine::CDialogueSceneCS::CommitChannels() {}

namespace NRadEngine {
void CDialogueSceneCS::CommitHistory() {
    hbb.CommitWrite();
    hbb.CopyBackToReadBuffer();
}
}

namespace NRadEngine {
CDialogueSceneCS::CDialogueSceneCS(const CComponentSystemInit &init)
    : CComponentSystem(init), datatable(nullptr), abortongamespacedisable(1), choiceschanged(0)
{
}
}

namespace NRadEngine {
CDialogueSceneCS::~CDialogueSceneCS() {}
}

namespace NRadEngine {
static unsigned __int64 kMaxDialogueScenes = 4096;
int CDialogueSceneCS::Initialize() {
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    SInitDialogueCI init;
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CDialogueSceneCS::InitDialogueCI, &init));
    history.Reset(0, kMaxDialogueScenes);
    history.GrowAll();
    hbb.Initialize(history, *CMemoryContext::CurrentPtr());
    history.SetUsed(0);
    channels.GrowAll();
    choiceid = (unsigned __int64)-1;
    return 0;
}
}

namespace NRadEngine {
int CDialogueSceneCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CDialogueSceneCS::OnGamespaceUnload(CncaGameSpace *gamespace_) {
    AbortLevel(gamespace_->levelname);
}
}

namespace NRadEngine {

void CDialogueSceneCS::OnGamespaceDisabled(CncaGameSpace *gamespace_) {
    if (abortongamespacedisable)
        AbortLevel(gamespace_->levelname);
}
}

namespace NRadEngine {
void CDialogueSceneCS::Update() {
    unsigned int changed = 0;
    for (unsigned __int64 i = 0, iused = channels.Used(); i < iused; ++i) {
        if (channels[i].current.scenename == kEmptySymbol) {
            if (channels[i].next.scenename != kEmptySymbol) {
                channels[i].current = channels[i].next;
                channels[i].next.scenename = kEmptySymbol;
                changed = 1;
            } else if (!channels[i].queue.IsEmpty()) {
                channels[i].current = channels[i].queue.GetFirst();
                channels[i].queue.Dequeue();
                changed = 1;
            }
        }
    }
    if (changed)
        DeferredCommitChannels();
    if (choiceschanged) {
        for (unsigned short i = 0; i < components.numenabled; ++i) {
            SCompactPoolHandle handle = components.HandleFromCompactIndex(i);
            EmitOnChoicesChanged(handle);
        }
        choiceschanged = 0;
    }
}
}

namespace NRadEngine {
unsigned int CDialogueSceneCS::HasSceneFinished(CSymbol64 scenename) const { return hbb->Contains(scenename); }
}
namespace NRadEngine {
unsigned int CDialogueSceneCS::IsSceneCurrent(CSymbol64 scenename) const {
    for (unsigned int i = 0, iused = (unsigned int)channels.Used(); i < iused; ++i)
        if (IsSceneCurrent(i, scenename))
            return 1;
    return 0;
}
}
namespace NRadEngine {
unsigned int CDialogueSceneCS::IsSceneCurrent(unsigned int channel, CSymbol64 scenename) const { return channels[channel].current.scenename == scenename; }
}

namespace NRadEngine {
unsigned int CDialogueSceneCS::IsChannelPlayingAnyScene(unsigned int channel) const { return channels[channel].current.scenename != kEmptySymbol; }
CSymbol64 CDialogueSceneCS::CurrentSceneType(unsigned int channel) const {
    if (channels[channel].current.scenename != kEmptySymbol)
        return channels[channel].current.scenetype;
    return kEmptySymbol;
}
}
namespace NRadEngine {

unsigned int CDialogueSceneCS::IsSceneActive(CSymbol64 scenename) const {
    for (unsigned int i = 0, iused = static_cast<unsigned int>(channels.Used()); i < iused; ++i) {
        if (IsSceneActive(i, scenename))
            return 1;
    }
    return 0;
}
}
namespace NRadEngine {

unsigned int CDialogueSceneCS::IsSceneActive(unsigned int channel, CSymbol64 scenename) const {
    if (channels[channel].next.scenename == scenename || channels[channel].current.scenename == scenename)
        return 1;
    const CFixedQueue<SDialogueScene, 10> &queue = channels[channel].queue;
    if (!queue.IsEmpty()) {
        for (unsigned int i = queue.GetFirstIndex(); i != 0xffffffff; i = queue.GetNextIndex(i)) {
            if (queue.GetEntry(i).scenename == scenename)
                return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CDialogueSceneCS::CanPlay(unsigned int channel, SDialogueScene scene) const {
    const SDialogueScene &current = channels[channel].current;
    if (current.scenename == kEmptySymbol)
        return 1;
    const EInteraction interaction = InteractionBehavior(scene, current);
    return interaction == (EInteraction)1;
}
}

namespace NRadEngine {
void CDialogueSceneCS::RequestScene(unsigned int ch, SDialogueScene scene) {
    const SDialogueScene &current = channels[ch].current;
    if (current.scenename == kEmptySymbol && channels[ch].next.scenename == kEmptySymbol && channels[ch].queue.IsEmpty()) {
        channels[ch].current = scene;
        if (kDbgDialogueOutputToConsole)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] start %s since nothing is currently playing", scene.scenename.String()); } while (0);
        return;
    }
    EInteraction interaction = InteractionBehavior(scene, current);
    if (interaction == eAbort) {
        DbgPrintSceneRequestAbort(current, scene);
        return;
    } else if (interaction == eQueueLine) {
        if (channels[ch].next.scenename != kEmptySymbol) {
            EEnqueue eb = EnqueueBehavior(scene, channels[ch].next);
            if (eb == eIgnore) {
                DbgPrintSceneRequestAbort(channels[ch].next, scene);
                return;
            }
            if (kDbgDialogueOutputToConsole)
                DbgPrintSceneRequestInterruption(channels[ch], scene, "line queuing");
            channels[ch].next = scene;
            channels[ch].queue.Reset();
            return;
        } else if (!channels[ch].queue.IsEmpty()) {
            if (kDbgDialogueOutputToConsole)
                DbgPrintSceneRequestInterruption(channels[ch], scene, "line queuing");
            channels[ch].next = scene;
            channels[ch].queue.Reset();
        } else {
            if (kDbgDialogueOutputToConsole)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] line queuing %s", scene.scenename.String()); } while (0);
            channels[ch].next = scene;
            return;
        }
    } else if (interaction == eQueueScene) {
        if (channels[ch].next.scenename != kEmptySymbol) {
            EEnqueue eb = EnqueueBehavior(scene, channels[ch].next);
            if (eb == eIgnore) {
                DbgPrintSceneRequestAbort(channels[ch].next, scene);
                return;
            } else if (eb == eReplace) {
                if (kDbgDialogueOutputToConsole)
                    DbgPrintSceneRequestInterruption(channels[ch], scene, "scene queuing");
                channels[ch].next.scenename = kEmptySymbol;
                channels[ch].queue.Reset();
                channels[ch].queue.Enqueue(scene);
            } else if (eb == eEnqueue) {
                if (kDbgDialogueOutputToConsole)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] scene queuing %s", scene.scenename.String()); } while (0);
                channels[ch].queue.Enqueue(scene);
            }
            return;
        } else if (!channels[ch].queue.IsEmpty()) {
            EEnqueue eb = EnqueueBehavior(scene, channels[ch].queue.GetFirst());
            if (eb == eIgnore) {
                DbgPrintSceneRequestAbort(channels[ch].queue.GetFirst(), scene);
                return;
            } else if (eb == eReplace) {
                if (kDbgDialogueOutputToConsole)
                    DbgPrintSceneRequestInterruption(channels[ch], scene, "scene queuing");
                channels[ch].next.scenename = kEmptySymbol;
                channels[ch].queue.Reset();
                channels[ch].queue.Enqueue(scene);
            } else if (eb == eEnqueue) {
                if (kDbgDialogueOutputToConsole)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] scene queuing %s", scene.scenename.String()); } while (0);
                channels[ch].queue.Enqueue(scene);
            }
        } else {
            if (kDbgDialogueOutputToConsole)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE][REQUEST] scene queuing %s", scene.scenename.String()); } while (0);
            channels[ch].queue.Enqueue(scene);
            return;
        }
    } else if (interaction == eInterrupt) {
        channels[ch].current = scene;
        channels[ch].next.scenename = kEmptySymbol;
        channels[ch].queue.Reset();
    }
}
}

namespace NRadEngine {
void CDialogueSceneCS::FinishScene(CSymbol64 scenename) {
    if (kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE] Finishing dialogue scene %s", scenename.String()); } while (0);
    unsigned int found = 0;
    for (unsigned __int64 i = 0, iused = channels.Used(); i < iused; ++i) {
        if (channels[i].current.scenename == scenename) {
            channels[i].current.scenename = kEmptySymbol;
            found = 1;
        }
    }
    history.Add(scenename);
    DeferredCommitHistory();
    if (!found && kDbgDialogueOutputToConsole) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Couldn't finish dialogue scene %s, it is not currently running.", scenename.String()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Currently Running Dialogue:"); } while (0);
        for (unsigned __int64 i = 0, iused = channels.Used(); i < iused; ++i)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "    Scene - %llu, %s", i, channels[i].current.scenename.String()); } while (0);
    }
}
}

namespace NRadEngine {
extern const unsigned __int64 kDbgDialogueOutputToConsole;

void CDialogueSceneCS::ForceFinishScene(CSymbol64 scenename)
{
    if (kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE] finish dialogue scene %s", scenename.String()); } while (0);
    history.Add(scenename);
    DeferredCommitHistory();
}
}

namespace NRadEngine {
extern const unsigned __int64 kDbgDialogueOutputToConsole;

void CDialogueSceneCS::ClearFinishScene(CSymbol64 scenename)
{
    if (kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE] Clearing finish dialogue scene %s", scenename.String()); } while (0);
    history.FindAndRemove(scenename);
    DeferredCommitHistory();
}
}

namespace NRadEngine {
void CDialogueSceneCS::CheckNextScene() {
    unsigned int changed = 0;
    for (unsigned __int64 i = 0, iused = channels.Used(); i < iused; ++i) {
        if (channels[i].next.scenename != kEmptySymbol) {
            channels[i].current = channels[i].next;
            channels[i].next.scenename = kEmptySymbol;
            changed = 1;
        }
    }
    if (changed)
        DeferredCommitChannels();
}
}
namespace NRadEngine {
extern const unsigned __int64 kDbgDialogueOutputToConsole;
}

namespace NRadEngine {
void CDialogueSceneCS::StopAllDialogue() {
    if (kDbgDialogueOutputToConsole)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[DIALOGUE] stopping all dialogue"); } while (0);
    for (unsigned __int64 i = 0, n = channels.Used(); i < n; ++i)
        channels[i].current.scenename = kEmptySymbol;
    for (unsigned __int64 i = 0, n = channels.Used(); i < n; ++i)
        channels[i].next.scenename = kEmptySymbol;
    for (unsigned __int64 i = 0, n = channels.Used(); i < n; ++i)
        channels[i].queue.Reset();
}
}

void NRadEngine::CDialogueSceneCS::StopAllDialogueInChannel(unsigned int channel)
{
    if (NRadEngine::kDbgDialogueOutputToConsole) {
        do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eInfo, 0, "[DIALOGUE] stopping all dialogue in channel %u", channel); } while (0);
    }
    if (channel < channels.Used()) {
        NRadEngine::SDialogueChannel &channeldata = channels.data[channel];
        channeldata.current.scenename = NRadEngine::kEmptySymbol;
        channeldata.next.scenename = NRadEngine::kEmptySymbol;
        channeldata.queue.current = 0;
        channeldata.queue.end = 0;
        channeldata.queue.count = 0;
    }
}

namespace NRadEngine {
void NRadEngine::CDialogueSceneCS::AbortScene(NRadEngine::CSymbol64 scenename)
{
    if (NRadEngine::kDbgDialogueOutputToConsole) {
        do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eInfo, 0, "[DIALOGUE] Aborting dialogue scene %s", scenename.String()); } while (0);
    }

    unsigned int found = 0;
    unsigned __int64 used = channels.Used();
    for (unsigned __int64 i = 0; i < used; ++i) {
        if (channels.data[i].current.scenename == scenename) {
            channels.data[i].current.scenename = NRadEngine::kEmptySymbol;
            found = 1;
        }
    }

    if (!found && NRadEngine::kDbgDialogueOutputToConsole) {
        do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eInfo, 0, "Couldn't abort dialogue scene %s, it is not currently running.", scenename.String()); } while (0);
        do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eInfo, 0, "Currently Running Dialogue:"); } while (0);
        used = channels.Used();
        for (unsigned __int64 iused = 0; iused < used; ++iused) {
            do { NRadEngine::NWriteLog::WriteLog(NRadEngine::NWriteLog::eInfo, 0, "    Scene - %llu, %s", iused, channels.data[iused].current.scenename.String()); } while (0);
        }
    }
}
}

namespace NRadEngine {
unsigned __int64 CDialogueSceneCS::AddChoice(CSymbol64 scenename, const char *text, float totaltime) {
    for (unsigned __int64 i = 0, iused = channels.Used(); i < iused; ++i) {
        if (channels[i].current.scenename == scenename && !channels[i].choices.Full()) {
            SDialogueChoice choice;
            choice.scenename = scenename;
            choice.text = text;
            choice.time = 0.0f;
            choice.totaltime = totaltime;
            while (++SDialogueChoice::key == (unsigned __int64)-1) {
            }
            choice.id = SDialogueChoice::key;
            channels[i].choices.Grow(choice);
            DeferredCommitChannels();
            choiceschanged = 1;
            return choice.id;
        }
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
void CDialogueSceneCS::RemoveChoice(unsigned __int64 id)
{
    for (unsigned __int64 i = 0, n = channels.Used(); i < n; i++)
    {
        for (unsigned __int64 j = 0, m = channels[i].choices.Used(); j < m; j++)
        {
            if (channels[i].choices[j].id == id)
            {
                channels[i].choices.Remove(j);
                choiceschanged = 1;
                return;
            }
        }
    }
}
}

namespace NRadEngine {
unsigned __int64 SDialogueChoice::key;
}

namespace NRadEngine {
void CDialogueSceneCS::SelectChoice(unsigned __int64 choice) { choiceid = choice; }
}

namespace NRadEngine {
void CDialogueSceneCS::AcceptChoice(unsigned __int64 choice) {
    if (choiceid == choice)
        choiceid = 0xffffffffffffffffull;
}
}

namespace NRadEngine {
void CDialogueSceneCS::UpdateChoiceTime(unsigned __int64 id, float time) {
    for (unsigned __int64 i = 0; i < channels.Used(); i++)
    {
        for (unsigned __int64 j = 0; j < channels[i].choices.Used(); j++)
        {
            if (channels[i].choices[j].id == id)
            {
                channels[i].choices[j].time = time;
                return;
            }
        }
    }
}
}
