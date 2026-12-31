// COMPILE_FLAGS: /O1
#include "EQ_Main10.h"
// V1 - Apply 0x0044b668 discovery: __declspec(dllimport) for SetRect

#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

// 0x004967a6 EQ_Requestor_draw
#include "EQ_Overlay.h"

#include "EQ_Requestor.h"
void EQ_Requestor::draw()   // 0x004967a6
{
    int rect[4];

    if (Active == 0)
        return;

    if ((unsigned int)EqGetTime() > (unsigned int)ExpireTime) {
        Deactivate(1);   // slot 4: clear the dialog with the expire answer
        return;
    }

    SetRect(rect, 0x1ba, 0, 0x280, 0x75);

    drawPartial(g_pMain10->OverlayHandle, (int)(rect), (int)(DestRect), 1); // 0x0046a173

    if (RequestType == 6) {
        if (PressedButton == 0) {
            SetRect(rect, 0x1eb, 0x138, 0x21a, 0x14a);
        } else {
            SetRect(rect, 0x1bb, 0x138, 0x1ea, 0x14a);
        }
        drawPartial(g_pMain10->OverlayHandle, (int)(rect), (int)(YesRect), 1); // 0x0046a173
    } else {
        if (PressedButton == 0) {
            SetRect(rect, 0x1bb, 0x75, 0x1ea, 0x87);
        } else {
            SetRect(rect, 0x21b, 0x75, 0x24a, 0x87);
        }
        drawPartial(g_pMain10->OverlayHandle, (int)(rect), (int)(YesRect), 1); // 0x0046a173

        if (PressedButton == 1) {
            SetRect(rect, 0x1eb, 0x75, 0x21a, 0x87);
        } else {
            SetRect(rect, 0x24b, 0x75, 0x27a, 0x87);
        }
        drawPartial(g_pMain10->OverlayHandle, (int)(rect), (int)(NoRect), 1); // 0x0046a173
    }

    DrawText(); // 0x004968ee
}
