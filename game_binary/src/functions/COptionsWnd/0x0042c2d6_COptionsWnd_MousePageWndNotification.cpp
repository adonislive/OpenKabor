#include "CButtonWnd.h"
#include "COptionsWnd.h"
#include "CSliderWnd.h"
#include "CLabel.h"
#include "CListWnd.h"
#include "CComboWnd.h"
extern "C" unsigned char g_0x00798570[];   // container of the data around 0x00798570
extern "C" unsigned char g_0x00798588[];   // container of the data around 0x00798588
#include "EQMisc.h"   // g_MouseSensitivity, g_LookSpring, g_MouseLook
extern int g_0x00798b0c; // best guess: cam_mod_current_sensitivity
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern "C" {
}

#include "Interlocked.h"

#include "CXStr.h"
typedef CXStr CXStr_2d6;   // was a local stand-in (its own inline ctor / copy / dtor, ??1CXStr_2d6 a second name at 0x00402247)
#include "CEverQuest.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x007985e8;   // 0x007985e8
int COptionsWnd::MousePageWndNotification(CXWnd* wnd, unsigned int notif, void* data)   // 0x0042c2d6
{
    if (notif == 1) {
        if (wnd == InvertYAxisCheckbox) {
            int checked = InvertYAxisCheckbox->Checked != 0;
            *(int*)0x00798b10 = checked;
            g_0x007985e8 = *(char*)0x00798b10;   // 0x007985e8
        } else if (wnd == LookSpringCheckbox) {
            unsigned int checked = LookSpringCheckbox->Checked != 0;
            g_LookSpring = checked;   // 0x00798b14
        } else if (wnd == MouseLookCheckbox) {
            unsigned int checked = MouseLookCheckbox->Checked != 0;
            g_MouseLook = checked;   // 0x00798b18
            g_MouseLookEnabled = (char)checked;   // 0x00798571
        }
    } else if (notif == 0xd && wnd == MouseSensitivitySlider) {
        int val = ((int)data + (int)((char*)&data - (char*)&data)) * 100 / 7;
        CXStr_2d6 str;
        str.PrintString("%d %c", val, 0x25);   // 0x005fdc6c
        if (MouseSensitivityValueLabel) {
            MouseSensitivityValueLabel->SetWindowTextA(str);
        }
        int sens = (int)data + 1;
        g_MouseSensitivity = sens;   // 0x00798b0c
        g_mouse_sensitivity = (short)sens;   // 0x0079858a
    }
    g_pEverQuest->saveOptions(); // 0x0053698a
    return 0;
}
