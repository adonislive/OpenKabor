
// 0x0047ef09 EQ_Main_MouseMoveMe
// Mac (__ZN7EQ_Main11MouseMoveMeEss) and PPC (MouseMoveMe__7EQ_MainFss) name it; ours was MouseMoveMe_ModelScrollPosition.
// It drags the GM screen's known-skills ("Me") scroll thumb, GmKnownTop, as MouseMoveGm 0x0047ee7c drags the teachable one.
// Caller: CEverQuest::MouseMove 0x005464b6.
#include "EQ_Main.h"
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int); // 0x005e32ac CopyRect

void EQ_Main::MouseMoveMe(short mouseX, short mouseY)   // 0x0047ef09
{
    if (GmKnownScrollDragging != 0) {
        int count = GmKnownCount;
        if (count - 5 > 0) {
            int range = count - 5;
            short my = mouseY;
            if (my > 0x1b1) my = 0x1b1;
            if (my < 0x9b) my = 0x9b;
            int clamped = (int)my;
            int scroll = (clamped - 0x9b) * range / 278;
            GmKnownTop = (short)scroll;
            ScrollThumbRects[2][1] = clamped;
            clamped += 0xb;
            ScrollThumbRects[2][3] = clamped;
            int srcAddr = (int)ScreenRects[CurrentScreen][22];
            CopyRect(srcAddr, (int)ScrollThumbRects[2]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    }
}
