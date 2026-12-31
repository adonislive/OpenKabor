#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "EQMisc.h"   // g_mouse_screen_res_x
// 0x004ffdf5 ReadViewportSettingFromINI
// __cdecl, void(void). EBP frame, callee-saved EBX/ESI/EDI.

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int  LoadStringFromUIIniFile(char*, char*, char*, char*, int);   // 0x00437542; LoadStringFromUIIniFile


void __cdecl ReadViewportSettingFromINI(void)   // 0x004ffdf5
{
    char iniKeyBuffer[128];
    char valueBuffer[16];
    int viewportX;

    if (GetUIIniFilename() != 0) {   // 0x00437481
        sprintf(iniKeyBuffer, "ViewPort%dx%d", g_mouse_screen_res_x, g_mouse_screen_res_y);  // 0x005c5f6c; 0x0060db40
        LoadStringFromUIIniFile(iniKeyBuffer, "X", "*NULL*", valueBuffer, 0x10);   // 0x00437542; 0x0060db3c; 0x005fbec0

        int value = 0;
        if (valueBuffer[0] != '*')
            viewportX = atoi(valueBuffer);  // 0x005c67f6
        else
            viewportX = value;

        LoadStringFromUIIniFile(iniKeyBuffer, "Y", "*NULL*", valueBuffer, 0x10);   // 0x00437542; 0x005fe850; 0x005fbec0
        if (valueBuffer[0] != '*')
            value = atoi(valueBuffer);  // 0x005c67f6

        LoadStringFromUIIniFile(iniKeyBuffer, "W", "*NULL*", valueBuffer, 0x10);   // 0x00437542; 0x005fe84c; 0x005fbec0
        int width;
        if (valueBuffer[0] != '*')
            width = atoi(valueBuffer);  // 0x005c67f6
        else
            width = g_mouse_screen_res_x;

        LoadStringFromUIIniFile(iniKeyBuffer, "H", "*NULL*", valueBuffer, 0x10);   // 0x00437542; 0x0060db38; 0x005fbec0
        int height;
        if (valueBuffer[0] != '*')
            height = atoi(valueBuffer);  // 0x005c67f6
        else
            height = g_mouse_screen_res_y;

        int rh = g_mouse_screen_res_y;
        int rw = g_mouse_screen_res_x;
        if (width > rw)
            width = rw;
        if (height > rh)
            height = rh;

        int X1;
        if (viewportX + width > rw)
            X1 = rw - width;
        else
            X1 = viewportX;

        if (height + value > rh)
            value = rh - height;

        g_viewport_right = (short)(width + X1);      // ViewportX2
        g_viewport_top = (short)value;             // ViewportY1
        g_viewport_left = (short)X1;                // ViewportX1
        g_viewport_bottom = (short)(height + value);  // ViewportY2
    }
}
