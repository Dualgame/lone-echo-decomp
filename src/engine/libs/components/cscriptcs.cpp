#include "components/cscriptcs.h"
#include "script/cscriptinstance.h"
#include "essentials/csymbol64.h"
#include "containers/ccompactpool.h"
#include "components/ccomponentsystem.h"
#include "numerics/c3vector.h"
#include "threading/cfiber.h"
#include "game/cncagame.h"
#include "components/sactor.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "game/cgamesavestream.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "threading/cthreaddata.h"
#include "containers/cstackallocator.h"
#include "script/resource/cscriptresource.h"
#include "events/ceventdb.h"
#include "essentials/cmemorycontext.h"
#include "threading/clockfreequeue.h"
#include "components/ccomponenthandle.h"
#include "game/cncagamespace.h"

namespace NRadEngine {
int SScriptCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp)
{
    CThreadData<CStackAllocator, 0> allocator;
    void *memory = allocator->DirectAlloc(kMaxScriptSaveSize, 0);
    static const unsigned int kMagicNumber = 0xfef0f00f;
    if (s.Loading()) {
        int size;
        s.Copy(size);
        int maxsize = static_cast<int>(kMaxScriptSaveSize);
        if (size > maxsize)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cscriptcs.cpp", 0x2c, RAD_SYM("RAD:CODE ERROR"),
                                              "Cannot load script %s as it has a save size of %d which is over the max save size of %d",
                                              script->AssetID().String(), size, maxsize);
        s.CopyBuffer(memory, size);
        int magic;
        s.Copy(magic);
        if (magic != kMagicNumber)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cscriptcs.cpp", 0x35, RAD_SYM("RAD:CODE ERROR"),
                                              "Cannot load script %s becaus the save data for it is corrupted.", script->AssetID().String());
        int savesize = size;
        script->LoadScript(memory, size);
        if (size != savesize)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cscriptcs.cpp", 0x3c, RAD_SYM("RAD:CODE ERROR"),
                                              "Script %s loaded, but the data was corrupted.  The script is now in a bad state",
                                              script->AssetID().String());
    } else {
        int size = 0;
        script->SaveScript(memory, size);
        int maxsize = static_cast<int>(kMaxScriptSaveSize);
        if (size > maxsize)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/components/cscriptcs.cpp", 0x47, RAD_SYM("RAD:CODE ERROR"),
                                              "Cannot save script '%s' because it has a save size of %d which is over the max save size of %d",
                                              script->AssetID().String(), size, maxsize);
        s.Copy(size);
        s.CopyBuffer(memory, size);
        int magic = kMagicNumber;
        s.Copy(magic);
    }
    allocator->DirectFree(static_cast<const char *>(memory), 0);
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::InitScriptCI(SScriptCI &ci, const SScriptCD::SProperties &cd, SComponentID compid, SCompactPoolHandle, unsigned __int64 dataidx, void *)
{
    ci.dataidx = dataidx;
    ci.context = RAD_NEW_IN_(*mspace, SComponentScriptNodeContext)();
    ci.context->scriptcs = this;
    ci.context->componentid = compid;
    ci.script = RAD_NEW_IN_(*mspace, CScriptInstance);
    ci.script->SetLookupCallback(ci.context, nullptr);
    RAD_CHECK_RETURN(ci.script->Load(cd.scriptasset, 1));
    ci.script->SetUseRealTime(cd.flags.True(2));
    ci.script->SetClock(GameSpaceClock());
    ci.script->AllocateScript();
    ci.script->RegisterEvents(gamespace->GetST()->EventDB());
    for (unsigned __int64 i = 0, iused = cd.realdata.Used(); i < iused; ++i)
        ci.script->SetReal(cd.realdata[i].name, cd.realdata[i].value);
    for (unsigned __int64 i = 0, iused = cd.real2data.Used(); i < iused; ++i)
        ci.script->SetReal2(cd.real2data[i].name, cd.real2data[i].value);
    for (unsigned __int64 i = 0, iused = cd.real3data.Used(); i < iused; ++i)
        ci.script->SetReal3(cd.real3data[i].name, cd.real3data[i].value);
    for (unsigned __int64 i = 0, iused = cd.real4data.Used(); i < iused; ++i)
        ci.script->SetReal4(cd.real4data[i].name, cd.real4data[i].value);
    for (unsigned __int64 i = 0, iused = cd.intdata.Used(); i < iused; ++i)
        ci.script->SetInteger(cd.intdata[i].name, static_cast<int>(cd.intdata[i].value));
    for (unsigned __int64 i = 0, iused = cd.symdata.Used(); i < iused; ++i)
        ci.script->SetSymbol(cd.symdata[i].name, cd.symdata[i].value);
    for (unsigned __int64 i = 0, iused = cd.flagdata.Used(); i < iused; ++i)
        ci.script->SetFlag(cd.flagdata[i].name, cd.flagdata[i].value != 0);
    for (unsigned __int64 i = 0, iused = cd.stringdata.Used(); i < iused; ++i)
        ci.script->SetString(cd.stringdata[i].name, cd.stringdata[i].value.Ascii());
    ci.script->SetSymbol(RAD_SYM("self"), gamespace->ActorNodeID(compid.actor));
    ci.script->SetInteger(RAD_SYM("self_poolidx"), compid.actor.poolidx);
    CFiber::Suspend(0);
    return 0;
}
}

