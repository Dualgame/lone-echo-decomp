#pragma once

#include "engine/libs/containers/cstring.h"
#include "engine/libs/network/uritypes.h"
#include <stddef.h>
namespace NRadEngine { class CString; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine {
class CUriContainer {
public:
    ::NRadEngine::SUriScheme::EValues scheme;
    unsigned short port;
    unsigned int hasauthority;
    ::NRadEngine::CString userinfo;
    ::NRadEngine::CString host;
    ::NRadEngine::CString path;
    ::NRadEngine::CString query;
    ::NRadEngine::CString fragment;
    CUriContainer();
    CUriContainer(::NRadEngine::SUriScheme::EValues, unsigned short);
    int Parse(const char *);
    void Clear();
    unsigned int HasScheme() const;
    unsigned int HasAuthority() const;
    unsigned int HasUserInfo() const;
    unsigned int HasHost() const;
    unsigned int HasPort() const;
    unsigned int HasPath() const;
    unsigned int HasQuery() const;
    unsigned int HasFragment() const;
    ::NRadEngine::SUriScheme::EValues Scheme() const;
    const ::NRadEngine::CString & UserInfo() const;
    const ::NRadEngine::CString & Host() const;
    unsigned short Port() const;
    const ::NRadEngine::CString & Path() const;
    const ::NRadEngine::CString & Query() const;
    const ::NRadEngine::CString & Fragment() const;
    void SetScheme(::NRadEngine::SUriScheme::EValues);
    void SetUserInfo(const char *);
    void SetHost(const char *);
    void SetPort(unsigned short);
    void SetPath(const char *);
    void SetQuery(const char *);
    void SetFragment(const char *);
    ::NRadEngine::CString Authority() const;
    ::NRadEngine::CString Recomposite() const;
    static __int64 Compare(const ::NRadEngine::CUriContainer &, const ::NRadEngine::CUriContainer &);
    unsigned int operator==(const ::NRadEngine::CUriContainer &) const;
    unsigned int operator!=(const ::NRadEngine::CUriContainer &) const;
    unsigned int operator>(const ::NRadEngine::CUriContainer &) const;
    unsigned int operator>=(const ::NRadEngine::CUriContainer &) const;
    unsigned int operator<(const ::NRadEngine::CUriContainer &) const;
    unsigned int operator<=(const ::NRadEngine::CUriContainer &) const;
};
}
static_assert(sizeof(::NRadEngine::CUriContainer) == 288, "sizeof NRadEngine::CUriContainer");
static_assert(offsetof(::NRadEngine::CUriContainer, scheme) == 0, "offsetof NRadEngine::CUriContainer::scheme");
static_assert(offsetof(::NRadEngine::CUriContainer, port) == 2, "offsetof NRadEngine::CUriContainer::port");
static_assert(offsetof(::NRadEngine::CUriContainer, hasauthority) == 4, "offsetof NRadEngine::CUriContainer::hasauthority");
static_assert(offsetof(::NRadEngine::CUriContainer, userinfo) == 8, "offsetof NRadEngine::CUriContainer::userinfo");
static_assert(offsetof(::NRadEngine::CUriContainer, host) == 64, "offsetof NRadEngine::CUriContainer::host");
static_assert(offsetof(::NRadEngine::CUriContainer, path) == 120, "offsetof NRadEngine::CUriContainer::path");
static_assert(offsetof(::NRadEngine::CUriContainer, query) == 176, "offsetof NRadEngine::CUriContainer::query");
static_assert(offsetof(::NRadEngine::CUriContainer, fragment) == 232, "offsetof NRadEngine::CUriContainer::fragment");

namespace NRadEngine {
inline unsigned int CUriContainer::HasScheme() const { return scheme != SUriScheme::eUndefined; }
inline unsigned int CUriContainer::HasUserInfo() const { return userinfo.Length() > 0; }
inline unsigned int CUriContainer::HasHost() const { return host.Length() > 0; }
inline unsigned int CUriContainer::HasPort() const { return port != 0; }
inline unsigned int CUriContainer::HasPath() const { return path.Length() > 0; }
inline unsigned int CUriContainer::HasQuery() const { return query.Length() > 0; }
inline unsigned int CUriContainer::HasFragment() const { return fragment.Length() > 0; }
}

inline unsigned int NRadEngine::CUriContainer::HasAuthority() const { return hasauthority; }
inline const ::NRadEngine::CString & NRadEngine::CUriContainer::Host() const { return host; }
inline const ::NRadEngine::CString & NRadEngine::CUriContainer::Path() const { return path; }
inline const ::NRadEngine::CString & NRadEngine::CUriContainer::Query() const { return query; }
inline ::NRadEngine::SUriScheme::EValues NRadEngine::CUriContainer::Scheme() const { return scheme; }
inline void NRadEngine::CUriContainer::SetPort(unsigned short a0) { port = a0; }
inline void NRadEngine::CUriContainer::SetScheme(::NRadEngine::SUriScheme::EValues a0) { scheme = a0; }
