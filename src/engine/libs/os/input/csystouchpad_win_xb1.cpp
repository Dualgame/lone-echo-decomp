#include "engine/libs/essentials/utils.h"
#include "containers/cflags.h"
#include "os/input/csystouchpad.h"

namespace NRadEngine {

void CSysTouchPad::Initialize() {}

void CSysTouchPad::Shutdown() {}

unsigned int CSysTouchPad::PortValid(unsigned __int64 index) { return 0; }

CFlagsT<unsigned int, 1> CSysTouchPad::PortsValid() { return CFlagsT<unsigned int, 1>(0); }

unsigned __int64 CSysTouchPad::CountTouchPads() { return 0; }

}

namespace NRadEngine {
ETouchPadInputResult CSysTouchPad::Update(unsigned __int64 portindex) { return eTouchPadInputInvalidParameter; }
}
