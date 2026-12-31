#include "CDisplay.h"
#include "EQMisc.h"   // the viewport / container aliases
extern "C" __declspec(dllimport) int __stdcall ShowWindow(int, int); // 0x005e3278 ShowWindow
extern "C" __declspec(dllimport) int __stdcall UpdateWindow(int); // 0x005e327c UpdateWindow
#include "EQGfx_Dx8.h"   // t3dSetCameraLens
// 0x004acb64 CDisplay_UpdateCameraAfterModeSwitch
typedef int (__stdcall *ShowWnFn2)(int, int);
typedef int (__stdcall *UpdateWnFn2)(int);

#pragma optimize("y", off)
// 0x004acb64
void CDisplay::UpdateCameraAfterModeSwitch() {
    int w = (int)g_viewport_right - (int)g_viewport_left;
    int h = (int)g_viewport_bottom - (int)g_viewport_top;   // 0x0079854e
    float fw = (float)w;
    float fh = (float)h;
    float aspect = fw / fh;
    LastResult = t3dSetCameraLens(Camera, FieldOfView, aspect, HitherClip, YonClip);   // 0x007f9ae0
    ResetRenderWindow();   // 0x0049f5d8
    int* pHwnd = &Hwnd;
    ((ShowWnFn2)(int)ShowWindow)(*pHwnd, 3); // 0x005e3278; cast kept on purpose (measured): without it the expression is not a function (C2064)
    ((UpdateWnFn2)(int)UpdateWindow)(*pHwnd); // 0x005e327c; cast kept on purpose (measured): without it the expression is not a function (C2064)
}
#pragma optimize("y", on)
