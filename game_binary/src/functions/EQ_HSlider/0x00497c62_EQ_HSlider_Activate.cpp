#include "CDisplay.h"
#include "EQ_Button.h"
#include "EQ_PC.h"
extern "C" __declspec(dllimport) int __stdcall SetRect(int* lprc, int l, int t, int r, int b);  // 0x005e32b0 SetRect
extern "C" __declspec(dllimport) int __stdcall CopyRect(int* dst, const int* src);              // 0x005e32ac CopyRect
extern int g_0x00799738;   // SHIFTisPressed
extern int g_0x0079973c;   // CTRLisPressed
extern "C" int g_0x007d0254;  // g_actionInProgress
extern int g_0x008092e8;   // MouseX
extern int g_0x008092ec;   // MouseY

#include "EQ_Main.h"



#include "EQ_HSlider.h"
#include "EQ_HSlider2.h"
#include "EQMisc.h"   // g_WaitingForServerAck

// 0x00497c62 EQ_HSlider::Activate: opens the splitter at the mouse on a coin count
void EQ_HSlider::Activate(int* coins, unsigned char coinType, int containerId)   // 0x00497c62 (unsigned char: Mac, PPC; was char)
{
    if ((g_pEQMain == 0 || g_WaitingForServerAck == 0)
        && g_pDisplay->CursorMoneyType == 0
        && g_pDisplay->CursorHasHotButton == 0
        && g_pCharInfo->Inventory[0] == 0
        && g_pDisplay->CursorHasItem == 0
        && g_pHSlider2->Active == 0) {

        CoinContainerId = containerId;
        Cancelled = 0;
        CoinSource = coins;
        CoinType = coinType;
        Amount = 0;
        int amount = *coins;
        Active = 1;
        Amount = amount;

        int xLeft = mouse_client_x_dinput_accum;   // 0x008092e8
        int yTop = mouse_client_y_dinput_accum;   // 0x008092ec
        if (0x200 < mouse_client_x_dinput_accum) xLeft = 0x200;   // 0x008092e8
        if (xLeft < 0) xLeft = 0;
        if (0x1a0 < mouse_client_y_dinput_accum) yTop = 0x1a0;   // 0x008092ec
        if (yTop < 0) yTop = 0;

        int deltaX = xLeft - DestRect[0];
        int deltaY = yTop - DestRect[1];
        SetRect(DestRect, xLeft, yTop, xLeft + 0x80, yTop + 0x40); // 0x005e32b0

        for (EQ_Button* e = Buttons; e != 0; e = e->Next) {
            e->Move(deltaX, deltaY); // 0x0043fd1e
            CopyRect(ButtonRects[e->Id], e->Rect); // 0x005e32ac
        }

        int* lprc = ThumbRect;
        SetRect(lprc, ButtonRects[4][2], lprc[1], ButtonRects[4][2] + 10, lprc[3]); // 0x005e32b0
        ThumbRect[0] = ButtonRects[3][0] - 10;
        ThumbRect[2] = ThumbRect[0] + 10;
        CopyRect(ButtonRects[4], ThumbRect); // 0x005e32ac

        if (g_0x0079973c != 0) {
            Amount = 1;
            ProcessButton(0, 1);
        } else {
            if (g_0x00799738 == 0)
                return;
            Amount = *CoinSource;
            ProcessButton(0, 1);
        }
    }
}
