#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int); // 0x005e32ac CopyRect

// 0x0047e235 EQ_Main_UpdateScrollbarPosition
// Mac and PPC name it MoveSlider(short) (__ZN7EQ_Main10MoveSliderEs); it moves the skill list's scroll thumb to SkillListTop.
// Kept on purpose: the rename splits its overload pair with UpdateScrollbarPosition 0x0047e338 in EQ_Main.h, which moved
// MainThread 0x005589d1's scope table from $T5879 to $T5878 (link_facts/scope_tables.txt:3) and read 0 of 4 (three builds);
// that line stays as it is.
void EQ_Main::UpdateScrollbarPosition(short idx)   // 0x0047e235 (short: Mac's and PPC's MoveSlider; was int)
{
    if (g_ScreenMode == 2) {
        InventoryWin.Changed = 0;
        // The two pinned reads below are on purpose (EQ_Main check 2, measured): as plain reads of SkillListCount /
        // InventoryWin.Y both loads move above the Changed store; through int* locals they keep the order but SkillListCount
        // loads straight into edi (sub edi, 6 instead of the original's lea edi, [eax - 6]).
        int count = *(volatile int*)&SkillListCount;
        int baseX = *(volatile int*)&InventoryWin.Y;
        int totalItems = count - 6;
        baseX += 0x14;
        if (totalItems > 0) {
            ScrollThumbRects[0][1] =
                (short)(SkillListTop * 0x140 / totalItems) + baseX + 0x21;
            if (ScrollThumbRects[0][1] > baseX + 0x15e)
                ScrollThumbRects[0][1] = baseX + 0x15e;
            if (ScrollThumbRects[0][1] < baseX + 0x21)
                ScrollThumbRects[0][1] = baseX + 0x21;
        } else {
            return;
        }
    } else {
        int count = SkillListCount;
        if (count - 6 > 0) {
            int totalItems = count - 6;
            ScrollThumbRects[0][1] =
                (short)(SkillListTop * 0x180 / totalItems) + 0x35;
            if (ScrollThumbRects[0][1] > 0x1b5)
                ScrollThumbRects[0][1] = 0x1b5;
            if (ScrollThumbRects[0][1] < 0x35)
                ScrollThumbRects[0][1] = 0x35;
        } else {
            return;
        }
    }
    ScrollThumbRects[0][3] = ScrollThumbRects[0][1] + 0xb;
    int dest = (int)ScreenRects[CurrentScreen][42];
    CopyRect(dest, (int)ScrollThumbRects[0]); // 0x005e32ac
    NeedsRedraw = 1;
}
