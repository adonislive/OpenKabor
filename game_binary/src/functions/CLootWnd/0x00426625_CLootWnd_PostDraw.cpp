#include "CLootWnd.h"
#include "CXWndManager.h"
#include "CXWnd.h"
#include "CXPoint.h"
#include "CInvSlotWnd.h"
#include "CInvSlot.h"
// 0x00426625 CLootWnd_PostDraw
// Same routine as solved twins 0x004270dc CMerchantWnd::PostDraw and
// 0x00407615 CBazaarWnd::PostDraw (byte-exact, 227B family).
// Differences here: array offset 0x234, loop count 0x1e (30).



// (local struct CXRect: now CXRect.h)



#pragma optimize("y", off)
int CLootWnd::PostDraw()   // 0x00426625
{
    int rectBottom;
    int rect2[4];
    int rectMid[4];
    int rect1[4];
    int lastXPosition;
    char hasValidScreenRect;
    CInvSlotWnd** currentWndPtr;
    CXWnd* windowPtr;
    CXRect* windowScreenRect;
    int visible;
    CXRect* screenRect;
    int tooltipYPos;
    int keyboardFlags;
    int leftX;
    int topY;
    int rightX;
    int drawX;
    int zero;

    zero = 0;
    keyboardFlags = (unsigned char)(g_pCXWndManager->GetKeyboardFlags() >> 2); // 0x00809db4; 0x0059e6f0
    if ((keyboardFlags & 1) && IsMouseOver != zero)
    {
        lastXPosition = -1;
        currentWndPtr = LootSlot;
        rectBottom = 0;
        rect1[2] = zero;
        rect1[3] = zero;
        rectMid[1] = zero;
        hasValidScreenRect = (char)zero;
        if ((int)*currentWndPtr != zero)
        {
            windowPtr = (*currentWndPtr)->ParentWnd;
            if (windowPtr != 0)
            {
                windowScreenRect = (windowPtr->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)rect1); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                rectMid[1] = windowScreenRect->top;
                rectBottom = windowScreenRect->bottom;
                hasValidScreenRect = 1;
            }
        }
        rect1[3] = 0x1e;
        do
        {
            if ((int)*currentWndPtr != zero
                && (visible = (*currentWndPtr)->IsReallyVisible(), (char)visible != 0) // 0x00573c30
                && (int)(*currentWndPtr)->InvSlot->Item != zero)
            {
                screenRect = ((*currentWndPtr)->*(CXRect* (CXWnd::*)(CXRect*) const)&CXWnd::GetScreenRect)((CXRect*)rect2); // 0x005751c0; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
                leftX = screenRect->left;
                topY = screenRect->top;
                rightX = screenRect->right;
                if (lastXPosition == -1)
                    lastXPosition = leftX;
                if (leftX == lastXPosition)
                {
                    drawX = rightX + -5;
                    tooltipYPos = topY + 2;
                }
                else
                {
                    drawX = rightX + -5;
                    tooltipYPos = topY + 0x16;
                }
                if (hasValidScreenRect == zero
                    || (tooltipYPos <= rectBottom - 0xf && tooltipYPos >= rectMid[1]))
                {
                    (*currentWndPtr)->DrawTooltipAtPoint(CXPoint(drawX, tooltipYPos)); // 0x00574800
                }
            }
            currentWndPtr = currentWndPtr + 1;
            rect1[3] = rect1[3] - 1;
        } while (rect1[3] != 0);
    }
    return 0;
}
#pragma optimize("", on)
