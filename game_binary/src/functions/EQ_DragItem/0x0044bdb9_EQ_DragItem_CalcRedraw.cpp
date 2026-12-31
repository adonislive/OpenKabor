#include "EQ_Bag.h"
#include "CDisplay.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
// 0x0044bdb9 EQ_DragItem_CalcRedraw

struct RECT { int left; int top; int right; int bottom; };
struct POINT { int x; int y; };


extern "C" __declspec(dllimport) int __stdcall CopyRect(void* dst, void* src);  // 0x005e32ac CopyRect
extern "C" __declspec(dllimport) int __stdcall SetRect(void* lprc, int l, int t, int r, int b);  // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall PtInRect(RECT* lprc, POINT pt);  // 0x005e32a8 PtInRect
extern int g_0x007989dc;   // g_trackingFlags
extern int g_0x008092e8;   // MouseX
extern int g_0x008092ec;   // MouseY

#include "EQ_Main.h"
extern "C" int g_0x007989d4;   // _currentTime

#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQ_Container.h"



#include "EQ_DragItem.h"
void EQ_DragItem::CalcRedraw()   // 0x0044bdb9
{
    POINT pt;
    short screen = 0;
    if (g_pEQMain != 0)
        screen = (short)g_pEQMain->CurrentScreen;

    CopyRect(PreviousRect, LastRect); // 0x005e32ac
    CopyRect(LastRect, DestRect); // 0x005e32ac

    int x = mouse_client_x_dinput_accum;   // 0x008092e8
    int y = mouse_client_y_dinput_accum;   // 0x008092ec

    if (g_pEQMain != 0 && g_pEQMain->CursorObject <= 1
        && g_pDisplay->CursorHasItem== 1
        && g_pCharInfo->Inventory[0] == 0) {
        g_pDisplay->CursorHasItem= 0;
    }

    if (g_pDisplay->CursorHasItem== 0) {
        g_pDisplay->CursorMoneyType= 0;
        EQ_PC* ci = g_pCharInfo;
        if (ci->CursorPlatinum > 0)      g_pDisplay->CursorMoneyType= 1;
        else if (ci->CursorGold > 0) g_pDisplay->CursorMoneyType= 2;
        else if (ci->CursorSilver > 0) g_pDisplay->CursorMoneyType= 3;
        else if (ci->CursorCopper > 0) g_pDisplay->CursorMoneyType= 4;
    }

    if (g_0x007989dc == 0) {
        if ((unsigned)(EqGetTime() - g_0x007989d4) > 2000) {
            g_0x007989d4 = EqGetTime();
            g_0x007989dc = g_0x007989dc + 1;
        }
    }

    if (g_0x007989dc >= 4) {
        if (g_pEQMain != 0) {
            for (int n = 0; n < 600; n++)
                g_pEQMain->RectUnderCursor[screen][n] = 0;
        }
    } else {
        if (g_pDisplay->CursorHasItem!= 0 || g_pDisplay->CursorMoneyType!= 0)
            g_pDisplay->CursorHasHotButton= 0;

        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (g_ScreenMode == 2) {
            int mx = g_mouse_screen_res_x - 12;
            if (x > mx) x = mx;
            int maxY = g_mouse_screen_res_y - 21;
            if (y > maxY) y = maxY;
        } else {
            if (x > 628) x = 628;
            int maxY = 459;
            if (y > maxY) y = maxY;
        }
        int bottom = y + 0x15;
        int right = x + 0x0C;
        SetRect(DestRect, x, y, right, bottom); // 0x005e32b0
        SetRect(CursorRect, x, y, right, bottom); // 0x005e32b0

        int w = 0x29;
        int h = 0x29;
        if (g_pDisplay->CursorHasItem== 1) {
            if (g_pEQMain != 0 && g_pEQMain->CursorObject <= 1) {
                EQ_Item* itemPtr = g_pCharInfo->Inventory[0];
                if (itemPtr->Type == 1) {
                    if (((EQ_Container*)itemPtr)->IsOpen() != 0 /* IsOpen 0x004cd7dd */
                        && (g_pBag1->IsMoving != 0 || g_pBag2->IsMoving != 0)) {
                        w = 0x104;
                        h = 0x96;
                        g_pBag1->NeedsRedraw = 1;
                        g_pBag2->NeedsRedraw = 1;
                    }
                } else {
                    if (IsStackable((EQ_Item*)(int)itemPtr) != 0) {   // 0x004f0bd4
                        w = 0x33;
                        h = 0x33;
                    }
                }
            }
        } else if (g_pDisplay->CursorHasHotButton!= 0) {
            w = 0x32;
            h = 0x32;
        }

        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (g_ScreenMode == 2) {
            int mx = g_mouse_screen_res_x - w;
            if (x > mx) x = mx;
            int my = g_mouse_screen_res_y - h;
            if (y > my) y = my;
        } else {
            int mx = 0x280 - w;
            if (x > mx) x = mx;
            int my = 0x1e0 - h;
            if (y > my) y = my;
        }
        SetRect(DestRect, x, y, x + w, y + h); // 0x005e32b0

        if (g_ScreenMode != 2 && g_pEQMain != 0) {
            // no carrier
            int j = screen * 600;   // the flat [screen][slot] index; RectUnderCursor[0][j] on purpose: RectUnderCursor[screen][i] without j gives 0 of 4 (measured)
            for (int i = 0; i < 600; i++, j++) {

                g_pEQMain->RectUnderCursor[0][j] = 0;
                if (g_pEQMain->ScreenRects[screen][i][1] != -1) {
                    RECT* prc94 = (RECT*)LastRect;   // on purpose: the midpoints below reach PreviousRect through LastRect / DestRect,
                    int* pi24 = DestRect;            // as the original orders those two adds' loads (PreviousRect[0] + PreviousRect[2] loads them the other way round)
                    RECT* lprc = &prc94[1];          // = PreviousRect
                    pt.x = PreviousRect[0];
                    pt.y = PreviousRect[1];
                    if (PtInRect((RECT*)g_pEQMain->ScreenRects[screen][i], pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = PreviousRect[2];
                    pt.y = PreviousRect[1];
                    if (PtInRect((RECT*)g_pEQMain->ScreenRects[screen][i], pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = lprc->left;
                    pt.y = PreviousRect[3];
                    if (PtInRect((RECT*)g_pEQMain->ScreenRects[screen][i], pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = PreviousRect[2];
                    pt.y = PreviousRect[3];
                    if (PtInRect((RECT*)g_pEQMain->ScreenRects[screen][i], pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = (prc94[1].left + PreviousRect[2]) / 2;   // prc94[1].left = PreviousRect[0]
                    pt.y = (pi24[33] + PreviousRect[3]) / 2;   // pi24[33] = PreviousRect[1] (DestRect + 0x84)
                    if (PtInRect((RECT*)g_pEQMain->ScreenRects[screen][i], pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = g_pEQMain->ScreenRects[screen][i][0];
                    pt.y = g_pEQMain->ScreenRects[screen][i][1];
                    if (PtInRect(lprc, pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = g_pEQMain->ScreenRects[screen][i][2];
                    pt.y = g_pEQMain->ScreenRects[screen][i][1];
                    if (PtInRect(lprc, pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = g_pEQMain->ScreenRects[screen][i][0];
                    pt.y = g_pEQMain->ScreenRects[screen][i][3];
                    if (PtInRect(lprc, pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = g_pEQMain->ScreenRects[screen][i][2];
                    pt.y = g_pEQMain->ScreenRects[screen][i][3];
                    if (PtInRect(lprc, pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;

                    pt.x = (g_pEQMain->ScreenRects[screen][i][2] + g_pEQMain->ScreenRects[screen][i][0]) / 2;
                    pt.y = (g_pEQMain->ScreenRects[screen][i][1] + g_pEQMain->ScreenRects[screen][i][3]) / 2;
                    if (PtInRect(lprc, pt)) // 0x005e32a8
                        g_pEQMain->RectUnderCursor[0][j] = 1;
                }
            }
        }
    }
}
