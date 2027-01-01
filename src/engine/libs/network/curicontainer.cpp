namespace NRadEngine {
enum EUriCaptures : int { eScheme = 0, eAuthority = 1, eUserInfo = 2, eHost = 3, ePort = 4, ePath = 5, eQuery = 6, eFragment = 7, eUriCaptureCount = 8 };
}

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/network/abnf.h"
#include "engine/libs/network/curicontainer.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/essentials/cmemorycontext.h"

namespace NRadEngine {
namespace ABNF {
typedef SCharSet<'!', '$', '&', '\'', '(', ')', '*', '+', ',', ';', '='> sub_delims;
typedef SAlternatives<ALPHA, DIGIT, SCharSet<'-', '.', '_', '~'>> unreserved;
typedef SConcatenation<SChar<'%'>, HEXDIG, HEXDIG> pct_encoded;
typedef SAlternatives<unreserved, pct_encoded, sub_delims, SCharSet<':', '@'>> pchar;
typedef SOptional<SChar<'#'>, SCapture<EUriCaptures, eFragment, SRepetition<SAlternatives<pchar, SCharSet<'/', '?'>>>>> fragment_part;
typedef SOptional<SChar<'?'>, SCapture<EUriCaptures, eQuery, SRepetition<SAlternatives<pchar, SCharSet<'/', '?'>>>>> query_part;
typedef SRepetition<pchar> segment;
typedef SVariableRepetition<1, -1, pchar> segment_nz;
typedef SVariableRepetition<1, -1, SAlternatives<unreserved, pct_encoded, sub_delims, SChar<'@'>>> segment_nz_nc;
typedef SCapture<EUriCaptures, ePath, SRepetition<SChar<'/'>, segment>> path_abempty;
typedef SCapture<EUriCaptures, ePath, SChar<'/'>, SOptional<segment_nz, SRepetition<SChar<'/'>, segment>>> path_absolute;
typedef SCapture<EUriCaptures, ePath, segment_nz_nc, SRepetition<SChar<'/'>, segment>> path_noscheme;
typedef SCapture<EUriCaptures, ePath, segment_nz, SRepetition<SChar<'/'>, segment>> path_rootless;
typedef SCapture<EUriCaptures, ePath, SFixedRepetition<0, pchar>> path_empty;
typedef SRepetition<SAlternatives<unreserved, pct_encoded, sub_delims>> reg_name;
typedef SAlternatives<DIGIT,
                      SConcatenation<SValueRange<'1', '9'>, DIGIT>,
                      SConcatenation<SChar<'1'>, SFixedRepetition<2, DIGIT>>,
                      SConcatenation<SChar<'2'>, SValueRange<'0', '4'>, DIGIT>,
                      SConcatenation<SCharSequence<'2', '5'>, SValueRange<'0', '5'>>> dec_octet;
typedef SConcatenation<dec_octet, SChar<'.'>, dec_octet, SChar<'.'>, dec_octet, SChar<'.'>, dec_octet> IPv4address;
typedef SVariableRepetition<1, 4, HEXDIG> h16;
typedef SAlternatives<SConcatenation<h16, SChar<':'>, h16>, IPv4address> ls32;
typedef SAlternatives<
    SConcatenation<SFixedRepetition<6, h16, SChar<':'>>, ls32>,
    SConcatenation<SCharSequence<':', ':'>, SFixedRepetition<5, h16, SChar<':'>>, ls32>,
    SConcatenation<SOptional<h16>, SCharSequence<':', ':'>, SFixedRepetition<4, h16, SChar<':'>>, ls32>,
    SConcatenation<SOptional<SVariableRepetition<0, 1, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>, SFixedRepetition<3, h16, SChar<':'>>, ls32>,
    SConcatenation<SOptional<SVariableRepetition<0, 2, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>, SFixedRepetition<2, h16, SChar<':'>>, ls32>,
    SConcatenation<SOptional<SVariableRepetition<0, 3, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>, h16, SChar<':'>, ls32>,
    SConcatenation<SOptional<SVariableRepetition<0, 4, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>, ls32>,
    SConcatenation<SOptional<SVariableRepetition<0, 5, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>, h16>,
    SConcatenation<SOptional<SVariableRepetition<0, 6, h16, SChar<':'>>, h16>, SCharSequence<':', ':'>>> IPv6address;
typedef SConcatenation<SChar<'v'>, SVariableRepetition<1, -1, HEXDIG>, SChar<'.'>,
                       SVariableRepetition<1, -1, SAlternatives<unreserved, sub_delims, SChar<':'>>>> IPvFuture;
typedef SConcatenation<SChar<'['>, SAlternatives<IPv6address, IPvFuture>, SChar<']'>> IP_literal;
typedef SCapture<EUriCaptures, eUserInfo, SRepetition<SAlternatives<unreserved, pct_encoded, sub_delims, SChar<':'>>>> userinfo;
typedef SCapture<EUriCaptures, eHost, SAlternatives<IP_literal, IPv4address, reg_name>> host;
typedef SCapture<EUriCaptures, ePort,
                 SAlternatives<DIGIT,
                               SConcatenation<SValueRange<'1', '9'>, SVariableRepetition<0, 3, DIGIT>>,
                               SConcatenation<SValueRange<'1', '5'>, SFixedRepetition<4, DIGIT>>,
                               SConcatenation<SChar<'6'>, SValueRange<'0', '4'>, SFixedRepetition<3, DIGIT>>,
                               SConcatenation<SCharSequence<'6', '5'>, SValueRange<'0', '4'>, SFixedRepetition<2, DIGIT>>,
                               SConcatenation<SCharSequence<'6', '5', '5'>, SValueRange<'0', '2'>, DIGIT>,
                               SConcatenation<SCharSequence<'6', '5', '5', '3'>, SValueRange<'0', '5'>>>> port;
typedef SCapture<EUriCaptures, eAuthority, SOptional<userinfo, SChar<'@'>>, host, SOptional<SChar<':'>, port>> authority;
typedef SCapture<EUriCaptures, eScheme, ALPHA, SRepetition<SAlternatives<ALPHA, DIGIT, SCharSet<'+', '-', '.'>>>> scheme;
typedef SAlternatives<SConcatenation<SCharSequence<'/', '/'>, authority, path_abempty>, path_absolute, path_noscheme, path_empty> relative_part;
typedef SConcatenation<relative_part, query_part, fragment_part> relative_ref;
typedef SAlternatives<SConcatenation<SCharSequence<'/', '/'>, authority, path_abempty>, path_absolute, path_rootless, path_empty> hier_part;
typedef SConcatenation<scheme, SChar<':'>, hier_part, query_part, fragment_part> URI;
typedef SAlternatives<URI, authority, relative_ref> URI_reference;
}
}

