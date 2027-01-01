#include "os/utilities/sysusers_defines.h"

namespace NRadEngine {

UserAccountID::UserAccountID() : value(0) {
}

}

#include "engine/libs/os/utilities/sysusers_defines.h"
NRadEngine::LocalUserID::LocalUserID() { *this = LocalUserID(0xffffffff); }
