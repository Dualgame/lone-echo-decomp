#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CGComputePicker {
public:
    ::NRadEngine::CGBuffer pickerconst;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> computeshader;
    ::NRadEngine::CGBuffer coloroutput;
    ::NRadEngine::SGReadbackBuffer colorrbb;
    ::NRadEngine::C2Vector mpos;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::SPad<4> _pad;
    CGComputePicker();
    ~CGComputePicker();
    int Initialize();
    int Shutdown();
    int UpdatePicker(unsigned __int64, unsigned __int64);
    void SetMousePosition(const ::NRadEngine::C2Vector &);
    void SetActive(unsigned int);
    void SetLuminanceMode(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGComputePicker) == 152, "sizeof NRadEngine::CGComputePicker");
static_assert(offsetof(::NRadEngine::CGComputePicker, pickerconst) == 0, "offsetof NRadEngine::CGComputePicker::pickerconst");
static_assert(offsetof(::NRadEngine::CGComputePicker, computeshader) == 48, "offsetof NRadEngine::CGComputePicker::computeshader");
static_assert(offsetof(::NRadEngine::CGComputePicker, coloroutput) == 80, "offsetof NRadEngine::CGComputePicker::coloroutput");
static_assert(offsetof(::NRadEngine::CGComputePicker, colorrbb) == 128, "offsetof NRadEngine::CGComputePicker::colorrbb");
static_assert(offsetof(::NRadEngine::CGComputePicker, mpos) == 136, "offsetof NRadEngine::CGComputePicker::mpos");
static_assert(offsetof(::NRadEngine::CGComputePicker, flags) == 144, "offsetof NRadEngine::CGComputePicker::flags");
static_assert(offsetof(::NRadEngine::CGComputePicker, _pad) == 148, "offsetof NRadEngine::CGComputePicker::_pad");
