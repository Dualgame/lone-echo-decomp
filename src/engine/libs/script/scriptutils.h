#pragma once

#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SScriptContext; }
namespace NRadEngine { struct SScriptEvent; }
namespace NRadEngine { struct SScriptData; }
namespace NRadEngine { struct SScriptThread; }
namespace NRadEngine { struct SScriptThreadData; }
namespace NRadEngine {
struct SScriptEvent {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 actor;
    ::NRadEngine::CSymbol64 nodeid;
    unsigned short poolidx;
    ::NRadEngine::CSymbol64 component;
    unsigned __int64 userdata;
};
}
static_assert(sizeof(::NRadEngine::SScriptEvent) == 48, "sizeof NRadEngine::SScriptEvent");
static_assert(offsetof(::NRadEngine::SScriptEvent, name) == 0, "offsetof NRadEngine::SScriptEvent::name");
static_assert(offsetof(::NRadEngine::SScriptEvent, actor) == 8, "offsetof NRadEngine::SScriptEvent::actor");
static_assert(offsetof(::NRadEngine::SScriptEvent, nodeid) == 16, "offsetof NRadEngine::SScriptEvent::nodeid");
static_assert(offsetof(::NRadEngine::SScriptEvent, poolidx) == 24, "offsetof NRadEngine::SScriptEvent::poolidx");
static_assert(offsetof(::NRadEngine::SScriptEvent, component) == 32, "offsetof NRadEngine::SScriptEvent::component");
static_assert(offsetof(::NRadEngine::SScriptEvent, userdata) == 40, "offsetof NRadEngine::SScriptEvent::userdata");
namespace NRadEngine {
struct SScriptBindings {
public:
    void *(* lookup)(::NRadEngine::CSymbol64);
    void *(* lookupexp)(::NRadEngine::CSymbol64);
    void (* lookupdata)(::NRadEngine::CSymbol64, const char *, int, int *, char *);
    void (* alloc)(::NRadEngine::SScriptContext *);
    void (* init)(::NRadEngine::SScriptContext *);
    void (* checkpoint)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64);
    void (* autorun)(::NRadEngine::SScriptContext *);
    void (* run)(::NRadEngine::SScriptContext *);
    void (* stop)(::NRadEngine::SScriptContext *);
    void (* shutdown)(::NRadEngine::SScriptContext *);
    int (* update)(::NRadEngine::SScriptContext *);
    void (* errormsg)(const char *);
    void (* save)(::NRadEngine::SScriptContext *, char *, int *);
    void (* load)(::NRadEngine::SScriptContext *, char *, int *);
    void (* rebindfunctioncalls)(::NRadEngine::SScriptContext *);
    int (* get)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, char *);
    int (* set)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, char *);
    bool (* functionexists)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64);
    void (* functionsetparam)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, void *);
    void (* functioncall)(::NRadEngine::SScriptContext *, ::NRadEngine::CSymbol64, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void (* functionrebind)(::NRadEngine::SScriptContext *, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    bool (* externalfunctionexists)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void (* externalfunctionsetparam)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *, void *);
    void (* externalfunctioncall)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *, void *, __int64);
    void (* externalfunctionrebind)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *, void *, __int64);
    int (* threadcount)();
    int (* threaddatacount)();
    unsigned __int64 (* globaldatalen)();
    unsigned __int64 (* threaddatalen)();
    void (* sendevent)(::NRadEngine::SScriptContext *, ::NRadEngine::SScriptEvent *);
    int (* debugnames)(::NRadEngine::CSymbol64, char ** *, int *);
    int (* metadata)(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *);
    static unsigned int ExternalFunctionExists(const void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    static void ExternalFunctionSetParam(const void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, void *);
    static void ExternalFunctionCall(const void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *, void *, __int64);
    static void ExternalFunctionRebind(const void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, void *, void *, __int64);
    SScriptBindings()
    {
        lookup = nullptr; lookupexp = nullptr; lookupdata = nullptr; alloc = nullptr;
        init = nullptr; checkpoint = nullptr; autorun = nullptr; run = nullptr; stop = nullptr;
        shutdown = nullptr; update = nullptr; errormsg = nullptr; save = nullptr; load = nullptr;
        rebindfunctioncalls = nullptr; get = nullptr; set = nullptr; functionexists = nullptr;
        functionsetparam = nullptr; functioncall = nullptr; functionrebind = nullptr;
        externalfunctionexists = nullptr; externalfunctionsetparam = nullptr;
        externalfunctioncall = nullptr; externalfunctionrebind = nullptr; threadcount = nullptr;
        threaddatacount = nullptr; globaldatalen = nullptr; threaddatalen = nullptr;
        sendevent = nullptr; debugnames = nullptr; metadata = nullptr;
    }
};
}
static_assert(sizeof(::NRadEngine::SScriptBindings) == 256, "sizeof NRadEngine::SScriptBindings");
static_assert(offsetof(::NRadEngine::SScriptBindings, lookup) == 0, "offsetof NRadEngine::SScriptBindings::lookup");
static_assert(offsetof(::NRadEngine::SScriptBindings, lookupexp) == 8, "offsetof NRadEngine::SScriptBindings::lookupexp");
static_assert(offsetof(::NRadEngine::SScriptBindings, lookupdata) == 16, "offsetof NRadEngine::SScriptBindings::lookupdata");
static_assert(offsetof(::NRadEngine::SScriptBindings, alloc) == 24, "offsetof NRadEngine::SScriptBindings::alloc");
static_assert(offsetof(::NRadEngine::SScriptBindings, init) == 32, "offsetof NRadEngine::SScriptBindings::init");
static_assert(offsetof(::NRadEngine::SScriptBindings, checkpoint) == 40, "offsetof NRadEngine::SScriptBindings::checkpoint");
static_assert(offsetof(::NRadEngine::SScriptBindings, autorun) == 48, "offsetof NRadEngine::SScriptBindings::autorun");
static_assert(offsetof(::NRadEngine::SScriptBindings, run) == 56, "offsetof NRadEngine::SScriptBindings::run");
static_assert(offsetof(::NRadEngine::SScriptBindings, stop) == 64, "offsetof NRadEngine::SScriptBindings::stop");
static_assert(offsetof(::NRadEngine::SScriptBindings, shutdown) == 72, "offsetof NRadEngine::SScriptBindings::shutdown");
static_assert(offsetof(::NRadEngine::SScriptBindings, update) == 80, "offsetof NRadEngine::SScriptBindings::update");
static_assert(offsetof(::NRadEngine::SScriptBindings, errormsg) == 88, "offsetof NRadEngine::SScriptBindings::errormsg");
static_assert(offsetof(::NRadEngine::SScriptBindings, save) == 96, "offsetof NRadEngine::SScriptBindings::save");
static_assert(offsetof(::NRadEngine::SScriptBindings, load) == 104, "offsetof NRadEngine::SScriptBindings::load");
static_assert(offsetof(::NRadEngine::SScriptBindings, rebindfunctioncalls) == 112, "offsetof NRadEngine::SScriptBindings::rebindfunctioncalls");
static_assert(offsetof(::NRadEngine::SScriptBindings, get) == 120, "offsetof NRadEngine::SScriptBindings::get");
static_assert(offsetof(::NRadEngine::SScriptBindings, set) == 128, "offsetof NRadEngine::SScriptBindings::set");
static_assert(offsetof(::NRadEngine::SScriptBindings, functionexists) == 136, "offsetof NRadEngine::SScriptBindings::functionexists");
static_assert(offsetof(::NRadEngine::SScriptBindings, functionsetparam) == 144, "offsetof NRadEngine::SScriptBindings::functionsetparam");
static_assert(offsetof(::NRadEngine::SScriptBindings, functioncall) == 152, "offsetof NRadEngine::SScriptBindings::functioncall");
static_assert(offsetof(::NRadEngine::SScriptBindings, functionrebind) == 160, "offsetof NRadEngine::SScriptBindings::functionrebind");
static_assert(offsetof(::NRadEngine::SScriptBindings, externalfunctionexists) == 168, "offsetof NRadEngine::SScriptBindings::externalfunctionexists");
static_assert(offsetof(::NRadEngine::SScriptBindings, externalfunctionsetparam) == 176, "offsetof NRadEngine::SScriptBindings::externalfunctionsetparam");
static_assert(offsetof(::NRadEngine::SScriptBindings, externalfunctioncall) == 184, "offsetof NRadEngine::SScriptBindings::externalfunctioncall");
static_assert(offsetof(::NRadEngine::SScriptBindings, externalfunctionrebind) == 192, "offsetof NRadEngine::SScriptBindings::externalfunctionrebind");
static_assert(offsetof(::NRadEngine::SScriptBindings, threadcount) == 200, "offsetof NRadEngine::SScriptBindings::threadcount");
static_assert(offsetof(::NRadEngine::SScriptBindings, threaddatacount) == 208, "offsetof NRadEngine::SScriptBindings::threaddatacount");
static_assert(offsetof(::NRadEngine::SScriptBindings, globaldatalen) == 216, "offsetof NRadEngine::SScriptBindings::globaldatalen");
static_assert(offsetof(::NRadEngine::SScriptBindings, threaddatalen) == 224, "offsetof NRadEngine::SScriptBindings::threaddatalen");
static_assert(offsetof(::NRadEngine::SScriptBindings, sendevent) == 232, "offsetof NRadEngine::SScriptBindings::sendevent");
static_assert(offsetof(::NRadEngine::SScriptBindings, debugnames) == 240, "offsetof NRadEngine::SScriptBindings::debugnames");
static_assert(offsetof(::NRadEngine::SScriptBindings, metadata) == 248, "offsetof NRadEngine::SScriptBindings::metadata");
namespace NRadEngine {
struct SScriptContext {
public:
    ::NRadEngine::CSymbol64 name;
    void *(* alloc)(void *, unsigned __int64);
    void (* free)(void *, void *);
    void *context;
    void *(* lookup)(void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void *lookupcontext;
    int seed;
    int nodesize;
    int maxinit;
    int maxupdate;
    __int64 starttime;
    __int64 deltatime;
    __int64 gametime;
    bool aborting;
    bool loadedsave;
    unsigned char pad_[6];
    ::NRadEngine::SScriptData * data;
    ::NRadEngine::SScriptThread * threads;
    ::NRadEngine::SScriptThreadData * threaddata;
    SScriptContext();
};
}
static_assert(sizeof(::NRadEngine::SScriptContext) == 120, "sizeof NRadEngine::SScriptContext");
static_assert(offsetof(::NRadEngine::SScriptContext, name) == 0, "offsetof NRadEngine::SScriptContext::name");
static_assert(offsetof(::NRadEngine::SScriptContext, alloc) == 8, "offsetof NRadEngine::SScriptContext::alloc");
static_assert(offsetof(::NRadEngine::SScriptContext, free) == 16, "offsetof NRadEngine::SScriptContext::free");
static_assert(offsetof(::NRadEngine::SScriptContext, context) == 24, "offsetof NRadEngine::SScriptContext::context");
static_assert(offsetof(::NRadEngine::SScriptContext, lookup) == 32, "offsetof NRadEngine::SScriptContext::lookup");
static_assert(offsetof(::NRadEngine::SScriptContext, lookupcontext) == 40, "offsetof NRadEngine::SScriptContext::lookupcontext");
static_assert(offsetof(::NRadEngine::SScriptContext, seed) == 48, "offsetof NRadEngine::SScriptContext::seed");
static_assert(offsetof(::NRadEngine::SScriptContext, nodesize) == 52, "offsetof NRadEngine::SScriptContext::nodesize");
static_assert(offsetof(::NRadEngine::SScriptContext, maxinit) == 56, "offsetof NRadEngine::SScriptContext::maxinit");
static_assert(offsetof(::NRadEngine::SScriptContext, maxupdate) == 60, "offsetof NRadEngine::SScriptContext::maxupdate");
static_assert(offsetof(::NRadEngine::SScriptContext, starttime) == 64, "offsetof NRadEngine::SScriptContext::starttime");
static_assert(offsetof(::NRadEngine::SScriptContext, deltatime) == 72, "offsetof NRadEngine::SScriptContext::deltatime");
static_assert(offsetof(::NRadEngine::SScriptContext, gametime) == 80, "offsetof NRadEngine::SScriptContext::gametime");
static_assert(offsetof(::NRadEngine::SScriptContext, aborting) == 88, "offsetof NRadEngine::SScriptContext::aborting");
static_assert(offsetof(::NRadEngine::SScriptContext, loadedsave) == 89, "offsetof NRadEngine::SScriptContext::loadedsave");
static_assert(offsetof(::NRadEngine::SScriptContext, pad_) == 90, "offsetof NRadEngine::SScriptContext::pad_");
static_assert(offsetof(::NRadEngine::SScriptContext, data) == 96, "offsetof NRadEngine::SScriptContext::data");
static_assert(offsetof(::NRadEngine::SScriptContext, threads) == 104, "offsetof NRadEngine::SScriptContext::threads");
static_assert(offsetof(::NRadEngine::SScriptContext, threaddata) == 112, "offsetof NRadEngine::SScriptContext::threaddata");
namespace NRadEngine {
struct SScriptThreadData {
public:
    unsigned __int64 userdata;
};
}
static_assert(sizeof(::NRadEngine::SScriptThreadData) == 8, "sizeof NRadEngine::SScriptThreadData");
static_assert(offsetof(::NRadEngine::SScriptThreadData, userdata) == 0, "offsetof NRadEngine::SScriptThreadData::userdata");
namespace NRadEngine {
struct SScriptThread {
public:
    ::NRadEngine::SScriptContext * script;
    ::NRadEngine::SScriptThreadData * threaddata;
    __int64 currentnode;
    __int64 nodestate;
    __int64 spawntime;
    __int64 timelinestarttime;
    __int64 starttime;
    __int64 endtime;
    __int64 spawnedfunctionthread;
    __int64 *timeline_result;
    int *timeline_sentinel;
    int *event_sentinel;
    int *function_complete_sentinel;
    int *function_semaphor_sentinel;
    int *while_sentinel;
    int *repeat_sentinel;
    int *r14playcinobjective_sentinel;
    char *nodebuffer;
    ::NRadEngine::CSymbol64 callcontextnodeid;
    ::NRadEngine::CSymbol64 callcontextcomponent;
    __int64 callcontextthread;
    char *functioncalldata;
    unsigned int manualupdate;
    ::NRadEngine::SPad<4> pad_;
};
}
static_assert(sizeof(::NRadEngine::SScriptThread) == 184, "sizeof NRadEngine::SScriptThread");
static_assert(offsetof(::NRadEngine::SScriptThread, script) == 0, "offsetof NRadEngine::SScriptThread::script");
static_assert(offsetof(::NRadEngine::SScriptThread, threaddata) == 8, "offsetof NRadEngine::SScriptThread::threaddata");
static_assert(offsetof(::NRadEngine::SScriptThread, currentnode) == 16, "offsetof NRadEngine::SScriptThread::currentnode");
static_assert(offsetof(::NRadEngine::SScriptThread, nodestate) == 24, "offsetof NRadEngine::SScriptThread::nodestate");
static_assert(offsetof(::NRadEngine::SScriptThread, spawntime) == 32, "offsetof NRadEngine::SScriptThread::spawntime");
static_assert(offsetof(::NRadEngine::SScriptThread, timelinestarttime) == 40, "offsetof NRadEngine::SScriptThread::timelinestarttime");
static_assert(offsetof(::NRadEngine::SScriptThread, starttime) == 48, "offsetof NRadEngine::SScriptThread::starttime");
static_assert(offsetof(::NRadEngine::SScriptThread, endtime) == 56, "offsetof NRadEngine::SScriptThread::endtime");
static_assert(offsetof(::NRadEngine::SScriptThread, spawnedfunctionthread) == 64, "offsetof NRadEngine::SScriptThread::spawnedfunctionthread");
static_assert(offsetof(::NRadEngine::SScriptThread, timeline_result) == 72, "offsetof NRadEngine::SScriptThread::timeline_result");
static_assert(offsetof(::NRadEngine::SScriptThread, timeline_sentinel) == 80, "offsetof NRadEngine::SScriptThread::timeline_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, event_sentinel) == 88, "offsetof NRadEngine::SScriptThread::event_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, function_complete_sentinel) == 96, "offsetof NRadEngine::SScriptThread::function_complete_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, function_semaphor_sentinel) == 104, "offsetof NRadEngine::SScriptThread::function_semaphor_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, while_sentinel) == 112, "offsetof NRadEngine::SScriptThread::while_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, repeat_sentinel) == 120, "offsetof NRadEngine::SScriptThread::repeat_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, r14playcinobjective_sentinel) == 128, "offsetof NRadEngine::SScriptThread::r14playcinobjective_sentinel");
static_assert(offsetof(::NRadEngine::SScriptThread, nodebuffer) == 136, "offsetof NRadEngine::SScriptThread::nodebuffer");
static_assert(offsetof(::NRadEngine::SScriptThread, callcontextnodeid) == 144, "offsetof NRadEngine::SScriptThread::callcontextnodeid");
static_assert(offsetof(::NRadEngine::SScriptThread, callcontextcomponent) == 152, "offsetof NRadEngine::SScriptThread::callcontextcomponent");
static_assert(offsetof(::NRadEngine::SScriptThread, callcontextthread) == 160, "offsetof NRadEngine::SScriptThread::callcontextthread");
static_assert(offsetof(::NRadEngine::SScriptThread, functioncalldata) == 168, "offsetof NRadEngine::SScriptThread::functioncalldata");
static_assert(offsetof(::NRadEngine::SScriptThread, manualupdate) == 176, "offsetof NRadEngine::SScriptThread::manualupdate");
static_assert(offsetof(::NRadEngine::SScriptThread, pad_) == 180, "offsetof NRadEngine::SScriptThread::pad_");
namespace NRadEngine {
inline SScriptContext::SScriptContext() {
    name=kEmptySymbol;
    lookup=nullptr;
    lookupcontext=nullptr;
    seed=0;
    nodesize=512; maxinit=512; maxupdate=512;
    aborting=false; loadedsave=false;
    pad_[0]=0; pad_[1]=0; pad_[2]=0; pad_[3]=0; pad_[4]=0; pad_[5]=0;
    data=nullptr;
    threads=nullptr;
    threaddata=nullptr;
}
}

namespace NRadEngine {
}
