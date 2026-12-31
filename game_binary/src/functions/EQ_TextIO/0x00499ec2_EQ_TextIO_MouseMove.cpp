extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
// 0x00499ec2 EQ_TextIO_MouseMove
#include "EQ_TextIO.h"
typedef struct tagRECT { long left; long top; long right; long bottom; } RECT;
typedef RECT* LPRECT;

#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode

extern "C" __declspec(dllimport) int __stdcall CopyRect(LPRECT dst, const RECT* src);  // 0x005e32ac CopyRect
extern int g_0x006256e8;   // uiWindowWidth
extern int g_0x007b9640;   // g_chatHistoryIndex



void EQ_TextIO::MouseMove(short x, short y)   // 0x00499ec2
{
    InitializeOverlayProperties_t* c;
    int res;

    if (g_ScreenMode == 2) {
        res = 4;
        if (g_mouse_screen_res_x == 0x320) { res = 2; goto have_res; }
        if (g_mouse_screen_res_x == 0x400) res = 3;
        else if (g_mouse_screen_res_x != 0x500) res = ((g_mouse_screen_res_x != 0x640) - 1 & res) + 1;
have_res:

        c = &g_pEQMain->ChatWin;
        c->Changed = 0;
        if (c->IsMoving != 0) {
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (c->Width + x > g_mouse_screen_res_x) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int w = c->Width;
                x = g_mouse_screen_res_x - w;
            }
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (c->Height + y > g_mouse_screen_res_y) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int h = c->Height;
                y = g_mouse_screen_res_y - h;
            }
            if (x < 4) x = 4;
            if (y < 6) y = 6;
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->X = x - 3;
            c->Y = y - 5;
            {
                InitializeOverlayProperties_t* e = &g_pEQMain->ChatWinLayout[res];
                e->Changed = 1;
                e->X = x - 3;
                e->Y = y - 5;
            }
            Deactivate();
            Activate();
            return;
        } else {
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (c->IsResizing == 0) goto LAB_tail;

            if (x >= g_mouse_screen_res_x - 5) x = g_mouse_screen_res_x - 5;
            if (y >= g_mouse_screen_res_y - 5) y = g_mouse_screen_res_y - 5;

            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (x < c->X + 100) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int lx = c->X;
                x = lx + 100;
            }
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (y < c->Y + 0x3c) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int ly = c->Y;
                y = ly + 0x3c;
            }
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (x > c->X + 0x2a8) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int lx2 = c->X;
                x = lx2 + 0x2a8;
            }
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            if (y > c->Y + 0x12c) {
                c = &g_pEQMain->ChatWin;
                c->Changed = 0;
                int ly2 = c->Y;
                y = ly2 + 0x12c;
            }

            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            int yTop = c->Y;
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            int xLeft = c->X;
            c = &g_pEQMain->ChatWin;
            c->Changed = 1;
            c->Width = (x - xLeft) + 4;
            c->Height = (y - yTop) + 4;

            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            int yTop2 = c->Y;
            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            int xLeft2 = c->X;
            {
                InitializeOverlayProperties_t* e = &g_pEQMain->ChatWinLayout[res];
                e[0].Changed = 1;
                e->Width = (x - xLeft2) + 4;
                e->Height = (y - yTop2) + 4;
            }

            c = &g_pEQMain->ChatWin;
            c->Changed = 0;
            g_0x006256e8 = c->Width - 0x28;
            if (g_0x006256e8 > 0x280) g_0x006256e8 = 0x280;
        }

        Deactivate();
        Activate();
        return;
    }

LAB_tail:
    {
        if (ThumbDragging != 0 && InputActive == 0) {
            if (y > ThumbMaxY) y = ThumbMaxY;
            if (y < ThumbMinY) y = ThumbMinY;
            int oldIdx = g_0x007b9640;
            ThumbRect[1] = (int)y;
            ThumbRect[3] = (int)ThumbHeight + (int)y;
            CopyRect((LPRECT)ThumbDestRect, (const RECT*)ThumbRect); // 0x005e32ac
            int sc = (int)g_ChatBufferLineCount;   // 0x007cd64e
            short d = ThumbTravel;
            g_0x007b9640 = (int)(short)(d - y + ThumbMinY) * sc / (int)ThumbTravel;
            if (g_0x007b9640 > sc - 1) g_0x007b9640 = sc - 1;
            if (g_0x007b9640 < 0) g_0x007b9640 = 0;
            if (g_0x007b9640 != oldIdx) {
                up_display(); // 0x0049b7c6
                draw(0); // 0x0049a6e7
            }
        }
    }
}