namespace NRadEngine {
CUriContainer::CUriContainer()
    : scheme(SUriScheme::eUndefined), port(0), hasauthority(0), userinfo(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      host(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), path(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      query(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), fragment(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) {}
}

namespace NRadEngine {
int CUriContainer::Parse(const char *rawuri) {
    Clear();
    ABNF::SCaptureRecord captures[eUriCaptureCount];
    unsigned __int64 loc;
    if (!ABNF::Parse<ABNF::URI_reference>(rawuri, CArrayView<ABNF::SCaptureRecord, 0>(captures, eUriCaptureCount), loc))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/curicontainer.cpp", 214, RAD_SYM("uri"),
                                          "unexpected character at index %llu in uri \"%s\"", loc, rawuri);
    const ABNF::SCaptureRecord &schemecapture = captures[eScheme];
    scheme = SUriScheme::eUndefined;
    if (schemecapture.start < schemecapture.end) {
        const char *schemestart = rawuri + schemecapture.start;
        const unsigned __int64 schemelen = schemecapture.end - schemecapture.start;
        for (unsigned short i = 0; i < SUriScheme::N; ++i) {
            if (CSysString::Compare(schemestart, SUriScheme::kNames[i], 0, schemelen) == 0) {
                scheme = (SUriScheme::EValues)i;
                break;
            }
        }
        if (scheme == SUriScheme::eUndefined)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/curicontainer.cpp", 232, RAD_SYM("uri"),
                                              "uri contains unknown protocol %.*s", (int)schemelen, schemestart);
    }
    const ABNF::SCaptureRecord &userinfocapture = captures[eUserInfo];
    if (userinfocapture.Captured())
        userinfo = CString(rawuri + userinfocapture.start, rawuri + userinfocapture.end, 0, CMemParmsT<unsigned __int64>());
    hasauthority = captures[eAuthority].Captured();
    const ABNF::SCaptureRecord &hostcapture = captures[eHost];
    if (hostcapture.Captured())
        host = CString(rawuri + hostcapture.start, rawuri + hostcapture.end, 0, CMemParmsT<unsigned __int64>());
    const ABNF::SCaptureRecord &portcapture = captures[ePort];
    if (portcapture.Captured())
        port = (unsigned short)CString(rawuri + portcapture.start, rawuri + portcapture.end, 0, CMemParmsT<unsigned __int64>()).ToUInt64(10);
    const ABNF::SCaptureRecord &pathcapture = captures[ePath];
    if (pathcapture.Captured())
        path = CString(rawuri + pathcapture.start, rawuri + pathcapture.end, 0, CMemParmsT<unsigned __int64>());
    const ABNF::SCaptureRecord &querycapture = captures[eQuery];
    if (querycapture.Captured())
        query = CString(rawuri + querycapture.start, rawuri + querycapture.end, 0, CMemParmsT<unsigned __int64>());
    const ABNF::SCaptureRecord &fragmentcapture = captures[eFragment];
    if (fragmentcapture.Captured())
        fragment = CString(rawuri + fragmentcapture.start, rawuri + fragmentcapture.end, 0, CMemParmsT<unsigned __int64>());
    return 0;
}
}
namespace NRadEngine {
void CUriContainer::Clear() {
    scheme = SUriScheme::eUndefined;
    hasauthority = 0;
    userinfo.Reset();
    host.Reset();
    port = 0;
    path.Reset();
    query.Reset();
    fragment.Reset();
}
}
namespace NRadEngine {
CString CUriContainer::Recomposite() const {
    unsigned __int64 length = 1;
    if (HasScheme()) {
        length += CSysString::Length(SUriScheme::kNames[scheme], 0xffffffffffffffff);
        ++length;
    }
    if (HasAuthority()) {
        length += 2;
        if (HasUserInfo())
            length += userinfo.Length() + 1;
        length += host.Length();
        if (HasPort())
            length += 6;
    }
    length += path.Length();
    if (HasQuery())
        length += query.Length() + 1;
    if (HasFragment())
        length += fragment.Length() + 1;
    CString result(CMemParmsT<unsigned __int64>(length, 0));
    if (HasScheme()) {
        result.Append(SUriScheme::kNames[scheme], 0xffffffffffffffff);
        result.Append(':');
    }
    if (HasAuthority()) {
        result.Append("//", 0xffffffffffffffff);
        if (HasUserInfo()) {
            result.Append(userinfo);
            result.Append('@');
        }
        result.Append(host);
        if (HasPort())
            result.Append(MakeTStrPrintF<512>(":%hu", port).Ascii(), 0xffffffffffffffff);
    }
    result.Append(path);
    if (HasQuery()) {
        result.Append('?');
        result.Append(query);
    }
    if (HasFragment()) {
        result.Append('#');
        result.Append(fragment);
    }
    return result;
}
}
