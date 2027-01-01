#pragma once

namespace NRadEngine { class CQuad; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine {
class CSysWindow {
public:
    static int *Create(const char *, const ::NRadEngine::CQuad &, unsigned int);
    static void Destroy(int *);
    static void SetPosition(int *, int, int);
    static unsigned int IsValid(int *);
    static unsigned int HasFocus(int *);
    static unsigned int IsForeground(int *);
    static unsigned int IsActive(int *);
    static void Hide(int *);
    static void Show(int *);
    static unsigned int CreateTTY(const char *);
    static void PositionTTY(const ::NRadEngine::C2Vector &);
    static void DestroyTTY();
    static void SetTTYInput(void (*)(const char *));
    static unsigned int UpdateWindow(int *);
    static void WindowExtents(int *, ::NRadEngine::CQuad &);
    static void AbsoluteWindowExtents(int *, ::NRadEngine::CQuad &);
    static unsigned int GetAltEnterStatus(int *);
    static unsigned int GetEscapePressed(int *);
    static unsigned int GetF10Pressed(int *);
    static unsigned int GetF11Pressed(int *);
    static void SetWindowExtents(int *, const ::NRadEngine::CQuad &);
    static void MinimizeWindow(int *);
    static void MaximizeWindow(int *);
    static void SetClientAreaSize(int *, unsigned int, unsigned int);
    static void ShowSystemCursor(unsigned int);
    static int *FindWindowByName(const char *);
    static void BringToFront(int *);
    static void ShowMessageBox(int *, const char *, const char *);
    static unsigned int ProcessWindowHasFocus();
    static unsigned int ExternalProcessWindowHasFocus(int *);
    static float DisplaySafeArea();
    static float DisplaySafeAreaMin();
};
}
static_assert(sizeof(::NRadEngine::CSysWindow) == 1, "sizeof NRadEngine::CSysWindow");

inline void NRadEngine::CSysWindow::Hide(int *) {}
