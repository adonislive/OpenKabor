
// 0x0046a4fe EQ_Overlay_TileRect
// PPC's name (TileRect__10EQ_OverlayFsP7tagRECT); Mac has none. Ours: CalculateOverlayElementRect. It sets the rect of
// tile idx in a grid of 40 x 40 tiles, 12 to a column. Caller: EQ_Main::DefineImages 0x00485ba1 (127 calls).
extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int); // 0x005e32b0 SetRect
#include "EQ_Overlay.h"
void EQ_Overlay::TileRect(short idx, int* rect) {   // 0x0046a4fe
    int i = (int)idx;
    short x = (short)((i / 12) * 0x28);
    short y = (short)((i % 12) * 0x28);
    SetRect(rect, (int)x, (int)y, (int)x + 0x28, (int)y + 0x28); // 0x005e32b0
}
