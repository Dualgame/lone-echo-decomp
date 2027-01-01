#include "engine/libs/gui/gui.h"
#include "engine/libs/gui/guiext.h"
#include "engine/libs/numerics/srbftypes.h"
namespace NRadEngine {
namespace NRadGui {
void BeginVisibleGui();
void PushTextShadow(bool, const C2Vector &, const C4Vector &);
void PushFont(CSymbol64);
void PushStyleVar(EGuiStyleVar, float);
void PushStyleVar(EGuiStyleVar, const C2Vector &);
void PushStyleColor(EGuiColors, const C4Vector &);
void SetNextWindowPos(const C2Vector &, const CFlagsT<unsigned int, 1> &);
void SetNextWindowSize(const C2Vector &, const CFlagsT<unsigned int, 1> &);
bool Begin(const char *, bool *, const CFlagsT<unsigned int, 1> &);
static const C2Vector kWindowPadding(8.0f, 8.0f);
static CFlagsT<unsigned int, 1> kCanvasOpts(0x313f);
static const C2Vector kTxtPadV(2.0f, 2.0f);
void BeginPanel(const char *name, const C2Vector &pos, const C2Vector &size, const C4Vector &bkgcol, CSymbol64 font, unsigned int autoresize, unsigned int nofocus, unsigned int noinputs, unsigned int norounding) {
    bool open = true;
    BeginVisibleGui();
    PushTextShadow(true, 2.0f, C4Vector(0.0f, 0.0f, 0.0f, 1.0f));
    PushFont(font);
    PushStyleVar(eGuiStyleVarFrameRounding, 6.0f);
    PushStyleVar(eGuiStyleVarWindowRounding, norounding ? 0.0f : 9.0f);
    PushStyleVar(eGuiStyleVarWindowPadding, kWindowPadding);
    PushStyleVar(eGuiStyleVarWindowMinSize, C2Vector(0.0f, 0.0f));
    PushStyleColor(eGuiColorWindowBg, bkgcol);
    SetNextWindowPos(pos, eGuiCondAlways);
    SetNextWindowSize(size, eGuiCondAlways);
    Begin(name, &open, eGuiWindowNoTitleBar | eGuiWindowNoResize | eGuiWindowNoMove | eGuiWindowNoScrollbar | eGuiWindowNoScrollWithMouse | eGuiWindowNoSavedSettings | (autoresize ? eGuiWindowAlwaysAutoResize : 0) | (nofocus ? eGuiWindowNoFocusOnAppearing : 0) | (noinputs ? eGuiWindowNoInputs : 0) | eGuiWindowNoBringToFrontOnFocus);
}
}
}
#include "engine/libs/gs/cgresourcetracker.h"

#include "engine/libs/gui/guiext.h"
namespace NRadEngine {
namespace NRadGui { void PopStyleVar(); void PopFont(); void PopTextShadow(); void EndVisibleGui(); }
void NRadGui::EndPanel() {
    End();
    PopStyleColor();
    PopStyleVar();
    PopStyleVar();
    PopStyleVar();
    PopStyleVar();
    PopFont();
    PopTextShadow();
    EndVisibleGui();
}
}
