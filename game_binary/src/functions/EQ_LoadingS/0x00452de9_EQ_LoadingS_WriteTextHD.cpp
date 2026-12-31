#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x0063af34[]; // static text buffer
extern int g_0x007986ac; // g_screenResolutionMode
#include "CDisplay.h"
// 0x00452de9 EQ_LoadingS_WriteTextHD -- single 6-float object (shadow v[0..2], pos v[3..5])
#include "EQGfx_Dx8.h"   // t3dDeferTextA

extern "C" unsigned char g_0x008092d8;     // is_new_ui (byte)

#include "EQ_LoadingS.h"
#include "EQMisc.h"   // g_mouse_screen_res_x
void EQ_LoadingS::WriteTextHD(char* text, int x, int y, short colorCode, int fontId)   // 0x00452de9
{
    unsigned int color;
    float v[6];

    v[3] = (float)x;
    v[4] = (float)y;
    v[5] = 0.0f;

    if (g_bNewUI == 0)
    {
        int mode = g_0x007986ac;
        if (mode == 1) { v[3] += *(float*)0x005e7814; v[4] += 60.0f; }   // 0x005e7810; 0x005e7814 left by address on purpose (measured): as g_0x005e7814 (a const float) the code changes
        if (mode == 2) { v[3] += 192.0f; v[4] += 144.0f; }   // 0x005e7808; 0x005e7804
        if (mode == 3) { v[3] += 320.0f; v[4] += 272.0f; }   // 0x005e7800; 0x005e77fc
        if (mode == 4) { v[3] += 480.0f; v[4] += 360.0f; }   // 0x005e77f8; 0x005e77f4
    }
    else if (g_viewport_right > 0x280)
    {
        int sw = g_mouse_screen_res_x;
        v[3] = (float)((sw - 0x280) / 2) + v[3];
        v[4] = (float)((g_mouse_screen_res_y - 0x1e0) / 2) + v[4];
    }

    if (colorCode > 0xff)
    {
        int c = CDisplay::GetUserDefinedColor(colorCode - 0x100); // 0x004aa2c1
        if (c == 0)
            c = 0xf0f0f0;
        color = ((c >> 16) & 0xff) | (((c & 0xff) << 16) | 0xff000000) | (c & 0xff00);
    }
    else
    {
        switch (colorCode)
        {
        case 2:  color = 0xff008000; break;
        case 4:  color = 0xff000080; break;
        case 5:  color = 0xfff000f0; break;
        case 6:  color = 0xff808080; break;
        case 7:  color = 0xffe0e0e0; break;
        case 10: color = 0xfff0f0f0; break;
        case 12: color = 0xffa0a0a0; break;
        case 13: color = 0xfff00000; break;
        case 14: color = 0xff00f000; break;
        case 15: color = 0xfff0f000; break;
        case 16: color = 0xff0000f0; break;
        case 18: color = 0xff00f0f0; break;
        case 20: color = 0xff000000; break;
        default: color = 0xff606060; break;
        }
    }

    strcpy(g_0x0063af34, text);  // 0x005c63c0

    v[2] = v[5];
    v[0] = v[3] + 1.0f;
    v[1] = v[4] + 1.0f;
    t3dDeferTextA(g_0x0063af34, fontId, v, 0xff000000, 0);   // 0x007f991c
    t3dDeferTextA(g_0x0063af34, fontId, v + 3, color, 0);   // 0x007f991c
}