namespace NRadEngine {
void CScriptCS::OnComponentRecycled(SCompactPoolHandle component)
{
    ++components.Get(component).context->componentid.actor.genidx;
}
}

namespace NRadEngine {
int CScriptCS::PrepareForLoad()
{
    for (unsigned __int64 i = 0; i < components.numitems; ++i)
        components.entries[i].script->Stop(1);
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::SaveLoadInternal(CGameSaveStream &s) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) {
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstance(s, components, compid));
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::FinalizeLoad()
{
    for (unsigned short i = 0; i < components.numitems; ++i)
        components.entries[i].script->RebindFunctionCalls();
    return 0;
}
}

namespace NRadEngine {
void CScriptCS::UpdateScriptMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        SScriptCI &ci = components.entries[i];
        ci.script->Update();
    }
}
}

namespace NRadEngine {
CScriptCS::CScriptCS(const CComponentSystemInit &init) : CComponentSystem(init) , datatable(nullptr) {
}
}

namespace NRadEngine {
CScriptCS::~CScriptCS() {}
}

namespace NRadEngine {
int CScriptCS::Initialize()
{
    RAD_CHECK_RETURN(CComponentSystem::Initialize());
    for (unsigned __int64 i = 0; i < 2; ++i) {
        numexclusiveupdates[i] = 0;
        if (i != eExclusiveUpdatePriorityLevelLoad)
            exclusiveupdatequeues[i].Initialize(0x40);
        else
            exclusiveupdatequeues[i].Initialize(2);
    }
    RAD_CHECK_RETURN(InitializeComponentsFromData(datatable, components, &CScriptCS::InitScriptCI, nullptr));
    RAD_CHECK_RETURN(InitializeStartScripts());
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::InitializeStartScripts()
{
    for (unsigned short lookupidx = 0; lookupidx < components.lookup.Used(); ++lookupidx)
    {
        CScriptInstance *script = components.entries[components.lookup.GetValue(lookupidx)].script;
        CSymbol64 checkpoint = gamespace->GetST()->Game()->activecheckpoint;
        script->RunInitializeNodes();
        if (!gamespace->GetST()->Game()->flags.True(0x40))
            script->RunCheckpointNodes(checkpoint);
        script->StartAutorunNodes();
        CFiber::Suspend(0);
    }
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::RemoveReferences()
{
    if (gamespace) {
        CEventDB &db = gamespace->GetST()->EventDB();
        for (unsigned short i = 0; i < components.numitems; ++i)
            components.entries[i].script->UnregisterEvents(db);
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CScriptInstance *script = components.entries[i].script;
        if (script->Initialized())
            OutputError(script->Shutdown(), NWriteLog::eError);
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        CScriptInstance *script = components.entries[i].script;
        if (script->Loaded())
            OutputError(script->Unload(1), NWriteLog::eError);
    }
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SScriptCI &ci = components.entries[i];
        ci.script->SetLookupCallback(nullptr, nullptr);
        RAD_DELETE_IN_(*mspace, components.entries[i].context);
        components.entries[i].context = nullptr;
        RAD_DELETE_IN_(*mspace, ci.script);
        ci.script = nullptr;
    }
    for (unsigned __int64 i = 0; i < 2; ++i) {
        numexclusiveupdates[i] = 0;
        exclusiveupdatequeues[i].Shutdown();
    }
    return 0;
}
}

namespace NRadEngine {
int CScriptCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CScriptCS::RestoreCheckpoint(CSymbol64 checkpoint)
{
    for (unsigned short i = 0; i < components.numitems; ++i)
        components.entries[i].script->RunCheckpointNodes(checkpoint);
}
}

namespace NRadEngine {
void CScriptCS::Run(SCompactPoolHandle hcomp)
{
    if (gamespace->flags.True(0xc))
        return;
    components.Get(hcomp).script->StartRunNodes();
}
}

namespace NRadEngine {
void CScriptCS::Stop(SCompactPoolHandle hcomp)
{
    if (GameSpaceMT()->flags.True(0xc))
        return;
    components.Get(hcomp).script->Stop(0);
}
}

namespace NRadEngine {
extern const unsigned __int64 kScriptUpdateMT;
extern const unsigned __int64 kScriptUpdateSpan;

void CScriptCS::UpdateScripts()
{
    if (components.numenabled == 0)
        return;
    if (kScriptUpdateMT) {
        unsigned int span = (unsigned int)kScriptUpdateSpan;
        if (kScriptUpdateSpan == (unsigned __int64)-1)
            span = (unsigned int)-1;
        TaskedUpdate(static_cast<void (CComponentSystem::*)(unsigned int, unsigned int)>(&CScriptCS::UpdateScriptMT),
                     components.numenabled, span, "CScriptCS");
    } else {
        unsigned int count = components.numenabled;
        for (unsigned int i = 0; i < count; ++i)
            components.entries[i].script->Update();
    }
}
}

namespace NRadEngine {
void CScriptCS::UpdateScriptsExclusive(EExclusiveUpdatePriority priority)
{
    SScriptNodeExclusiveUpdate update;
    while (exclusiveupdatequeues[priority].Dequeue(update))
        (update.node->*update.method)();
    numexclusiveupdates[priority] = 0;
}
}

namespace NRadEngine {
void CScriptCS::UpdateScriptsExclusiveNormal() { UpdateScriptsExclusive(eExclusiveUpdatePriorityNormal); }
}

namespace NRadEngine {
void CScriptCS::UpdateScriptsExclusiveLevelLoad() { UpdateScriptsExclusive(eExclusiveUpdatePriorityLevelLoad); }
}

namespace NRadEngine {
void CScriptCS::RegisterScriptNodeExclusiveUpdate(CComponentScriptNode *node, void (CComponentScriptNode::*method)(), EExclusiveUpdatePriority priority) {
    SScriptNodeExclusiveUpdate update;
    update.node = node;
    update.method = method;
    exclusiveupdatequeues[priority].Enqueue(update);
    const __int64 prevnumupdates = CSysThread::AtomicIncrementVariable64(&numexclusiveupdates[priority]);
    if (prevnumupdates == 0) {
        if (priority == eExclusiveUpdatePriorityNormal)
            RegisterExclusiveUpdate(&CScriptCS::UpdateScriptsExclusiveNormal, priority);
        else if (priority == eExclusiveUpdatePriorityLevelLoad)
            RegisterExclusiveUpdate(&CScriptCS::UpdateScriptsExclusiveLevelLoad, priority);
    }
}
}

namespace NRadEngine {
float CScriptCS::Real(SCompactPoolHandle component, CSymbol64 name) const
{
    return components.Get(component).script->Real(name);
}
}

namespace NRadEngine {
int CScriptCS::Integer(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).script->Integer(name); }
}

