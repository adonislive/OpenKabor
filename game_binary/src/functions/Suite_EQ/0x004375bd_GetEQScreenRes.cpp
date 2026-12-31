#include "EQMisc.h"

// 0x004375bd GetEQScreenRes
// Mac (__Z14GetEQScreenResPiS_) and PPC (GetEQScreenRes__FPiPi); ours: GetScreenDimensions. It hands back the screen
// resolution. Callers: CSidlScreenWnd::LoadIniInfo 0x0056f5a0, CSidlScreenWnd::StoreIniInfo 0x0056fe10.
// One of the Suite_EQ module's free functions.
void __cdecl GetEQScreenRes(int* widthPtr, int* heightPtr) {   // 0x004375bd
    *widthPtr = g_mouse_screen_res_x;
    *heightPtr = g_mouse_screen_res_y;
}
