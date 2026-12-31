extern int* g_0x00797420; // CDisplay rect global
// 0x004cbb8b EQ_Columns_Activate
// Mac (__ZN10EQ_Columns8ActivateEv) and PPC name it, the EQ_Overlay slot-1 override; the file and labels had our old
// InitializeOverlayLayout.
// Twin: 0x004cb823 EQ_Columns_EQ_Columns (same class, same struct, same SetRect arithmetic)

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);  // cached in EDI

#include "EQ_Overlay.h"
#include "EQ_Button.h"


// 0x004cbb8b EQ_Columns_Activate
#include "EQ_Columns.h"
// 0x004cbb8b
void EQ_Columns::Activate()   // 0x004cbb8b (EQ_Overlay slot 1, Mac EQ_Columns::Activate)
{
    Active = 1;

    GemTypes[0] = 0x801;
    GemTypes[1] = 0x806;
    GemTypes[2] = 0x849;
    GemTypes[3] = 0x803;
    GemTypes[4] = 0x80b;
    GemTypes[5] = 0x7e6;
    GemTypes[6] = 0x7e2;
    GemTypes[7] = 0x824;
    GemTypes[8] = 0x843;
    GemTypes[9] = 0x7e3;
    GemTypes[10] = 0x7e8;
    GemTypes[11] = 0x82a;

    if (g_0x00797420) {
        CellWidth = g_0x00797420[3] - g_0x00797420[1];
        CellHeight = g_0x00797420[4] - g_0x00797420[2];

        EQ_Button* elem = GetButton(0); // 0x0046a19a
        if (elem) {
            SetRect(ButtonRects[0], 0x7d, 0xa, CellWidth * 10 + 0x87, CellHeight * 0xc + 0x23);
            elem->SetRect_EQ(ButtonRects[0]); // 0x0043fd33
        }

        elem = GetButton(2); // 0x0046a19a
        if (elem) {
            SetRect(ButtonRects[2], ButtonRects[0][2], ButtonRects[0][1], ButtonRects[0][2] + 0x38, ButtonRects[0][1] + 0x18);
            elem->SetRect_EQ(ButtonRects[2]); // 0x0043fd33
        }

        elem = GetButton(1); // 0x0046a19a
        if (elem) {
            SetRect(ButtonRects[1], ButtonRects[0][2], ButtonRects[0][3] - 0x18, ButtonRects[0][2] + 0x38, ButtonRects[0][3]);
            elem->SetRect_EQ(ButtonRects[1]); // 0x0043fd33
        }

        SetRect(DestRect, ButtonRects[0][0], ButtonRects[0][1], ButtonRects[1][2], ButtonRects[1][3]);
    } else {
        CellWidth = 0x28;
        CellHeight = 0x28;
    }
}
