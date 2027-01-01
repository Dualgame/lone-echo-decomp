#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimplequeue.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/threading/cthread.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CLoggingData {
public:
    struct SWriteLogCallbackData {
    public:
        void (* callback)(::NRadEngine::NWriteLog::ELogLevel, unsigned __int64, const char *);
        ::NRadEngine::CFlagsT<unsigned int,1> loglevels;
        unsigned int padding;
        SWriteLogCallbackData(void (*)(::NRadEngine::NWriteLog::ELogLevel, unsigned __int64, const char *), const ::NRadEngine::CFlagsT<unsigned int,1> &);
    };
    ::NRadEngine::CFlagsT<unsigned int,1> logoptions;
    unsigned int padding;
    ::NRadEngine::CTable<::NRadEngine::CLoggingData::SWriteLogCallbackData> callbackslocal;
    ::NRadEngine::CTable<::NRadEngine::CLoggingData::SWriteLogCallbackData> callbacksremote;
    ::NRadEngine::CSimpleQueue<::NRadEngine::CFixedStringT<256> > history;
    ::NRadEngine::CThreadLock historylock;
    static ::NRadEngine::CSymbol64 ID();
    CLoggingData()
    {
        history.InitConstruct(0x2000, 0, CMemoryContext::CurrentPtr());
        history.SetUsed(0);
    }
    ~CLoggingData()
    {
        RemoveAllCallbacks(1, 1);
    }
    unsigned __int64 NumCallbacks() const;
    unsigned int AllLoggingDisabled() const;
    unsigned int LocalLoggingDisabled() const;
    void AddCallback(void (*callback)(NWriteLog::ELogLevel, unsigned __int64, const char *), const CFlagsT<unsigned int, 1> &loglevels,
                                          unsigned int overrideoptions, unsigned int remote)
    {
        CTable<SWriteLogCallbackData> &callbacks = remote ? callbacksremote : callbackslocal;
        for (unsigned __int64 i = 0; i < callbacks.Used(); i++) {
            if (callbacks[i].callback == callback) {
                if (overrideoptions)
                    callbacks[i].loglevels = loglevels;
                return;
            }
        }
        callbacks.Grow(SWriteLogCallbackData(callback, loglevels));
    }
    void RemoveCallback(void (*callback)(NWriteLog::ELogLevel, unsigned __int64, const char *), unsigned int remote)
    {
        CTable<SWriteLogCallbackData> &callbacks = remote ? callbacksremote : callbackslocal;
        for (unsigned __int64 i = 0; i < callbacks.Used(); i++) {
            if (callbacks[i].callback == callback) {
                callbacks.Remove(i, 1);
                break;
            }
        }
    }
    void RemoveAllCallbacks(unsigned int, unsigned int);
    void SetLoggingDisabled(unsigned int);
    void SetLocalLoggingDisabled(unsigned int);
    void ExecuteAllCallbacks(const char *str, unsigned __int64 channel, NWriteLog::ELogLevel loglevel) {
        if (AllLoggingDisabled())
            return;
        if (channel != 1000)
            AddToHistory(str, loglevel);
        if (!LocalLoggingDisabled()) {
            for (unsigned __int64 i = 0; i < callbackslocal.Used(); ++i) {
                if (callbackslocal[i].loglevels.True(loglevel))
                    callbackslocal[i].callback(loglevel, channel, str);
            }
        }
        for (unsigned __int64 i = 0; i < callbacksremote.Used(); ++i) {
            if (callbacksremote[i].loglevels.True(loglevel))
                callbacksremote[i].callback(loglevel, channel, str);
        }
    }
    void AddToHistory(const char *str, NWriteLog::ELogLevel loglevel) {
        CThreadLocker locker(historylock);
        if (history.Full())
            history.Dequeue();
        CFixedStringT<256> temp;
        CFixedStringT<256> &last = history.IsEmpty() ? temp : history.GetLast();
        last.SPrintF("%s", str);
        history.Enqueue(last);
    }
    ::NRadEngine::CSimpleQueue<::NRadEngine::CFixedStringT<256> > & History();
};
}
static_assert(sizeof(::NRadEngine::CLoggingData) == 200, "sizeof NRadEngine::CLoggingData");
static_assert(offsetof(::NRadEngine::CLoggingData, logoptions) == 0, "offsetof NRadEngine::CLoggingData::logoptions");
static_assert(offsetof(::NRadEngine::CLoggingData, padding) == 4, "offsetof NRadEngine::CLoggingData::padding");
static_assert(offsetof(::NRadEngine::CLoggingData, callbackslocal) == 8, "offsetof NRadEngine::CLoggingData::callbackslocal");
static_assert(offsetof(::NRadEngine::CLoggingData, callbacksremote) == 64, "offsetof NRadEngine::CLoggingData::callbacksremote");
static_assert(offsetof(::NRadEngine::CLoggingData, history) == 120, "offsetof NRadEngine::CLoggingData::history");
static_assert(offsetof(::NRadEngine::CLoggingData, historylock) == 160, "offsetof NRadEngine::CLoggingData::historylock");
static_assert(sizeof(::NRadEngine::CLoggingData::SWriteLogCallbackData) == 16, "sizeof NRadEngine::CLoggingData::SWriteLogCallbackData");
static_assert(offsetof(::NRadEngine::CLoggingData::SWriteLogCallbackData, callback) == 0, "offsetof NRadEngine::CLoggingData::SWriteLogCallbackData::callback");
static_assert(offsetof(::NRadEngine::CLoggingData::SWriteLogCallbackData, loglevels) == 8, "offsetof NRadEngine::CLoggingData::SWriteLogCallbackData::loglevels");
static_assert(offsetof(::NRadEngine::CLoggingData::SWriteLogCallbackData, padding) == 12, "offsetof NRadEngine::CLoggingData::SWriteLogCallbackData::padding");

namespace NRadEngine {
}

inline NRadEngine::CLoggingData::SWriteLogCallbackData::SWriteLogCallbackData(void (*cb)(NWriteLog::ELogLevel, unsigned __int64, const char *), const CFlagsT<unsigned int, 1> &levels)
    : loglevels(0), padding(0)
{
    callback = cb;
    loglevels = levels;
}

namespace NRadEngine {
}

#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CLoggingData::RemoveAllCallbacks(unsigned int local, unsigned int remote)
{
    if (local)
        callbackslocal.RemoveAll();
    if (remote)
        callbacksremote.RemoveAll();
}
}

inline unsigned __int64 NRadEngine::CLoggingData::NumCallbacks() const {
    unsigned __int64 count = 0;
    if (!AllLoggingDisabled()) {
        count += callbacksremote.Used();
        if (!LocalLoggingDisabled())
            count += callbackslocal.Used();
    }
    return count;
}

#include "engine/libs/threading/cthread.h"
namespace NRadEngine {

}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CLoggingData::AllLoggingDisabled() const { return logoptions.True(1); }
inline ::NRadEngine::CSimpleQueue<::NRadEngine::CFixedStringT<256> > & NRadEngine::CLoggingData::History() { return history; }
inline ::NRadEngine::CSymbol64 NRadEngine::CLoggingData::ID() { return RAD_SYM("CLoggingData"); }
inline unsigned int NRadEngine::CLoggingData::LocalLoggingDisabled() const { return logoptions.True(2); }
