// 0x0047e745 EQ_Main_MouseMove
// Twins: 0x0047e909 bbMouseMove (CopyRect idiom), 0x0047ee7c MouseMoveGm (divide block),
//        0x005c1f70 CGaugeWnd::CalcFillRect (FILD/FMUL/FIMUL/__ftol)
// FULL TYPED STRUCT: testing whether consistent typed member access enables VC6 alias
// analysis -> field-6 rematerialization (recompute) instead of CSE/keep-in-EDX.
#include "EQ_Main.h"
#include "EQMisc.h"   // g_ScreenMode
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int);     // 0x005e32ac CopyRect import (FF 15)
extern const float g_0x005e7958;   // 0x005e7958 .rdata 0.0033112583f (FMUL const, else path; const: the binary holds it in .rdata; defined in EQ_Main_data.cpp)
extern const float g_0x005e795c;   // 0x005e795c .rdata 0.004166667f (FMUL const, screen-mode-2 path; const; defined in EQ_Main_data.cpp)

void EQ_Main::MouseMove(short mouseX, short mouseY)   // 0x0047e745
{
    HandleMousePositionForUIElements(mouseX, mouseY); // 0x0047e450
    if (TrackScrollDragging != 0) {
        float fVal;
        if (g_ScreenMode == 2) {
            int trackTop = TrackWin.Y;
            TrackWin.Changed = 0;
            trackTop += 5;
            if (mouseY > trackTop + 0xf0) mouseY = trackTop + 0xf0;
            if (mouseY < trackTop) mouseY = trackTop;
            fVal = (float)(mouseY - trackTop);
            fVal *= g_0x005e795c;
            fVal *= TrackCount;
            TrackTopIndex = (int)fVal;
            ScrollThumbRects[3][1] = mouseY;
            ScrollThumbRects[3][3] = mouseY + 0xb;
            CopyRect((int)ScreenRects[CurrentScreen][108], (int)ScrollThumbRects[3]); // 0x005e32ac
            NeedsRedraw = 1;
        } else {
            if (mouseY > 0x14f) mouseY = 0x14f;
            if (mouseY < 0x21) mouseY = 0x21;
            fVal = (float)(mouseY - 0x21);
            fVal *= g_0x005e7958;
            fVal *= TrackCount;
            TrackTopIndex = (int)fVal;
            ScrollThumbRects[3][1] = mouseY;
            ScrollThumbRects[3][3] = mouseY + 0xb;
            CopyRect((int)ScreenRects[CurrentScreen][108], (int)ScrollThumbRects[3]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    }
    if (List0ScrollDragging != 0) {
        // The pinned read of SkillListCount below is on purpose (EQ_Main check 2, measured): as a plain read it is
        // merged with the re-read further down; through an int* local it loads straight into edx (sub edx, 6 instead of the
        // original's lea edx, [eax - 6]).
        int count = *(volatile int*)&SkillListCount;
        int range = count - 6;
        if (range > 0) {
        int adjustedY;
        int screenOffset;
        if (g_ScreenMode == 2) {
            int base = InventoryWin.Y;
            InventoryWin.Changed = 0;
            base += 0x14;
            if (mouseY > base + 0x15e) mouseY = base + 0x15e;
            if (mouseY < base + 0x21) mouseY = base + 0x21;
            adjustedY = mouseY;
            int sliderRange = 0x140;
            screenOffset = (SkillListCount - 6) * (adjustedY - 0x21);
            SkillListTop = (short)(screenOffset / sliderRange);
            ScrollThumbRects[0][1] = adjustedY;
            ScrollThumbRects[0][3] = adjustedY + 0xb;
            CopyRect((int)ScreenRects[CurrentScreen][42], (int)ScrollThumbRects[0]); // 0x005e32ac
            NeedsRedraw = 1;
        } else {
            if (mouseY > 0x1b5) mouseY = 0x1b5;
            if (mouseY < 0x35) mouseY = 0x35;
            adjustedY = mouseY;
            screenOffset = (adjustedY - 0x35) * range;
            SkillListTop = (short)(screenOffset / 0x180);
            ScrollThumbRects[0][1] = adjustedY;
            ScrollThumbRects[0][3] = adjustedY + 0xb;
            CopyRect((int)ScreenRects[CurrentScreen][42], (int)ScrollThumbRects[0]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    }
    }
}
