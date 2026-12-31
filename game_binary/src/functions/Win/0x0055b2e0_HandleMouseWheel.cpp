extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
#include "CXWndManager.h"
#include "EQMisc.h"   // g_ChatBufferLineCount

// 0x0055b2e0 HandleMouseWheel

#include "EQ_TextIO.h"
extern "C" __declspec(dllimport) void __stdcall CopyRect(int*, int*);   // 0x005e32ac CopyRect
extern int g_0x007b9640; // g_chatHistoryIndex


void __cdecl HandleMouseWheel(int wheelDelta)   // 0x0055b2e0
{
    CXWndManager* mgr = g_pCXWndManager;   // 0x00809db4
    if (mgr) {
        mgr->HandleWheelMove(wheelDelta); // 0x0059f1c0
    } else {
        int clamped = g_0x007b9640;
        int original = clamped;
        if (wheelDelta < 0)
            clamped += wheelDelta / 0x78;
        else
            clamped += wheelDelta / 0x78;
        g_0x007b9640 = clamped;
        if (clamped > (int)g_ChatBufferLineCount - 1)   // 0x007cd64e
            clamped = (int)g_ChatBufferLineCount - 1;   // 0x007cd64e
        else if (clamped < 0)
            clamped = 0;
        else
            goto changed_check;
        g_0x007b9640 = clamped;
changed_check:
        if (clamped != original && g_pTextIO != 0) {
            int maxIdx;
            if ((int)g_ChatBufferLineCount - 1)   // 0x007cd64e
                maxIdx = (int)g_pTextIO->ThumbTravel * clamped / ((int)g_ChatBufferLineCount - 1);   // 0x007cd64e
            else
                maxIdx = 0;
            int* field88 = g_pTextIO->ThumbRect;
            if (field88) {
                field88[1] = (int)g_pTextIO->ThumbMaxY - maxIdx;
                field88 = g_pTextIO->ThumbRect;
                field88[3] = (int)g_pTextIO->ThumbHeight + field88[1];
                CopyRect(g_pTextIO->ThumbDestRect, g_pTextIO->ThumbRect); // 0x005e32ac
            }
            g_pTextIO->up_display(); // 0x0049b7c6
            g_pTextIO->NeedsRedraw = 1;
        }
    }
}