namespace NRadEngine {
CSymbol64 CScriptCS::Symbol(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).script->Symbol(name); }
}

namespace NRadEngine {
bool CScriptCS::Flag(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).script->Flag(name); }
}

namespace NRadEngine {
const char *CScriptCS::String(SCompactPoolHandle component, CSymbol64 name) const { return components.Get(component).script->String(name); }
}

namespace NRadEngine {
void CScriptCS::SetReal(SCompactPoolHandle component, CSymbol64 name, float value)
{
    components.Get(component).script->SetReal(name, value);
}
}

namespace NRadEngine {
void CScriptCS::SetReal3(SCompactPoolHandle component, CSymbol64 name, C3Vector value)
{
    components.Get(component).script->SetReal3(name, value);
}
}

namespace NRadEngine {
void CScriptCS::SetInteger(SCompactPoolHandle component, CSymbol64 name, int value)
{
    components.Get(component).script->SetInteger(name, value);
}
}

namespace NRadEngine {
void CScriptCS::SetSymbol(SCompactPoolHandle component, CSymbol64 name, CSymbol64 value)
{
    components.Get(component).script->SetSymbol(name, value);
}
}

namespace NRadEngine {
void CScriptCS::SetFlag(SCompactPoolHandle component, CSymbol64 name, bool value)
{
    components.Get(component).script->SetFlag(name, value);
}
}

