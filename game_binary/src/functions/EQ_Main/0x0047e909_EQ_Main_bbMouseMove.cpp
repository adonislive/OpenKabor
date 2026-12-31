// 0x0047e909 EQ_Main_bbMouseMove
#include "EQ_Main.h"
extern "C" __declspec(dllimport) void __stdcall CopyRect(int, int);     // 0x005e32ac CopyRect import (FF 15)
#include "EQBBoard.h"   // g_pBBoardList
extern "C" EQBBoard* g_0x007f94b0;            // pintEQBoard

void EQ_Main::bbMouseMove(short mouseX, short mouseY)   // 0x0047e909
{
    if (List0ScrollDragging != 0 && BoardRequestPending == 0) {
        if (mouseY > 0x16d) mouseY = 0x16d;
        if (mouseY < 0x51) mouseY = 0x51;

        short totalEntries = BoardEntryCount;
        if (totalEntries <= 1) {
            BoardTopIndex = 0;
        } else {
            short selectedIndex = (short)(((mouseY - 0x51) * (totalEntries - 1)) / 0x11c);
            BoardTopIndex = selectedIndex;
            if (selectedIndex < 0)
                BoardTopIndex = 0;
            if ((int)BoardTopIndex > totalEntries - 1)
                BoardTopIndex = totalEntries - 1;
        }

        BoardSelectedIndex = 0;
        EQBBoard* currentBoardEntry = g_pBBoardList;   // 0x007f94b0
        if (BoardTopIndex > 0) {
            int remainingEntries = (int)BoardTopIndex;
            do {
                currentBoardEntry = currentBoardEntry->next;
                remainingEntries--;
            } while (remainingEntries != 0);
        }

        int* displayEntryPtr = BoardEntries;
        int count = 0x14;
        do {
            *displayEntryPtr = 0;
            if (currentBoardEntry != 0) {
                *displayEntryPtr = (int)currentBoardEntry;
                currentBoardEntry = currentBoardEntry->next;
            }
            displayEntryPtr++;
            count--;
        } while (count != 0);

        int clamped = (int)mouseY;
        ScrollThumbRects[0][1] = clamped;
        clamped += 0xb;
        ScrollThumbRects[0][3] = clamped;
        int dest = (int)ScreenRects[CurrentScreen][6];
        CopyRect(dest, (int)ScrollThumbRects[0]); // 0x005e32ac
        NeedsRedraw = 1;
    }
}
