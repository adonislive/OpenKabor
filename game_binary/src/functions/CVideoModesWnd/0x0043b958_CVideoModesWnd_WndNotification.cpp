#include <stdio.h>  // sprintf (the real C runtime header)
extern int g_0x005fe990; // s_iSavedWidth
extern int g_0x005fe994; // s_iSavedHeight
extern int g_0x005fe998; // s_iSavedBitDepth
extern int g_0x0063ae8c; // s_iSavedRefreshRate
#include "CVideoModesWnd.h"
#include "CComboWnd.h"
// 0x0043b958 CVideoModesWnd_WndNotification
// Mac (__ZN14CVideoModesWnd15WndNotificationEP5CXWndjPv) and PPC (WndNotification__14CVideoModesWndFP5CXWndUlPv)
// name it as our code does; the label had the stand-in class CVideoModesWnd_l_v.

void __cdecl ReadViewportSettingFromINI(void);   // definer's C++ declaration; 0x004ffdf5
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern "C" __declspec(dllimport) long __stdcall SendMessageA(void*, unsigned int, unsigned int, long);

extern "C" int g_0x007f97d0;  // t3dgGlobals ptr
#include "CXWndManager.h"


extern "C" int g_0x00630e88;  // resolution arr2 base
extern int g_0x00630e8c;   // resolution arr1 base
extern "C" int g_0x00630e90;  // resolution arr (indexed +choice1)
extern int g_0x00630f14;   // mode table (indexed +choice2)


#include "CDisplay.h"
#include "CListWnd.h"




#include "StringTable.h"




#include "CConfirmationDialog.h"
#include "CSidlScreenWnd.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
int CVideoModesWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0043b958
{
    if (msg == 1) {
        if ((int)sender == (int)VideoResolutionsList) {
            UpdateSelection(VideoResolutionsList->GetItemData(VideoResolutionsList->GetCurSel())); // 0x00578e80 ; 0x00578e40 ; 0x0043b77a
        }
        else if ((int)sender == (int)AcceptButton && VideoResolutionsList != 0) {
            int item = VideoResolutionsList->GetItemData(VideoResolutionsList->GetCurSel()); // 0x00578e80 ; 0x00578e40
            CComboWnd* c1 = RefreshRateCombobox;
            int choice1 = 0;
            int choice2 = 0;
            int flag = 0x10;
            if (c1)
                choice1 = c1->GetCurChoice(); // 0x005a18a0
            CComboWnd* c2 = BitDepthCombobox;
            if (c2)
                choice2 = c2->GetCurChoice(); // 0x005a18a0

            int tv = (&g_0x00630f14)[choice2 + item * 0x28];
            if (tv == 0x16 || tv == 0x15)
                flag = 0x20;

            g_0x005fe990 = *(int*)(g_0x007f97d0 + 0x7a28);
            g_0x005fe994 = *(int*)(g_0x007f97d0 + 0x7a2c);
            g_0x005fe998 = *(int*)(g_0x007f97d0 + 0x7a20);
            g_0x0063ae8c = *(int*)(g_0x007f97d0 + 0x7a30);

            int modeInfo[4];
            modeInfo[0] = (&g_0x00630e88)[item * 0x28];
            modeInfo[1] = (&g_0x00630e8c)[item * 0x28];
            modeInfo[2] = (&g_0x00630e90)[item * 0x28 + choice1];
            modeInfo[3] = flag;

            g_pDisplay->DeactivateMainUI(); // 0x004a7705
            SendMessageA(*(void**)(g_0x007f97d0 + 0x789c), 0x4644, 0x4244, (long)&modeInfo[0]);

            int xRight = (&g_0x00630e88)[item * 0x28];
            g_mouse_screen_res_y = (&g_0x00630e8c)[item * 0x28];
            g_mouse_screen_res_x = xRight;
            g_pCXWndManager->ScreenWidth = xRight;   // 0x00809db4
            g_pCXWndManager->ScreenHeight = g_mouse_screen_res_y;   // 0x00809db4

            ReadViewportSettingFromINI();   // 0x004ffdf5

            char buf[32];
            sprintf(buf, (char*)"%d", *(int*)(g_0x007f97d0 + 0x7a28));  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA((char*)"VideoMode", "Width", buf, (char*)".\\eqclient.ini");  // 0x005fea54; 0x005fb6d8; 0x005fea4c
            sprintf(buf, (char*)"%d", *(int*)(g_0x007f97d0 + 0x7a2c));  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA((char*)"VideoMode", (char*)"Height", buf, (char*)".\\eqclient.ini");  // 0x005fea54; 0x005fea44; 0x005fb6d8
            sprintf(buf, (char*)"%d", *(int*)(g_0x007f97d0 + 0x7a30));  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA((char*)"VideoMode", (char*)"RefreshRate",buf, (char*)".\\eqclient.ini");  // 0x005fea54; 0x005fb6d8, 0x005fea38
            sprintf(buf, (char*)"%d", *(int*)(g_0x007f97d0 + 0x7a20));  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA((char*)"VideoMode", (char*)"BitsPerPixel",buf, (char*)".\\eqclient.ini");  // 0x005fea54; 0x005fb6d8, 0x005fea28

            g_pDisplay->UpdateCameraAfterModeSwitch(); // 0x004acb64
            g_pDisplay->ActivateMainUI(1); // 0x004a741b
            char* s = g_pStringTable->getString(STR_DO_YOU_WANT_TO_USE_THIS, 0); // 0x007f9490; 0x00550efe
            g_pConfirmationDialog->Activate(0x1f, 0x3a98, s); // 0x0063d5d4; 0x00415a80
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(sender, msg, data); // 0x0056e920
}