namespace NRadEngine {
void CScriptCS::SetString(SCompactPoolHandle component, CSymbol64 name, const char *value)
{
    components.Get(component).script->SetString(name, value);
}
}

namespace NRadEngine {
unsigned int CScriptCS::FunctionExists(SCompactPoolHandle component, CSymbol64 functionname) { return components.Get(component).script->FunctionExists(functionname); }
}

namespace NRadEngine {
void CScriptCS::FunctionSetParam(SCompactPoolHandle component, CSymbol64 functionname, CSymbol64 paramname, const void *value, void *parammem) {
    components.Get(component).script->FunctionSetParam(functionname, paramname, value, parammem);
}
}

namespace NRadEngine {
void CScriptCS::FunctionCall(SCompactPoolHandle h, CSymbol64 name, void* in, void* out,
       CSymbol64 inType, CSymbol64 outType, __int64 id)
{
    components.Get(h).script->FunctionCall(name, in, out, inType, outType, id);
}
}

namespace NRadEngine {
void CScriptCS::FunctionRebind(SCompactPoolHandle component, void *sentinel, void *parammem,
                               CSymbol64 callernodeid, CSymbol64 callercomponent, __int64 callerthread)
{
    components.Get(component).script->FunctionRebind(sentinel, parammem, callernodeid, callercomponent,
                                                     callerthread);
}
}

namespace NRadEngine {
unsigned int CScriptCS::Running(SCompactPoolHandle component) const
{
    const CScriptInstance *script = components.Get(component).script;
    return script ? (script->ActiveThreads() != 0) : 0;
}
}

namespace NRadEngine {
void CScriptCS::TransferParticipants(CComponentHandle<CScriptCS> src, SCompactPoolHandle dst)
{
    SCompactPoolHandle hsrc = src.Component();
    CScriptCS::MT *srccs = src.ComponentSystem<CScriptCS>();
    const CScriptInstance *srcscript = srccs->GetST()->components.Get(hsrc).script;
    CScriptInstance *dstscript = components.Get(dst).script;
    RAD_ASSERT(srcscript != nullptr);
    RAD_ASSERT(dstscript != nullptr);
    if (!srcscript || !dstscript)
        return;
    for (unsigned int i = 0, count = srcscript->Resource()->NumParticipants(); i < count; ++i) {
        const char *participantname = srcscript->Resource()->ParticipantName(i);
        CSymbol64 participant = CSymbol64(CSymbol64::CalculateSymbolValue(participantname, -1, 1, 0xffffffffffffffff, 0));
        if (participant == kEmptySymbol || participant == RAD_SYM("self"))
            continue;
        CSymbol64 value = srcscript->Symbol(participant);
        if (value == kEmptySymbol)
            continue;
        dstscript->SetSymbol(participant, value);
    }
}
}
