#include "engine/libs/os/input/csysmotion.h"
namespace NRadEngine {
void CSysMotion::Initialize() {}
void CSysMotion::Shutdown() {}
unsigned int CSysMotion::PortValid(unsigned __int64) { return 0; }
CFlagsT<unsigned int, 1> CSysMotion::PortsValid() { return CFlagsT<unsigned int, 1>(0); }
EMotionInputResult CSysMotion::Update(unsigned __int64) { return eMotionInputInvalidParameter; }
}
