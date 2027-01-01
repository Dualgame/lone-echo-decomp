#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cimvector.h"
#include <stddef.h>
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CGLightInstance; }
struct ImGuiContext;
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
struct SRenderContext {
public:
    ::NRadEngine::CGRenderer * renderer;
    ::NRadEngine::CGRenderCollector * collector;
    const ::NRadEngine::CGLightInstance * primarydirlight;
    ::NRadEngine::C3Vector campos;
};
}
static_assert(sizeof(::NRadEngine::SRenderContext) == 40, "sizeof NRadEngine::SRenderContext");
static_assert(offsetof(::NRadEngine::SRenderContext, renderer) == 0, "offsetof NRadEngine::SRenderContext::renderer");
static_assert(offsetof(::NRadEngine::SRenderContext, collector) == 8, "offsetof NRadEngine::SRenderContext::collector");
static_assert(offsetof(::NRadEngine::SRenderContext, primarydirlight) == 16, "offsetof NRadEngine::SRenderContext::primarydirlight");
static_assert(offsetof(::NRadEngine::SRenderContext, campos) == 24, "offsetof NRadEngine::SRenderContext::campos");
namespace NRadEngine { namespace NRadGui {
enum EGuiWindowOpts : int { eGuiWindowNoTitleBar = 1, eGuiWindowNoResize = 2, eGuiWindowNoMove = 4, eGuiWindowNoScrollbar = 8, eGuiWindowNoScrollWithMouse = 16, eGuiWindowNoCollapse = 32, eGuiWindowAlwaysAutoResize = 64, eGuiWindowShowBorders = 128, eGuiWindowNoSavedSettings = 256, eGuiWindowNoInputs = 512, eGuiWindowMenuBar = 1024, eGuiWindowHorizontalScrollbar = 2048, eGuiWindowNoFocusOnAppearing = 4096, eGuiWindowNoBringToFrontOnFocus = 8192, eGuiWindowAlwaysVerticalScrollbar = 16384, eGuiWindowAlwaysHorizontalScrollbar = 32768, eGuiWindowAlwaysUseWindowPadding = 65536, eGuiWindowSendToBackOnBegin = 524288 };
}}
namespace NRadEngine { namespace NRadGui {
enum EGuiSetCond : int { eGuiCondAlways = 1, eGuiCondOnce = 2, eGuiCondFirstUseEver = 4, eGuiCondAppearing = 8 };
}}
namespace NRadEngine { namespace NRadGui {
enum EGuiTextOpts : int { eGuiTextCharsDecimal = 1, eGuiTextCharsHexadecimal = 2, eGuiTextCharsUppercase = 4, eGuiTextCharsNoBlank = 8, eGuiTextAutoSelectAll = 16, eGuiTextEnterReturnsTrue = 32, eGuiTextAllowTabInput = 1024, eGuiTextCtrlEnterForNewLine = 2048, eGuiTextNoHorizontalScroll = 4096, eGuiTextAlwaysInsertMode = 8192, eGuiTextReadOnly = 16384, eGuiTextPassword = 32768 };
}}
namespace NRadEngine { namespace NRadGui {
enum EGuiTreeNodeOpts : int { eGuiTreeNodeSelected = 1, eGuiTreeNodeFramed = 2, eGuiTreeNodeAllowOverlapMode = 4, eGuiTreeNodeNoTreePushOnOpen = 8, eGuiTreeNodeNoAutoOpenOnLog = 16, eGuiTreeNodeDefaultOpen = 32, eGuiTreeNodeOpenOnDoubleClick = 64, eGuiTreeNodeOpenOnArrow = 128, eGuiTreeNodeLeaf = 256, eGuiTreeNodeBullet = 512, eGuiTreeNodeCollapsingHeader = 18 };
}}
namespace NRadEngine { namespace NRadGui {
enum EGuiColors : int { eGuiColorText = 0, eGuiColorTextDisabled = 1, eGuiColorWindowBg = 2, eGuiColorChildWindowBg = 3, eGuiColorPopupBg = 4, eGuiColorBorder = 5, eGuiColorBorderShadow = 6, eGuiColorFrameBg = 7, eGuiColorFrameBgHovered = 8, eGuiColorFrameBgActive = 9, eGuiColorTitleBg = 10, eGuiColorTitleBgCollapsed = 11, eGuiColorTitleBgActive = 12, eGuiColorMenuBarBg = 13, eGuiColorScrollbarBg = 14, eGuiColorScrollbarGrab = 15, eGuiColorScrollbarGrabHovered = 16, eGuiColorScrollbarGrabActive = 17, eGuiColorComboBg = 18, eGuiColorCheckMark = 19, eGuiColorSliderGrab = 20, eGuiColorSliderGrabActive = 21, eGuiColorButton = 22, eGuiColorButtonHovered = 23, eGuiColorButtonActive = 24, eGuiColorHeader = 25, eGuiColorHeaderHovered = 26, eGuiColorHeaderActive = 27, eGuiColorColumn = 28, eGuiColorColumnHovered = 29, eGuiColorColumnActive = 30, eGuiColorResizeGrip = 31, eGuiColorResizeGripHovered = 32, eGuiColorResizeGripActive = 33, eGuiColorCloseButton = 34, eGuiColorCloseButtonHovered = 35, eGuiColorCloseButtonActive = 36, eGuiColorPlotLines = 37, eGuiColorPlotLinesHovered = 38, eGuiColorPlotHistogram = 39, eGuiColorPlotHistogramHovered = 40, eGuiColorTextSelectedBg = 41, eGuiColorModalWindowDarkening = 42, eGuiColorCount = 43 };
}}
namespace NRadEngine { namespace NRadGui {
enum EGuiStyleVar : int { eGuiStyleVarAlpha = 0, eGuiStyleVarWindowPadding = 1, eGuiStyleVarWindowRounding = 2, eGuiStyleVarWindowMinSize = 3, eGuiStyleVarChildWindowRounding = 4, eGuiStyleVarFramePadding = 5, eGuiStyleVarFrameRounding = 6, eGuiStyleVarItemSpacing = 7, eGuiStyleVarItemInnerSpacing = 8, eGuiStyleVarIndentSpacing = 9, eGuiStyleVarGrabMinSize = 10, eGuiStyleVarCount = 11 };
}}
namespace NRadEngine { namespace NRadGui {
struct RadGuiState {
public:
    ::ImGuiContext * imguicontext;
    bool previouslyhidegui;
    ::NRadEngine::SPad<7> padding;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::RadGuiState) == 16, "sizeof NRadEngine::NRadGui::RadGuiState");
static_assert(offsetof(::NRadEngine::NRadGui::RadGuiState, imguicontext) == 0, "offsetof NRadEngine::NRadGui::RadGuiState::imguicontext");
static_assert(offsetof(::NRadEngine::NRadGui::RadGuiState, previouslyhidegui) == 8, "offsetof NRadEngine::NRadGui::RadGuiState::previouslyhidegui");
static_assert(offsetof(::NRadEngine::NRadGui::RadGuiState, padding) == 9, "offsetof NRadEngine::NRadGui::RadGuiState::padding");
namespace NRadEngine { namespace NRadGui {
struct SViewportConfig {
public:
    float scale;
    float userscale;
    float marginscale;
    float left;
    float right;
    float top;
    float bottom;
    SViewportConfig();
    SViewportConfig(float, float, float, float, float, float, float);
    float Left() const;
    float Right() const;
    float Top() const;
    float Bottom() const;
    ::NRadEngine::C2Vector Orig() const;
    ::NRadEngine::C2Vector EndP() const;
    ::NRadEngine::C2Vector Area() const;
    float Scale() const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SViewportConfig) == 28, "sizeof NRadEngine::NRadGui::SViewportConfig");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, scale) == 0, "offsetof NRadEngine::NRadGui::SViewportConfig::scale");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, userscale) == 4, "offsetof NRadEngine::NRadGui::SViewportConfig::userscale");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, marginscale) == 8, "offsetof NRadEngine::NRadGui::SViewportConfig::marginscale");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, left) == 12, "offsetof NRadEngine::NRadGui::SViewportConfig::left");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, right) == 16, "offsetof NRadEngine::NRadGui::SViewportConfig::right");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, top) == 20, "offsetof NRadEngine::NRadGui::SViewportConfig::top");
