
// 0x0047ee7c EQ_Main_MouseMoveGm
#include "EQ_Main.h"
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int); // 0x005e32ac CopyRect

void EQ_Main::MouseMoveGm(short mouseX, short mouseY)   // 0x0047ee7c
{
    if (GmTeachableScrollDragging != 0) {
        int count = GmTeachableCount;
        if (count - 5 > 0) {
            int range = count - 5;
            short my = mouseY;
            if (my > 0x148) my = 0x148;
            if (my < 0x32) my = 0x32;
            int clamped = (int)my;
            int scroll = (clamped - 0x32) * range / 278;
            GmTeachableTop = (short)scroll;
            ScrollThumbRects[1][1] = clamped;
            clamped += 0xb;
            ScrollThumbRects[1][3] = clamped;
            int srcAddr = (int)ScreenRects[CurrentScreen][21];
            CopyRect(srcAddr, (int)ScrollThumbRects[1]); // 0x005e32ac
            NeedsRedraw = 1;
        }
    }
}
