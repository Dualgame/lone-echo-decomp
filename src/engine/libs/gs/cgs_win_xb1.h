#pragma once

#include <stddef.h>
struct ID3D11Device;
struct ID3D11DeviceContext;
struct IDXGIFactory1;
struct IDXGIAdapter1;
struct AGSContext;
struct IDXGIOutput;
namespace NRadEngine {
class CGSContext {
public:
    ::ID3D11Device *device = nullptr;
    ::ID3D11DeviceContext *immcontext = nullptr;
    ::IDXGIFactory1 *dxgifactory = nullptr;
    ::IDXGIAdapter1 *adapter = nullptr;
    unsigned __int64 flipmodelsupported = 0;
    ::AGSContext *agscontext = nullptr;
    ::IDXGIOutput * outputs[16] = {};
    unsigned int canfullscreen[16] = {};
    unsigned __int64 gpumemoryamt = 0;
};
}
static_assert(sizeof(::NRadEngine::CGSContext) == 248, "sizeof NRadEngine::CGSContext");
static_assert(offsetof(::NRadEngine::CGSContext, device) == 0, "offsetof NRadEngine::CGSContext::device");
static_assert(offsetof(::NRadEngine::CGSContext, immcontext) == 8, "offsetof NRadEngine::CGSContext::immcontext");
static_assert(offsetof(::NRadEngine::CGSContext, dxgifactory) == 16, "offsetof NRadEngine::CGSContext::dxgifactory");
static_assert(offsetof(::NRadEngine::CGSContext, adapter) == 24, "offsetof NRadEngine::CGSContext::adapter");
static_assert(offsetof(::NRadEngine::CGSContext, flipmodelsupported) == 32, "offsetof NRadEngine::CGSContext::flipmodelsupported");
static_assert(offsetof(::NRadEngine::CGSContext, agscontext) == 40, "offsetof NRadEngine::CGSContext::agscontext");
static_assert(offsetof(::NRadEngine::CGSContext, outputs) == 48, "offsetof NRadEngine::CGSContext::outputs");
static_assert(offsetof(::NRadEngine::CGSContext, canfullscreen) == 176, "offsetof NRadEngine::CGSContext::canfullscreen");
static_assert(offsetof(::NRadEngine::CGSContext, gpumemoryamt) == 240, "offsetof NRadEngine::CGSContext::gpumemoryamt");
