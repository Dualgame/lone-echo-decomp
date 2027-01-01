#pragma once

#include <stddef.h>
namespace NRadEngine { namespace NRadCrypt { struct TEphemeralKey; }}
namespace NRadEngine { namespace NRadCrypt { struct TPersistentKey; }}
namespace NRadEngine { namespace NRadCrypt {
struct TEphemeralKey {
public:
    unsigned __int64 value;
    static const ::NRadEngine::NRadCrypt::TEphemeralKey kInvalid;
    TEphemeralKey();
    TEphemeralKey(unsigned __int64);
    TEphemeralKey(void *);
    operator unsigned __int64() const;
    operator void *() const;
    bool operator==(::NRadEngine::NRadCrypt::TEphemeralKey);
    bool operator!=(::NRadEngine::NRadCrypt::TEphemeralKey);
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::TEphemeralKey) == 8, "sizeof NRadEngine::NRadCrypt::TEphemeralKey");
static_assert(offsetof(::NRadEngine::NRadCrypt::TEphemeralKey, value) == 0, "offsetof NRadEngine::NRadCrypt::TEphemeralKey::value");
namespace NRadEngine { namespace NRadCrypt {
struct TPersistentKey {
public:
    unsigned __int64 value;
    static const ::NRadEngine::NRadCrypt::TPersistentKey kInvalid;
    TPersistentKey();
    TPersistentKey(unsigned __int64);
    TPersistentKey(void *);
    operator unsigned __int64() const;
    operator void *() const;
    bool operator==(::NRadEngine::NRadCrypt::TPersistentKey);
    bool operator!=(::NRadEngine::NRadCrypt::TPersistentKey);
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::TPersistentKey) == 8, "sizeof NRadEngine::NRadCrypt::TPersistentKey");
static_assert(offsetof(::NRadEngine::NRadCrypt::TPersistentKey, value) == 0, "offsetof NRadEngine::NRadCrypt::TPersistentKey::value");
namespace NRadEngine { namespace NRadCrypt {
struct SECDSAKey256 {
public:
    ::NRadEngine::NRadCrypt::TEphemeralKey key;
    unsigned char x[32];
    unsigned char y[32];
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::SECDSAKey256) == 72, "sizeof NRadEngine::NRadCrypt::SECDSAKey256");
static_assert(offsetof(::NRadEngine::NRadCrypt::SECDSAKey256, key) == 0, "offsetof NRadEngine::NRadCrypt::SECDSAKey256::key");
static_assert(offsetof(::NRadEngine::NRadCrypt::SECDSAKey256, x) == 8, "offsetof NRadEngine::NRadCrypt::SECDSAKey256::x");
static_assert(offsetof(::NRadEngine::NRadCrypt::SECDSAKey256, y) == 40, "offsetof NRadEngine::NRadCrypt::SECDSAKey256::y");
namespace NRadEngine { namespace NRadCrypt {
struct THmacHandle {
public:
    void *raw = nullptr;
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::THmacHandle) == 8, "sizeof NRadEngine::NRadCrypt::THmacHandle");
static_assert(offsetof(::NRadEngine::NRadCrypt::THmacHandle, raw) == 0, "offsetof NRadEngine::NRadCrypt::THmacHandle::raw");

namespace NRadEngine { namespace NRadCrypt {
inline TEphemeralKey::TEphemeralKey() : value(kInvalid.value) {}
inline TPersistentKey::TPersistentKey(unsigned __int64 v) : value(v) {}
inline TEphemeralKey::TEphemeralKey(unsigned __int64 v) : value(v) {}
inline TEphemeralKey::TEphemeralKey(void *a0) : value((unsigned __int64)a0) {}
inline TEphemeralKey::operator unsigned __int64() const { return value; }
inline TEphemeralKey::operator void *() const { return (void *)value; }
inline bool TEphemeralKey::operator==(TEphemeralKey k) { return value == k.value; }
inline TPersistentKey::operator unsigned __int64() const { return value; }
inline TPersistentKey::operator void *() const { return (void *)value; }
inline bool TPersistentKey::operator==(TPersistentKey k) { return value == k.value; }
}}
