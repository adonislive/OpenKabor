// 0x0047e338 EQ_Main_UpdateScrollbarPosition (sibling, 2 scrollbars, RET 8)
// Mac and PPC name it MoveSliderGm(short, short) (__ZN7EQ_Main12MoveSliderGmEss); it moves the GM trainer's teachable or
// known list's thumb. Kept on purpose, as its sibling 0x0047e235: renaming either splits their overload pair in EQ_Main.h;
// for 0x0047e235 that moved MainThread 0x005589d1's scope-table name (link_facts/scope_tables.txt:3) and read 0 of 4.
#include "EQ_Main.h"
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int);   // 0x005e32ac CopyRect import (FF 15)

void EQ_Main::UpdateScrollbarPosition(short unused, short which)   // 0x0047e338 (short, short: Mac's and PPC's MoveSliderGm; was int, short)
{
    if (which == 0) {
        int count = GmTeachableCount;
        if (count - 5 > 0) {
            int totalItems = count - 5;
            ScrollThumbRects[1][1] =
                (short)(GmTeachableTop * 0x116 / totalItems) + 0x32;
            if (ScrollThumbRects[1][1] > 0x148)
                ScrollThumbRects[1][1] = 0x148;
            if (ScrollThumbRects[1][1] < 0x32)
                ScrollThumbRects[1][1] = 0x32;
            ScrollThumbRects[1][3] = ScrollThumbRects[1][1] + 0xb;
            int dest = (int)ScreenRects[CurrentScreen][21];
            CopyRect(dest, (int)ScrollThumbRects[1]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    } else {
        int count = GmKnownCount;
        if (count - 5 > 0) {
            int totalItems = count - 5;
            ScrollThumbRects[2][1] =
                (short)(GmKnownTop * 0x116 / totalItems) + 0x9b;
            if (ScrollThumbRects[2][1] > 0x1b1)
                ScrollThumbRects[2][1] = 0x1b1;
            if (ScrollThumbRects[2][1] < 0x9b)
                ScrollThumbRects[2][1] = 0x9b;
            ScrollThumbRects[2][3] = ScrollThumbRects[2][1] + 0xb;
            int dest = (int)ScreenRects[CurrentScreen][22];
            CopyRect(dest, (int)ScrollThumbRects[2]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    }
}
