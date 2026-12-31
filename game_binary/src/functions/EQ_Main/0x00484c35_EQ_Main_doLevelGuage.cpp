#include "EQ_Main3.h"
#include "EQ_Main10.h"
#include "EQ_Main7.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00484c35 EQ_Main_doLevelGuage
// Mac (__ZN7EQ_Main12doLevelGuageEm) and PPC (doLevelGuage__7EQ_MainFUl) name it, spelled Guage; ours was DrawExperienceBar.
// It draws the experience gauge: draw 0x00454aa1 passes it Experience. Its sibling is doAltLevelGuage 0x00484a3c.

extern "C" __declspec(dllimport) int __stdcall SetRect(void* rect, int left, int top, int right, int bottom);


#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode
struct ExpBarImage {
    int field_0;
    int rectLeft;
    int rectTop;
    int rectRight;
    int rectBottom;
};
extern "C" ExpBarImage* g_0x00795584;
extern "C" ExpBarImage* g_0x00795778;

void EQ_Main::doLevelGuage(unsigned int experiencePoints)   // 0x00484c35
{
    int barRect[4];

    if (CurrentScreen == 6) {
        SetRect(barRect, 0x223, 0x60, 0x264, 0x65);
        ((EQ_Image*)(g_0x00795778))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, 0x222, 0x60, 0x264, 0x65);
        g_0x00795584->field_0 = g_pMain7->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0x222, 0x60, experiencePoints / 5 + 0x223, 0x65);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, 0x223, 0x62, 0x264, 0x65);
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0xd2, 0x124, experiencePoints % 0x42 + 0xd2, 0x125);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
    } else if (g_ScreenMode == 2) {
        InitializeOverlayProperties_t* sub = &InventoryWin;
        sub->Changed = 0;
        int xb = InventoryWin.X + 0xf4;
        sub->Changed = 0;
        int yb = sub->Y + 0x14;
        SetRect(barRect, xb + 0x14, yb + 0x69, xb + 0x37, yb + 0x6e);
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0x91, 0x145, 0xd2, 0x14a);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, xb + 0x14, yb + 0x69, xb + 0x37, yb + 0x6e);
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0x91, 0x14c, experiencePoints / 5 + 0x91, 0x151);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, xb + 0x15, yb + 0x6b, xb + 0x37, yb + 0x6b);
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0xd2, 0x124, experiencePoints % 0x42 + 0xd2, 0x125);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
    } else {
        SetRect(barRect, 0x1b, 0xc3, 0x5c, 200);
        ((EQ_Image*)(g_0x00795778))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, 0x1a, 0xc3, 0x5c, 200);
        g_0x00795584->field_0 = g_pMain3->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0x102, 0xa2, experiencePoints / 5 + 0x103, 0xa7);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
        SetRect(barRect, 0x1b, 0xc5, 0x5d, 200);
        g_0x00795584->field_0 = g_pMain10->OverlayHandle;
        SetRect(&g_0x00795584->rectLeft, 0xd2, 0x124, experiencePoints % 0x42 + 0xd2, 0x125);
        ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(barRect), 1);
    }
}
