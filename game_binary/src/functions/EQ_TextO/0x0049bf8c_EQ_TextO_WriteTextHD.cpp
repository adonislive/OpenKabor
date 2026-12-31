extern const float g_0x005e7814;   // 0x005e7814 .rdata 80.0f (const; shared with 0x0049c251, 0x0049c2ed; defined once, after its last caller)
extern int g_0x007986ac; // g_screenResolutionMode
// 0x0049bf8c EQ_TextO_WriteTextHD
// Hybrid: plain float[3] (prologue schedules) + volatile-read in adds (forces memory reload, kills keep)

extern "C" unsigned char g_0x008092d8;   // is_new_ui


#include "EQ_TextO.h"


#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
#include "EQGfx_Dx8.h"   // _imp__t3dDeferTextA
void EQ_TextO::WriteTextHD(char* textStr, int xPos, int yPos, short colorCode, int fontId, int unused)   // 0x0049bf8c
{
    unsigned int finalColor;
    float pos[3];

    pos[0] = (float)xPos;
    pos[1] = (float)yPos;
    pos[2] = 0.0f;
    if (g_bNewUI == 0 && (g_ScreenMode == 1 || g_ScreenMode == 5 || g_ScreenMode == 6)) {
        if (g_0x007986ac == 1) { pos[0] = *(volatile float*)&pos[0] + g_0x005e7814; pos[1] = *(volatile float*)&pos[1] + 60.0f; }   // 0x005e7810
        if (g_0x007986ac == 2) { pos[0] = *(volatile float*)&pos[0] + 192.0f; pos[1] = *(volatile float*)&pos[1] + 144.0f; }   // 0x005e7804, 0x005e7808
        if (g_0x007986ac == 3) { pos[0] = *(volatile float*)&pos[0] + 320.0f; pos[1] = *(volatile float*)&pos[1] + 272.0f; }   // 0x005e77fc, 0x005e7800
        if (g_0x007986ac == 4) { pos[0] = *(volatile float*)&pos[0] + 480.0f; pos[1] = *(volatile float*)&pos[1] + 360.0f; }   // 0x005e77f4, 0x005e77f8
    }
    if (0xff < colorCode) {
        int c = CDisplay::GetUserDefinedColor(colorCode - 0x100); // 0x004aa2c1
        if (g_ScreenMode == 2 && c == 0) {
            c = 0xf0f0f0;
        }
        finalColor = (c & 0xff00) | ((c >> 0x10) & 0xff) | ((c | 0xffffff00) << 0x10);
    }
    else {
        switch (colorCode) {
        case 0:  finalColor = 0xff000000; break;
        case 2:  finalColor = 0xff008000; break;
        case 4:  finalColor = 0xff000080; break;
        case 5:  finalColor = 0xfff000f0; break;
        case 6:  finalColor = 0xff808080; break;
        case 7:  finalColor = 0xffe0e0e0; break;
        case 10: finalColor = 0xfff0f0f0; break;
        case 12: finalColor = 0xffa0a0a0; break;
        case 13: finalColor = 0xfff00000; break;
        case 14: finalColor = 0xff00f000; break;
        case 15: finalColor = 0xfff0f000; break;
        case 16: finalColor = 0xff0000f0; break;
        case 18: finalColor = 0xff00f0f0; break;
        case 20: finalColor = 0xff000000; break;
        default: finalColor = 0xff606060; break;
        }
    }
    _imp__t3dDeferTextA(textStr, fontId, pos, finalColor, 0);  // 0x007f991c
}
