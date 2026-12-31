// COMPILE_FLAGS: /O1
#include "EQ_CharSelS.h"
// V1 - Apply 0x0044b668 discovery: __declspec(dllimport) for SetRect

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

#include "EQ_Overlay.h"


// 0x00497400 EQ_Requestor2::draw
#include "EQ_Requestor2.h"
void EQ_Requestor2::draw()   // 0x00497400
{
    int rect[4];
    int rect2[4];

    if (Active == 0)
        return;

    if ((unsigned int)EqGetTime() > (unsigned int)ExpireTime) {
        Deactivate();
        return;
    }

    SetRect(rect, 0x164, 0xa2, 0x22a, 0x117);
    SetRect(rect2, 0x87, 0x32, 0x280, 0x1e0);

    drawPartial(g_pCharSelS->OverlayHandle, (int)(rect), (int)(rect2), 1); // 0x0046a173

    if (PressedButton == 0) {
        SetRect(rect, 0x165, 0x117, 0x194, 0x129);
        drawPartial(g_pCharSelS->OverlayHandle, (int)(rect), (int)(YesRect), 1); // 0x0046a173
    }

    if (PressedButton == 1) {
        SetRect(rect, 0x195, 0x117, 0x1c4, 0x129);
        drawPartial(g_pCharSelS->OverlayHandle, (int)(rect), (int)(NoRect), 1); // 0x0046a173
    }

    DrawText(); // 0x00497503
}
