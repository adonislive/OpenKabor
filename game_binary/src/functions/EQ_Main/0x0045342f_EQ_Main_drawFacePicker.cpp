#include "EQPlayer.h"
#include "EQ_PC.h"
#include "EQMisc.h"   // g_FontArial12, g_FontArial14
extern int g_0x0063d3ac; // FontArial12
extern int g_0x0063d3b0; // FontArial14
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0045342f EQ_Main_drawFacePicker  (EQ_Main_v member fn, ECX=this=ESI)
// EXPERIMENT: flag = (charInfo != 0) -- guard-proven 1, live range starts BEFORE stores -> hoist the ebx-def?

extern "C" int g_0x007957dc;
extern "C" int g_0x007959b0;

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

#include "EQ_TextO.h"
#include "EQ_Main.h"
extern char strings_EqploadBmp[];   // 0x005ffee4 (the block; uses below at offsets into it)
extern "C" char strings_NewAppearance[];   // 0x005fff44


struct ImgC {
};

void EQ_Main::drawFacePicker()   // 0x0045342f
{
    EQ_PC* charInfo = g_pCharInfo;
    int zero = 0;
    if (charInfo == (EQ_PC*)zero) return;
    EQPlayer* item = (charInfo)->SpawnInfo;
    if (item == (EQPlayer*)zero) return;
    if ((int)(item)->ActorInfo == zero) return;
    if (g_pSelf == (EQPlayer*)zero) return;
    if (((char)(charInfo)->Expansions & 4) == 0) {
        if ((char)g_pSelf->IsGameMaster == zero) return;
    }

    int one = 1;
    InitializeOverlayProperties_t* fd = &FacePickerWin;
    int* pd = &FacePickerWin.Changed;
    // pc: the two Changed stores through their own int* (EQ_Main check 2, measured): written as fd->Changed,
    // *pd or FacePickerWin.Changed = zero they measured other bytes (the four repeated stores are not all kept).
    int x = fd->X;
    int* pc = &fd->Changed; *pc = zero;
    int y = fd->Y;
    *pc = zero;
    FacePickerWin.Changed = zero;
    *pd = zero;

    g_pTextO->WriteTextHD(strings_NewAppearance + 16, x + 0x18, y + 0xa, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff54
    g_pTextO->WriteTextHD(strings_NewAppearance, x + 0x1f, y + 0x17, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff44

    int rect[4];
    SetRect(rect, x + 0xa, y + 0x28, x + 0x8c, y + 0x28);
    drawRectangle(rect); // 0x00485a97

    if ((char)FacePickerOptions & 1) {
        g_pTextO->WriteTextHD("Face", x + 0x3e, y + 0x2f, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff3c
        DrawArrowPair(0x1af, 0x1b0); // 0x00453856
    }

    if (g_pSelf->HasAttachedHair()) { // 0x0052049a
        if ((char)FacePickerOptions & 2) {
            g_pTextO->WriteTextHD(strings_EqploadBmp + 80, x + 0x41, y + 0x43, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff34
            DrawArrowPair(0x1b1, 0x1b2); // 0x00453856
        }
        if ((char)FacePickerOptions & 4) {
            g_pTextO->WriteTextHD(strings_EqploadBmp + 68, x + 0x34, y + 0x57, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff28
            DrawArrowPair(0x1b3, 0x1b4); // 0x00453856
        }
    }

    if ((char)FacePickerOptions & 8) {
        g_pTextO->WriteTextHD(strings_EqploadBmp + 56, x + 0x35, y + 0x6b, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff1c
        DrawArrowPair(0x1b5, 0x1b6); // 0x00453856
    }

    if (g_pSelf->HasAttachedBeard()) { // 0x00520436
        if ((char)FacePickerOptions & 0x10) {
            g_pTextO->WriteTextHD(strings_EqploadBmp + 48, x + 0x3c, y + 0x7f, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff14
            DrawArrowPair(0x1b7, 0x1b8); // 0x00453856
        }
        if ((char)FacePickerOptions & 0x20) {
            g_pTextO->WriteTextHD(strings_EqploadBmp + 36, x + 0x2f, y + 0x93, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff08
            DrawArrowPair(0x1b9, 0x1ba); // 0x00453856
        }
    }

    if ((short)g_pSelf->Race == RACE_BARBARIAN) {
        g_pTextO->WriteTextHD(strings_EqploadBmp + 28, x + 0x3e, y + 0xa7, 0xa, g_FontArial14, one); // 0x0063d3b0; 0x0049bf8c; 0x005fff00
        DrawArrowPair(0x1be, 0x1bf); // 0x00453856
    }

    int idx = CurrentScreen;
    if (PressedAction == 0x1bb)
        ((EQ_Image*)(((ImgC*)g_0x007957dc)))->draw((tagRECT*)(ScreenRects[idx][0x1bb]), one);
    else
        ((EQ_Image*)(((ImgC*)g_0x007959b0)))->draw((tagRECT*)(ScreenRects[idx][0x1bb]), one);

    int idx2 = CurrentScreen;
    if (PressedAction == 0x1bc)
        ((EQ_Image*)(((ImgC*)g_0x007957dc)))->draw((tagRECT*)(ScreenRects[idx2][0x1bc]), one);
    else
        ((EQ_Image*)(((ImgC*)g_0x007959b0)))->draw((tagRECT*)(ScreenRects[idx2][0x1bc]), one);

    int idx3 = CurrentScreen;
    if (PressedAction == 0x1bd)
        ((EQ_Image*)(((ImgC*)g_0x007957dc)))->draw((tagRECT*)(ScreenRects[idx3][0x1bd]), one);
    else
        ((EQ_Image*)(((ImgC*)g_0x007959b0)))->draw((tagRECT*)(ScreenRects[idx3][0x1bd]), one);

    int idx4 = CurrentScreen;
    int yv1 = ScreenRects[idx4][0x1bb][1] + 3;
    int xv1 = ScreenRects[idx4][0x1bb][0] + 7;
    g_pTextO->WriteTextHD(strings_EqploadBmp + 20, xv1, yv1, 0x14, g_FontArial12, one); // 0x0063d3ac; 0x0049bf8c; 0x005ffef8

    int idx5 = CurrentScreen;
    int yv2 = ScreenRects[idx5][0x1bc][1] + 3;
    int xv2 = ScreenRects[idx5][0x1bc][0] + 7;
    g_pTextO->WriteTextHD("Cancel", xv2, yv2, 0x14, g_FontArial12, one); // 0x0063d3ac; 0x0049bf8c; 0x005fcec4

    int idx6 = CurrentScreen;
    int yv3 = ScreenRects[idx6][0x1bd][1] + 3;
    int xv3 = ScreenRects[idx6][0x1bd][0] + 7;
    g_pTextO->WriteTextHD("Random", xv3, yv3, 0x14, g_FontArial12, one); // 0x0063d3ac; 0x0049bf8c; 0x005fd694
}