static_assert(offsetof(::NRadEngine::NRadGui::SViewportConfig, bottom) == 24, "offsetof NRadEngine::NRadGui::SViewportConfig::bottom");
namespace NRadEngine { namespace NRadGui {
struct SExPlot {
public:
    ::NRadEngine::C2Vector offset;
    ::NRadEngine::C2Vector size;
    ::NRadEngine::C2Vector border;
    ::NRadEngine::CRange xaxis;
    ::NRadEngine::CRange yaxis;
    ::NRadEngine::CImVector subscolor;
    ::NRadEngine::C2iVector subs;
    ::NRadEngine::CFixedStringT<32> subsxf;
    ::NRadEngine::CFixedStringT<32> subsyf;
    ::NRadEngine::CImVector background;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SExPlot) == 120, "sizeof NRadEngine::NRadGui::SExPlot");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, offset) == 0, "offsetof NRadEngine::NRadGui::SExPlot::offset");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, size) == 8, "offsetof NRadEngine::NRadGui::SExPlot::size");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, border) == 16, "offsetof NRadEngine::NRadGui::SExPlot::border");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, xaxis) == 24, "offsetof NRadEngine::NRadGui::SExPlot::xaxis");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, yaxis) == 32, "offsetof NRadEngine::NRadGui::SExPlot::yaxis");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, subscolor) == 40, "offsetof NRadEngine::NRadGui::SExPlot::subscolor");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, subs) == 44, "offsetof NRadEngine::NRadGui::SExPlot::subs");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, subsxf) == 52, "offsetof NRadEngine::NRadGui::SExPlot::subsxf");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, subsyf) == 84, "offsetof NRadEngine::NRadGui::SExPlot::subsyf");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlot, background) == 116, "offsetof NRadEngine::NRadGui::SExPlot::background");
