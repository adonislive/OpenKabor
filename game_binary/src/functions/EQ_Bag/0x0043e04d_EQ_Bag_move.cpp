#include "EQ_Container.h"
#include "EQ_Item.h"
// 0x0043e04d EQ_Bag_move
// Mac (__ZN6EQ_Bag4moveEii) and PPC (move__6EQ_BagFii) name it; ours was updateBagPosition. It moves the bag to (x, y),
// clamps it to the screen, asks for a redraw and moves its buttons with it. Callers: EQ_Bag::draw 0x0043e1b5 and
// EQ_Main::Activate 0x0048a91a.
// member fn, ECX=this (RET 8), callee-saved EBX/ESI/EDI

#include "EQ_Button.h"
extern "C" __declspec(dllimport) int __stdcall SetRect(void*, int, int, int, int);   // 0x005e32b0 SetRect IAT
extern "C" __declspec(dllimport) int __stdcall CopyRect(void*, void*);  // 0x005e32ac CopyRect IAT
extern int g_0x0063aeb4;
#include "EQ_Main.h"
extern "C" int g_0x0063aeb0;


#include "EQ_Bag.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Bag::move(int newX, int newY)   // 0x0043e04d
{
    int* lprc = DestRect;
    int oldPos[2];
    g_pEQMain->NeedsRedraw = 1;
    oldPos[0] = lprc[0];
    lprc[0] = newX;
    oldPos[1] = DestRect[1];
    DestRect[1] = newY;

    int clampX;
    if (g_ScreenMode == 2 || g_mouse_screen_res_x == 0x280) {
        clampX = g_mouse_screen_res_x - Width - 1;
        if (newX > clampX) lprc[0] = clampX;
        if (newY > g_mouse_screen_res_y - Height - 1)
            DestRect[1] = g_mouse_screen_res_y - Height - 1;
    } else {
        clampX = 0x27f - Width;
        if (newX > clampX) lprc[0] = clampX;
        if (newY > 0x1df - Height)
            DestRect[1] = 0x1df - Height;
    }

    if (lprc[0] < 0) lprc[0] = 0;
    if (DestRect[1] < 0) DestRect[1] = 0;

    int adjustedX = lprc[0];
    int top = DestRect[1];
    oldPos[1] = top - oldPos[1];
    int deltaX = adjustedX - oldPos[0];
    SetRect(lprc, adjustedX, top, // 0x005e32b0
                 Width + adjustedX,
                 Height + top);

    if (BagIndex != -1) {
        (&g_0x0063aeb0)[BagIndex * 2] = lprc[0];
        (&g_0x0063aeb4)[BagIndex * 2] = DestRect[1];
    }

    EQ_Button* childElement = Buttons;
    while (childElement) {
        childElement->Move(deltaX, oldPos[1]); // 0x0043fd1e
        short elementId = childElement->Id;
        if (elementId < (short)(unsigned char)Container->Capacity) {
            CopyRect((char*)SlotRects[elementId], (char*)childElement->Rect); // 0x005e32ac
        } else if (elementId == 10) {
            CopyRect((char*)DoneRect, (char*)childElement->Rect); // 0x005e32ac
        } else if (elementId == 0xb) {
            CopyRect((char*)CombineRect, (char*)childElement->Rect); // 0x005e32ac
        }
        childElement = childElement->Next;
    }
}
