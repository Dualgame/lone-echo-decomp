#pragma once

#include <stddef.h>
namespace NRadEngine { struct LocalUserID; }
namespace NRadEngine {
struct LocalUserID {
public:
    unsigned int value;
    LocalUserID();
    LocalUserID(unsigned int);
    operator unsigned int() const;
    ::NRadEngine::LocalUserID & operator++();
    ::NRadEngine::LocalUserID operator++(int);
};
}
static_assert(sizeof(::NRadEngine::LocalUserID) == 4, "sizeof NRadEngine::LocalUserID");
static_assert(offsetof(::NRadEngine::LocalUserID, value) == 0, "offsetof NRadEngine::LocalUserID::value");
namespace NRadEngine {
struct UserAccountID {
public:
    unsigned __int64 value;
    UserAccountID();
    UserAccountID(unsigned __int64);
    operator unsigned __int64() const;
};
}
static_assert(sizeof(::NRadEngine::UserAccountID) == 8, "sizeof NRadEngine::UserAccountID");
static_assert(offsetof(::NRadEngine::UserAccountID, value) == 0, "offsetof NRadEngine::UserAccountID::value");

inline NRadEngine::UserAccountID::operator unsigned __int64() const { return value; }

inline NRadEngine::UserAccountID::UserAccountID(unsigned __int64 v) : value(v) {}
inline NRadEngine::LocalUserID::LocalUserID(unsigned int v) : value(v) {}

inline NRadEngine::LocalUserID::operator unsigned int() const { return value; }