namespace NRadEngine { namespace NRadGui {
struct SExPlotRec {
public:
    ::NRadEngine::CImVector color;
    float thickness;
    unsigned __int64 base;
    unsigned __int64 count;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SExPlotRec) == 24, "sizeof NRadEngine::NRadGui::SExPlotRec");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlotRec, color) == 0, "offsetof NRadEngine::NRadGui::SExPlotRec::color");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlotRec, thickness) == 4, "offsetof NRadEngine::NRadGui::SExPlotRec::thickness");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlotRec, base) == 8, "offsetof NRadEngine::NRadGui::SExPlotRec::base");
static_assert(offsetof(::NRadEngine::NRadGui::SExPlotRec, count) == 16, "offsetof NRadEngine::NRadGui::SExPlotRec::count");
namespace NRadEngine { namespace NRadGui {
struct STension {
public:
    ::NRadEngine::C2Vector origin;
    float radius;
    float borderthickness;
    unsigned int gridsubs : 8;
    unsigned int secondary : 1;
    unsigned int unused : 23;
    ::NRadEngine::CImVector backgrndc;
    ::NRadEngine::CImVector borderc;
    ::NRadEngine::CImVector gridc;
    ::NRadEngine::CImVector primc;
    ::NRadEngine::CImVector primborderc;
    ::NRadEngine::CImVector secoc;
    ::NRadEngine::CImVector secoborderc;
    ::NRadEngine::CImVector labelc;
    STension();
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::STension) == 52, "sizeof NRadEngine::NRadGui::STension");
static_assert(offsetof(::NRadEngine::NRadGui::STension, origin) == 0, "offsetof NRadEngine::NRadGui::STension::origin");
static_assert(offsetof(::NRadEngine::NRadGui::STension, radius) == 8, "offsetof NRadEngine::NRadGui::STension::radius");
static_assert(offsetof(::NRadEngine::NRadGui::STension, borderthickness) == 12, "offsetof NRadEngine::NRadGui::STension::borderthickness");
static_assert(offsetof(::NRadEngine::NRadGui::STension, backgrndc) == 20, "offsetof NRadEngine::NRadGui::STension::backgrndc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, borderc) == 24, "offsetof NRadEngine::NRadGui::STension::borderc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, gridc) == 28, "offsetof NRadEngine::NRadGui::STension::gridc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, primc) == 32, "offsetof NRadEngine::NRadGui::STension::primc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, primborderc) == 36, "offsetof NRadEngine::NRadGui::STension::primborderc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, secoc) == 40, "offsetof NRadEngine::NRadGui::STension::secoc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, secoborderc) == 44, "offsetof NRadEngine::NRadGui::STension::secoborderc");
static_assert(offsetof(::NRadEngine::NRadGui::STension, labelc) == 48, "offsetof NRadEngine::NRadGui::STension::labelc");
namespace NRadEngine { namespace NRadGui {
struct STensionRec {
public:
    ::NRadEngine::CFixedStringT<32> label;
    ::NRadEngine::C2Vector offset;
    float prim;
    float seco;
    ::NRadEngine::C2Vector vert;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::STensionRec) == 56, "sizeof NRadEngine::NRadGui::STensionRec");
static_assert(offsetof(::NRadEngine::NRadGui::STensionRec, label) == 0, "offsetof NRadEngine::NRadGui::STensionRec::label");
static_assert(offsetof(::NRadEngine::NRadGui::STensionRec, offset) == 32, "offsetof NRadEngine::NRadGui::STensionRec::offset");
static_assert(offsetof(::NRadEngine::NRadGui::STensionRec, prim) == 40, "offsetof NRadEngine::NRadGui::STensionRec::prim");
static_assert(offsetof(::NRadEngine::NRadGui::STensionRec, seco) == 44, "offsetof NRadEngine::NRadGui::STensionRec::seco");
static_assert(offsetof(::NRadEngine::NRadGui::STensionRec, vert) == 48, "offsetof NRadEngine::NRadGui::STensionRec::vert");

namespace NRadEngine { namespace NRadGui {
bool Hidden();
} }

namespace NRadEngine { class CSymbol64; class C2Vector; }
namespace NRadEngine { namespace NRadGui {
void SetBackgroundHostsEnabled(unsigned int);
void SetMouseCooperativeWindow(int *);
void SetCursorEnabled(unsigned int);
void HideGui();
int AddFont(CSymbol64, const char *, const char *, float, const C2Vector &);
}}

namespace NRadEngine { namespace NRadGui { void Heartbeat(unsigned __int64); } }

namespace NRadEngine {
namespace NRadGui {
void Terminate();
}
}

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine { namespace NRadGui {
inline float SViewportConfig::Left() const { return left * marginscale; }
inline float SViewportConfig::Right() const { return right * marginscale; }
inline float SViewportConfig::Top() const { return top * marginscale; }
inline float SViewportConfig::Bottom() const { return bottom * marginscale; }
inline C2Vector SViewportConfig::Orig() const { return C2Vector(Left(), Top()); }
inline C2Vector SViewportConfig::EndP() const { return C2Vector(1.0f - Right(), 1.0f - Bottom()); }
inline C2Vector SViewportConfig::Area() const { return EndP() - Orig(); }
inline float SViewportConfig::Scale() const
{
    const C2Vector area = Area();
    return scale * userscale * CMath::Min(area.x, area.y);
}
}}

namespace NRadEngine { namespace NRadGui { void EndFrame(); }}

#include "engine/libs/containers/cflags.h"
#include "engine/libs/numerics/c4vector.h"
namespace NRadEngine { namespace NRadGui {
void PushStyleColor(EGuiColors, const C4Vector &);
void PushStyleColor(EGuiColors, const CImVector &);
void PopStyleColor();
void OpenPopup(const char *);
bool BeginPopupModal(const char *, bool *, const CFlagsT<unsigned int, 1> &);
void EndPopup();
void Separator();
void SameLine(float, float);
void Spacing(unsigned int);
void OffsetCursorPos(const C2Vector &);
void Columns(unsigned int, const char *, bool);
void NextColumn(unsigned int);
void Text(const char *);
void TextF(const char *, ...);
void TextColoredF(const C4Vector &, const char *, ...);
bool Button(const char *, const C2Vector &);
bool Checkbox_(const char *, bool *);
bool Combo_(const char *, int *, const char **, unsigned int, int);
bool Combo_(const char *, int *, bool (*)(void *, int, const char **), void *, unsigned int, int);
bool SliderReal(const char *, float *, float, float, const char *, float);
bool Selectable(const char *, bool, const CFlagsT<unsigned int, 1> &, const C2Vector &);
template <class T> bool CheckboxFlags(const char *label, T *flags, T mask) {
    bool value = (*flags & mask) ? true : false;
    if (Checkbox_(label, &value)) {
        if (value)
            *flags |= mask;
        else
            *flags &= ~mask;
        return true;
    }
    return false;
}
template <class T> bool CheckboxFlags(const char *label, CFlagsT<T, 1> *flags, T mask) { return CheckboxFlags(label, &flags->Flags(0), mask); }
template <class T> bool Checkbox(const char *label, T *value) {
    bool v = *value ? true : false;
    if (Checkbox_(label, &v)) {
        *value = v ? true : false;
        return true;
    }
    return false;
}
template <class T> bool Combo(const char *label, T *value, const char **items, unsigned int count, int height) {
    int current = *value;
    if (Combo_(label, &current, items, count, height)) {
        *value = current;
        return true;
    }
    return false;
}
template <class T> bool Combo(const char *label, T *value, bool (*getter)(void *, int, const char **), void *data, unsigned int count, int height) {
    int current = *value;
    if (Combo_(label, &current, getter, data, count, height)) {
        *value = current;
        return true;
    }
    return false;
}
}}

namespace NRadEngine {
namespace NRadGui {
void Terminate();
void StartFrame();
}
}

namespace NRadEngine { namespace NRadGui { void Initialize(CAllocator *, CAllocator *, const char *, void (*)(void *), void *); }}

namespace NRadEngine {
namespace NRadGui {
bool Begin(const char *, bool *, const CFlagsT<unsigned int, 1> &);
void End();
}
}
namespace NRadEngine { namespace NRadGui {
RadGuiState GetRadGuiState();
void RadGuiSetState(RadGuiState);
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGui::SViewportConfig::SViewportConfig() : scale(1.0f), userscale(1.0f), marginscale(1.0f), left(0.0f), right(0.0f), top(0.0f), bottom(0.0f) {}
