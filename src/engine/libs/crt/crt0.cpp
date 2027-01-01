#include "engine/libs/crt/crt0.h"
#include "engine/libs/essentials/utils.h"
#include <stdio.h>
namespace NRadEngine {
void CRT0::Init() {
    char tempstr[256];
    sprintf(tempstr, "RAD_Version: release298315");
    InitPlatform();
}
}
