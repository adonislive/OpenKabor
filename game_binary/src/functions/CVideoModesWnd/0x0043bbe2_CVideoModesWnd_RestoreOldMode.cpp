extern int g_0x005fe990; // best guess: s_iSavedWidth
extern int g_0x005fe994; // best guess: s_iSavedHeight
extern int g_0x005fe998; // best guess: s_iSavedBitDepth
extern int g_0x0063ae8c; // best guess: s_iSavedRefreshRate
#include "CDisplay.h"
// CVideoModesWnd - C++ recovery

extern "C" __declspec(dllimport) int __stdcall SendMessageA(void*, unsigned int, unsigned int, int);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

extern "C" int __cdecl sprintf(char*, const char*, ...);   // real library name; 0x005c5f6c
void __cdecl ReadViewportSettingFromINI(void);   // definer's C++ declaration; 0x004ffdf5

// Left on purpose: a view of the t3d graphics DLL's globals (_t3dgGlobals_ptr), not CDisplay; the source has no class for
// that object yet, so it keeps the name InitDDraw (0x004a5171) already gives it.
struct T3dg {
    char pad[0x789c];
    int field_789c;
    char pad2[0x7a20-0x789c-4];
    int field_7a20;
    char pad3[0x7a28-0x7a20-4];
    int field_7a28;
    int field_7a2c;
    int field_7a30;
};


extern "C" T3dg* g_0x007f97d0;  // 0x007f97d0
#include "CXWndManager.h"


// 0x0043bbe2 CVideoModesWnd::RestoreOldMode
#include "CVideoModesWnd.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
void CVideoModesWnd::RestoreOldMode()   // 0x0043bbe2
{
    char buf[32];
    int modeInfo[4];
    modeInfo[0] = g_0x005fe990;
    modeInfo[1] = g_0x005fe994;
    modeInfo[2] = g_0x0063ae8c;
    modeInfo[3] = g_0x005fe998;

    g_pDisplay->DeactivateMainUI();
    SendMessageA((void*)g_0x007f97d0->field_789c, 0x4644, 0x4244, (int)&modeInfo[0]);

    g_mouse_screen_res_x = g_0x005fe990;
    g_mouse_screen_res_y = g_0x005fe994;
    g_pCXWndManager->ScreenWidth = g_viewport_right;   // 0x00809db4
    g_pCXWndManager->ScreenHeight = g_viewport_bottom;  // 0x00809db4

    ReadViewportSettingFromINI();   // 0x004ffdf5
 // ReadViewportSettingFromINI

    sprintf(buf, "%d", g_0x007f97d0->field_7a28);  // my_sprintf
    WritePrivateProfileStringA("VideoMode", "Width", buf, ".\\eqclient.ini");   // 0x005fea4c
    sprintf(buf, "%d", g_0x007f97d0->field_7a2c);  // my_sprintf
    WritePrivateProfileStringA("VideoMode", "Height", buf, ".\\eqclient.ini");
    sprintf(buf, "%d", g_0x007f97d0->field_7a30);  // my_sprintf
    WritePrivateProfileStringA("VideoMode", "RefreshRate", buf, ".\\eqclient.ini");
    sprintf(buf, "%d", g_0x007f97d0->field_7a20);  // my_sprintf
    WritePrivateProfileStringA("VideoMode", "BitsPerPixel", buf, ".\\eqclient.ini");

    g_pDisplay->UpdateCameraAfterModeSwitch();
    g_pDisplay->ActivateMainUI(1);
}
