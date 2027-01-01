#pragma once

namespace NRadEngine {
enum ENSLobbyType : unsigned char { ePublic = 0, ePrivate = 1, eUnassigned = 2 };
}
namespace NRadEngine {
struct _es_ENSLobbySessionFailureReason { enum ENSLobbySessionFailureReason : unsigned char { eUnspecified = 0, eUnsupportedVersion = 1, eBadRequest = 2, eTimeout = 3, eLobbyInvalid = 4, eLobbyIncompatible = 5, eLobbyNoCrossplay = 6, eLobbyLocked = 7, eLobbyFull = 8 }; };
typedef _es_ENSLobbySessionFailureReason::ENSLobbySessionFailureReason ENSLobbySessionFailureReason;
}

namespace NRadEngine {
enum class ENSPlayerSessionError : unsigned char { eInternal = 0, eBadRequest = 1, eTimeout = 2, eDuplicate = 3, eLobbyLocked = 4,
    eLobbyFull = 5, eLobbyEnding = 6, eSmite = 7, eDisconnection = 8 };
}

namespace NRadEngine {
static const char *PlayerSessionErrorString(ENSPlayerSessionError error) {
    switch (error) {
    case ENSPlayerSessionError::eInternal: return "internal error";
    case ENSPlayerSessionError::eBadRequest: return "bad request";
    case ENSPlayerSessionError::eTimeout: return "timeout";
    case ENSPlayerSessionError::eDuplicate: return "duplicate";
    case ENSPlayerSessionError::eLobbyLocked: return "lobby locked";
    case ENSPlayerSessionError::eLobbyFull: return "lobby full";
    case ENSPlayerSessionError::eLobbyEnding: return "lobby ending";
    case ENSPlayerSessionError::eSmite: return "smite";
    case ENSPlayerSessionError::eDisconnection: return "disconnection";
    }
    return "invalid";
}
}
