// COMPILE_FLAGS: /O1
// V2 - Fix field_4 to int
// Also try moving PreviousGameState = -1 later to fix scheduling

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

#include "EQ_Overlay.h"

#include "EQ_Columns.h"


// 0x004cb823 EQ_Columns_EQ_Columns
EQ_Columns::EQ_Columns()   // the compiler stores the vtable ??_7EQ_Columns (0x005e8c58) itself -- the hand-written store is gone
{
    ReadHighScores(); // 0x004ccc8f

    PreviousGameState = -1;

    GemTypes[0] = 0x801;
    GemTypes[1] = 0x806;
    GemTypes[2] = 0x849;
    GemTypes[3] = 0x803;
    GemTypes[4] = 0x80b;
    GemTypes[5] = 0x843;
    GemTypes[6] = 0x7e2;
    GemTypes[7] = 0x824;
    GemTypes[8] = 0x7e6;
    GemTypes[9] = 0x7e3;
    GemTypes[10] = 0x7e8;
    GemTypes[11] = 0x82a;

    CellWidth = 0x28;
    CellHeight = 0x28;

    Active = 0;
    ShowBorders = 1;
    Buttons = 0;
    NeedsFullRedraw = 0;
    ResourceFile[0] = 0;
    BitmapFile[0] = 0;
    IgnoreBounds = 0;
    Unknown08C = 0;
    OwnsHandle = 0;
    OverlayHandle = 0;

    SetRect(ButtonRects[0], 0x7d, 0xa, 0x217, 0x203);
    AddButton(0, ButtonRects[0], -1, -1, 0, 0); // 0x0046a401
    SetRect(ButtonRects[2], ButtonRects[0][2], ButtonRects[0][1], ButtonRects[0][2] + 0x38, ButtonRects[0][1] + 0x18);
    AddButton(2, ButtonRects[2], -1, -1, 0, 0); // 0x0046a401
    SetRect(ButtonRects[1], ButtonRects[0][2], ButtonRects[0][3] - 0x18, ButtonRects[0][2] + 0x38, ButtonRects[0][3]);
    AddButton(1, ButtonRects[1], -1, -1, 0, 0); // 0x0046a401
    SetRect(SourceRect, 0, 0, 0x280, 0x1e0);
    SetRect(DestRect, ButtonRects[0][0], ButtonRects[0][1], ButtonRects[1][2], ButtonRects[1][3]);

    GameState = 0;
    Restart(); // 0x004cba14
    GameState = 0;
}
