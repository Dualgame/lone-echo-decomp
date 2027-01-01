#include "engine/libs/network/uritypes.h"
#include "engine/libs/essentials/utils.h"
namespace NRadEngine {
const unsigned short SUriScheme::kPortDefaults[] = { 0, 0, 0, 80, 443, 80, 443 };
const char * const SUriScheme::kNames[] = { "undefined", "tcp", "tls", "ws", "wss", "http", "https" };
}
