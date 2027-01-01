#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/script/scriptutils.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CClock; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CEventDB; }
namespace NRadEngine { struct SScriptContext; }
namespace NRadEngine { class CScriptResource; }
namespace NRadEngine { class CPresence; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
struct SComponentEvent {
    static const char * TypeName();
    static ::NRadEngine::CSymbol64 TypeId();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 nodeid;
    unsigned short poolidx = 0xffff;
    ::NRadEngine::SPad<6> pad;
    ::NRadEngine::CSymbol64 gamespace;
    ::NRadEngine::CSymbol64 component;
    unsigned __int64 userdata = 0xffffffffffffffff;
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SComponentEvent) == 56, "sizeof NRadEngine::SComponentEvent");
static_assert(offsetof(::NRadEngine::SComponentEvent, name) == 0, "offsetof NRadEngine::SComponentEvent::name");
static_assert(offsetof(::NRadEngine::SComponentEvent, actor) == 8, "offsetof NRadEngine::SComponentEvent::actor");
static_assert(offsetof(::NRadEngine::SComponentEvent, nodeid) == 16, "offsetof NRadEngine::SComponentEvent::nodeid");
static_assert(offsetof(::NRadEngine::SComponentEvent, poolidx) == 24, "offsetof NRadEngine::SComponentEvent::poolidx");
static_assert(offsetof(::NRadEngine::SComponentEvent, pad) == 26, "offsetof NRadEngine::SComponentEvent::pad");
static_assert(offsetof(::NRadEngine::SComponentEvent, gamespace) == 32, "offsetof NRadEngine::SComponentEvent::gamespace");
static_assert(offsetof(::NRadEngine::SComponentEvent, component) == 40, "offsetof NRadEngine::SComponentEvent::component");
static_assert(offsetof(::NRadEngine::SComponentEvent, userdata) == 48, "offsetof NRadEngine::SComponentEvent::userdata");
namespace NRadEngine {
class CScriptInstance : public ::NRadEngine::CResourceInstance {
public:
    enum EInitStage : int { eUninitialized = 0, eAllocated = 1, eRanInitializationNodes = 2, eRanCheckpointNodes = 3, eStartedAutorunNodes = 4, eInitialized = 5 };
    ::NRadEngine::SScriptContext context;
    ::NRadEngine::CTable<unsigned __int64> events;
    const ::NRadEngine::CClock * clock;
    ::NRadEngine::CScriptInstance::EInitStage initstage;
    ::NRadEngine::SPad<4> pad_;
protected:
    unsigned int NamedEvent(const ::NRadEngine::SComponentEvent &);
public:
    CScriptInstance();
    virtual ~CScriptInstance();
    virtual int Load(::NRadEngine::CSymbol64, unsigned int);
    virtual int Unload(unsigned int);
    virtual int Initialize();
    virtual int Shutdown();
    void SaveScript(void *, int &);
    void LoadScript(void *, int &);
    void RebindFunctionCalls();
    void AllocateScript();
    void RunInitializeNodes();
    void RunCheckpointNodes(::NRadEngine::CSymbol64);
    void StartAutorunNodes();
    void StartRunNodes();
    void Stop(unsigned int);
    void RegisterEvents(::NRadEngine::CEventDB &);
    void UnregisterEvents(::NRadEngine::CEventDB &);
    unsigned int UseRealTime() const;
    void SetUseRealTime(unsigned int);
    const ::NRadEngine::SScriptContext & Context() const;
    ::NRadEngine::SScriptContext & Context();
    const ::NRadEngine::CScriptResource * Resource() const;
    ::NRadEngine::CScriptResource * Resource();
    const ::NRadEngine::CClock * Clock();
    void SetClock(const ::NRadEngine::CClock *);
    unsigned int Update();
    void SetLookupCallback(void *, ::NRadEngine::CPresence * (*)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64));
    unsigned __int64 ActiveThreads() const;
    void SetReal(::NRadEngine::CSymbol64, float);
    void SetReal2(::NRadEngine::CSymbol64, const ::NRadEngine::C2Vector &);
    void SetReal3(::NRadEngine::CSymbol64, const ::NRadEngine::C3Vector &);
    void SetReal4(::NRadEngine::CSymbol64, const ::NRadEngine::C4Vector &);
    void SetInteger(::NRadEngine::CSymbol64, int);
    void SetSymbol(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetFlag(::NRadEngine::CSymbol64, bool);
    void SetString(::NRadEngine::CSymbol64, const char *);
    void SendEvent(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned short, ::NRadEngine::CSymbol64, unsigned __int64);
    float Real(::NRadEngine::CSymbol64) const;
    ::NRadEngine::C2Vector Real2(::NRadEngine::CSymbol64) const;
    ::NRadEngine::C3Vector Real3(::NRadEngine::CSymbol64) const;
    ::NRadEngine::C4Vector Real4(::NRadEngine::CSymbol64) const;
    int Integer(::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Symbol(::NRadEngine::CSymbol64) const;
    bool Flag(::NRadEngine::CSymbol64) const;
    const char * String(::NRadEngine::CSymbol64) const;
    unsigned int FunctionExists(::NRadEngine::CSymbol64);
    void FunctionSetParam(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, void *);
    void FunctionCall(::NRadEngine::CSymbol64, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void FunctionRebind(void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void DrawDebugGUI();
};
}
static_assert(sizeof(::NRadEngine::CScriptInstance) == 216, "sizeof NRadEngine::CScriptInstance");
static_assert(offsetof(::NRadEngine::CScriptInstance, context) == 24, "offsetof NRadEngine::CScriptInstance::context");
static_assert(offsetof(::NRadEngine::CScriptInstance, events) == 144, "offsetof NRadEngine::CScriptInstance::events");
static_assert(offsetof(::NRadEngine::CScriptInstance, clock) == 200, "offsetof NRadEngine::CScriptInstance::clock");
static_assert(offsetof(::NRadEngine::CScriptInstance, initstage) == 208, "offsetof NRadEngine::CScriptInstance::initstage");
static_assert(offsetof(::NRadEngine::CScriptInstance, pad_) == 212, "offsetof NRadEngine::CScriptInstance::pad_");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SComponentEvent::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(actor);
    RAD_INSPECT(nodeid);
    RAD_INSPECT(poolidx);
    RAD_INSPECT(pad);
    RAD_INSPECT(gamespace);
    RAD_INSPECT(component);
    RAD_INSPECT(userdata);
    return 0;
}
}

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 NRadEngine::SComponentEvent::TypeId() { return RAD_SYM("SComponentEvent"); }
}

#include "engine/libs/script/resource/cscriptresource.h"
inline NRadEngine::CScriptResource *NRadEngine::CScriptInstance::Resource() { return static_cast<CScriptResource *>(resource); }
inline const NRadEngine::CScriptResource *NRadEngine::CScriptInstance::Resource() const { return static_cast<const CScriptResource *>(resource); }

namespace NRadEngine {
extern const unsigned __int64 kMaxScriptSaveSize;
inline void CScriptInstance::SetClock(const CClock *clock_) { clock = clock_; }
}

inline void NRadEngine::CScriptInstance::DrawDebugGUI() {}
