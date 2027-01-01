#pragma once
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "environment/cenvironment.h"
#include "os/thread/csysthread.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

template <class T, int N> class CEnvData {
protected:
    static int tls;
public:
    T *data_;
protected:
    static volatile __int64 myrefs;
public:
    enum EInitMode : int;
protected:
    static T *CreateData() { return RAD_NEW(T)(); }
    static void SetData(EInitMode mode, T *(*create)());
public:
    CEnvData() : data_(Instance()) {}
    T *operator->() { return data_; }
    static void InitData(EInitMode mode) { SetData(mode, &CreateData); }
    static void ShutdownData() {
        int currtls = tls;
        if (currtls != -1) {
            CEnvironment *environment = CGlobal<CEnvironment>::Instance();
            CEnvironment::CScopedLock lock_(*environment);
            void *global = environment->GetGlobalUnsafe(T::ID(), N);
            T *data = Instance();
            if (global == 0) {
                --myrefs;
                RAD_DELETE(data);
            } else if (myrefs > 0) {
                --myrefs;
                if (myrefs == 0) {
                    RAD_DELETE(data);
                    environment->SetGlobalUnsafe(T::ID(), N, 0);
                }
            }
            CSysThread::SetTLS(currtls, 0);
        }
    }
    static T *Instance() {
        int currtls = tls;
        if (currtls == -1) {
            CGlobal<CEnvironment> environment(0);
            currtls = environment->GetTlsHandle(T::ID(), N);
            tls = currtls;
        }
        void *data = CSysThread::GetTLS(currtls);
        if (!data) {
            CGlobal<CEnvironment> environment(0);
            if (environment) {
                data = environment->GetGlobal(T::ID(), N);
                CSysThread::SetTLS(currtls, data);
            }
        }
        return (T *)data;
    }
    static T &Instance_() { T *current = Instance(); RAD_ASSERT(current != 0); return *current; }
};

template <class T, int N> int CEnvData<T, N>::tls = -1;
template <class T, int N> volatile __int64 CEnvData<T, N>::myrefs;

template <class T, int N> void CEnvData<T, N>::SetData(EInitMode mode, T *(*create)()) {
    CEnvironment *environment = CGlobal<CEnvironment>::Instance();
    int currtls = tls;
    if (currtls == -1) {
        currtls = environment->GetTlsHandle(T::ID(), N);
        tls = currtls;
    }
    T *data = (T *)CSysThread::GetTLS(currtls);
    switch ((int)mode) {
    case 0:
        data = create();
        ++myrefs;
        break;
    case 1: {
        CEnvironment::CScopedLock lock_(*environment);
        data = (T *)environment->GetGlobalUnsafe(T::ID(), N);
        if (!data) {
            data = create();
            myrefs = 1;
            environment->SetGlobalUnsafe(T::ID(), N, data);
        } else if (myrefs > 0) {
            ++myrefs;
        }
        break;
    }
    }
    CSysThread::SetTLS(currtls, data);
}

}
